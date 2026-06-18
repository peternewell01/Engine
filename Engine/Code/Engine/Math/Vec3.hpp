#pragma once

struct Vec3 {
public:
	float x = 0.0f;
	float y = 0.0f;
	float z = 0.0f;
public:
	Vec3() {}
	explicit Vec3(float initialX, float initialY, float initialZ);
	~Vec3() {}

	float GetLength() const;
	float GetLengthXY() const;
	float GetLengthSquared() const;
	float GetLengthXYSquared() const;
	float GetOrientationAboutZDegrees() const;
	float GetOrientationAboutZRadians() const;
	Vec3  GetRotatedAboutZDegrees(float rotationDegreesAboutZ) const;
	Vec3  GetRotatedAboutZRadians(float rotationRadiansAboutZ) const;
	Vec3  GetClampedToMaxLength(float maxLength) const;
	Vec3  GetNormalized() const;

	void  SetFromText(char const* stringToParseFrom);

	static const Vec3 MakeFromPolarRadians(float pitchRadians, float yawRadians, float length = 1.f);
	static const Vec3 MakeFromPolarDegrees(float pitchDegrees, float yawDegrees, float length = 1.f);

	bool		operator==(Vec3 const& compare) const;
	bool		operator!=(Vec3 const& compare) const;
	Vec3 const  operator+(Vec3 const& vecToAdd) const;
	Vec3 const  operator-(Vec3 const& vecToSubtract) const;
	Vec3 const	operator-() const;
	Vec3 const  operator*(float uniformScale) const;
	Vec3 const  operator*(Vec3 const& vecToMultiply) const;
	Vec3 const  operator/(float inverseScale) const;


	void		operator+=(Vec3 const& vecToAdd);
	void		operator-=(Vec3 const& vecToSubtract);
	void		operator*=(const float uniformScale);
	void		operator/=(const float uniformDivisor);
	void		operator=(Vec3 const& copyFrom);


	friend Vec3 const operator*(float uniformScale, Vec3 const& vecToScale);
};