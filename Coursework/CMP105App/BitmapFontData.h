#pragma once

#include <unordered_map>

/* This is sectioned out like this because it needs to be used by ResourceManager, which compiles way before BitmapFontand so
  implodes if you make it try to reference things within BitmapFont. It's scuffed but I'm running out of time and it'll do. */

struct GlyphData {
	bool hasCustomKerningLeft, hasCustomKerningRight, hasCustomBaseline; bool hasCustomPosition;
	int kerningLeft, kerningRight, baseline; int customX, customY;
	GlyphData(bool hasKerningLeft = false, bool hasKerningRight = false, bool hasBaseline = false, bool hasPosition = false, int kerningLeft = 0, int kerningRight = 0, int baseline = 0, int x = 0, int y = 0);
};

struct FontData {
	int width, height, defaultKerning, defaultBaseline;
	std::unordered_map<char, GlyphData> glyphInfo;
	FontData(int width, int height, int baseline, int kerning, std::unordered_map<char, GlyphData> glyphInfo = {});
};
