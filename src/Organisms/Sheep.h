#pragma once
#include "Animal.h"

using namespace std;

class Sheep : public Animal
{
public:
	static shared_ptr<Organism> createInstance();

	Sheep();
	Sheep(Position position);
	shared_ptr<Organism> clone() override;
};

