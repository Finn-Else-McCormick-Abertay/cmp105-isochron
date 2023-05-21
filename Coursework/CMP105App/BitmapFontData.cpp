#include "BitmapFontData.h"

GlyphData::GlyphData(bool hasKerningLeft, bool hasKerningRight, bool hasBaseline, bool hasPosition, int kerningLeft, int kerningRight, int baseline, int x, int y) {
	hasCustomKerningLeft = hasKerningLeft, hasCustomKerningRight = hasKerningRight, hasCustomBaseline = hasBaseline, hasCustomPosition = hasPosition;
	this->kerningLeft = kerningLeft, this->kerningRight = kerningRight, this->baseline = baseline; customX = x, customY = y;
}

FontData::FontData(int width, int height, int baseline, int kerning, std::unordered_map<char, GlyphData> glyphInfo) {
	this->width = width, this->height = height; defaultBaseline = baseline, defaultKerning = kerning; this->glyphInfo = glyphInfo;
}
