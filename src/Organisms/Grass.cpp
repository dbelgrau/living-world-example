#include "Grass.h"

shared_ptr<Organism> Grass::createInstance()
{
	return make_shared<Grass>();
}

Grass::Grass() : Plant() 
{
	setSpecies("G");
	setPosition(Position(0, 0));
	setLiveLength(5);
	setPower(1);
	setPowerToReproduce(4);
	setInitiative(1);
}

Grass::Grass(Position position) : Grass()
{
	setPosition(position);
}

shared_ptr<Organism> Grass::clone()
{
	shared_ptr<Grass> child = make_shared<Grass>();
	child->setAscentors(this->getAscentors());
	return child;
}
