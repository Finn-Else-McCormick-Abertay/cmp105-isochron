#include "Animation.h"

Animation::Data::Data(unsigned int row, unsigned int length, float frameTime, bool loops) {
	hasTextureData = false;
	this->row = row; this->length = length; this->frameTime = frameTime; this->looping = loops;
}
Animation::Data::Data(std::string textureIdentifier, sf::Vector2u tileDimensions, unsigned int row, unsigned int length, float frameTime, bool loops) :
	Data(row, length, frameTime, loops) {
	this->textureIdentifier = textureIdentifier; this->tileDimensions = tileDimensions; hasTextureData = true;
}
Animation::Data::Data() { hasTextureData = false; row = 0; length = 0; frameTime = 0.1; looping = false; }


Animation::Animation(const Data& data, float speed, bool play) : ITickedObject() {
	this->data = new Data(data);
	this->speed = speed; this->playing = play;
	frame = 0; timer = 0;
}
Animation::~Animation() { delete data; }

const Animation::Data& Animation::getData() const { return *data; }

unsigned int Animation::getFrameIndex() const { return frame; }
sf::Vector2u Animation::getFramePosition() const { return sf::Vector2u(frame, data->row); }

float Animation::getSpeed() const { return speed; }
void Animation::setSpeed(float newSpeed) { if (newSpeed >= 0) { speed = newSpeed; } }

bool Animation::isPlaying() const { return playing; }
void Animation::play() { if (frame >= data->length) { restart(); } else { playing = true; } }
void Animation::restart() { frame = 0; timer = 0; playing = true; }
void Animation::pause() { playing = false; }

void Animation::update(float delta) {
	if (playing) {
		timer += delta * speed;
		while (timer > 0) { // While there remain animation frames to go past this tick
			timer -= data->frameTime;
			frame++;
			if (frame >= data->length) { // If reached end of animation
				if (data->looping) { restart(); } else { frame--; pause(); }
				break;
			}
		}
	}
}