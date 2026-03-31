#pragma once
#ifndef SPHERECAMERA_H
#define SPHERECAMERA_H

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <cmath>
#include <iostream>

#ifdef _MSC_VER
#   include <gp_Ax2.hxx>
#   include <gp_Pnt.hxx>
#   include <gp_Dir.hxx>
#   include <V3d_View.hxx>  // OCC视图头文件
#endif

// 相机移动枚举（保留原有，不影响读取逻辑）
enum Camera_Movement {
    FORWARD = 0,
    BACKWARD = 1,
    LEFT = 2,
    RIGHT = 3,
    UP = 4,
    DOWN = 5
};

class SphereCamera
{
public:
    // 相机核心参数（从OCC读取后同步）
    glm::vec3 Position;   // 相机位置（对应OCC的Eye）
    glm::vec3 Front;      // 相机前向向量（看向目标点）
    glm::vec3 Up;         // 相机上方向（对应OCC的Up）
    glm::vec3 Right;      // 相机右方向（计算得出）
    glm::vec3 WorldUp;    // 世界坐标系上方向（与OCC Up一致）
    glm::vec3 Center;     // 相机目标点（对应OCC的At）

    // 球坐标参数（基于Position和Center计算）
    float Zenith;   // 与+Y轴夹角（0~180°，限制范围避免极端值）
    float Azimuth;  // 绕Y轴旋转角（0~360°）
    float R;        // 相机到目标点的距离（半径）

    // 相机配置（保留原有）
    float MovementSpeed = 15.0f;
    float Zoom = 45.0f;

public:
    /*-----------------------------------------------------------
     * 默认构造函数：初始化默认参数（后续通过SyncFromOCC更新）
     *----------------------------------------------------------*/
    SphereCamera(glm::vec3 defaultPos = glm::vec3(0, 0, 10),
        glm::vec3 defaultWorldUp = glm::vec3(0, 1, 0))
        : Position(defaultPos),
        WorldUp(defaultWorldUp),
        Center(glm::vec3(0, 0, 0))  // 默认目标点为原点
    {
        // 初始化默认球坐标
        R = glm::length(Position - Center);
        Zenith = glm::degrees(std::acos((Position - Center).y / R));
        Azimuth = glm::degrees(std::atan2((Position - Center).x, (Position - Center).z));
        updateCameraVectors();  // 刷新方向向量
    }

    /*-----------------------------------------------------------
     * OCC专用构造函数：基于用户坐标系初始化（保留，不影响读取）
     *----------------------------------------------------------*/
#ifdef _MSC_VER
    SphereCamera(const gp_Ax2& userCoord, double distance = 10.0)
    {
        Center = glm::vec3(userCoord.Location().X(), userCoord.Location().Y(), userCoord.Location().Z());
        WorldUp = glm::vec3(userCoord.YDirection().X(), userCoord.YDirection().Y(), userCoord.YDirection().Z());
        R = static_cast<float>(distance);
        Zenith = 0.0f;   // 默认在+Z轴上方
        Azimuth = 0.0f;
        updatePositionFromSphere();  // 初始化相机位置
    }
#endif

