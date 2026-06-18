#include "Engine/Core/XmlUtils.hpp"
#include "Engine/Core/Rgba8.hpp"
#include "Engine/Math/Vec2.hpp"
#include "Engine/Math/IntVec2.hpp"


int ParseXmlAttribute(XmlElement const& element, char const* attributeName, int defaultValue)
{
	int attributeValue = element.IntAttribute(attributeName, defaultValue);
	return attributeValue;
}

char ParseXmlAttribute(XmlElement const& element, char const* attributeName, char defaultValue)
{
	char attributeValue = static_cast<char>(element.IntAttribute(attributeName, defaultValue));
	return attributeValue;
}

bool ParseXmlAttribute(XmlElement const& element, char const* attributeName, bool defaultValue)
{
	bool attributeValue = element.BoolAttribute(attributeName, defaultValue);
	return attributeValue;
}

float ParseXmlAttribute(XmlElement const& element, char const* attributeName, float defaultValue)
{
	float attributeValue = element.FloatAttribute(attributeName, defaultValue);
	return attributeValue;
}

Rgba8 ParseXmlAttribute(XmlElement const& element, char const* attributeName, Rgba8 defaultValue)
{
	Rgba8 attributeValue;
	const char* rgbaValues = element.Attribute(attributeName);
	if (rgbaValues[0] == 0)
	{
		return defaultValue;
	}
	else
	{
		attributeValue.SetFromText(rgbaValues);
		return attributeValue;
	}
}

Vec2 ParseXmlAttribute(XmlElement const& element, char const* attributeName, Vec2 defaultValue)
{
	Vec2 attributeValue;


	const char* vec2Values = element.Attribute(attributeName);
	if (vec2Values[0] == 0)
	{
		return defaultValue;
	}
	else
	{
		attributeValue.SetFromText(vec2Values);
		return attributeValue;
	}
}

IntVec2 ParseXmlAttribute(XmlElement const& element, char const* attributeName, IntVec2 defaultValue)
{
	IntVec2 attributeValue;
	const char* intVec2Values = element.Attribute(attributeName);
	if (intVec2Values[0] == 0)
	{
		return defaultValue;
	}
	else
	{
		attributeValue.SetFromText(intVec2Values);
		return attributeValue;
	}
}

std::string ParseXmlAttribute(XmlElement const& element, char const* attributeName, std::string const& defaultValue)
{
	std::string attributeValue = element.Attribute(attributeName);

	if (attributeValue.size() == 0)
	{
		return defaultValue;
	}
	else
	{
		return attributeValue;
	}
}

std::string ParseXmlAttribute(XmlElement const& element, char const* attributeName, char const* defaultValue)
{
	if (element.Attribute(attributeName) != 0)
	{
		std::string attributeValue = element.Attribute(attributeName);

		if (attributeValue.size() == 0)
		{
			std::string defaultString = defaultValue;
			return defaultString;
		}
		else
		{
			return attributeValue;
		}
	}
	else
	{
		std::string defaultString = defaultValue;
		return defaultString;
	}
}

Strings ParseXmlAttribute(XmlElement const& element, char const* attributeName, Strings const& defaultValue, char delimiter)
{
	Strings attributeValue;
	std::string strings = element.Attribute(attributeName);
	if (strings.size() == 0)
	{
		return defaultValue;
	}
	else
	{
		attributeValue = SplitStringOnDelimiter(strings, delimiter);
		return attributeValue;
	}
}
