#ifndef BOSSMUSICCOMPONENT_H
#define BOSSMUSICCOMPONENT_H

#include <string>

// A boss with its own fight music: AudioSystem plays musicId while the player is
// within engageTiles of it, and brings the level music back when the fight ends.
struct BossMusicComponent {
	std::string musicId;
	double engageTiles;

	BossMusicComponent(std::string musicId = "", double engageTiles = 12.0) {
		this->musicId = musicId;
		this->engageTiles = engageTiles;
	}
};

#endif // !BOSSMUSICCOMPONENT_H