    /*-----------------------------------------------------------
     * 核心修改：从OCC视图（V3d_View）读取相机参数并同步到SphereCamera
     * 功能：OCC视图 → SphereCamera（替代原SyncToOCC的“设置”逻辑）
     *----------------------------------------------------------*/
#ifdef _MSC_VER
    void SyncFromOCC(const V3d_View* view)
    {
        // 1. 校验OCC视图指针有效性
        if (view == nullptr)
        {
            std::cerr << "[SphereCamera] Error: V3d_View pointer is null!" << std::endl;
            return;
        }

        // 2. 从OCC视图读取相机关键参数（double转float适配glm）
        Standard_Real occEyeX, occEyeY, occEyeZ;    // OCC相机位置（Eye）
        Standard_Real occAtX, occAtY, occAtZ;      // OCC相机目标点（At）
        Standard_Real occUpX, occUpY, occUpZ;      // OCC相机上方向（Up）

        view->Eye(occEyeX, occEyeY, occEyeZ);      // 读取OCC相机位置
        view->At(occAtX, occAtY, occAtZ);          // 读取OCC相机目标点
        view->Up(occUpX, occUpY, occUpZ);          // 读取OCC相机上方向

        // 3. 同步到SphereCamera成员变量
        Position = glm::vec3(static_cast<float>(occEyeX),
            static_cast<float>(occEyeY),
            static_cast<float>(occEyeZ));  // 相机位置（关键：从OCC获取）
        Center = glm::vec3(static_cast<float>(occAtX),
            static_cast<float>(occAtY),
            static_cast<float>(occAtZ));    // 目标点
        Up = glm::vec3(static_cast<float>(occUpX),
            static_cast<float>(occUpY),
            static_cast<float>(occUpZ));      // 上方向
        WorldUp = Up;  // 同步世界坐标系上方向（与OCC保持一致）

        // 4. 重新计算球坐标参数（基于OCC读取的Position和Center）
        glm::vec3 relPos = Position - Center;  // 相机相对于目标点的向量
        R = glm::length(relPos);               // 相机到目标点的距离（半径）

        // 5. 边界处理：避免相机与目标点重合（除以零错误）
        if (R < 1e-6f)  // 阈值：避免浮点精度问题
        {
            R = 1.0f;                // 默认半径
            relPos = glm::vec3(0, 0, R);  // 默认相机在目标点Z轴正方向
            Position = Center + relPos;   // 重置相机位置
        }

        // 6. 计算球坐标角度（Zenith：与Y轴夹角；Azimuth：绕Y轴旋转角）
        Zenith = glm::degrees(std::acos(relPos.y / R));  // 0~180°
        Azimuth = glm::degrees(std::atan2(relPos.x, relPos.z));  // 0~360°

        // 7. 限制仰角范围（避免相机翻转导致方向异常）
        Zenith = std::max(1.0f, std::min(179.0f, Zenith));

        // 8. 刷新相机方向向量（Front/Right）
        updateCameraVectors();
    }
#endif

    /*-----------------------------------------------------------
     * 视图矩阵（保留原有：基于当前相机参数计算）
     *----------------------------------------------------------*/
    glm::mat4 GetViewMatrix() const
    {
        return glm::lookAt(Position, Center, Up);
    }

    /*-----------------------------------------------------------
     * 相机旋转（保留原有：基于球坐标更新位置）
     *----------------------------------------------------------*/
    void Rotate(float dAzimuth, float dZenith)
    {
        Azimuth += dAzimuth;
        Zenith += dZenith;

        // 限制仰角范围（避免极端值）
        Zenith = std::max(1.0f, std::min(179.0f, Zenith));

        updatePositionFromSphere();  // 基于新球坐标更新相机位置
    }

    /*-----------------------------------------------------------
     * 相机平移（保留原有：同步移动相机和目标点）
     *----------------------------------------------------------*/
    void Pan(float dx, float dy)
    {
        float scale = R / 500.0f;  // 平移缩放系数（适配屏幕尺寸）
        glm::vec3 moveVec = Right * dx * scale + Up * dy * scale;

        Center += moveVec;  // 目标点平移
        Position += moveVec;  // 相机位置同步平移
    }

    /*-----------------------------------------------------------
     * 基于球坐标更新相机位置（保留原有）
     *----------------------------------------------------------*/
    void updatePositionFromSphere()
    {
        float zenRad = glm::radians(Zenith);  // 角度转弧度
        float aziRad = glm::radians(Azimuth);

        // 计算相机相对于目标点的相对位置
        glm::vec3 relPos(
            R * std::sin(zenRad) * std::sin(aziRad),
            R * std::cos(zenRad),
            R * std::sin(zenRad) * std::cos(aziRad)
        );

        Position = Center + relPos;  // 更新相机绝对位置
        updateCameraVectors();       // 刷新方向向量
    }

    /*-----------------------------------------------------------
     * 更新相机方向向量（Front/Right/Up）（保留原有）
     *----------------------------------------------------------*/
    void updateCameraVectors()
    {
        Front = glm::normalize(Center - Position);  // 前向：指向目标点
        Right = glm::normalize(glm::cross(Front, WorldUp));  // 右向：前向×世界上方向
        Up = glm::normalize(glm::cross(Right, Front));       // 上向：右向×前向（确保正交）
    }

    /*-----------------------------------------------------------
     * （可选）删除原SyncToOCC函数：避免误调用（若不需要设置OCC相机）
     *----------------------------------------------------------*/
     // #ifdef _MSC_VER
     // void SyncToOCC(V3d_View* view) const { ... }  // 注释或删除此函数
     // #endif
};

#endif  // SPHERECAMERA_H