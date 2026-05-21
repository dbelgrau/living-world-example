#pragma once
#include <vector>
#include <ctime>
#include "Organism.h"
#include "OrganismLifeInfo.h"
#include <iostream>
#include <algorithm>
#include <map>
#include "Grass.h"
#include "Dandelion.h"
#include "Toadstool.h"
#include "Sheep.h"
#include "Wolf.h"

using namespace std;



class World
{
private:
	typedef shared_ptr<Organism>(*CreateOrganismFn)();
	map<string, CreateOrganismFn> organismCreators = {
		{ "G", &Grass::createInstance },
		{ "D", &Dandelion::createInstance },
		{ "T", &Toadstool::createInstance },
		{ "S", &Sheep::createInstance },
		{ "W", &Wolf::createInstance }
	};

	int worldX;
	int worldY;
	int turn = 0;
	vector<shared_ptr<Organism>> organisms;
	vector<shared_ptr<OrganismLifeInfo>> organismsLifeInfo;
	char separator = '.';

	shared_ptr<Organism> getOrganismFromPosition(int x, int y);
	bool isPositionOnWorld(int x, int y);
	bool isPositionFree(Position position);
	int findIndexInLifeInfo(shared_ptr<OrganismLifeInfo> ptr);

public:
	World(int worldX, int worldY);
	World() : World(7, 7) {};
	~World();

	int getWorldX();
	void setWorldX(int worldX);
	int getWorldY();
	void setWorldY(int worldY);

	int getTurn();

	shared_ptr<Organism> eatSomething(shared_ptr<Organism> organism);
	void addOrganism(shared_ptr<Organism> organism);
	void reproduce(shared_ptr<Organism> parent);
	void killOrganism(shared_ptr<Organism> organism);

	vector<Position> getVectorOfFreePositionsAround(Position position);
	vector<Position> getVectorOfBusyPositionsAround(Position position);
	shared_ptr<Position> getRandomNeighboringPosition(shared_ptr<Organism> organism);

	void makeTurn();
	void sortWorld();

	void writeWorld(string fileName);
	void readWorld(string fileName);

	string toString();
};