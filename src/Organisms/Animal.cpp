#include "Animal.h"

Animal::Animal() : Organism()
{
	setSpecies("A");
}

void Animal::move(int dx, int dy)
{
	setPosition(Position(dx, dy));
}

void Animal::move(shared_ptr<Position> position)
{
	setPosition(*position);
}