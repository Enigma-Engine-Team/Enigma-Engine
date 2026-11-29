#pragma once

#include <string>
#include "emath/emath.h"

inline std::string ToString(const bool value)
{
	if (value)
		return "true";

	return "false";
}

inline std::string ToString(const int value)
{
	return std::to_string(value);
}

inline std::string ToString(const size_t value)
{
	return std::to_string(value);
}

inline std::string ToString(const long long value)
{
	return std::to_string(value);
}

inline std::string ToString(const float value)
{
	return std::to_string(value);
}

inline std::string ToString(const double value)
{
	return std::to_string(value);
}

inline std::string ToString(const unsigned int value)
{
	return std::to_string(value);
}

inline std::string ToString(const Math::Vector3D& value)
{
	return std::to_string(value.x) + ", " + std::to_string(value.y) + ", " + std::to_string(value.z);
}

inline std::string ToString(const char* value)
{
	return std::string(value);
}