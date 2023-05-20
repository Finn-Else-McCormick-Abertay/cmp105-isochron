#pragma once

#include <SFML/Graphics.hpp>

#define _USE_MATH_DEFINES
#include <math.h>

class Vector2 : public sf::Vector2f {
public:
	using sf::Vector2f::Vector2;

	template<typename T> Vector2(const sf::Vector2<T>&);
	Vector2(const Vector2&);

	static const float magnitude(const Vector2&); const float magnitude();
	static const Vector2 normalised(const Vector2&); const Vector2 normalised();
	static const Vector2 rotatedBy(const Vector2&, const double angle); const Vector2 rotatedBy(const double angle);

	static const double dot(const Vector2& firstVector, const Vector2& secondVector); const double dot(const Vector2 otherVector);
	static const double cross(const Vector2& firstVector, const Vector2& secondVector); const double cross(const Vector2 otherVector);
	static const double angleTo(const Vector2& firstVector, const Vector2& secondVector); const double angleTo(const Vector2 otherVector);
};

std::ostream& operator <<(std::ostream& stream, const Vector2& vector); // Allow Vector2s to be easily printed