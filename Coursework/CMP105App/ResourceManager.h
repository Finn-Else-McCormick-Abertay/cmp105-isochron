#pragma once

#include <SFML/Graphics.hpp>

#include <unordered_map>
#include <string>

class ResourceManager {
	std::unordered_map<std::string, sf::Texture> loadedTextures;
	std::unordered_map<std::string, sf::Font> loadedFonts;
public:
	sf::Texture* getTexture(std::string identifier);
	sf::Font* getFont(std::string identifier);
};

