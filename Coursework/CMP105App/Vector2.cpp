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
	return Vector2(vector.x * cos(angle), vector.x * sin(angle)) + Vector2(vector.y * -sin(angle), vector.y * cos(angle));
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
	return acos(dot / (magFirst * magSecond));
}
const double Vector2::angleTo(const Vector2 otherVector) { return Vector2::angleTo(*this, otherVector); }

/*
template<typename T> Vector2 Vector2::operator * (const T& scalar) {
	return Vector2(x * scalar, y * scalar);
}
template<typename T> Vector2& Vector2::operator *= (const T& scalar) {
	x *= scalar;
	y *= scalar;
	return *this;
}

template<typename T> Vector2 Vector2::operator / (const T& scalar) {
	return Vector2(x / scalar, y / scalar);
}
template<typename T> Vector2& Vector2::operator /= (const T& scalar) {
	x /= scalar;
	y /= scalar;
	return *this;
}*/


/*
template<typename T> Vector2<T>::Vector2(const T x, const T y) { this->x = x; this->y = y; }
template<typename T> Vector2<T>::Vector2() { this->x = 0; this->y = 0; }

//template<typename T, typename U> Vector2<T>::Vector2(const Vector2<U>& other) { this->x = (T)other->x; this->y = (T)other->y; }
template<typename T> Vector2<T>::Vector2(const sf::Vector2<T>& other) { this->x = other->x; this->y = other->y; }
template<typename T, typename U> Vector2<T>::Vector2(const sf::Vector2<U>& other) { this->x = (T)other->x; this->y = (T)other->y; }


template<typename T, typename U> Vector2<T> operator + (const Vector2<T>& vecA, const Vector2<U>& vecB) {
	return Vector2<T>(vecA->x + vecB->x, vecA->y + vecB->y);
}
template<typename T, typename U> Vector2<T>& operator += (Vector2<T>& vecA, const Vector2<U>& vecB) {
	vecA->x += vecB->x;
	vecA->y += vecB->y;
	return vecA;
}

template<typename T, typename U> Vector2<T> operator - (const Vector2<T>& vecA, const Vector2<U>& vecB) {
	return Vector2<T>(vecA->x - vecB->x, vecA->y - vecB->y);
}
template<typename T, typename U> Vector2<T>& operator -= (Vector2<T>& vecA, const Vector2<U>& vecB) {
	vecA->x -= vecB->x;
	vecA->y -= vecB->y;
	return vecA;
}

template<typename T, typename U> Vector2<T> operator * (const Vector2<T>& vector, const U scalar) {
	return Vector2<T>(vector->x * scalar, vector->y * scalar);
}
template<typename T, typename U> Vector2<T>& operator *= (Vector2<T>& vector, const U scalar) {
	vector->x *= scalar;
	vector->y *= scalar;
	return vector;
}

template<typename T, typename U> Vector2<T> operator / (const Vector2<T>& vector, const U scalar) {
	return Vector2<T>(vector->x / scalar, vector->y / scalar);
}
template<typename T, typename U> Vector2<T>& operator /= (Vector2<T>& vector, const U scalar) {
	vector->x /= scalar;
	vector->y /= scalar;
	return vector;
}

template<typename T, typename U> bool operator == (const Vector2<T>& vecA, const Vector2<U>& vecB) {
	return (vecA->x == vecB->x) && (vecA->y == vecB->y);
}

template<typename T, typename U> bool operator != (const Vector2<T>& vecA, const Vector2<U>& vecB) {
	return (vecA->x != vecB->x) || (vecA->y != vecB->y);
}




template<typename T> const Vector2<double> Vector2<T>::normalised() {
	double mag = magnitude();
	Vector2<double> normalised = Vector2<double>(this);
	if (mag != 0) { normalised /= mag; }
	return normalised;
}

template<typename T> const double Vector2<T>::magnitude() { return sqrt(pow(x,2)+pow(y,2)); }

template<typename T> const Vector2<double> Vector2<T>::rotatedBy(double angle) {
	return Vector2<double>(x * cos(angle),x*sin(angle)) + Vector2(y * -sin(angle), y * cos(angle));
}


template<typename T> const double Vector2<T>::dot(Vector2 otherVector) {
	return (x * otherVector.x) + (y * otherVector.y);
}

template<typename T> const double Vector2<T>::cross(Vector2 otherVector) {
	// this is just the z component cause we're in 2d
	return (x * otherVector.y) - (y * otherVector.x);
}

template<typename T> const double Vector2<T>::angleTo(Vector2 otherVector) {
	double magFirst = this->magnitude();
	double magSecond = otherVector.magnitude();
	double dot = this->dot(otherVector);
	return acos(dot / (magFirst * magSecond));;
}
*/