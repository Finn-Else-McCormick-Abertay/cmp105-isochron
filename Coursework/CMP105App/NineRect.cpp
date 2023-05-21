#include "NineRect.h"

NineRect::NineRect(sf::Texture& texture, float left, float top, float width, float height, int texLeft, int texTop, int texWidth, int texHeight, int leftMargin, int topMargin, int rightMargin, int bottomMargin) {
	setTexture(texture);
	setTextureBounds(texLeft, texTop, texWidth, texHeight, leftMargin, topMargin, rightMargin, bottomMargin,false);
	setBounds(left, top, width, height, false);
	updateVertexArrays();
}

NineRect::NineRect(sf::Texture& texture, sf::FloatRect rect, sf::IntRect texRect, int leftMargin, int topMargin, int rightMargin, int bottomMargin) :
	NineRect(texture,rect.left,rect.top,rect.width,rect.height,texRect.left,texRect.top,texRect.width,texRect.height,leftMargin,topMargin,rightMargin,bottomMargin) {}

NineRect::NineRect() { texture = nullptr; setTextureBounds(0, 0, 0, 0, 0, 0, 0, 0, false); setBounds(0, 0, 0, 0, false); }



void NineRect::draw(sf::RenderTarget& target, sf::RenderStates states) const {
	states.texture = texture;
	states.transform = getTransform();
	target.draw(unwrappedQuads, states);
}

void NineRect::updateVertexArrays() {
	sf::FloatRect* boundsRects[9] = { &bounds.topLeft,&bounds.topCentre,&bounds.topRight,&bounds.centreLeft,&bounds.centre,&bounds.centreRight,&bounds.bottomLeft,&bounds.bottomCentre,&bounds.bottomRight };
	sf::IntRect*  textureRects[9] = { &textureBounds.topLeft,&textureBounds.topCentre,&textureBounds.topRight,&textureBounds.centreLeft,&textureBounds.centre,&textureBounds.centreRight,&textureBounds.bottomLeft,&textureBounds.bottomCentre,&textureBounds.bottomRight };

	unwrappedQuads = sf::VertexArray(sf::Quads);
	for (int i = 0; i < 9; i++) {
		sf::FloatRect& boundsRect = *boundsRects[i]; sf::IntRect& texRect = *textureRects[i];
		unwrappedQuads.append(sf::Vertex(Vector2( boundsRect.left, boundsRect.top ),										Vector2( texRect.left, texRect.top )));
		unwrappedQuads.append(sf::Vertex(Vector2( boundsRect.left + boundsRect.width, boundsRect.top ),						Vector2( texRect.left + texRect.width, texRect.top )));
		unwrappedQuads.append(sf::Vertex(Vector2( boundsRect.left + boundsRect.width, boundsRect.top + boundsRect.height ), Vector2( texRect.left + texRect.width, texRect.top + texRect.height )));
		unwrappedQuads.append(sf::Vertex(Vector2( boundsRect.left, boundsRect.top + boundsRect.height ),					Vector2( texRect.left, texRect.top + texRect.height )));
	}
}



const sf::Texture* NineRect::getTexture() const { return texture; }
void NineRect::setTexture(sf::Texture& newTexture) { texture = &newTexture; }

sf::FloatRect NineRect::getBounds() const { return sf::FloatRect(left,top,width,height); }
void NineRect::setBounds(float newLeft, float newTop, float newWidth, float newHeight, bool update) {
	left = newLeft; top = newTop; width = newWidth; height = newHeight;

	bounds.topLeft =	sf::FloatRect(left, top, leftMargin, topMargin);
	bounds.topCentre =	sf::FloatRect(left + leftMargin, top, width - leftMargin - rightMargin, topMargin);
	bounds.topRight =	sf::FloatRect(left + width - rightMargin, top, rightMargin, topMargin);

	bounds.centreLeft = sf::FloatRect(left, top + topMargin, leftMargin, height - topMargin - bottomMargin);
	bounds.centre =		sf::FloatRect(left + leftMargin, top + topMargin, width - leftMargin - rightMargin, height - topMargin - bottomMargin);
	bounds.centreRight =sf::FloatRect(left + width - rightMargin, top + topMargin, rightMargin, height - topMargin - bottomMargin);

	bounds.bottomLeft = sf::FloatRect(left, top + height - bottomMargin, leftMargin, bottomMargin);
	bounds.bottomCentre=sf::FloatRect(left + leftMargin, top + height - bottomMargin, width - leftMargin - rightMargin,bottomMargin);
	bounds.bottomRight =sf::FloatRect(left + width - rightMargin, top + height - bottomMargin, rightMargin, bottomMargin);

	/*
	debug::print("----------------");
	debug::print(" OBJECT  BOUNDS");
	debug::print("----------------");
	debug::print("TL : L ", bounds.topLeft.left, " T ", bounds.topLeft.top, " W ", bounds.topLeft.width, " H ", bounds.topLeft.height);
	debug::print("TC : L ", bounds.topCentre.left, " T ", bounds.topCentre.top, " W ", bounds.topCentre.width, " H ", bounds.topCentre.height);
	debug::print("TR : L ", bounds.topRight.left, " T ", bounds.topRight.top, " W ", bounds.topRight.width, " H ", bounds.topRight.height);
	debug::print("-----");
	debug::print("CL : L ", bounds.centreLeft.left, " T ", bounds.centreLeft.top, " W ", bounds.centreLeft.width, " H ", bounds.centreLeft.height);
	debug::print("C  : L ", bounds.centre.left, " T ", bounds.centre.top, " W ", bounds.centre.width, " H ", bounds.centre.height);
	debug::print("CR : L ", bounds.centreRight.left, " T ", bounds.centreRight.top, " W ", bounds.centreRight.width, " H ", bounds.centreRight.height);
	debug::print("-----");
	debug::print("BL : L ", bounds.bottomLeft.left, " T ", bounds.bottomLeft.top, " W ", bounds.bottomLeft.width, " H ", bounds.bottomLeft.height);
	debug::print("BC : L ", bounds.bottomCentre.left, " T ", bounds.bottomCentre.top, " W ", bounds.bottomCentre.width, " H ", bounds.bottomCentre.height);
	debug::print("BR : L ", bounds.bottomRight.left, " T ", bounds.bottomRight.top, " W ", bounds.bottomRight.width, " H ", bounds.bottomRight.height);
	debug::print("----------------\n\n");
	*/

	if (update) { updateVertexArrays(); }
}
void NineRect::setBounds(sf::FloatRect rect) { setBounds(rect.left, rect.top, rect.width, rect.height); }

