#pragma once

#include <SFML/Graphics.hpp>

#include <unordered_map>
#include <string>

class ResourceManager {
	std::unordered_map<std::string, sf::Texture> loadedTextures;
public:
	sf::Texture* getTexture(std::string identifier);
};

