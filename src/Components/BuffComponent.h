#ifndef BUFFCOMPONENT_H
#define BUFFCOMPONENT_H

#include "AttributesComponent.h"
#include <string>
#include <vector>

// One timed buff, +50 attack for 5 seconds from an ability.
struct ActiveBuff{
	std::string source;				//who gave it
	int amount[Skill_Count] = {};	//added to AttributesComponent::bonus while active; = {} zeroes every stat
	double secondsLeft = 0.0;		//counted down by BuffSystem with deltaTime, so pause/editor freeze it
};

struct BuffComponent{
	std::vector<ActiveBuff> buffs;
};

#endif // !BUFFCOMPONENT_H