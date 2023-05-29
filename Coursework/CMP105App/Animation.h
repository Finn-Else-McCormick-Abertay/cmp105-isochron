#pragma once

#include "ObjectInterfaces.h"
#include <string>

class Animation : public ITickedObject {
public:
	struct Data {
		std::string textureIdentifier; sf::Vector2u tileDimensions; bool hasTextureData;
		unsigned int row, length; float frameTime; bool looping;
		Data(std::string textureIdentifier, sf::Vector2u tileDimensions, unsigned int row, unsigned int length, float frameTime = 0.1, bool loops = false);
		Data(unsigned int row, unsigned int length, float defaultFrameLength = 0.1, bool loops = false);
		Data();
	};

private:
	Animation::Data* data;

	unsigned int frame; float timer; bool playing; float speed;

public:
	Animation(const Animation::Data&, float speed = 1, bool play = false);
	~Animation();

	const Animation::Data& getData() const;

	unsigned int getFrameIndex() const;
	sf::Vector2u getFramePosition() const;

	float getSpeed() const;
	void setSpeed(float newSpeed);

	bool isPlaying() const;

	void play();
	void restart();
	void pause();

	void update(float delta) override;
};