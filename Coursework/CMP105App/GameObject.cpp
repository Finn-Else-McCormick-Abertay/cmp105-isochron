#include "GameObject.h"

TickedObject::TickedObject() {
	global::objectManager->tickRegisterObject(this);
}

TickedObject::~TickedObject() {
	global::objectManager->tickDeregisterObject(this);
}

// Default empty forms means child classes don't have to override them if not necesary
void TickedObject::handleInputEvent(sf::Event* event) {}
void TickedObject::update(float delta) {}





RenderedObject::RenderedObject(int renderLayer) {
	this->renderLayer = renderLayer;
	global::objectManager->renderRegisterObject(this,renderLayer);
}

RenderedObject::RenderedObject() : RenderedObject::RenderedObject(0) {}

RenderedObject::~RenderedObject() {
	global::objectManager->renderDeregisterObject(this,renderLayer);
}

void RenderedObject::render(sf::RenderWindow* window) {}

int RenderedObject::getRenderLayer() { return renderLayer; }
void RenderedObject::setRenderLayer(int renderLayer) {
	global::objectManager->renderDeregisterObject(this, this->renderLayer);
	this->renderLayer = renderLayer;
	global::objectManager->renderRegisterObject(this, this->renderLayer);
}




GameObject::GameObject(TreeNode* parent) : TreeNode(parent), TickedObject() {}
GameObject::GameObject() : GameObject(NULL) {}