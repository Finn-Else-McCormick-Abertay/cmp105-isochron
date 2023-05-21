#include "BitmapFont.h"

BitmapFont::BitmapFont(std::string fontTextureIdentifier, int width, int height, int baseline, int kerning, std::unordered_map<char, GlyphData> glyphInfo) {
	setTexture(fontTextureIdentifier);
	setDimensions(width, height);
	setBaseline(baseline);
	setKerning(kerning);
	glyphInformation = glyphInfo;
}
BitmapFont::BitmapFont(std::string fontTextureIdentifier, FontData data) :
	BitmapFont(fontTextureIdentifier, data.width, data.height, data.defaultBaseline, data.defaultKerning, data.glyphInfo) {}
BitmapFont::BitmapFont() {
	texture = nullptr;
	setDimensions(0,0); setBaseline(0); setKerning(0);
}

GlyphData BitmapFont::getGlyphData(char c) {
	if (glyphInformation.contains(c)) { return glyphInformation[c]; }
	return GlyphData();
}
void BitmapFont::setGlyphData(char c, GlyphData data) { glyphInformation[c] = data; }

int BitmapFont::getWidth() const { return width; }
int BitmapFont::getHeight() const { return height; }
void BitmapFont::setDimensions(int width, int height) { this->width = width; this->height = height; }

int BitmapFont::getBaseline() const { return baseline; }
void BitmapFont::setBaseline(int newBaseline) { baseline = newBaseline; }

int BitmapFont::getKerning() const { return kerning; }
void BitmapFont::setKerning(int newKerning) { kerning = newKerning; }

sf::Texture& BitmapFont::getTexture() const { return *texture; }
void BitmapFont::setTexture(std::string fontTextureIdentifier) { texture = global::resourceManager->getTexture(fontTextureIdentifier,true); }


BitmapGlyph::BitmapGlyph(BitmapFont& font,int tileX,int tileY) {
	this->font = &font;
	setTexture(font.getTexture());
	int width = font.getWidth(), height = font.getHeight();
	setTextureRect({tileX * width, tileY * height, width, height});
}
BitmapGlyph::BitmapGlyph(BitmapFont& font, char character) {
	this->font = &font;
	setTexture(font.getTexture());
	GlyphData data = this->font->getGlyphData(character);
	int width = font.getWidth(), height = font.getHeight();
	int tileX, tileY;
	if (data.hasCustomPosition) { tileX = data.customX, tileY = data.customY; }
	else {
		sf::Vector2u textureSize = font.getTexture().getSize();
		int charPos = (int)character;
		int charsInRow = (textureSize.x / width);
		tileX = charPos % charsInRow;
		tileY = floor(charPos / charsInRow);
	}
	setTextureRect({ tileX * width, tileY * height, width, height });
}