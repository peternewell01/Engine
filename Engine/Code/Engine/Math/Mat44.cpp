#include "Engine/Math/Mat44.hpp"
#include "Engine/Math/MathUtils.hpp"

Mat44::Mat44()
{
	m_values[Ix] = 1.f;
	m_values[Iy] = 0.f;
	m_values[Iz] = 0.f;
	m_values[Iw] = 0.f;

	m_values[Jx] = 0.f;
	m_values[Jy] = 1.f;
	m_values[Jz] = 0.f;
	m_values[Jw] = 0.f;

	m_values[Kx] = 0.f;
	m_values[Ky] = 0.f;
	m_values[Kz] = 1.f;
	m_values[Kw] = 0.f;

	m_values[Tx] = 0.f;
	m_values[Ty] = 0.f;
	m_values[Tz] = 0.f;
	m_values[Tw] = 1.f;
}

Mat44::Mat44(Vec2 const& iBasis2D, Vec2 const& jBasis2D, Vec2 const& translation2D)
{
	m_values[Ix] = iBasis2D.x;
	m_values[Iy] = iBasis2D.y;
	m_values[Iz] = 0.f;
	m_values[Iw] = 0.f;

	m_values[Jx] = jBasis2D.x;
	m_values[Jy] = jBasis2D.y;
	m_values[Jz] = 0.f;
	m_values[Jw] = 0.f;
	
	m_values[Kx] = 0.f;
	m_values[Ky] = 0.f;
	m_values[Kz] = 1.f;
	m_values[Kw] = 0.f;

	m_values[Tx] = translation2D.x;
	m_values[Ty] = translation2D.y;
	m_values[Tz] = 0.f;
	m_values[Tw] = 1.f;
}

Mat44::Mat44(Vec3 const& iBasis3D, Vec3 const& jBasis3D, Vec3 const& kBasis3D, Vec3 const& translation3D)
{
	m_values[Ix] = iBasis3D.x;
	m_values[Iy] = iBasis3D.y;
	m_values[Iz] = iBasis3D.z;
	m_values[Iw] = 0.f;

	m_values[Jx] = jBasis3D.x;
	m_values[Jy] = jBasis3D.y;
	m_values[Jz] = jBasis3D.z;
	m_values[Jw] = 0.f;
	
	m_values[Kx] = kBasis3D.x;
	m_values[Ky] = kBasis3D.y;
	m_values[Kz] = kBasis3D.z;
	m_values[Kw] = 0.f;

	m_values[Tx] = translation3D.x;
	m_values[Ty] = translation3D.y;
	m_values[Tz] = translation3D.z;
	m_values[Tw] = 1.f;
}

Mat44::Mat44(Vec4 const& iBasis4D, Vec4 const& jBasis4D, Vec4 const& kBasis4D, Vec4 const& translation4D)
{
	m_values[Ix] = iBasis4D.x;
	m_values[Iy] = iBasis4D.y;
	m_values[Iz] = iBasis4D.z;
	m_values[Iw] = iBasis4D.w;

	m_values[Jx] = jBasis4D.x;
	m_values[Jy] = jBasis4D.y;
	m_values[Jz] = jBasis4D.z;
	m_values[Jw] = jBasis4D.w;

	m_values[Kx] = kBasis4D.x;
	m_values[Ky] = kBasis4D.y;
	m_values[Kz] = kBasis4D.z;
	m_values[Kw] = kBasis4D.w;

	m_values[Tx] = translation4D.x;
	m_values[Ty] = translation4D.y;
	m_values[Tz] = translation4D.z;
	m_values[Tw] = translation4D.w;
}

Mat44::Mat44(float const* sixteenValuesBasisMajor)
{
	for (int i = 0; i <= Tw; ++i)
	{
		m_values[i] = sixteenValuesBasisMajor[i];
	}
}

Mat44 const Mat44::MakeTranslation2D(Vec2 const& translationXY)
{
	Mat44 newMatrix = Mat44();
	newMatrix.m_values[Tx] = translationXY.x;
	newMatrix.m_values[Ty] = translationXY.y;
	return newMatrix;
}

Mat44 const Mat44::MakeTranslation3D(Vec3 const& translationXYZ)
{
	Mat44 newMatrix = Mat44();
	newMatrix.m_values[Tx] = translationXYZ.x;
	newMatrix.m_values[Ty] = translationXYZ.y;
	newMatrix.m_values[Tz] = translationXYZ.z;
	return newMatrix;
}

Mat44 const Mat44::MakeUniformScale2D(float uniformScaleXY)
{
	Mat44 newMatrix = Mat44();
	newMatrix.m_values[Ix] *= uniformScaleXY;
	newMatrix.m_values[Iy] *= uniformScaleXY;
	newMatrix.m_values[Jx] *= uniformScaleXY;
	newMatrix.m_values[Jy] *= uniformScaleXY;

	return newMatrix;
}

Mat44 const Mat44::MakeUniformScale3D(float uniformScaleXYZ)
{
	Mat44 newMatrix = Mat44();
	newMatrix.m_values[Ix] *= uniformScaleXYZ;
	newMatrix.m_values[Iy] *= uniformScaleXYZ;
	newMatrix.m_values[Iz] *= uniformScaleXYZ;
	newMatrix.m_values[Jx] *= uniformScaleXYZ;
	newMatrix.m_values[Jy] *= uniformScaleXYZ;
	newMatrix.m_values[Jz] *= uniformScaleXYZ;
	newMatrix.m_values[Kx] *= uniformScaleXYZ;
	newMatrix.m_values[Ky] *= uniformScaleXYZ;
	newMatrix.m_values[Kz] *= uniformScaleXYZ;

	return newMatrix;
}

