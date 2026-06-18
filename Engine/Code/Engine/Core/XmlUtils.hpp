#pragma once
#include "Third Party/TinyXML2/tinyxml2.h"
#include "Engine/Core/StringUtils.hpp"

typedef tinyxml2::XMLElement XmlElement;
typedef tinyxml2::XMLAttribute XmlAttribute;
typedef tinyxml2::XMLDocument XmlDocument;
typedef tinyxml2::XMLError XmlResult;

struct Rgba8;
struct IntVec2;
struct Vec2;

int ParseXmlAttribute( XmlElement const& element, char const* attributeName, int defaultValue );
char ParseXmlAttribute( XmlElement const& element, char const* attributeName, char defaultValue );
bool ParseXmlAttribute ( XmlElement const& element, char const* attributeName, bool defaultValue );
float ParseXmlAttribute ( XmlElement const& element, char const* attributeName, float defaultValue );
Rgba8 ParseXmlAttribute ( XmlElement const& element, char const* attributeName, Rgba8 defaultValue );
Vec2 ParseXmlAttribute( XmlElement const& element, char const* attributeName, Vec2 defaultValue);
IntVec2 ParseXmlAttribute( XmlElement const& element, char const* attributeName, IntVec2 defaultValue );
std::string ParseXmlAttribute( XmlElement const& element, char const* attributeName, std::string const& defaultValue );
std::string ParseXmlAttribute( XmlElement const& element, char const* attributeName, char const* defaultValue );
Strings ParseXmlAttribute( XmlElement const& element, char const* attributeName, Strings const& defaultValue, char delimiter );
