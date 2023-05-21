#include "BitmapText.h"

BitmapText::BitmapText(BitmapFont& font, std::string text, sf::Color color) {
	this->font = font;
	this->color = color;
	setText(text);
}
BitmapText::BitmapText() {}

sf::FloatRect BitmapText::getBounds() const { return sf::FloatRect(-width/2,-height/2,width,height); }

void BitmapText::setText(std::string string) {
	int fontWidth = font.getWidth(), fontHeight = font.getHeight(), baseline = font.getBaseline(), kerning = font.getKerning();
	float textWidth = 0, textHeight = fontHeight, lineWidth = 0;
	int charPos = 0;
	for (char& c : string) {
		if (c == '\n') { charPos = 0; lineWidth = 0; textHeight += fontHeight + baseline; }
		else {
			glyphs.push_back(BitmapGlyph(font, c));
			GlyphData data = font.getGlyphData(c);
			int charBaseline = (data.hasCustomBaseline) ? data.baseline : baseline;
			int charKerningLeft = (data.hasCustomKerningLeft) ? data.kerningLeft : kerning;
			int charKerningRight = (data.hasCustomKerningRight) ? data.kerningRight : 0;

			glyphs[glyphs.size() - 1].setPosition(lineWidth - charKerningLeft, textHeight - fontHeight - charBaseline);
			glyphs[glyphs.size() - 1].setColor(color);
			charPos++;
			lineWidth += fontWidth - charKerningLeft - charKerningRight;
			textWidth = std::max(textWidth, lineWidth);
		}
	}
	textWidth -= kerning;
	width = textWidth; height = textHeight;
	setOrigin(width / 2, height / 2);
}

void BitmapText::draw(sf::RenderTarget& target, sf::RenderStates states) const {
	states.transform = getTransform();
	for (const BitmapGlyph& glyph : glyphs) { target.draw(glyph,states); }
}