Mat44 const Mat44::MakeNonUniformScale2D(Vec2 const& nonUniformScaleXY)
{
	Mat44 newMatrix = Mat44();
	newMatrix.m_values[Ix] *= nonUniformScaleXY.x;
	newMatrix.m_values[Iy] *= nonUniformScaleXY.y;
	newMatrix.m_values[Jx] *= nonUniformScaleXY.x;
	newMatrix.m_values[Jy] *= nonUniformScaleXY.y;

	return newMatrix;
}

Mat44 const Mat44::MakeNonUniformScale3D(Vec3 const nonUniformScaleXYZ)
{
	Mat44 newMatrix = Mat44();
	newMatrix.m_values[Ix] *= nonUniformScaleXYZ.x;
	newMatrix.m_values[Iy] *= nonUniformScaleXYZ.y;
	newMatrix.m_values[Iz] *= nonUniformScaleXYZ.z;
	newMatrix.m_values[Jx] *= nonUniformScaleXYZ.x;
	newMatrix.m_values[Jy] *= nonUniformScaleXYZ.y;
	newMatrix.m_values[Jz] *= nonUniformScaleXYZ.z;
	newMatrix.m_values[Kx] *= nonUniformScaleXYZ.x;
	newMatrix.m_values[Ky] *= nonUniformScaleXYZ.y;
	newMatrix.m_values[Kz] *= nonUniformScaleXYZ.z;

	return newMatrix;
}

Mat44 const Mat44::MakeZRotationDegrees(float rotationDegreesAboutZ)
{
	Mat44 newMatrix = Mat44();

	newMatrix.m_values[Ix] = CosDegrees(rotationDegreesAboutZ);
	newMatrix.m_values[Jy] = CosDegrees(rotationDegreesAboutZ);
	newMatrix.m_values[Iy] = SinDegrees(rotationDegreesAboutZ);
	newMatrix.m_values[Jx] = -SinDegrees(rotationDegreesAboutZ);

	return newMatrix;
}

Mat44 const Mat44::MakeXRotationDegrees(float rotationDegreesAboutX)
{
	Mat44 newMatrix = Mat44();

	newMatrix.m_values[Jy] = CosDegrees(rotationDegreesAboutX);
	newMatrix.m_values[Kz] = CosDegrees(rotationDegreesAboutX);
	newMatrix.m_values[Jz] = SinDegrees(rotationDegreesAboutX);
	newMatrix.m_values[Ky] = -SinDegrees(rotationDegreesAboutX);

	return newMatrix;
}

Mat44 const Mat44::MakeYRotationDegrees(float rotationDegreesAboutY)
{
	Mat44 newMatrix = Mat44();

	newMatrix.m_values[Ix] = CosDegrees(rotationDegreesAboutY);
	newMatrix.m_values[Kz] = CosDegrees(rotationDegreesAboutY);
	newMatrix.m_values[Iz] = -SinDegrees(rotationDegreesAboutY);
	newMatrix.m_values[Kx] = SinDegrees(rotationDegreesAboutY);

	return newMatrix;
}

Mat44 const Mat44::MakeOrthoProjection(float left, float right, float bottom, float top, float close, float far)
{
	float scaleX = 2 / (right - left);
	float scaleY = 2 / (top - bottom);
	float scaleZ = 1 / (far - close);
	float translateX = (left + right) / (left - right);
	float translateY = (bottom + top) / (bottom - top);
	float translateZ = -close / (far - close);
	Mat44 orthoMatrix = Mat44(Vec4(scaleX, 0.f, 0.f, 0.f), Vec4(0.f, scaleY, 0.f, 0.f), Vec4(0.f, 0.f, scaleZ, 0.f), Vec4(translateX, translateY, translateZ, 1.f));
	return orthoMatrix;
}

Mat44 const Mat44::MakePerspectiveProjection(float fovYDegrees, float aspect, float zNear, float zFar)
{
	Mat44 perspective = Mat44();

	float c = CosDegrees(fovYDegrees * .5f);
	float s = SinDegrees(fovYDegrees * .5f);

	float scaleY = c / s;
	float scaleX = scaleY / aspect;

	float scaleZ = zFar / (zFar - zNear);
	float translateZ = (zNear * zFar) / (zNear - zFar);
	 
	 perspective.m_values[Ix] = scaleX;
	 perspective.m_values[Jy] = scaleY;
	 perspective.m_values[Kz] = scaleZ;
	 perspective.m_values[Kw] = 1.f;
	 perspective.m_values[Tz] = translateZ;
	 perspective.m_values[Tw] = 0.f;

	return perspective;
}

Vec2 const Mat44::TransformVectorQuantity2D(Vec2 const& vectorQuantityXY) const
{
	float newX = (m_values[Ix] * vectorQuantityXY.x) + (m_values[Jx] * vectorQuantityXY.y);
	float newY = (m_values[Iy] * vectorQuantityXY.x) + (m_values[Jy] * vectorQuantityXY.y);
	return Vec2(newX, newY);
}

