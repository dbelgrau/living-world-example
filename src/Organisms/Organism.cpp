#include "Organism.h"
#include "World.h"

Organism::Organism(int power, Position position,
	int liveLength, int initiative,
	int powerToReproduce)
{
	setPower(power);
	setPosition(position);
	setLiveLength(liveLength);
	setInitiative(initiative);
	setPowerToReproduce(powerToReproduce);
}
Organism::Organism(const Organism& other)
{
	setPower(other.power);
	setPosition(other.position);
	setLiveLength(other.liveLength);
	setInitiative(other.initiative);
	setPowerToReproduce(other.powerToReproduce);
	setSpecies(other.species);
	this->ascentors = other.ascentors;
	this->selfLifeInfo = other.selfLifeInfo;
}
Organism::~Organism()
{
	/*for (OrganismLifeInfo* info : ascentors)
	{
		delete info;
	}*/
}

string Organism::getSpecies()
{
	return this->species;
}
void Organism::setSpecies(string species)
{
	this->species = species;
}
Position Organism::getPosition()
{
	return this->position;
}
void Organism::setPosition(Position position)
{
	this->position = position;
}
int Organism::getLiveLength()
{
	return this->liveLength;
}
void Organism::setLiveLength(int liveLength)
{
	this->liveLength = liveLength;
}
int Organism::getPower()
{
	return this->power;
}
void Organism::setPower(int power)
{
	this->power = power;
}
int Organism::getPowerToReproduce()
{
	return this->powerToReproduce;
}
void Organism::setPowerToReproduce(int powerToReproduce)
{
	this->powerToReproduce = powerToReproduce;
}
int Organism::getInitiative()
{
	return this->initiative;
}
void Organism::setInitiative(int initiative)
{
	this->initiative = initiative;
}
set<string> Organism::getEatenOrganisms()
{
	return this->eatenOrganisms;
}
void Organism::setEatenOrganisms(set<string> eatenOrganisms)
{
	this->eatenOrganisms = eatenOrganisms;
}
bool Organism::getIsPoisonous()
{
	return this->isPoisonous;
}
void Organism::setIsPoisonous(bool isPoisonous)
{
	this->isPoisonous = isPoisonous;
}

shared_ptr<OrganismLifeInfo> Organism::getSelfLifeInfo()
{
	return this->selfLifeInfo;
}
void Organism::setSelfLifeInfo(shared_ptr<OrganismLifeInfo> organismInfo)
{
	this->selfLifeInfo = organismInfo;
}
vector<shared_ptr<OrganismLifeInfo>> Organism::getAscentors()
{
	return this->ascentors;
}
void Organism::addAscentor(shared_ptr<OrganismLifeInfo> organismInfo)
{
	this->ascentors.push_back(organismInfo);
}
void Organism::setAscentors(vector<shared_ptr<OrganismLifeInfo>> ascentors)
{
	this->ascentors = ascentors;
}

bool Organism::canReproduce()
{
	return this->power >= this->powerToReproduce;
}

void Organism::write(fstream& my_file)
{
	int data;
	string s_data = getSpecies();
	int s_size = s_data.size();
	my_file.write((char*)&s_size, sizeof(int));
	my_file.write(s_data.data(), s_data.size());
	data = getPower();
	my_file.write((char*)&data, sizeof(int));
	data = getPosition().getX();
	my_file.write((char*)&data, sizeof(int));
	data = getPosition().getY();
	my_file.write((char*)&data, sizeof(int));
	data = getLiveLength();
	my_file.write((char*)&data, sizeof(int));
	data = getPowerToReproduce();
	my_file.write((char*)&data, sizeof(int));
	data = getInitiative();
	my_file.write((char*)&data, sizeof(int));
	bool b_data = getIsPoisonous();
	my_file.write((char*)&b_data, sizeof(bool));
}

void Organism::read(fstream& my_file)
{
	int data;
	my_file.read((char*)&data, sizeof(int));
	setPower(data);

	Position position;
	my_file.read((char*)&data, sizeof(int));
	position.setX(data);

	my_file.read((char*)&data, sizeof(int));
	position.setY(data);
	setPosition(position);

	my_file.read((char*)&data, sizeof(int));
	setLiveLength(data);

	my_file.read((char*)&data, sizeof(int));
	setPowerToReproduce(data);

	my_file.read((char*)&data, sizeof(int));
	setInitiative(data);

	bool b_data;
	my_file.read((char*)&b_data, sizeof(bool));
	setIsPoisonous(b_data);
}

string Organism::printAscentors()
{
	string result = "\nAscentors life info:\n";

	for (shared_ptr<OrganismLifeInfo> ascentor : ascentors)
	{
		result += ascentor->toString() + "\n";
	}
	return result;
}
string Organism::toString()
{
	return "{ species: " + this->getSpecies() +
		", power: " + to_string(getPower()) +
		", position: " + getPosition().toString() + "}";
}
string Organism::printSelfInfo()
{
	return this->getSelfLifeInfo()->toString();
}