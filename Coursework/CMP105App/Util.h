#pragma once

#include <sstream>

using std::to_string;

template <typename...Args>
std::string to_string(Args&&...args) {
	std::stringstream stream;
	(stream << ... << args);
	return stream.str();
}
