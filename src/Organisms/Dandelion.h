#pragma once
#include "Plant.h"

using namespace std;

class Dandelion : public Plant
{
public:
	static shared_ptr<Organism> createInstance();

	Dandelion();
	Dandelion(Position position);
	shared_ptr<Organism> clone() override;
};