Vec3 const Mat44::TransformVectorQuantity3D(Vec3 const& vectorQuantityXYZ) const
{
	float newX = (m_values[Ix] * vectorQuantityXYZ.x) + (m_values[Jx] * vectorQuantityXYZ.y) + (m_values[Kx] * vectorQuantityXYZ.z);
	float newY = (m_values[Iy] * vectorQuantityXYZ.x) + (m_values[Jy] * vectorQuantityXYZ.y) + (m_values[Ky] * vectorQuantityXYZ.z);
	float newZ = (m_values[Iz] * vectorQuantityXYZ.x) + (m_values[Jz] * vectorQuantityXYZ.y) + (m_values[Kz] * vectorQuantityXYZ.z);
	return Vec3(newX, newY, newZ);
}

Vec2 const Mat44::TransformPosition2D(Vec2 const& positionXY) const
{
	float newX = (m_values[Ix] * positionXY.x) + (m_values[Jx] * positionXY.y) + (m_values[Tx] * 1.f);
	float newY = (m_values[Iy] * positionXY.x) + (m_values[Jy] * positionXY.y) + (m_values[Ty] * 1.f);
	return Vec2(newX, newY);
}

Vec3 const Mat44::TransformPosition3D(Vec3 const& positionXYZ) const
{
	float newX = (m_values[Ix] * positionXYZ.x) + (m_values[Jx] * positionXYZ.y) + (m_values[Kx] * positionXYZ.z) + (m_values[Tx] * 1.f);
	float newY = (m_values[Iy] * positionXYZ.x) + (m_values[Jy] * positionXYZ.y) + (m_values[Ky] * positionXYZ.z) + (m_values[Ty] * 1.f);
	float newZ = (m_values[Iz] * positionXYZ.x) + (m_values[Jz] * positionXYZ.y) + (m_values[Kz] * positionXYZ.z) + (m_values[Tz] * 1.f);
	return Vec3(newX, newY, newZ);
}

Vec4 const Mat44::TransformHomogeneous3D(Vec4 const& homogeneousPoint3D) const
{
	float newX = (m_values[Ix] * homogeneousPoint3D.x) + (m_values[Jx] * homogeneousPoint3D.y) + (m_values[Kx] * homogeneousPoint3D.z) + (m_values[Tx] * homogeneousPoint3D.w);
	float newY = (m_values[Iy] * homogeneousPoint3D.x) + (m_values[Jy] * homogeneousPoint3D.y) + (m_values[Ky] * homogeneousPoint3D.z) + (m_values[Ty] * homogeneousPoint3D.w);
	float newZ = (m_values[Iz] * homogeneousPoint3D.x) + (m_values[Jz] * homogeneousPoint3D.y) + (m_values[Kz] * homogeneousPoint3D.z) + (m_values[Tz] * homogeneousPoint3D.w);
	float newW = (m_values[Iw] * homogeneousPoint3D.x) + (m_values[Jw] * homogeneousPoint3D.y) + (m_values[Kw] * homogeneousPoint3D.z) + (m_values[Tw] * homogeneousPoint3D.w);
	return Vec4(newX, newY, newZ, newW);
}

float* Mat44::GetAsFloatArray()
{
	return &m_values[0];
}

float const* Mat44::GetAsFloatArray() const
{
	return &m_values[0];
}

Vec2 const Mat44::GetIBasis2D() const
{
	return Vec2(m_values[Ix], m_values[Iy]);
}

Vec2 const Mat44::GetJBasis2D() const
{
	return Vec2(m_values[Jx], m_values[Jy]);
}

Vec2 const Mat44::GetTranslation2D() const
{
	return Vec2(m_values[Tx], m_values[Ty]);
}

Vec3 const Mat44::GetIBasis3D() const
{
	return Vec3(m_values[Ix], m_values[Iy], m_values[Iz]);
}

Vec3 const Mat44::GetJBasis3D() const
{
	return Vec3(m_values[Jx], m_values[Jy], m_values[Jz]);
}

Vec3 const Mat44::GetKBasis3D() const
{
	return Vec3(m_values[Kx], m_values[Ky], m_values[Kz]);
}

Vec3 const Mat44::GetTranslation3D() const
{
	return Vec3(m_values[Tx], m_values[Ty], m_values[Tz]);
}

Vec4 const Mat44::GetIBasis4D() const
{
	return Vec4(m_values[Ix], m_values[Iy], m_values[Iz], m_values[Iw]);
}

Vec4 const Mat44::GetJBasis4D() const
{
	return Vec4(m_values[Jx], m_values[Jy], m_values[Jz], m_values[Jw]);
}

Vec4 const Mat44::GetKBasis4D() const
{
	return Vec4(m_values[Kx], m_values[Ky], m_values[Kz], m_values[Kw]);
}

Vec4 const Mat44::GetTranslation4D() const
{
	return Vec4(m_values[Tx], m_values[Ty], m_values[Tz], m_values[Tw]);
}

Mat44 const Mat44::GetOrthonormalInverse() const
{
	Mat44 result = *this;
	Mat44 inverseTranslation = MakeTranslation3D(Vec3(-result.m_values[Tx], -result.m_values[Ty], -result.m_values[Tz]));

	result.Transpose();

	result.Append(inverseTranslation);
	

	result.m_values[Iw] = 0.f;
	result.m_values[Jw] = 0.f;
	result.m_values[Kw] = 0.f;
	result.m_values[Tw] = 1.f;

	return result;
}

void Mat44::SetTranslation2D(Vec2 const& translationXY)
{
	m_values[Tx] = translationXY.x;
	m_values[Ty] = translationXY.y;
	m_values[Tz] = 0.f;
	m_values[Tw] = 1.f;
}

