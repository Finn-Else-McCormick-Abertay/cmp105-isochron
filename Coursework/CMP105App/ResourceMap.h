#pragma once

#include <string>

#include "BitmapFontData.h"

const struct TextureIdentifier {
	inline static const std::string testBox = "test_box";
	inline static const std::string ui = "ui";
	inline static const std::string title = "title";

	inline static const std::string playerSpritesheet = "player/player_spritesheet";
};

const struct SoundBufferIdentifier {
	inline static const std::string menuMove = "menu/move.wav";
	inline static const std::string menuConfirm = "menu/confirm.wav";
};

const struct MusicIdentifier {
	inline static const std::string titleMusic = "Assets/audio/music/Hypnothis.ogg";
	inline static const std::string ingameMusic = "Assets/audio/music/In a Heartbeat.ogg";
};


const struct BitmapFontIdentifier {
	inline static const std::string gelatin = "gelatin mono";
	inline static const std::string nineteenEighty = "1980_v23_style1";
};

inline static const std::unordered_map<std::string, FontData> DEFAULT_FONT_DATA = {
	{ BitmapFontIdentifier::gelatin, FontData(7, 10, 1, 1, {
		{'j',GlyphData(false,true,false,false,0,2)}
		})},
	{ BitmapFontIdentifier::nineteenEighty, FontData(9, 10, 2, 3, {
		{'E',GlyphData(false,true,false,false,0,1)},
		{'F',GlyphData(false,true,false,false,0,1)},
		{'I',GlyphData(true,true,false,false,1,2)},
		{'J',GlyphData(false,true,false,false,0,1)},
		{'L',GlyphData(false,true,false,false,0,1)},
		{'M',GlyphData(true,true,false,false,0,0)},
		{'N',GlyphData(true,false,false,false,0)},
		{'T',GlyphData(false,true,false,false,0,1)},
		{'W',GlyphData(true,true,false,false,-1,0)},
		{'f',GlyphData(false,true,false,false,0,1)},
		{'i',GlyphData(true,true,false,false,1,2)},
		{'j',GlyphData(true,true,false,false,1,2)},
		{'l',GlyphData(true,true,false,false,1,2)},
		{'m',GlyphData(true,true,false,false,-1,0)},
		{'t',GlyphData(false,true,false,false,0,1)},
		{'n',GlyphData(false,true,false,false,0,0)},
		{'!',GlyphData(true,true,false,false,1,2)},
		{'|',GlyphData(true,true,false,false,1,2)},
		{'.',GlyphData(true,true,false,false,1,2)},
		{',',GlyphData(false,true,false,false,0,2)},
		{':',GlyphData(true,true,false,false,1,2)},
		{';',GlyphData(false,true,false,false,0,2)},
		{'-',GlyphData(false,true,false,false,0,1)},
		{'1',GlyphData(false,true,false,false,0,1)},
		{'4',GlyphData(true,false,false,false,0)}
		})}
};