#pragma once

#include "Global.h"
#include <SFML/Graphics.hpp>

#include <iostream>
#include <sstream>
#include "Vector2.h"
#include <vector>

namespace debug {
	template <typename...Args>
	void print(Args&&...args) {
		std::cout << "[DEBUG] ";
		(std::cout << ... << args) << std::endl;
	}

	template <typename...Args>
	std::string asString(Args&&...args) {
		std::stringstream stream;
		(stream << ... << args);
		return stream.str();
	}

	

	static struct DebugData {
		sf::Font debugFont;
		
		DebugData();
	} debugData;

	void drawPolygon(sf::VertexArray, sf::Color = sf::Color::White, unsigned int frames = 1);
	void drawLine(Vector2, Vector2, float thickness = 3, sf::Color = sf::Color::Red, unsigned int frames = 1);
	void drawPoint(Vector2, float thickness = 3, sf::Color = sf::Color::Magenta, unsigned int frames = 1);
	void drawText(std::string, Vector2, unsigned int size = 10, sf::Color = sf::Color::Black, unsigned int frames = 1);
}