#pragma once

#include <SFML/Graphics.hpp>

#include <unordered_map>
#include <string>

#include "BitmapFont.h"
#include "ResourceMap.h"

class BitmapFont;

class ResourceManager {
	std::unordered_map<std::string, sf::Texture> loadedTextures;
	std::unordered_map<std::string, sf::Font> loadedFonts;
	std::unordered_map<std::string, BitmapFont> loadedBitmapFonts;
public:
	sf::Texture* getTexture(std::string identifier, bool isFontTexture = false);
	sf::Font* getFont(std::string identifier);
	BitmapFont* getBitmapFont(std::string identifier);
};

