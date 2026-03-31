#include "stdafx.h"
#include "GocatorManager.h"
//#include "pch.h"
#include "..\..\gocator\move\include\NetUdpDll.h"

#define INVALID_RANGE_DOUBLE    (-1.7976931348623157e+308)    
#define IS_ZERO_DATA(a) (fabs(((a)-INVALID_RANGE_DOUBLE)) <= 0.000001)

namespace {
	NET_UDPIPADD MOVE_MACHINE_INFO = {
		_T("192.168.3.100"),//本机
		2001, //本机
		_T("192.168.3.199"),//目标机
		2000, //目标机
	};
	motionpara MOVE_ACTION_DATA_USE;

	const int OBJECT_LEN_DEFAULT_MM = 50;
	const int SPEED_DEFAULT = 5000;
	const int ACCELERATION_DEFAULT = 4000;
	const int RAIL_SPACE_DEFALUT = 10;
	const int WEEK_PULSE_DEFAULT = 5000;
}

GocatorManager* GocatorManager::Instance()
{
	static GocatorManager ins;
	return &ins;
}

bool GocatorManager::Init()
{
	if (m_isInitSuccess) {
		return true;
	}
	m_goHandlerPtr = std::make_shared<GocatorHandler>();

	// 设置为 轮廓扫描非均匀，软件触发
	if (!m_goHandlerPtr->Init() ||
		!m_goHandlerPtr->SetMode(ModeType::MODE_TYPE_PROFILE_NO_RESAMPLE) ||
		!m_goHandlerPtr->GetConfigPtr()->SetTriggerSource(GO_TRIGGER_SOFTWARE)) {
		return false;
	}

	if (InitNetUdp(MOVE_MACHINE_INFO, m_udp) != 0) {
		return false;
	}

	// 设置默认速度和加速度
	MOVE_ACTION_DATA_USE.speed = SPEED_DEFAULT;
	MOVE_ACTION_DATA_USE.acceleration = ACCELERATION_DEFAULT;
	SetMotorParasNet(MOVE_ACTION_DATA_USE, m_udp);

	m_objectLenMm = OBJECT_LEN_DEFAULT_MM;
	m_isInitSuccess = true;

    return true;
}

GocatorManager::~GocatorManager()
{
	m_isInitSuccess = false;
	if (m_goHandlerPtr && m_goHandlerPtr->IsInitSuccess()) {
		m_goHandlerPtr->StopSensor();
	}
}

void GocatorManager::ScanObjectLeft()
{
	if (!m_goHandlerPtr || !m_goHandlerPtr->IsInitSuccess()) {
		return;
	}
	m_goHandlerPtr->StartSensor();  // 需先开启
	m_goHandlerPtr->EnableSensorData();  // 可能数据失效 ，重新enable

	MoveMotor(DIR_MINUS, AXIS_Y);

	auto scanCnt = m_objectLenMm / 0.13;
	auto timeout = 1;
	TriggerExecuteForProfile(scanCnt, timeout, true);
}

void GocatorManager::ScanObjectRight()
{
	if (!m_goHandlerPtr || !m_goHandlerPtr->IsInitSuccess()) {
		return;
	}
	m_goHandlerPtr->StartSensor();  // 需先开启
	m_goHandlerPtr->EnableSensorData();

	MoveMotor(DIR_PLUS, AXIS_Y);

	auto scanCnt = m_objectLenMm / 0.13;
	auto timeout = 1;
	TriggerExecuteForProfile(scanCnt, timeout, true);
}

void GocatorManager::SetObjectLen(double mm)
{
	if (mm < 1) {
		m_objectLenMm = 1;
		return;
	}
	m_objectLenMm = mm;
}

std::shared_ptr<std::vector<POINT3D>> GocatorManager::GetXyzData()
{
	std::shared_lock<std::shared_mutex> lck(m_mtxXyzData);
	return m_xyzDataVec;
}

std::shared_ptr<GocatorHandler> GocatorManager::GetHandlerPtr()
{
	return m_goHandlerPtr;
}

std::shared_ptr<std::vector<ProfileLinePointData>> GocatorManager::GetProfileData()
{
	std::shared_lock<std::shared_mutex> lck(m_mtxData);
	return m_lineDataVec;
}


