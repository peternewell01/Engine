#pragma once
#include "Engine/Core/XmlUtils.hpp"
#include <map>

class NamedStrings
{
public:
	void			PopulateFromXmlDocument(XmlElement const& element);
	void			SetValue( std::string const& keyName, std::string const& newValue);
	std::string		GetValue(std::string const& keyName, std::string const& defaultValue) const;
	float			GetValue(std::string const& keyName, float defaultValue) const;
	bool			GetValue(std::string const& keyName, bool defaultValue) const;
	int				GetValue(std::string const& keyName, int defaultValue) const;
	std::string		GetValue(std::string const& keyName, char const* defaultValue);
	Rgba8			GetValue(std::string keyName, Rgba8 defaultValue);
	Vec2			GetValue(std::string keyName, Vec2 defaultValue);
	IntVec2			GetValue(std::string keyName, IntVec2 defaultValue);

private:
	std::map<std::string, std::string> m_keyValues;
};