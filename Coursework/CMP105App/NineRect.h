#pragma once

#include <SFML/Graphics.hpp>

#include "Vector2.h"

#include "Debug.h"

class NineRect : public sf::Drawable, public sf::Transformable {
	sf::Texture* texture;

	struct {
		sf::IntRect topLeft;		sf::IntRect topCentre;		sf::IntRect topRight;
		sf::IntRect centreLeft;		sf::IntRect centre;			sf::IntRect centreRight;
		sf::IntRect bottomLeft;		sf::IntRect bottomCentre;	sf::IntRect bottomRight;
	} textureBounds;

	int leftMargin, topMargin, rightMargin, bottomMargin;

	struct {
		sf::FloatRect topLeft;		sf::FloatRect topCentre;	sf::FloatRect topRight;
		sf::FloatRect centreLeft;	sf::FloatRect centre;		sf::FloatRect centreRight;
		sf::FloatRect bottomLeft;	sf::FloatRect bottomCentre;	sf::FloatRect bottomRight;
	} bounds;

	sf::VertexArray unwrappedQuads;

	void updateVertexArrays();

	float left, top, width, height;

	void draw(sf::RenderTarget& target, sf::RenderStates states) const;

public:
	NineRect(sf::Texture&, float left, float top, float width, float height, int texLeft, int texTop, int texWidth, int texHeight, int leftMargin, int topMargin, int rightMargin, int bottomMargin);
	NineRect(sf::Texture&, sf::FloatRect rect, sf::IntRect texRect, int leftMargin, int topMargin, int rightMargin, int bottomMargin);
	NineRect();

	const sf::Texture* getTexture() const;
	void setTexture(sf::Texture&);

	sf::FloatRect getBounds() const;
	void setBounds(float left, float top, float width, float height, bool update = true);
	void setBounds(sf::FloatRect);

	void setTextureBounds(int left, int top, int width, int height, int leftMargin, int topMargin, int rightMargin, int bottomMargin, bool update = true);
	void setTextureBounds(sf::IntRect rect, int leftMargin, int topMargin, int rightMargin, int bottomMargin);
};