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
	this->renderLayer = renderLayer;
	global::objectManager->renderRegisterObject(this, renderLayer);
}
IRenderedObject::IRenderedObject() : IRenderedObject::IRenderedObject(0) {}

IRenderedObject::~IRenderedObject() {
	global::objectManager->renderDeregisterObject(this, renderLayer);
}

int IRenderedObject::getRenderLayer() { return renderLayer; }
void IRenderedObject::setRenderLayer(int renderLayer) {
	global::objectManager->renderDeregisterObject(this, this->renderLayer);
	this->renderLayer = renderLayer;
	global::objectManager->renderRegisterObject(this, this->renderLayer);
}



IInputListener::IInputListener() {
	global::objectManager->registerInputListener(this);
}
IInputListener::~IInputListener() {
	global::objectManager->deregisterInputListener(this);
}




ICollider::ICollider(CollisionLayer layer) {
	if ((int)layer >= MIN_COLLISION_LAYER && (int)layer <= MAX_COLLISION_LAYER) { this->layer = layer; }
	else { this->layer = CollisionLayer::NoCollision;	}

	global::objectManager->registerCollider(this, layer);
}
ICollider::ICollider() : ICollider(CollisionLayer::NoCollision) {}

ICollider::~ICollider() {
	global::objectManager->deregisterCollider(this, layer);
}

CollisionLayer ICollider::getCollisionLayer() { return layer; }

void ICollider::setCollisionLayer(CollisionLayer newLayer) {
	if ((int)newLayer >= MIN_COLLISION_LAYER && (int)newLayer <= MAX_COLLISION_LAYER) {
		global::objectManager->deregisterCollider(this, layer);
		layer = newLayer;
		global::objectManager->registerCollider(this, layer);
	}
}