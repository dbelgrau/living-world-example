#include "Dandelion.h"

shared_ptr<Organism> Dandelion::createInstance()
{
	return make_shared<Dandelion>();
}

Dandelion::Dandelion() : Plant()
{
	setSpecies("D");
	setPosition(Position(0, 0));
	setLiveLength(6);
	setPower(0);
	setPowerToReproduce(2);
	setInitiative(0);
}

Dandelion::Dandelion(Position position) : Dandelion()
{
	setPosition(position);
}

shared_ptr<Organism> Dandelion::clone()
{
	shared_ptr<Dandelion> child = make_shared<Dandelion>();
	child->setAscentors(this->getAscentors());
	return child;
}