void Mat44::SetTranslation3D(Vec3 const& translationXYZ)
{
	m_values[Tx] = translationXYZ.x;
	m_values[Ty] = translationXYZ.y;
	m_values[Tz] = translationXYZ.z;
	m_values[Tw] = 1.f;
}

void Mat44::SetIJ2D(Vec2 const& iBasis2D, Vec2 const& jBasis2D)
{
	m_values[Ix] = iBasis2D.x;
	m_values[Iy] = iBasis2D.y;
	m_values[Iz] = 0.f;
	m_values[Iw] = 0.f;

	m_values[Jx] = jBasis2D.x;
	m_values[Jy] = jBasis2D.y;
	m_values[Jz] = 0.f;
	m_values[Jw] = 0.f;
}

void Mat44::SetIJT2D(Vec2 const& iBasis2D, Vec2 const& jBasis2D, Vec2 const& translationXY)
{
	m_values[Ix] = iBasis2D.x;
	m_values[Iy] = iBasis2D.y;
	m_values[Iz] = 0.f;
	m_values[Iw] = 0.f;

	m_values[Jx] = jBasis2D.x;
	m_values[Jy] = jBasis2D.y;
	m_values[Jz] = 0.f;
	m_values[Jw] = 0.f;

	m_values[Tx] = translationXY.x;
	m_values[Ty] = translationXY.y;
	m_values[Tz] = 0.f;
	m_values[Tw] = 1.f;
}

void Mat44::SetIJK3D(Vec3 const& iBasis3D, Vec3 const& jBasis3D, Vec3 const& kBasis3D)
{
	m_values[Ix] = iBasis3D.x;
	m_values[Iy] = iBasis3D.y;
	m_values[Iz] = iBasis3D.z;
	m_values[Iw] = 0.f;

	m_values[Jx] = jBasis3D.x;
	m_values[Jy] = jBasis3D.y;
	m_values[Jz] = jBasis3D.z;
	m_values[Jw] = 0.f;

	m_values[Kx] = kBasis3D.x;
	m_values[Ky] = kBasis3D.y;
	m_values[Kz] = kBasis3D.z;
	m_values[Kw] = 0.f;
}

void Mat44::SetIJKT3D(Vec3 const& iBasis3D, Vec3 const& jBasis3D, Vec3 const& kBasis3D, Vec3 const& translationXYZ)
{
	m_values[Ix] = iBasis3D.x;
	m_values[Iy] = iBasis3D.y;
	m_values[Iz] = iBasis3D.z;
	m_values[Iw] = 0.f;

	m_values[Jx] = jBasis3D.x;
	m_values[Jy] = jBasis3D.y;
	m_values[Jz] = jBasis3D.z;
	m_values[Jw] = 0.f;

	m_values[Kx] = kBasis3D.x;
	m_values[Ky] = kBasis3D.y;
	m_values[Kz] = kBasis3D.z;
	m_values[Kw] = 0.f;

	m_values[Tx] = translationXYZ.x;
	m_values[Ty] = translationXYZ.y;
	m_values[Tz] = translationXYZ.z;
	m_values[Tw] = 1.f;
}

void Mat44::SetIJKT4D(Vec4 const& iBasis4D, Vec4 const& jBasis4D, Vec4 const& kBasis4D, Vec4 const& translation4D)
{
	m_values[Ix] = iBasis4D.x;
	m_values[Iy] = iBasis4D.y;
	m_values[Iz] = iBasis4D.z;
	m_values[Iw] = iBasis4D.w;

	m_values[Jx] = jBasis4D.x;
	m_values[Jy] = jBasis4D.y;
	m_values[Jz] = jBasis4D.z;
	m_values[Jw] = jBasis4D.w;

	m_values[Kx] = kBasis4D.x;
	m_values[Ky] = kBasis4D.y;
	m_values[Kz] = kBasis4D.z;
	m_values[Kw] = kBasis4D.w;

	m_values[Tx] = translation4D.x;
	m_values[Ty] = translation4D.y;
	m_values[Tz] = translation4D.z;
	m_values[Tw] = translation4D.w;
}

void Mat44::Transpose()
{
	float iX = m_values[Ix];
	float iY = m_values[Iy];
	float iZ = m_values[Iz];
	float iW = m_values[Iw];

	float jX = m_values[Jx];
	float jY = m_values[Jy];
	float jZ = m_values[Jz];
	float jW = m_values[Jw];

	float kX = m_values[Kx];
	float kY = m_values[Ky];
	float kZ = m_values[Kz];
	float kW = m_values[Kw];

	float tX = m_values[Tx];
	float tY = m_values[Ty];
	float tZ = m_values[Tz];
	float tW = m_values[Tw];

	m_values[Ix] = iX;
	m_values[Jx] = iY;
	m_values[Kx] = iZ;
	m_values[Tx] = iW;

	m_values[Iy] = jX;
	m_values[Jy] = jY;
	m_values[Ky] = jZ;
	m_values[Ty] = jW;

	m_values[Iz] = kX;
	m_values[Jz] = kY;
	m_values[Kz] = kZ;
	m_values[Tz] = kW;
	
	m_values[Iw] = tX;
	m_values[Jw] = tY;
	m_values[Kw] = tZ;
	m_values[Tw] = tW;

}

