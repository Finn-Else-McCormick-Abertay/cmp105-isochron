#include "Vector2.h"

template<typename T> Vector2::Vector2(const sf::Vector2<T>& other) { x = (float)other.x; y = (float)other.y; }
Vector2::Vector2(const Vector2& other) { x = other.x; y = other.y; }

const float Vector2::magnitude(const Vector2& vector) { return (float)sqrt(pow(vector.x, 2) + pow(vector.y, 2)); }
const float Vector2::magnitude() { return Vector2::magnitude(*this); }

const Vector2 Vector2::normalised(const Vector2& vector) {
	double mag = Vector2::magnitude(vector); Vector2 normalised = Vector2(vector);
	if (mag != 0) { normalised.x = normalised.x / mag; normalised.y = normalised.y / mag; }
	return normalised;
}
const Vector2 Vector2::normalised() { return Vector2::normalised(*this); }

const Vector2 Vector2::rotatedBy(const Vector2& vector, const double angle) {
	double angleRadians = (angle * M_PI) / 180; // C++ uses radians and SFML uses degrees
	float cosine = (float)cos(angleRadians), sine = (float)sin(angleRadians);
	return Vector2( vector.x * cosine + vector.y * -sine, vector.x * sine + vector.y * cosine ) + Vector2(); // I have no idea why I need to add another vector here but it won't compile unless I do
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