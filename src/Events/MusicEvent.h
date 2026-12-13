#ifndef MUSICEVENT_H
#define MUSICEVENT_H

#include "../EventBus/Event.h"
#include <string>

// A script asks for music: a track id to play, or "" to fade the music out.
class MusicEvent : public Event {

public:
	std::string musicId;
	double fadeSeconds;
	bool resume;		//true: continue the track where it was left, false: from the start

	MusicEvent(std::string musicId, double fadeSeconds, bool resume = false) {
		this->musicId = musicId;
		this->fadeSeconds = fadeSeconds;
		this->resume = resume;
	}
};

#endif // !MUSICEVENT_H