void Mat44::OrthoNormalize_XFwd_YLeft_ZUp()
{
	Vec3 iBasis = GetIBasis3D();
	iBasis = iBasis.GetNormalized();
	m_values[Ix] = iBasis.x;
	m_values[Iy] = iBasis.y;
	m_values[Iz] = iBasis.z;

	Vec3 kBasis = GetKBasis3D();
	float kBasisInfluence = DotProduct3D(kBasis, iBasis);
	Vec3 kBasisIVector = iBasis * kBasisInfluence;
	kBasis -= kBasisIVector;

	kBasis = kBasis.GetNormalized();

	m_values[Kx] = kBasis.x;
	m_values[Ky] = kBasis.y;
	m_values[Kz] = kBasis.z;

	Vec3 jBasis = GetJBasis3D();
	float jBasisInfluence = DotProduct3D(jBasis, iBasis);
	Vec3 jBasisIVector = iBasis * jBasisInfluence;
	jBasis -= jBasisIVector;

	float jBasisKInfluence = DotProduct3D(jBasis, kBasis);
	Vec3 jBasisKVector = kBasis * jBasisKInfluence;
	jBasis -= jBasisKVector;

	jBasis = jBasis.GetNormalized();

	m_values[Jx] = jBasis.x;
	m_values[Jy] = jBasis.y;
	m_values[Jz] = jBasis.z;

}

void Mat44::Append(Mat44 const& appendThis)
{
	Mat44 resultantMatrix = Mat44();

	resultantMatrix.m_values[Ix] = (m_values[Ix] * appendThis.m_values[Ix]) + (m_values[Jx] * appendThis.m_values[Iy]) + (m_values[Kx] * appendThis.m_values[Iz]) + (m_values[Tx] * appendThis.m_values[Iw]);
	resultantMatrix.m_values[Iy] = (m_values[Iy] * appendThis.m_values[Ix]) + (m_values[Jy] * appendThis.m_values[Iy]) + (m_values[Ky] * appendThis.m_values[Iz]) + (m_values[Ty] * appendThis.m_values[Iw]);
	resultantMatrix.m_values[Iz] = (m_values[Iz] * appendThis.m_values[Ix]) + (m_values[Jz] * appendThis.m_values[Iy]) + (m_values[Kz] * appendThis.m_values[Iz]) + (m_values[Tz] * appendThis.m_values[Iw]);
	resultantMatrix.m_values[Iw] = (m_values[Iw] * appendThis.m_values[Ix]) + (m_values[Jw] * appendThis.m_values[Iy]) + (m_values[Kw] * appendThis.m_values[Iz]) + (m_values[Tw] * appendThis.m_values[Iw]);

	resultantMatrix.m_values[Jx] = (m_values[Ix] * appendThis.m_values[Jx]) + (m_values[Jx] * appendThis.m_values[Jy]) + (m_values[Kx] * appendThis.m_values[Jz]) + (m_values[Tx] * appendThis.m_values[Jw]);
	resultantMatrix.m_values[Jy] = (m_values[Iy] * appendThis.m_values[Jx]) + (m_values[Jy] * appendThis.m_values[Jy]) + (m_values[Ky] * appendThis.m_values[Jz]) + (m_values[Ty] * appendThis.m_values[Jw]);
	resultantMatrix.m_values[Jz] = (m_values[Iz] * appendThis.m_values[Jx]) + (m_values[Jz] * appendThis.m_values[Jy]) + (m_values[Kz] * appendThis.m_values[Jz]) + (m_values[Tz] * appendThis.m_values[Jw]);
	resultantMatrix.m_values[Jw] = (m_values[Iw] * appendThis.m_values[Jx]) + (m_values[Jw] * appendThis.m_values[Jy]) + (m_values[Kw] * appendThis.m_values[Jz]) + (m_values[Tw] * appendThis.m_values[Jw]);

	resultantMatrix.m_values[Kx] = (m_values[Ix] * appendThis.m_values[Kx]) + (m_values[Jx] * appendThis.m_values[Ky]) + (m_values[Kx] * appendThis.m_values[Kz]) + (m_values[Tx] * appendThis.m_values[Kw]);
	resultantMatrix.m_values[Ky] = (m_values[Iy] * appendThis.m_values[Kx]) + (m_values[Jy] * appendThis.m_values[Ky]) + (m_values[Ky] * appendThis.m_values[Kz]) + (m_values[Ty] * appendThis.m_values[Kw]);
	resultantMatrix.m_values[Kz] = (m_values[Iz] * appendThis.m_values[Kx]) + (m_values[Jz] * appendThis.m_values[Ky]) + (m_values[Kz] * appendThis.m_values[Kz]) + (m_values[Tz] * appendThis.m_values[Kw]);
	resultantMatrix.m_values[Kw] = (m_values[Iw] * appendThis.m_values[Kx]) + (m_values[Jw] * appendThis.m_values[Ky]) + (m_values[Kw] * appendThis.m_values[Kz]) + (m_values[Tw] * appendThis.m_values[Kw]);

	resultantMatrix.m_values[Tx] = (m_values[Ix] * appendThis.m_values[Tx]) + (m_values[Jx] * appendThis.m_values[Ty]) + (m_values[Kx] * appendThis.m_values[Tz]) + (m_values[Tx] * appendThis.m_values[Tw]);
	resultantMatrix.m_values[Ty] = (m_values[Iy] * appendThis.m_values[Tx]) + (m_values[Jy] * appendThis.m_values[Ty]) + (m_values[Ky] * appendThis.m_values[Tz]) + (m_values[Ty] * appendThis.m_values[Tw]);
	resultantMatrix.m_values[Tz] = (m_values[Iz] * appendThis.m_values[Tx]) + (m_values[Jz] * appendThis.m_values[Ty]) + (m_values[Kz] * appendThis.m_values[Tz]) + (m_values[Tz] * appendThis.m_values[Tw]);
	resultantMatrix.m_values[Tw] = (m_values[Iw] * appendThis.m_values[Tx]) + (m_values[Jw] * appendThis.m_values[Ty]) + (m_values[Kw] * appendThis.m_values[Tz]) + (m_values[Tw] * appendThis.m_values[Tw]);

	for (int i = 0; i <= Tw; ++i)
	{
		m_values[i] = resultantMatrix.m_values[i];
	}
}