void NineRect::setTextureBounds(int left, int top, int width, int height, int newLeftMargin, int newTopMargin, int newRightMargin, int newBottomMargin, bool update) {
	leftMargin = newLeftMargin; topMargin = newTopMargin; rightMargin = newRightMargin; bottomMargin = newBottomMargin;

	textureBounds.topLeft =		sf::IntRect(left, top, leftMargin, topMargin);
	textureBounds.topCentre =	sf::IntRect(left + leftMargin, top, width - leftMargin - rightMargin, topMargin);
	textureBounds.topRight =	sf::IntRect(left + width - rightMargin, top, rightMargin, topMargin);

	textureBounds.centreLeft =	sf::IntRect(left, top + topMargin, leftMargin, height - topMargin - bottomMargin);
	textureBounds.centre =		sf::IntRect(left + leftMargin, top + topMargin, width - leftMargin - rightMargin, height - topMargin - bottomMargin);
	textureBounds.centreRight = sf::IntRect(left + width - rightMargin, top + topMargin, rightMargin, height - topMargin - bottomMargin);

	textureBounds.bottomLeft =	sf::IntRect(left, top + height - bottomMargin, leftMargin, bottomMargin);
	textureBounds.bottomCentre =sf::IntRect(left + leftMargin, top + height - bottomMargin, width - leftMargin - rightMargin, bottomMargin);
	textureBounds.bottomRight = sf::IntRect(left + width - rightMargin, top + height - bottomMargin, rightMargin, bottomMargin);

	/*
	debug::print("----------------");
	debug::print(" TEXTURE BOUNDS");
	debug::print("----------------");
	debug::print("TL : L ", textureBounds.topLeft.left, " T ", textureBounds.topLeft.top, " W ", textureBounds.topLeft.width, " H ", textureBounds.topLeft.height);
	debug::print("TC : L ", textureBounds.topCentre.left, " T ", textureBounds.topCentre.top, " W ", textureBounds.topCentre.width, " H ", textureBounds.topCentre.height);
	debug::print("TR : L ", textureBounds.topRight.left, " T ", textureBounds.topRight.top, " W ", textureBounds.topRight.width, " H ", textureBounds.topRight.height);
	debug::print("-----");
	debug::print("CL : L ", textureBounds.centreLeft.left, " T ", textureBounds.centreLeft.top, " W ", textureBounds.centreLeft.width, " H ", textureBounds.centreLeft.height);
	debug::print("C  : L ", textureBounds.centre.left, " T ", textureBounds.centre.top, " W ", textureBounds.centre.width, " H ", textureBounds.centre.height);
	debug::print("CR : L ", textureBounds.centreRight.left, " T ", textureBounds.centreRight.top, " W ", textureBounds.centreRight.width, " H ", textureBounds.centreRight.height);
	debug::print("-----");
	debug::print("BL : L ", textureBounds.bottomLeft.left, " T ", textureBounds.bottomLeft.top, " W ", textureBounds.bottomLeft.width, " H ", textureBounds.bottomLeft.height);
	debug::print("BC : L ", textureBounds.bottomCentre.left, " T ", textureBounds.bottomCentre.top, " W ", textureBounds.bottomCentre.width, " H ", textureBounds.bottomCentre.height);
	debug::print("BR : L ", textureBounds.bottomRight.left, " T ", textureBounds.bottomRight.top, " W ", textureBounds.bottomRight.width, " H ", textureBounds.bottomRight.height);
	debug::print("----------------\n\n");
	*/

	if (update) { updateVertexArrays();	}
}
void NineRect::setTextureBounds(sf::IntRect rect, int leftMargin, int topMargin, int rightMargin, int bottomMargin) {
	setTextureBounds(rect.left, rect.top, rect.width, rect.height, leftMargin, topMargin, rightMargin, bottomMargin);
}