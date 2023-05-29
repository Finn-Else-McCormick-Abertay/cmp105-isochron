#include "ObjectInterfaces.h"

ITickedObject::ITickedObject(bool isUI) {
	this->isUI = isUI;
	if (isUI) { global::objectManager->uiRegisterObject(this); } else { global::objectManager->tickRegisterObject(this); }
}
ITickedObject::~ITickedObject() {
	if (isUI) { global::objectManager->uiDeregisterObject(this); } else { global::objectManager->tickDeregisterObject(this); }
}



IPhysicsObject::IPhysicsObject() {
	global::objectManager->physicsRegisterObject(this);
}
IPhysicsObject::~IPhysicsObject() {
	global::objectManager->physicsDeregisterObject(this);
}



IRenderedObject::IRenderedObject(int renderLayer, bool overlay) {
	this->renderLayer = std::clamp(renderLayer, 0, MAX_RENDER_LAYER); this->overlay = overlay;
	if (overlay) { global::objectManager->overlayRenderRegisterObject(this, this->renderLayer); } else { global::objectManager->renderRegisterObject(this, this->renderLayer); }
}
IRenderedObject::IRenderedObject() : IRenderedObject(0) { }

IRenderedObject::~IRenderedObject() {
	if (overlay) { global::objectManager->overlayRenderDeregisterObject(this, renderLayer); } else { global::objectManager->renderDeregisterObject(this, renderLayer); }
}

int IRenderedObject::getRenderLayer() const { return renderLayer; }
void IRenderedObject::setRenderLayer(int newRenderLayer) {
	if (overlay) { global::objectManager->overlayRenderRegisterObject(this, renderLayer); } else { global::objectManager->renderRegisterObject(this, renderLayer); }
	renderLayer = newRenderLayer;
	if (overlay) { global::objectManager->overlayRenderDeregisterObject(this, renderLayer); } else { global::objectManager->renderDeregisterObject(this, renderLayer); }
}

bool IRenderedObject::isOverlay() const { return overlay; }
void IRenderedObject::setOverlay(bool newOverlay) {
	if (overlay) { global::objectManager->overlayRenderDeregisterObject(this, renderLayer); } else { global::objectManager->renderDeregisterObject(this, renderLayer); }
	overlay = newOverlay;
	if (overlay) { global::objectManager->overlayRenderRegisterObject(this, renderLayer); }	else { global::objectManager->renderRegisterObject(this, renderLayer); }
}



IInputListener::IInputListener() {
	global::objectManager->registerInputListener(this);
}
IInputListener::~IInputListener() {
	global::objectManager->deregisterInputListener(this);
}
void IInputListener::handleRawInputEvent(sf::Event* event) {}
void IInputListener::handleAction(Action action, bool isHeld, float actionDelta) {}
// Default empty forms so they don't need to be overriden
// (since not all listeners use both)



template<typename...CollisionLayer>
ICollider::ICollider(CollisionLayer... layer) {
	((setCollisionLayer(layer)), ...); // Unpack layer arguments, setting each one on self
}
ICollider::ICollider() {}

ICollider::~ICollider() {
	global::objectManager->deregisterCollider(this, layerFlags);
}

bool ICollider::isOnCollisionLayer(CollisionLayer layer) const { return layerFlags.test((int)layer); }

void ICollider::setCollisionLayer(CollisionLayer layer) {
	if (!isOnCollisionLayer(layer)) {
		layerFlags.set((int)layer);
		global::objectManager->registerCollider(this, layer);
	}
}
void ICollider::clearCollisionLayer(CollisionLayer layer) {
	if (isOnCollisionLayer(layer)) {
		layerFlags.reset((int)layer);
		global::objectManager->deregisterCollider(this, layer);
	}
}
void ICollider::replaceCollisionFlags(LayerFlags newFlags) {
	global::objectManager->deregisterCollider(this, layerFlags);
	layerFlags = newFlags;
	global::objectManager->registerCollider(this, layerFlags);
}