#include "Engine/Core/NamedStrings.hpp"
#include "Engine/Core/Rgba8.hpp"
#include "Engine/Math/IntVec2.hpp"
#include "Engine/Math/Vec2.hpp"

void NamedStrings::PopulateFromXmlDocument(XmlElement const& element)
{
	XmlAttribute const* att = element.FirstAttribute();
	while (att)
	{
		char const* attributeName = att->Name();
		char const* attributeValue = att->Value();
		SetValue(attributeName, attributeValue); 
		att = att->Next();
	}

}

void NamedStrings::SetValue(std::string const& keyName, std::string const& newValue)
{
	m_keyValues[keyName] = newValue;
}

std::string NamedStrings::GetValue(std::string const& keyName, std::string const& defaultValue) const
{
	std::map<std::string, std::string>::const_iterator attributeValue = m_keyValues.find(keyName);
	if (attributeValue == m_keyValues.end())
	{
		return defaultValue;
	}
	else
	{
		return attributeValue->second;
	}
}

float NamedStrings::GetValue(std::string const& keyName, float defaultValue) const
{
	std::map<std::string, std::string>::const_iterator attributeValue = m_keyValues.find(keyName);
	if (attributeValue == m_keyValues.end())
	{
		return defaultValue;
	}
	else
	{
		
		return static_cast<float>(atof(attributeValue->second.c_str()));
	}
}

bool NamedStrings::GetValue(std::string const& keyName, bool defaultValue) const
{
	std::map<std::string, std::string>::const_iterator attributeValue = m_keyValues.find(keyName);
	if (attributeValue == m_keyValues.end())
	{
		return defaultValue;
	}
	else
	{
		if (attributeValue->second[0] == 'T' || attributeValue->second[0] == 't' || attributeValue->second == "true" || attributeValue->second == "True")
		{
			return true;
		}
		else if (attributeValue->second[0] == 'F' || attributeValue->second[0] == 'f' || attributeValue->second == "false" || attributeValue->second == "False")
		{
			return false;
		}
		else
		{
			return false;
		}
	}
}

int NamedStrings::GetValue(std::string const& keyName, int defaultValue) const
{
	std::map<std::string, std::string>::const_iterator attributeValue = m_keyValues.find(keyName);
	if (attributeValue == m_keyValues.end())
	{
		return defaultValue;
	}
	else
	{

		return atoi(attributeValue->second.c_str());
	}
}

std::string NamedStrings::GetValue(std::string const& keyName, char const* defaultValue)
{
	std::map<std::string, std::string>::const_iterator attributeValue = m_keyValues.find(keyName);
	if (attributeValue == m_keyValues.end())
	{
		std::string defaultString = defaultValue;
		return defaultString;
	}
	else
	{
		return attributeValue->second;
	}
}

Rgba8 NamedStrings::GetValue(std::string keyName, Rgba8 defaultValue)
{
	std::map<std::string, std::string>::const_iterator attributeValue = m_keyValues.find(keyName);
	if (attributeValue == m_keyValues.end())
	{
	
		return defaultValue;
	}
	else
	{
		Rgba8 attributeColor;
		attributeColor.SetFromText(attributeValue->second.c_str());
		return attributeColor;
	}
}

Vec2 NamedStrings::GetValue(std::string keyName, Vec2 defaultValue)
{
	std::map<std::string, std::string>::const_iterator attributeValue = m_keyValues.find(keyName);
	if (attributeValue == m_keyValues.end())
	{

		return defaultValue;
	}
	else
	{
		Vec2 attributeVector;
		attributeVector.SetFromText(attributeValue->second.c_str());
		return attributeVector;
	}
}

IntVec2 NamedStrings::GetValue(std::string keyName, IntVec2 defaultValue)
{
	std::map<std::string, std::string>::const_iterator attributeValue = m_keyValues.find(keyName);
	if (attributeValue == m_keyValues.end())
	{

		return defaultValue;
	}
	else
	{
		IntVec2 attributeVector;
		attributeVector.SetFromText(attributeValue->second.c_str());
		return attributeVector;
	}
}
