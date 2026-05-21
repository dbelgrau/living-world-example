#include "Toadstool.h"

shared_ptr<Organism> Toadstool::createInstance()
{
	return make_shared<Toadstool>();
}

Toadstool::Toadstool() : Plant()
{
	setSpecies("T");
	setPosition(Position(0, 0));
	setLiveLength(8);
	setPower(0);
	setPowerToReproduce(4);
	setInitiative(0);
	setIsPoisonous(true);
}

Toadstool::Toadstool(Position position) : Toadstool()
{
	setPosition(position);
}

shared_ptr<Organism> Toadstool::clone()
{
	shared_ptr<Toadstool> child = make_shared<Toadstool>();
	child->setAscentors(this->getAscentors());
	return child;
}
