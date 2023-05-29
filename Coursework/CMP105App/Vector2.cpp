#include "Vector2.h"

template<typename T> Vector2::Vector2(const sf::Vector2<T>& other) { x = (float)other.x; y = (float)other.y; }
Vector2::Vector2(const Vector2& other) { x = other.x; y = other.y; }

const float Vector2::magnitude(const Vector2& vector) { return (float)sqrt(pow(vector.x, 2) + pow(vector.y, 2)); }
const float Vector2::magnitude() const { return Vector2::magnitude(*this); }

Vector2 Vector2::normalised(const Vector2& vector) {
	float mag = Vector2::magnitude(vector); Vector2 normalised = Vector2(vector);
	if (mag != 0) { normalised /= mag; } return normalised;
}
Vector2 Vector2::normalised() const { return Vector2::normalised(*this); }

Vector2 Vector2::rotatedBy(const Vector2& vector, const float angle) {
	double angleRadians = (angle * M_PI) / 180; // C++ uses radians and SFML uses degrees
	float cosine = (float)cos(angleRadians), sine = (float)sin(angleRadians);
	return Vector2( vector.x * cosine + vector.y * -sine, vector.x * sine + vector.y * cosine ) + Vector2(); // I have no idea why I need to add another vector here but it won't compile unless I do
}
Vector2 Vector2::rotatedBy(const float angle) const { return Vector2::rotatedBy(*this, angle); }

const float Vector2::dot(const Vector2& firstVector, const Vector2& secondVector) {
	return (firstVector.x * secondVector.x) + (firstVector.y * secondVector.y);
}
const float Vector2::dot(const Vector2 otherVector) const { return Vector2::dot(*this, otherVector); }

const float Vector2::cross(const Vector2& firstVector, const Vector2& secondVector) {
	// this is just the z component cause we're in 2d
	return (firstVector.x * secondVector.y) - (firstVector.y * secondVector.x);
}
const float Vector2::cross(const Vector2 otherVector) const { return Vector2::cross(*this, otherVector); }

// These are weirder and more exotic but also do exist and are necessary for angular momentum stuff
Vector2 Vector2::cross(const Vector2& vector, const float scalar) {
	return Vector2(scalar * vector.y, -scalar * vector.x);
}
Vector2 Vector2::cross(const float scalar, const Vector2& vector) {
	return Vector2(-scalar * vector.y, scalar * vector.x);
}

const float Vector2::angleTo(const Vector2& firstVector, const Vector2& secondVector) {
	double magFirst = Vector2::magnitude(firstVector);
	double magSecond = Vector2::magnitude(secondVector);
	double dot = Vector2::dot(firstVector,secondVector);
	double angleRadians = acos(dot / (magFirst * magSecond));
	return (angleRadians * 180) / M_PI; // C++ uses radians and SFML uses degrees
}
const float Vector2::angleTo(const Vector2 otherVector) const { return Vector2::angleTo(*this, otherVector); }

std::ostream& operator <<(std::ostream& stream, const Vector2& vector) {
	return stream << "(" << vector.x << ", " << vector.y << ")";
}

const Vector2 Vector2::UP = Vector2(0,-1);
const Vector2 Vector2::DOWN = Vector2(0, 1);
const Vector2 Vector2::LEFT = Vector2(-1, 0);
const Vector2 Vector2::RIGHT = Vector2(1, 0);