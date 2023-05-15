#include "Debug.h"

debug::DebugData::DebugData() {
	debugFont.loadFromFile("font/arial.ttf");
}

namespace debug {
	void drawPolygon(sf::VertexArray array, sf::Color color, unsigned int frames) {
		sf::VertexArray* newArray = new sf::VertexArray(array);
		newArray->setPrimitiveType(sf::TriangleStrip);
		for (int i = 0; i < newArray->getVertexCount(); i++) { (*newArray)[i].color = color; }
		global::objectManager->addDebugDraw(newArray,frames);
	}

	void drawLine(Vector2 from, Vector2 to, float thickness, sf::Color color, unsigned int frames) {
		sf::VertexArray* array = new sf::VertexArray;
		array->setPrimitiveType(sf::Quads);

		Vector2 dir = Vector2(to-from).normalised();
		Vector2 perp = Vector2(-dir.y, dir.x);
		Vector2 offset = (thickness / 2) * perp;

		array->append(sf::Vertex(from + offset, color)); array->append(sf::Vertex(from - offset, color));
		array->append(sf::Vertex(to - offset, color)); array->append(sf::Vertex(to + offset, color));

		global::objectManager->addDebugDraw(array, frames);
	}

	void drawPoint(Vector2 point, float thickness, sf::Color color, unsigned int frames) {
		sf::VertexArray* array = new sf::VertexArray;
		array->setPrimitiveType(sf::Quads);

		float offset = thickness / 2;

		array->append(sf::Vertex(point + Vector2(-offset, -offset), color));
		array->append(sf::Vertex(point + Vector2(offset, -offset), color));
		array->append(sf::Vertex(point + Vector2(offset, offset), color));
		array->append(sf::Vertex(point + Vector2(-offset, offset), color));

		global::objectManager->addDebugDraw(array, frames);
	}

	void drawText(std::string string, Vector2 position, unsigned int size, sf::Color color, unsigned int frames) {
		sf::Text* text = new sf::Text;
		text->setString(string);
		text->setFillColor(color);
		text->setFont(debugData.debugFont);
		text->setCharacterSize(size);
		text->setPosition(position);

		global::objectManager->addDebugDraw(text, frames);
	}
}