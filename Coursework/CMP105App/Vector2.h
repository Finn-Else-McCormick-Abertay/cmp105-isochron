#pragma once

#include <SFML/Graphics.hpp>

#define _USE_MATH_DEFINES
#include <math.h>

class Vector2 : public sf::Vector2f {
public:
	using sf::Vector2f::Vector2;

	template<typename T> Vector2(const sf::Vector2<T>&);
	Vector2(const Vector2&);

	static const float magnitude(const Vector2&); const float magnitude() const;
	static Vector2 normalised(const Vector2&); Vector2 normalised() const;
	static Vector2 rotatedBy(const Vector2&, const float angle); Vector2 rotatedBy(const float angle) const;

	static const float dot(const Vector2& firstVector, const Vector2& secondVector); const float dot(const Vector2 otherVector) const;
	static const float cross(const Vector2& firstVector, const Vector2& secondVector); const float cross(const Vector2 otherVector) const;
	static Vector2 cross(const Vector2& vector, const float scalar);
	static Vector2 cross(const float scalar, const Vector2& vector);
	static const float angleTo(const Vector2& firstVector, const Vector2& secondVector); const float angleTo(const Vector2 otherVector) const;

	static const Vector2 UP;
	static const Vector2 DOWN;
	static const Vector2 LEFT;
	static const Vector2 RIGHT;
};

std::ostream& operator <<(std::ostream& stream, const Vector2& vector); // Allow Vector2s to be easily printed