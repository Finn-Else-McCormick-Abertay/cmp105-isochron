#include "ResourceManager.h"
#include <iostream>

// Allows the same texture to be reused by different sprites without loading multiple instances
sf::Texture* ResourceManager::getTexture(std::string identifier) {
	if (loadedTextures.count(identifier) != 0) { return &loadedTextures[identifier]; }

	sf::Texture texture;
	if (texture.loadFromFile(identifier)) {
		loadedTextures[identifier] = texture;
		return &loadedTextures[identifier];
	}
	return NULL;
}