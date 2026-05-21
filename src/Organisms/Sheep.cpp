#include "Sheep.h"

shared_ptr<Organism> Sheep::createInstance()
{
	return make_shared<Sheep>();
}

Sheep::Sheep() : Animal()
{
	setSpecies("S");
	setPosition(Position(0, 0));
	setLiveLength(10);
	setPower(3);
	setPowerToReproduce(6);
	setInitiative(3);
	setEatenOrganisms({ "G", "D", "T" });
}

Sheep::Sheep(Position position) : Sheep()
{
	setPosition(position);
}

shared_ptr<Organism> Sheep::clone()
{
	shared_ptr<Sheep> child = make_shared<Sheep>();
	child->setAscentors(this->getAscentors());
	return child;
}
