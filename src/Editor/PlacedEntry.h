#ifndef PLACEDENTRY_H
#define PLACEDENTRY_H

#include <string>

struct PlacedEntry {
	int id;
	std::string prefab;
	double x = 0.0;
	double y = 0.0;
};

struct PlaceableInfo {
	std::string id;
	std::string label;
};

#endif