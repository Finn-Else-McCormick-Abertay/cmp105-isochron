#pragma once

#include "BitmapFont.h"

#include <vector>

#include "Debug.h"

class BitmapText : public sf::Drawable, public sf::Transformable {
	BitmapFont font; sf::Color color;

	std::vector<BitmapGlyph> glyphs;

	void draw(sf::RenderTarget& target, sf::RenderStates states) const override;

	float width = 0, height = 0;

public:
	BitmapText(BitmapFont& font, std::string text, sf::Color color = sf::Color::Black);
	BitmapText();

	sf::FloatRect getBounds() const;

	void setText(std::string);
};