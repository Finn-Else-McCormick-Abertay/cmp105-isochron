#include "ResourceManager.h"

// Allows the same texture to be reused by different sprites without loading multiple instances
sf::Texture* ResourceManager::getTexture(std::string identifier) {
	if (loadedTextures.count(identifier) != 0) { return &loadedTextures[identifier]; }

	std::string path = "Assets/texture/" + identifier + ".png";
	sf::Texture texture;
	if (texture.loadFromFile(path)) {
		loadedTextures[identifier] = texture;
		return &loadedTextures[identifier];
	}
	return nullptr;
}

sf::Font* ResourceManager::getFont(std::string identifier) {
	if (loadedFonts.count(identifier) != 0) { return &loadedFonts[identifier]; }

	std::string path = "Assets/font/" + identifier + ".ttf";
	sf::Font font;
	if (font.loadFromFile(path)) {
		loadedFonts[identifier] = font;
		return &loadedFonts[identifier];
	}
	return nullptr;
}