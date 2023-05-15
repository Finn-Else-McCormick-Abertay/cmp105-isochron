#pragma once

#include <SFML/Graphics.hpp>

class Vector2 : public sf::Vector2f {
public:
	using sf::Vector2f::Vector2;

	template<typename T> Vector2(const sf::Vector2<T>&);
	Vector2(const Vector2&);

	//template<typename T> Vector2 operator * (const T& scalar);
	//template<typename T> Vector2& operator *= (const T& scalar);
	//template<typename T> Vector2 operator / (const T& scalar);
	//template<typename T> Vector2& operator /= (const T& scalar);

	static const double magnitude(const Vector2&); const double magnitude();
	static const Vector2 normalised(const Vector2&); const Vector2 normalised();
	static const Vector2 rotatedBy(const Vector2&, const double angle); const Vector2 rotatedBy(const double angle); // TODO - check if this is right (sfml uses degrees)

	static const double dot(const Vector2& firstVector, const Vector2& secondVector); const double dot(const Vector2 otherVector);
	static const double cross(const Vector2& firstVector, const Vector2& secondVector); const double cross(const Vector2 otherVector);
	static const double angleTo(const Vector2& firstVector, const Vector2& secondVector); const double angleTo(const Vector2 otherVector);
};

/*
template<typename T = double>
struct Vector2 {
	T x, y;
	Vector2(const T, const T);
	Vector2();

	//template<typename U> Vector2(const Vector2<U>&);
	Vector2(const sf::Vector2<T>&);
	template<typename U> Vector2(const sf::Vector2<U>&);

	// Linkage is weird for operators so they have to be defined in the header

	template<typename U> operator const Vector2<U>() { return Vector2<U>((U)x, (U)y); }
	template<typename U> operator const sf::Vector2<U>() { return sf::Vector2<U>((U)x, (U)y); }

	const double magnitude();
	const Vector2<double> normalised();
	const Vector2<double> rotatedBy(double angle);

	const double dot(Vector2 otherVector);
	const double cross(Vector2 otherVector);
	const double angleTo(Vector2 otherVector);
};

template<typename T, typename U> Vector2<T> operator + (const Vector2<T>& vecA, const Vector2<U>& vecB);
template<typename T, typename U> Vector2<T> operator += (Vector2<T>& vecA, const Vector2<U>& vecB);
template<typename T, typename U> Vector2<T> operator - (const Vector2<T>& vecA, const Vector2<U>& vecB);
template<typename T, typename U> Vector2<T> operator -= (Vector2<T>& vecA, const Vector2<U>& vecB);

template<typename T, typename U> Vector2<T> operator * (const Vector2<T>& vector, const U scalar);
template<typename T, typename U> Vector2<T> operator *= (Vector2<T>& vector, const U scalar);
template<typename T, typename U> Vector2<T> operator / (const Vector2<T>& vector, const U scalar);
template<typename T, typename U> Vector2<T> operator /= (Vector2<T>& vector, const U scalar);

template<typename T, typename U> bool operator == (const Vector2<T>& vecA, const Vector2<U>& vecB);
template<typename T, typename U> bool operator != (const Vector2<T>& vecA, const Vector2<U>& vecB);
*/