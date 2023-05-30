#include "MusicContainer.h"

MusicContainer::MusicContainer(std::string identifier) {
	music.openFromFile(identifier);
	music.setRelativeToListener(true);
	music.setLoop(true);
}
MusicContainer::~MusicContainer() { music.pause(); }

void MusicContainer::play() { music.play(); }
void MusicContainer::pause() { music.pause(); }