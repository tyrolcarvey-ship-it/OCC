#pragma once

#ifdef _DLL_EXPORTS
#define DLL_API _declspec(dllexport)
#else
#define DLL_API _declspec(dllimport)
#endif

#include <functional>
#include <string>
#include <map>

class CBase
{
public:
	CBase() {};
	virtual ~CBase() {};
	virtual void wk() = 0;
	virtual void readF() = 0;
	virtual void writeF() = 0;
	virtual size_t getLen() = 0;
	virtual void getContent(char* str) = 0;
	//设置读文件路径
	virtual void sRFP(const std::string& rFP) = 0;
	//设置写文件路径
	virtual void sWFP(const std::string& wFP) = 0;
};

/**
*	Point3D						3D点数据结构体
*	double Xcoordinate			X轴坐标信息
*	double Ycoordinate			Y轴坐标信息
*	double Zcoordinate			Z轴坐标信息
*/
typedef struct Point3D
{
	double x;
	double y;
	double z;
	double Xcoordinate;
	double Ycoordinate;
	double Zcoordinate;
}POINT3D_T;

/**
*	PointCloud3D				3D点云数据结构体
*	double Xcoordinate[1000]	X轴坐标信息
*	double Ycoordinate[1000]	Y轴坐标信息
*	double Zcoordinate[1000]	Z轴坐标信息
*/
typedef struct PointCloud3D
{
	double Xcoordinate[1000];
	double Ycoordinate[1000];
	double Zcoordinate[1000];
}POINTCLOUD3D_T;

/**
*	MessageSignal消息信号结构体
*	int stateA		C#端写状态位	0:默认状态		1:写入信息		-1:读取的数据有误	10:手动停止		4:传点信号
*	int stateB		3D端写状态位	0:默认状态		1:写入信息		-1:读取的数据有误	2:再次打标信号	10:手动停止
*	double dataType	数据类型		0:空数据		1:3D点云数据	2:新一轮打标		3:预设点数据
*	double dataLen	数据长度		传输的点云数据的总字节长度
*/
typedef struct MessageSignal
{
	int stateA;
	int stateB;
	double dataType;
	double dataLen;
}MSGSIGNAL_T;

/// <summary>
/// 多面轮廓度传输信号结构
/// </summary>
typedef struct SignMemory
{
	/// <summary>
	/// 上位机/3D软件读写状态
	/// -1：出错	0：默认(上位机软件可写)	1：上位机写入完成	2：3D软件写入完成	3：上位机/3D软件正在操作	4：测试完毕(3D软件弹出)
	/// </summary>
	int state;

	/// <summary>
	/// 总长度
	/// </summary>
	int TotalLength;

	/// <summary>
	/// 标识字节长度
	/// </summary>
	int idLength;

	/// <summary>
	/// 路径字节长度
	/// </summary>
	int pathLength;

	/// <summary>
	/// 数组长度
	/// </summary>
	int ArrayNum;
}SIGNMEMORY_T;

//上位机方的数据格式--仅供参考
/// <summary>
/// 多面轮廓度传输数据结构
/// </summary>
typedef struct dataMemory
{
	/// <summary>
	/// 面轮廓度
	/// </summary>
	double profileOfSurface;

	/// <summary>
	/// 元素标识符
	/// </summary>
	std::string elementId;

	/// <summary>
	/// 3D模型文件
	/// </summary>
	std::string modelFilePath;
	
	/// <summary>
	/// 坐标点集X
	/// </summary>
	double* Xcoordinate;

	/// <summary>
	/// 坐标点集Y
	/// </summary>
	double* Ycoordinate;

	/// <summary>
	/// 坐标点集Z
	/// </summary>
	double* Zcoordinate;
}DATAMEMORY_T;

//str:用于接收共享内存信号 res:获取信号标志 0:成功 -1:失败
using callbackSignal_t = std::function<void(char* str, int res)>;
//str:用于接收共享内存数据 res:获取数据标志 0:成功 -1:失败
using callbackData_t = std::function<void(char* str, int res)>;
//str:用于接收共享内存信号 res:获取信号标志 0:成功 -1:失败
using callback_t = std::function<void(char* str, int res)>;
/// <summary>
/// 标准机和3D软件多模型数据传输回调函数
/// </summary>
using callbackMultiModelF_t = std::function<void(char* signal, int res)>;

class CIPCBase
{
public:
	CIPCBase() {};
	~CIPCBase() {};
public:
	/**
	* 注册回调函数 cb:信号处理函数 str:用于接收信号字符串 len:信号长度
	*/
	virtual void setCallBackSignal(const callbackSignal_t& cb, char* str, int len) = 0;

	/**
	* 注册回调函数 cb:数据处理函数 str:用于接收数据字符串 len:数据长度
	*/
	virtual void setCallBackData(const callbackData_t& cb, char* str, int len) = 0;

