#pragma once
#include "Organism.h"

using namespace std;

class Plant : public virtual Organism
{
public:
	Plant();

	void move(int dx, int dy) override;
	void move(shared_ptr<Position> position) override;
};