#pragma once
#include "Plant.h"

using namespace std;

class Toadstool : public Plant
{
public:
	static shared_ptr<Organism> createInstance();

	Toadstool();
	Toadstool(Position position);
	shared_ptr<Organism> clone() override;
};

