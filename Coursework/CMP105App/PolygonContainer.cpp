#include "PolygonContainer.h"

PolygonContainer::PolygonContainer() {
	setPrimitiveType(sf::Quads);
}
PolygonContainer::PolygonContainer(int renderLayer, const sf::VertexArray& array, bool overlay) : IRenderedObject(renderLayer,overlay) {
	for (int i = 0; i < array.getVertexCount(); i++) { append(array[i]); }
	setPrimitiveType(sf::Quads);
}
PolygonContainer::PolygonContainer(int renderLayer, const std::vector<sf::Vertex>& vertices, bool overlay) : IRenderedObject(renderLayer, overlay) {
	for (const sf::Vertex& vertex : vertices) { append(vertex); }
	setPrimitiveType(sf::Quads);
}

void PolygonContainer::render(sf::RenderWindow* window) {
	if (isVisible()) {
		sf::RenderStates renderStates = sf::RenderStates::Default;
		renderStates.transform = getTransform();
		window->draw(*this,renderStates);
	}
}