#pragma once
#include "Engine/Math/Vec2.hpp"
#include "Engine/Math/Vec3.hpp"
#include "Engine/Math/EulerAngles.hpp"
#include "Engine/Math/Mat44.hpp"
#include "Engine/Math/AABB2.hpp"
#include "Engine/Core/EngineCommon.hpp"

class Camera {

public: 
	
	enum Mode
	{
		MODE_ORTHOGRAPHIC,
		MODE_PERSPECTIVE,
		MODE_NUM
	};
	
	Camera() = default;
	~Camera() = default;
	void SetOrthoView(Vec2 const& bottomLeft, Vec2 const& topRight, float close = 0.f, float far = 1.f);
	void SetPerspectiveView(float aspect, float fov, float close, float far);

	void SetPositionAndOrientation(Vec3 const& position, EulerAngles const& orientation);
	void SetPosition(Vec3 const& position);
	Vec3 GetPosition() const;
	void SetOrientation(EulerAngles const& newOrientation);
	void SetViewport(AABB2 const& viewport);

	EulerAngles GetOrientation() const;
	AABB2 GetCameraViewport() const;
	Mat44 GetCameraToWorldTransform() const;
	Mat44 GetWorldToCameraTransform() const;

	void SetCameraToRenderTransform(Mat44 const& matrix);
	Mat44 GetCameraToRenderTransform() const;

	Mat44 GetRenderToClipTransform() const;

	Vec2 GetOrthoBottomLeft()  const;
	Vec2 GetOrthoTopRight() const;
	void TranslateCamera2D(Vec2 const& translation);

	Mat44 GetOrthographicMatrix() const;
	Mat44 GetPerspectiveMatrix() const;
	Mat44 GetProjectionMatrix() const;

protected: 
	Mode m_mode = MODE_ORTHOGRAPHIC;
	
	Vec3 m_position;
	EulerAngles m_orientation;

	Vec2 m_orthoBottomLeft;
	Vec2 m_orthoTopRight;
	float m_orthoNear;
	float m_orthoFar;

	float m_perspectiveAspect;
	float m_perspectiveFOV;
	float m_perspectiveNear;
	float m_perspectiveFar;

	Mat44 m_cameraToRenderTransform;

	AABB2 m_viewport = AABB2(0.f, 0.f, (float)g_engine->m_window->GetClientDimensions().x, (float)g_engine->m_window->GetClientDimensions().y);
};