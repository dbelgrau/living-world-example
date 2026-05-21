#pragma once
#include "Plant.h"

using namespace std;

class Grass : public Plant
{
public:
	static shared_ptr<Organism> createInstance();

	Grass();
	Grass(Position position);
	shared_ptr<Organism> clone() override;
};

