#include "Camera.h"

Camera::Camera(sf::View view) { this->view = view; }

void Camera::setActive() { global::objectManager->setActiveView(&view); }

void Camera::repinChildren() {
	TreeNode::repinChildren();
	view.setCenter(getPosition());
}