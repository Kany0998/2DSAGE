#ifndef PLACEDCOMPONENT_H
#define PLACEDCOMPONENT_H


struct PlacedComponent {
	int placedId;

	PlacedComponent(int placedId = 0) {
		this->placedId = placedId;
	}
};

#endif 