void Mat44::AppendZRotation(float rotationDegreesAboutZ)
{
	Mat44 appendMatrix = MakeZRotationDegrees(rotationDegreesAboutZ);
	Mat44 resultantMatrix = Mat44();

	resultantMatrix.m_values[Ix] = (m_values[Ix] * appendMatrix.m_values[Ix]) + (m_values[Jx] * appendMatrix.m_values[Iy]);
	resultantMatrix.m_values[Iy] = (m_values[Iy] * appendMatrix.m_values[Ix]) + (m_values[Jy] * appendMatrix.m_values[Iy]);
	resultantMatrix.m_values[Iz] = (m_values[Iz] * appendMatrix.m_values[Ix]) + (m_values[Jz] * appendMatrix.m_values[Iy]);
	resultantMatrix.m_values[Iw] = (m_values[Iw] * appendMatrix.m_values[Ix]) + (m_values[Jw] * appendMatrix.m_values[Iy]);

	resultantMatrix.m_values[Jx] = (m_values[Ix] * appendMatrix.m_values[Jx]) + (m_values[Jx] * appendMatrix.m_values[Jy]);
	resultantMatrix.m_values[Jy] = (m_values[Iy] * appendMatrix.m_values[Jx]) + (m_values[Jy] * appendMatrix.m_values[Jy]);
	resultantMatrix.m_values[Jz] = (m_values[Iz] * appendMatrix.m_values[Jx]) + (m_values[Jz] * appendMatrix.m_values[Jy]);
	resultantMatrix.m_values[Jw] = (m_values[Iw] * appendMatrix.m_values[Jx]) + (m_values[Jw] * appendMatrix.m_values[Jy]);

	resultantMatrix.m_values[Kx] = (m_values[Kx] * appendMatrix.m_values[Kz]);
	resultantMatrix.m_values[Ky] = (m_values[Ky] * appendMatrix.m_values[Kz]);
	resultantMatrix.m_values[Kz] = (m_values[Kz] * appendMatrix.m_values[Kz]);
	resultantMatrix.m_values[Kw] = (m_values[Kw] * appendMatrix.m_values[Kz]);

	resultantMatrix.m_values[Tx] = (m_values[Tx] * appendMatrix.m_values[Tw]);
	resultantMatrix.m_values[Ty] = (m_values[Ty] * appendMatrix.m_values[Tw]);
	resultantMatrix.m_values[Tz] = (m_values[Tz] * appendMatrix.m_values[Tw]);
	resultantMatrix.m_values[Tw] = (m_values[Tw] * appendMatrix.m_values[Tw]);

	for (int i = 0; i <= Tw; ++i)
	{
		m_values[i] = resultantMatrix.m_values[i];
	}
}

void Mat44::AppendYRotation(float rotationDegreesAboutY)
{
	Mat44 appendMatrix = MakeYRotationDegrees(rotationDegreesAboutY);
	Mat44 resultantMatrix = Mat44();

	resultantMatrix.m_values[Ix] = (m_values[Ix] * appendMatrix.m_values[Ix]) + (m_values[Kx] * appendMatrix.m_values[Iz]);
	resultantMatrix.m_values[Iy] = (m_values[Iy] * appendMatrix.m_values[Ix]) + (m_values[Ky] * appendMatrix.m_values[Iz]);
	resultantMatrix.m_values[Iz] = (m_values[Iz] * appendMatrix.m_values[Ix]) + (m_values[Kz] * appendMatrix.m_values[Iz]);
	resultantMatrix.m_values[Iw] = (m_values[Iw] * appendMatrix.m_values[Ix]) + (m_values[Kw] * appendMatrix.m_values[Iz]);

	resultantMatrix.m_values[Jx] = (m_values[Jx] * appendMatrix.m_values[Jy]);
	resultantMatrix.m_values[Jy] = (m_values[Jy] * appendMatrix.m_values[Jy]);
	resultantMatrix.m_values[Jz] = (m_values[Jz] * appendMatrix.m_values[Jy]);
	resultantMatrix.m_values[Jw] = (m_values[Jw] * appendMatrix.m_values[Jy]);

	resultantMatrix.m_values[Kx] = (m_values[Ix] * appendMatrix.m_values[Kx]) + (m_values[Kx] * appendMatrix.m_values[Kz]);
	resultantMatrix.m_values[Ky] = (m_values[Iy] * appendMatrix.m_values[Kx]) + (m_values[Ky] * appendMatrix.m_values[Kz]);
	resultantMatrix.m_values[Kz] = (m_values[Iz] * appendMatrix.m_values[Kx]) + (m_values[Kz] * appendMatrix.m_values[Kz]);
	resultantMatrix.m_values[Kw] = (m_values[Iw] * appendMatrix.m_values[Kx]) + (m_values[Kw] * appendMatrix.m_values[Kz]);

	resultantMatrix.m_values[Tx] = (m_values[Tx] * appendMatrix.m_values[Tw]);
	resultantMatrix.m_values[Ty] = (m_values[Ty] * appendMatrix.m_values[Tw]);
	resultantMatrix.m_values[Tz] = (m_values[Tz] * appendMatrix.m_values[Tw]);
	resultantMatrix.m_values[Tw] = (m_values[Tw] * appendMatrix.m_values[Tw]);

	for (int i = 0; i <= Tw; ++i)
	{
		m_values[i] = resultantMatrix.m_values[i];
	}
}

