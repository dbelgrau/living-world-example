#include "Wolf.h"

shared_ptr<Organism> Wolf::createInstance()
{
	return make_shared<Wolf>();
}

Wolf::Wolf() : Animal()
{
	setSpecies("W");
	setPosition(Position(0, 0));
	setLiveLength(20);
	setPower(8);
	setPowerToReproduce(16);
	setInitiative(5);
	setEatenOrganisms({ "S" });
}

Wolf::Wolf(Position position) : Wolf()
{
	setPosition(position);
}

shared_ptr<Organism> Wolf::clone()
{
	shared_ptr<Wolf> child = make_shared<Wolf>();
	child->setAscentors(this->getAscentors());
	return child;
}