void GocatorManager::TriggerExecuteForProfile(unsigned int cnt, unsigned int durationMillsec, bool isCacheData)
{
	std::shared_ptr<std::vector<ProfileLinePointData>> dataTmp = std::make_shared<std::vector<ProfileLinePointData>>();

	for (int i = 0; i < cnt; ++i) {
		m_goHandlerPtr->TriggerSensor();
		Sleep(durationMillsec);
		if (isCacheData && m_goHandlerPtr->GetProfileCloudData()) {
			dataTmp->emplace_back(std::move(*m_goHandlerPtr->GetProfileCloudData()));
		}
	}

	TransformToXyzData(*dataTmp);

}

void GocatorManager::MoveMotor(DirectionSign dirSign, AxisXyz axis)
{
	auto speed = 1200 * m_objectLenMm / 260;

	MOVE_ACTION_DATA_USE.yweekpul = WEEK_PULSE_DEFAULT;
	MOVE_ACTION_DATA_USE.yrailspace = RAIL_SPACE_DEFALUT;
	MOVE_ACTION_DATA_USE.y = speed;

	auto ret = SendMotorMove(MOVE_ACTION_DATA_USE, dirSign, axis, m_udp);  // dir 0->减 1->加  ,index 0->x 1->y 2->z
}

bool GocatorManager::TransformToXyzData(const std::vector<ProfileLinePointData>& dataVec)
{
	if (dataVec.size() <= 0) {
		return false;
	}

	std::vector<ProfileLinePointData> dataVaild;
	GenVaildData(dataVec, dataVaild);

	std::shared_ptr<std::vector<POINT3D>> dataTmp = std::make_shared<std::vector<POINT3D>>();
	auto lenWalkMm = fabs(m_objectLenMm);
	auto step = lenWalkMm / dataVaild.size();
	auto startPos = -lenWalkMm / 2;

	for (auto& line : dataVaild) {
		startPos += step;
		for (auto& p : line) {
			if (IS_ZERO_DATA(p.z)) {
				continue;
			}
			auto x = IS_ZERO_DATA(p.x) ? 0 : p.x;
			auto y = startPos;
			auto z = IS_ZERO_DATA(p.z) ? 0 : p.z;
			POINT3D point{ x,y,z };
			dataTmp->emplace_back(std::move(point));
		}
	}

	{
		std::unique_lock<std::shared_mutex> lck(m_mtxXyzData);
		m_xyzDataVec.swap(dataTmp);
	}
	
	return true;
}

void GocatorManager::GenVaildData(const std::vector<ProfileLinePointData>& dataVec, std::vector<ProfileLinePointData>& dataGen)
{
	// 只留有效数据进行计算， 后面优化可以直接在取数据的地方只取有效值
	dataGen.clear();
	for (auto& line : dataVec) {
		ProfileLinePointData pointVec;
		for (auto& p : line) {
			if (IS_ZERO_DATA(p.z)) {
				continue;
			}
			ProfilePointLine point{ p.x, p.z, 0 };
			pointVec.emplace_back(std::move(point));
		}
		if (pointVec.size() > 0) {
			dataGen.emplace_back(std::move(pointVec));
		}
	}
}

bool GocatorManager::SaveVectorPointDataToFile(const std::vector<POINT3D>& data)
{
	auto flagNum = 01;
	FILE* fp = nullptr;
	std::string path = "./pointFile" + std::to_string(flagNum) + ".txt";
	if (fopen_s(&fp, path.c_str(), "w+")) {
		return false;
	}
	for (auto& p : data) {
		if (IS_ZERO_DATA(p.z)) {
			continue;
		}
		auto x = IS_ZERO_DATA(p.x) ? 0 : p.x;
		auto y = IS_ZERO_DATA(p.x) ? 0 : p.y;
		auto z = IS_ZERO_DATA(p.z) ? 0 : p.z;
		std::string s = std::to_string(x) + " " + std::to_string(y) + " " + std::to_string(z) + "\n";
		fwrite(s.c_str(), sizeof(char), s.size(), fp);
	}
	fclose(fp);
	return true;
}