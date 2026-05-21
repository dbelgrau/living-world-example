#pragma once
#include "Animal.h"

using namespace std;

class Wolf : public Animal
{
public:
	static shared_ptr<Organism> createInstance();

	Wolf();
	Wolf(Position position);
	shared_ptr<Organism> clone() override;
};