void Mat44::AppendXRotation(float rotationDegreesAboutX)
{
	Mat44 appendMatrix = MakeXRotationDegrees(rotationDegreesAboutX);
	Mat44 resultantMatrix = Mat44();

	resultantMatrix.m_values[Ix] = (m_values[Ix] * appendMatrix.m_values[Ix]);
	resultantMatrix.m_values[Iy] = (m_values[Iy] * appendMatrix.m_values[Ix]);
	resultantMatrix.m_values[Iz] = (m_values[Iz] * appendMatrix.m_values[Ix]);
	resultantMatrix.m_values[Iw] = (m_values[Iw] * appendMatrix.m_values[Ix]);

	resultantMatrix.m_values[Jx] = (m_values[Jx] * appendMatrix.m_values[Jy]) + (m_values[Kx] * appendMatrix.m_values[Jz]);
	resultantMatrix.m_values[Jy] = (m_values[Jy] * appendMatrix.m_values[Jy]) + (m_values[Ky] * appendMatrix.m_values[Jz]);
	resultantMatrix.m_values[Jz] = (m_values[Jz] * appendMatrix.m_values[Jy]) + (m_values[Kz] * appendMatrix.m_values[Jz]);
	resultantMatrix.m_values[Jw] = (m_values[Jw] * appendMatrix.m_values[Jy]) + (m_values[Kw] * appendMatrix.m_values[Jz]);

	resultantMatrix.m_values[Kx] = (m_values[Jx] * appendMatrix.m_values[Ky]) + (m_values[Kx] * appendMatrix.m_values[Kz]);
	resultantMatrix.m_values[Ky] = (m_values[Jy] * appendMatrix.m_values[Ky]) + (m_values[Ky] * appendMatrix.m_values[Kz]);
	resultantMatrix.m_values[Kz] = (m_values[Jz] * appendMatrix.m_values[Ky]) + (m_values[Kz] * appendMatrix.m_values[Kz]);
	resultantMatrix.m_values[Kw] = (m_values[Jw] * appendMatrix.m_values[Ky]) + (m_values[Kw] * appendMatrix.m_values[Kz]);

	resultantMatrix.m_values[Tx] = (m_values[Tx] * appendMatrix.m_values[Tw]);
	resultantMatrix.m_values[Ty] = (m_values[Ty] * appendMatrix.m_values[Tw]);
	resultantMatrix.m_values[Tz] = (m_values[Tz] * appendMatrix.m_values[Tw]);
	resultantMatrix.m_values[Tw] = (m_values[Tw] * appendMatrix.m_values[Tw]);

	for (int i = 0; i <= Tw; ++i)
	{
		m_values[i] = resultantMatrix.m_values[i];
	}
}

void Mat44::AppendTranslation2D(Vec2 const& translationXY)
{
	Mat44 appendMatrix = MakeTranslation2D(translationXY);
	Mat44 resultantMatrix = Mat44();

	resultantMatrix.m_values[Ix] = (m_values[Ix] * appendMatrix.m_values[Ix]);
	resultantMatrix.m_values[Iy] = (m_values[Iy] * appendMatrix.m_values[Ix]);
	resultantMatrix.m_values[Iz] = (m_values[Iz] * appendMatrix.m_values[Ix]);
	resultantMatrix.m_values[Iw] = (m_values[Iw] * appendMatrix.m_values[Ix]);

	resultantMatrix.m_values[Jx] = (m_values[Jx] * appendMatrix.m_values[Jy]);
	resultantMatrix.m_values[Jy] = (m_values[Jy] * appendMatrix.m_values[Jy]);
	resultantMatrix.m_values[Jz] = (m_values[Jz] * appendMatrix.m_values[Jy]);
	resultantMatrix.m_values[Jw] = (m_values[Jw] * appendMatrix.m_values[Jy]);

	resultantMatrix.m_values[Kx] = (m_values[Kx] * appendMatrix.m_values[Kz]);
	resultantMatrix.m_values[Ky] = (m_values[Ky] * appendMatrix.m_values[Kz]);
	resultantMatrix.m_values[Kz] = (m_values[Kz] * appendMatrix.m_values[Kz]);
	resultantMatrix.m_values[Kw] = (m_values[Kw] * appendMatrix.m_values[Kz]);

	resultantMatrix.m_values[Tx] = (m_values[Ix] * appendMatrix.m_values[Tx]) + (m_values[Jx] * appendMatrix.m_values[Ty]) + (m_values[Tx] * appendMatrix.m_values[Tw]);
	resultantMatrix.m_values[Ty] = (m_values[Iy] * appendMatrix.m_values[Tx]) + (m_values[Jy] * appendMatrix.m_values[Ty]) + (m_values[Ty] * appendMatrix.m_values[Tw]);
	resultantMatrix.m_values[Tz] = (m_values[Iz] * appendMatrix.m_values[Tx]) + (m_values[Jz] * appendMatrix.m_values[Ty]) + (m_values[Tz] * appendMatrix.m_values[Tw]);
	resultantMatrix.m_values[Tw] = (m_values[Iw] * appendMatrix.m_values[Tx]) + (m_values[Jw] * appendMatrix.m_values[Ty]) + (m_values[Tw] * appendMatrix.m_values[Tw]);

	for (int i = 0; i <= Tw; ++i)
	{
		m_values[i] = resultantMatrix.m_values[i];
	}

}

