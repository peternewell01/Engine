#include "Engine/Renderer/Camera.hpp"


void Camera::SetOrthoView(Vec2 const& bottomLeft, Vec2 const& topRight, float close, float far) {
	m_orthoBottomLeft = bottomLeft;
	m_orthoTopRight = topRight;
	m_orthoNear = close;
	m_orthoFar = far;
	m_mode = MODE_ORTHOGRAPHIC;
}

void Camera::SetPerspectiveView(float aspect, float fov, float close, float far)
{
	m_perspectiveAspect = aspect;
	m_perspectiveFOV = fov;
	m_perspectiveNear = close;
	m_perspectiveFar = far;
	m_mode = MODE_PERSPECTIVE;
}

void Camera::SetPositionAndOrientation(Vec3 const& position, EulerAngles const& orientation)
{
	m_position = position;
	m_orientation = orientation;
}

void Camera::SetPosition(Vec3 const& position)
{
	m_position = position;
}

Vec3 Camera::GetPosition() const
{
	return m_position;
}

void Camera::SetOrientation(EulerAngles const& newOrientation)
{
	m_orientation = newOrientation;
}

void Camera::SetViewport(AABB2 const& viewport)
{
	m_viewport = viewport;
}

EulerAngles Camera::GetOrientation() const
{
	return m_orientation;
}

AABB2 Camera::GetCameraViewport() const
{
	return m_viewport;
}

Mat44 Camera::GetCameraToWorldTransform() const
{
	Mat44 translation = Mat44::MakeTranslation3D(m_position);
	Mat44 rotation = m_orientation.GetAsMatrix_IFwd_JLeft_KUp();
	translation.OrthoNormalize_XFwd_YLeft_ZUp();
	translation.Append(rotation);
	return translation;
}

Mat44 Camera::GetWorldToCameraTransform() const
{
	Mat44 c2wMat = GetCameraToWorldTransform();
	
	return c2wMat.GetOrthonormalInverse();;
}

void Camera::SetCameraToRenderTransform(Mat44 const& matrix)
{
	m_cameraToRenderTransform = matrix;
}

Mat44 Camera::GetCameraToRenderTransform() const
{
	return m_cameraToRenderTransform;
}

Mat44 Camera::GetRenderToClipTransform() const
{
	return GetProjectionMatrix();
}

Vec2 Camera::GetOrthoBottomLeft() const {

	return m_orthoBottomLeft;
}

Vec2 Camera::GetOrthoTopRight() const {
	return m_orthoTopRight;
}

void Camera::TranslateCamera2D(Vec2 const& translation)
{
	m_orthoBottomLeft.x += translation.x;
	m_orthoTopRight.x += translation.x;

	m_orthoBottomLeft.y += translation.y;
	m_orthoTopRight.y += translation.y;
}

Mat44 Camera::GetOrthographicMatrix() const
{
	return Mat44::MakeOrthoProjection(m_orthoBottomLeft.x, m_orthoTopRight.x, m_orthoBottomLeft.y, m_orthoTopRight.y, m_orthoNear, m_orthoFar);
}

Mat44 Camera::GetPerspectiveMatrix() const
{
	
	return Mat44::MakePerspectiveProjection(m_perspectiveFOV, m_perspectiveAspect, m_perspectiveNear, m_perspectiveFar);
}

Mat44 Camera::GetProjectionMatrix() const
{
	if (m_mode == MODE_ORTHOGRAPHIC)
	{
		Mat44 orthoMatrix = GetOrthographicMatrix();
		return orthoMatrix;
	}
	else if (m_mode == MODE_PERSPECTIVE)
	{
		Mat44 perspMatrix = GetPerspectiveMatrix();
		return perspMatrix;
	}
	else
	{
		return Mat44();
	}
}
