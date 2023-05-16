#include "Vector2.h"

template<typename T> Vector2::Vector2(const sf::Vector2<T>& other) { x = (float)other.x; y = (float)other.y; }
Vector2::Vector2(const Vector2& other) { x = other.x; y = other.y; }

const double Vector2::magnitude(const Vector2& vector) { return sqrt(pow(vector.x, 2) + pow(vector.y, 2)); }
const double Vector2::magnitude() { return Vector2::magnitude(*this); }

const Vector2 Vector2::normalised(const Vector2& vector) {
	double mag = Vector2::magnitude(vector); Vector2 normalised = Vector2(vector);
	if (mag != 0) { normalised.x = normalised.x / mag; normalised.y = normalised.y / mag; }
	return normalised;
}
const Vector2 Vector2::normalised() { return Vector2::normalised(*this); }

const Vector2 Vector2::rotatedBy(const Vector2& vector, const double angle) {
	double angleRadians = (angle * M_PI) / 180; // C++ uses radians and SFML uses degrees
	return Vector2(vector.x * cos(angleRadians), vector.x * sin(angleRadians)) + Vector2(vector.y * -sin(angleRadians), vector.y * cos(angleRadians));
}
const Vector2 Vector2::rotatedBy(const double angle) { return Vector2::rotatedBy(*this, angle); }

const double Vector2::dot(const Vector2& firstVector, const Vector2& secondVector) {
	return (firstVector.x * secondVector.x) + (firstVector.y * secondVector.y);
}
const double Vector2::dot(const Vector2 otherVector) { return Vector2::dot(*this, otherVector); }

const double Vector2::cross(const Vector2& firstVector, const Vector2& secondVector) {
	// this is just the z component cause we're in 2d
	return (firstVector.x * secondVector.y) - (firstVector.y * secondVector.x);
}
const double Vector2::cross(const Vector2 otherVector) { return Vector2::cross(*this, otherVector); }

const double Vector2::angleTo(const Vector2& firstVector, const Vector2& secondVector) {
	double magFirst = Vector2::magnitude(firstVector);
	double magSecond = Vector2::magnitude(secondVector);
	double dot = Vector2::dot(firstVector,secondVector);
	double angleRadians = acos(dot / (magFirst * magSecond));
	return (angleRadians * 180) / M_PI; // C++ uses radians and SFML uses degrees
}
const double Vector2::angleTo(const Vector2 otherVector) { return Vector2::angleTo(*this, otherVector); }

std::ostream& operator <<(std::ostream& stream, const Vector2& vector) {
	return stream << "(" << vector.x << ", " << vector.y << ")";
}