#pragma once

#include <iostream>
#include <iomanip>
#include <string>

namespace debug {
	template <typename...Args>
	void print(Args&&...args) {
		std::cout << "[DEBUG] ";
		(std::cout << ... << args) << std::endl;
	}
}