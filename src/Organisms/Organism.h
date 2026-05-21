#pragma once
#include <string>
#include <vector>
#include "Position.h"
#include "OrganismLifeInfo.h"
#include <memory>
#include <set>

using namespace std;

class Organism
{
private:
	shared_ptr<OrganismLifeInfo> selfLifeInfo;
	vector<shared_ptr<OrganismLifeInfo>> ascentors;
	set<string> eatenOrganisms;
	string species = "O";
	Position position = Position(0, 0);
	int liveLength = 2;
	int power = 0;
	int powerToReproduce = 1;
	int initiative = 0;
	bool isPoisonous = false;
	
public:
	Organism(int power, Position position,
		int liveLength, int initiative,
		int powerToReproduce);
	Organism(const Organism& other);
	Organism() {};
	~Organism();

	string getSpecies();
	void setSpecies(string species);
	Position getPosition();
	void setPosition(Position position);
	int getLiveLength();
	void setLiveLength(int liveLength);
	int getPower();
	void setPower(int power);
	int getPowerToReproduce();
	void setPowerToReproduce(int powerToReproduce);
	int getInitiative();
	void setInitiative(int initiative);
	set<string> getEatenOrganisms();
	void setEatenOrganisms(set<string> eatenOrganisms);
	bool getIsPoisonous();
	void setIsPoisonous(bool isPoisonous);

	shared_ptr<OrganismLifeInfo> getSelfLifeInfo();
	void setSelfLifeInfo(shared_ptr<OrganismLifeInfo> organismInfo);
	vector<shared_ptr<OrganismLifeInfo>> getAscentors();
	void addAscentor(shared_ptr<OrganismLifeInfo> organismInfo);
	void setAscentors(vector<shared_ptr<OrganismLifeInfo>> ascentors);

	bool canReproduce();

	void write(fstream& my_file);
	void read(fstream& my_file);

	string toString();
	string printSelfInfo();
	string printAscentors();
	virtual void move(int dx, int dy) = 0;
	virtual void move(shared_ptr <Position> position) = 0;
	virtual shared_ptr<Organism> clone() = 0;
};