void Mat44::AppendTranslation3D(Vec3 const& translationXYZ)
{
	Mat44 appendMatrix = MakeTranslation3D(translationXYZ);
	Mat44 resultantMatrix = Mat44();

	resultantMatrix.m_values[Ix] = (m_values[Ix] * appendMatrix.m_values[Ix]);
	resultantMatrix.m_values[Iy] = (m_values[Iy] * appendMatrix.m_values[Ix]);
	resultantMatrix.m_values[Iz] = (m_values[Iz] * appendMatrix.m_values[Ix]);
	resultantMatrix.m_values[Iw] = (m_values[Iw] * appendMatrix.m_values[Ix]);

	resultantMatrix.m_values[Jx] = (m_values[Jx] * appendMatrix.m_values[Jy]);
	resultantMatrix.m_values[Jy] = (m_values[Jy] * appendMatrix.m_values[Jy]);
	resultantMatrix.m_values[Jz] = (m_values[Jz] * appendMatrix.m_values[Jy]);
	resultantMatrix.m_values[Jw] = (m_values[Jw] * appendMatrix.m_values[Jy]);

	resultantMatrix.m_values[Kx] = (m_values[Kx] * appendMatrix.m_values[Kz]);
	resultantMatrix.m_values[Ky] = (m_values[Ky] * appendMatrix.m_values[Kz]);
	resultantMatrix.m_values[Kz] = (m_values[Kz] * appendMatrix.m_values[Kz]);
	resultantMatrix.m_values[Kw] = (m_values[Kw] * appendMatrix.m_values[Kz]);

	resultantMatrix.m_values[Tx] = (m_values[Ix] * appendMatrix.m_values[Tx]) + (m_values[Jx] * appendMatrix.m_values[Ty]) + (m_values[Kx] * appendMatrix.m_values[Tz]) + (m_values[Tx] * appendMatrix.m_values[Tw]);
	resultantMatrix.m_values[Ty] = (m_values[Iy] * appendMatrix.m_values[Tx]) + (m_values[Jy] * appendMatrix.m_values[Ty]) + (m_values[Ky] * appendMatrix.m_values[Tz]) + (m_values[Ty] * appendMatrix.m_values[Tw]);
	resultantMatrix.m_values[Tz] = (m_values[Iz] * appendMatrix.m_values[Tx]) + (m_values[Jz] * appendMatrix.m_values[Ty]) + (m_values[Kz] * appendMatrix.m_values[Tz]) + (m_values[Tz] * appendMatrix.m_values[Tw]);
	resultantMatrix.m_values[Tw] = (m_values[Iw] * appendMatrix.m_values[Tx]) + (m_values[Jw] * appendMatrix.m_values[Ty]) + (m_values[Kw] * appendMatrix.m_values[Tz]) + (m_values[Tw] * appendMatrix.m_values[Tw]);

	for (int i = 0; i <= Tw; ++i)
	{
		m_values[i] = resultantMatrix.m_values[i];
	}
}

void Mat44::AppendScaleUniform2D(float uniformScaleXY)
{
	for (int i = 0; i < Kx; ++i)
	{
		m_values[i] *= uniformScaleXY;
	}
}

void Mat44::AppendScaleUniform3D(float uniformScaleXYZ)
{
	for (int i = 0; i < Tx; ++i)
	{
		m_values[i] *= uniformScaleXYZ;
	}
}

void Mat44::AppendScaleNonUniform2D(Vec2 const& nonUniformScaleXY)
{
	m_values[Ix] *= nonUniformScaleXY.x;
	m_values[Iy] *= nonUniformScaleXY.x;
	m_values[Iz] *= nonUniformScaleXY.x;
	m_values[Iw] *= nonUniformScaleXY.x;
	m_values[Jx] *= nonUniformScaleXY.y;
	m_values[Jy] *= nonUniformScaleXY.y;
	m_values[Jz] *= nonUniformScaleXY.y;
	m_values[Jw] *= nonUniformScaleXY.y;
}

void Mat44::AppendScaleNonUniform3D(Vec3 const& nonUniformScaleXYZ)
{
	m_values[Ix] *= nonUniformScaleXYZ.x;
	m_values[Iy] *= nonUniformScaleXYZ.x;
	m_values[Iz] *= nonUniformScaleXYZ.x;
	m_values[Iw] *= nonUniformScaleXYZ.x;
	m_values[Jx] *= nonUniformScaleXYZ.y;
	m_values[Jy] *= nonUniformScaleXYZ.y;
	m_values[Jz] *= nonUniformScaleXYZ.y;
	m_values[Jw] *= nonUniformScaleXYZ.y;
	m_values[Kx] *= nonUniformScaleXYZ.z;
	m_values[Ky] *= nonUniformScaleXYZ.z;
	m_values[Kz] *= nonUniformScaleXYZ.z;
	m_values[Kw] *= nonUniformScaleXYZ.z;
}

