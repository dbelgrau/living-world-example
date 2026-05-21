#include "Plant.h"

Plant::Plant() : Organism()
{
	setSpecies("P");
}

void Plant::move(int dx, int dy)
{
	return;
}

void Plant::move(shared_ptr<Position> position)
{
	return;
}