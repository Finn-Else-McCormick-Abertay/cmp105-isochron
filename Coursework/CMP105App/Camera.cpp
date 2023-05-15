#include "Camera.h"

Camera::Camera(bool active) { if (active) { setActive(); } }
Camera::Camera() : Camera(true) {}

void Camera::setActive() { global::objectManager->setActiveCamera(this); }