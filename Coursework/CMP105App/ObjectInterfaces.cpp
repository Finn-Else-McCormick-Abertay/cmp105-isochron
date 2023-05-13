#include "ObjectInterfaces.h"

ITickedObject::ITickedObject() {
	global::objectManager->tickRegisterObject(this);
}
ITickedObject::~ITickedObject() {
	global::objectManager->tickDeregisterObject(this);
}



IPhysicsObject::IPhysicsObject() {
	global::objectManager->physicsRegisterObject(this);
}
IPhysicsObject::~IPhysicsObject() {
	global::objectManager->physicsDeregisterObject(this);
}



IRenderedObject::IRenderedObject(int renderLayer) {
	this->renderLayer = std::clamp(renderLayer,0,MAX_RENDER_LAYER);
	global::objectManager->renderRegisterObject(this, this->renderLayer);
}
IRenderedObject::IRenderedObject() : IRenderedObject(0) { }

IRenderedObject::~IRenderedObject() {
	global::objectManager->renderDeregisterObject(this, renderLayer);
}

int IRenderedObject::getRenderLayer() const { return renderLayer; }
void IRenderedObject::setRenderLayer(int newRenderLayer) {
	global::objectManager->renderDeregisterObject(this, renderLayer);
	renderLayer = newRenderLayer;
	global::objectManager->renderRegisterObject(this, renderLayer);
}



IInputListener::IInputListener() {
	global::objectManager->registerInputListener(this);
}
IInputListener::~IInputListener() {
	global::objectManager->deregisterInputListener(this);
}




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
void ICollider::replaceCollisionFlags(std::bitset<MAX_COLLISION_LAYER> newFlags) {
	global::objectManager->deregisterCollider(this, layerFlags);
	layerFlags = newFlags;
	global::objectManager->registerCollider(this, layerFlags);
}