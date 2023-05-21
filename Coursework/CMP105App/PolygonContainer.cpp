#include "PolygonContainer.h"

PolygonContainer::PolygonContainer(int renderLayer, const sf::VertexArray& array, bool overlay) : IRenderedObject(renderLayer,overlay) {
	for (int i = 0; i < array.getVertexCount(); i++) { append(array[i]); }
	setPrimitiveType(sf::Quads); visible = true;
}
PolygonContainer::PolygonContainer(int renderLayer, const std::vector<sf::Vertex>& vertices, bool overlay) : IRenderedObject(renderLayer, overlay) {
	for (const sf::Vertex& vertex : vertices) { append(vertex); }
	setPrimitiveType(sf::Quads); visible = true;
}
PolygonContainer::PolygonContainer() {
	setPrimitiveType(sf::Quads); visible = true;
}

void PolygonContainer::render(sf::RenderWindow* window) {
	if (visible) {
		sf::RenderStates renderStates = sf::RenderStates::Default;
		renderStates.transform = getTransform();
		window->draw(*this,renderStates);
	}
}

bool PolygonContainer::isVisible() { return visible; }
void PolygonContainer::setVisible(bool newVisible) { visible = newVisible; }