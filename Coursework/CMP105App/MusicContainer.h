#pragma once

#include "SFML/Audio.hpp"

#include "ResourceMap.h"

class MusicContainer {
	sf::Music music;

public:
	MusicContainer(std::string identifier);
	~MusicContainer();

	void play();
	void pause();
};