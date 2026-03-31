#pragma once

#include <memory>
#include <shared_mutex>

#include "../../gocator/include/gocator_handler.h"
#include "../../gocator/move/include/NetUdp.h"

#include "..\..\inc\GeomCalc\CadBase.h"

class GocatorManager
{
private:
	enum DirectionSign {
		DIR_MINUS = 0,
		DIR_PLUS = 1,
	};

	enum AxisXyz {
		AXIS_X = 0,
		AXIS_Y = 1,
		AXIS_Z = 2,
	};

public:
	static GocatorManager* Instance();

	bool Init();
	~GocatorManager();

	void ScanObjectLeft();
	void ScanObjectRight();

	void SetObjectLen(double mm);
	bool IsInit();
	double GetObjectLen() const;
	
	std::shared_ptr<std::vector<POINT3D>> GetXyzData();

	std::shared_ptr<GocatorHandler> GetHandlerPtr();
	static bool SaveVectorPointDataToFile(const std::vector<POINT3D>& data);

private:
	// 需执行的次数, 每次时长: 单位毫秒
	void TriggerExecuteForProfile(unsigned int cnt, unsigned int durationMillsec, bool isCacheData);

	void MoveMotor(DirectionSign dirSign, AxisXyz axis);  // DirectionSign移动的正负值，AxisXyz移动x y z 哪个轴

	bool TransformToXyzData(const std::vector<ProfileLinePointData> &dataVec);
	void GenVaildData(const std::vector<ProfileLinePointData>& dataVec, std::vector<ProfileLinePointData>& dataGen);

private:
	std::shared_ptr<GocatorHandler> m_goHandlerPtr;
	CNetUdp m_udp;

	std::shared_mutex m_mtxData;
	std::shared_ptr<std::vector<ProfileLinePointData>> m_lineDataVec;
	std::shared_ptr<std::vector<ProfileLinePointData>> GetProfileData();

	std::shared_mutex m_mtxXyzData;
	std::shared_ptr<std::vector<POINT3D>> m_xyzDataVec;
	/*
	* speed = 1200 * m_objectLenMm / 260;
	* scanCnt = m_objectLenMm / 0.13;
	*/
	double m_objectLenMm{ 1 };  // 要扫描物体的长度 单位mm
	bool m_isInitSuccess{ false };

private:
	GocatorManager() = default;
	GocatorManager(const GocatorManager&) = delete;
	GocatorManager(GocatorManager&&) = delete;
	GocatorManager& operator= (const GocatorManager&) = delete;
	GocatorManager& operator= (GocatorManager&&) = delete;

};

inline bool GocatorManager::IsInit()
{
	return m_isInitSuccess;
}

inline double GocatorManager::GetObjectLen() const
{
	return m_objectLenMm;
}
