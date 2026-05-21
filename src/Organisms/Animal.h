#pragma once
#include "Organism.h"

using namespace std;

class Animal : public virtual Organism
{
public:
	Animal();

	void move(int dx, int dy) override;
	void move(shared_ptr<Position> position) override;
};