	/**
	*	void initThread():初始化线程
	*/
	virtual void initThread() = 0;

	/**
	* void setMReadDataSign(bool isRead):是否读取共享内存数据
	*/
	virtual void setMReadData(bool isRead) = 0;

	/**
	* void setMReadSignal(bool isRead):是否读取共享内存信号
	*/
	virtual void setMReadSignal(bool isRead) = 0;

	/**
	*	void releaseSDThread():释放线程
	*/
	virtual void releaseSDThread() = 0;

	/**
	* void notificateStart():通知C#端开始打标
	*/
	virtual void notificateStart() = 0;

	/**
	* 注册回调函数 cb:信号处理函数 str:用于接收信号字符串 len:信号长度
	*/
	virtual void setCallBack(const callback_t& cb, char* str, int len) = 0;

	/**
	* function:
	*	createShareMemory(int sharedMemorySize):创建共享内存
	* param:
	*	int sharedMemorySize：共享内存大小
	* return:
	*	int：0创建成功 -1创建失败 -2共享内存已存在
	*/
	virtual int createShareMemory(int sharedMemorySize = 1024) = 0;

	/**
	* function:
	*	writeToSharedMemory(const char*, int& strLen):将数据写入共享内存
	* param:
	*	const char* str：写入的数据
	* param:
	*	int& strLen：写入的数据长度
	* return:
	*	int：0写入成功 -1写入失败
	*/
	virtual int writeToSharedMemory(const char* str, int& strLen) = 0;
	
	/**
	* function:
	*	setZeroSignalSharedMemory():将共享内存的信号置为0
	* return:
	*	int：0写入成功 -1写入失败
	*/
	virtual int setZeroSignalSharedMemory() = 0;

	/**
	* function:
	*	writeToSignalSharedMemory(const char* str, double strLen):写信号到共享内存
	* param:
	*	const char* str：写入的信号
	* param:
	*	double strLen：写入的信号长度
	* return:
	*	int：0写入成功 -1写入失败
	*/
	virtual int writeToSignalSharedMemory(const char* str, double strLen) = 0;

	/**
	* function:
	*	readFromSharedMemory(char*, int& strLen):从共享内存读取数据
	* param:
	*	char* str：读取的数据
	* param:
	*	int& strLen：读取的数据长度
	* return:
	*	int：0读取成功 -1读取失败
	*/
	virtual int readFromSharedMemory(char* str, int& strLen) = 0;

	//启动轮询线程
	virtual void startThread() = 0;

	//释放轮询线程
	virtual void releaseThread() = 0;

	/**
	* function:
	*	clearSharedMemory:清空共享内存内容
	* return:
	*	int：0清空成功 -1清空失败
	*/
	virtual int clearSharedMemory() = 0;

	/// <summary>
	/// 多模型通信
	/// </summary>
	/// <param name="str"></param>
	/// <param name="strLen"></param>
	/// <returns></returns>

	/// <summary>
	/// 写信号
	/// </summary>
	/// <param name="str"></param>
	/// <param name="strLen"></param>
	/// <returns></returns>
	virtual int writeToMySignalSharedMemory(const char* str, double strLen) = 0;

	/// <summary>
	/// 读信号
	/// </summary>
	/// <param name="str"></param>
	/// <param name="len"></param>
	/// <returns></returns>
	virtual int readFromMySignalSharedMemory(char* str, int len) = 0;

	/// <summary>
	/// 写数据
	/// </summary>
	/// <param name="str"></param>
	/// <param name="strLen"></param>
	/// <returns></returns>
	virtual int writeToMyDataSharedMemory(const char* str, double strLen) = 0;

	/// <summary>
	/// 读数据
	/// </summary>
	/// <param name="str"></param>
	/// <param name="len"></param>
	/// <returns></returns>
	virtual int readFromMyDataSharedMemory(char* str, int len) = 0;

	/// <summary>
	/// 初始化信号轮询线程
	/// </summary>
	virtual void initMyThread() = 0;

	/// <summary>
	/// 释放信号轮询线程
	/// </summary>
	virtual void releaseMyThread() = 0;
	/// <summary>
	/// 设置数据处理回调函数
	/// </summary>
	/// <param name="cb"></param>
	/// <param name="signal"></param>
	/// <param name="signalLen"></param>
	virtual void setCallBackMultiModel(const callbackMultiModelF_t& cb, char* signal, int signalLen) = 0;
};

extern "C" DLL_API CIPCBase * GetInstance();
extern "C" DLL_API CBase * GetInstanceT(const std::string & readPath = "", const std::string & writePath = "");
extern "C" DLL_API std::string string_To_UTF8(const std::string & str);
extern "C" DLL_API std::string UTF8ToString(const std::string & str);

extern "C" DLL_API int IncludeChinese(const char* str);