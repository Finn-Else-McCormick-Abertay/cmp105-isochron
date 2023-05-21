#pragma once

#include "Global.h"
#include "BitmapFontData.h"

#include "SFML/Graphics.hpp"
#include <unordered_map>

class BitmapFont {
	sf::Texture* texture;

	int width, height;
	int baseline, kerning;

	std::unordered_map<char, GlyphData> glyphInformation;

public:
	BitmapFont(std::string fontTextureIdentifier, int width, int height, int baseline, int kerning, std::unordered_map<char, GlyphData> glyphInfo = {});
	BitmapFont(std::string fontTextureIdentifier, FontData data);
	BitmapFont();

	sf::Texture& getTexture() const;
	void setTexture(std::string fontTextureIdentifier);

	GlyphData getGlyphData(char);
	void setGlyphData(char, GlyphData);

	int getWidth() const; int getHeight() const;
	void setDimensions(int width, int height);

	int getBaseline() const;
	void setBaseline(int);

	int getKerning() const;
	void setKerning(int);
};

class BitmapGlyph : public sf::Sprite {
	BitmapFont* font;
public:
	BitmapGlyph(BitmapFont& font,int tileX,int tileY);
	BitmapGlyph(BitmapFont& font,char character);
};