#include "ResourceManager.h"

// Allows the same texture to be reused by different sprites without loading multiple instances
sf::Texture* ResourceManager::getTexture(std::string identifier, bool isFontTexture) {
	std::string section; if (isFontTexture) { section = "font"; } else { section = "texture"; }
	std::string path = "Assets/" + section + "/" + identifier + ".png";

	if (isFontTexture) { identifier = "font/" + identifier; }

	if (loadedTextures.contains(identifier)) { return &loadedTextures[identifier]; }

	sf::Texture texture;
	if (texture.loadFromFile(path)) {
		loadedTextures[identifier] = texture;
		return &loadedTextures[identifier];
	}
	return nullptr;
}

const sf::SoundBuffer* ResourceManager::getSoundBuffer(std::string identifier) {
	if (loadedSoundBuffers.contains(identifier)) { return &loadedSoundBuffers[identifier]; }

	std::string path = "Assets/audio/" + identifier;
	sf::SoundBuffer soundBuffer;
	if (soundBuffer.loadFromFile(path)) {
		loadedSoundBuffers[identifier] = soundBuffer;
		return &loadedSoundBuffers[identifier];
	}
	return nullptr;
}

sf::Font* ResourceManager::getFont(std::string identifier) {
	if (loadedFonts.contains(identifier)) { return &loadedFonts[identifier]; }

	std::string path = "Assets/font/" + identifier + ".ttf";
	sf::Font font;
	if (font.loadFromFile(path)) {
		loadedFonts[identifier] = font;
		return &loadedFonts[identifier];
	}
	return nullptr;
}

BitmapFont* ResourceManager::getBitmapFont(std::string identifier) {
	if (loadedBitmapFonts.contains(identifier)) { return &loadedBitmapFonts[identifier]; }

	const FontData& data = DEFAULT_FONT_DATA.at(identifier);
	BitmapFont font = BitmapFont(identifier, data);
	loadedBitmapFonts[identifier] = font;
	return &loadedBitmapFonts[identifier];
}