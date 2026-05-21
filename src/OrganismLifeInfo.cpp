#include "OrganismLifeInfo.h"

OrganismLifeInfo::OrganismLifeInfo(int birthTurn) 
{
	setBirthTurn(birthTurn);
};
OrganismLifeInfo::OrganismLifeInfo(const OrganismLifeInfo& other)
{
	birthTurn = other.birthTurn;
	deathTurn = other.deathTurn;
}

int OrganismLifeInfo::getBirthTurn()
{
	return this->birthTurn;
}

void OrganismLifeInfo::setBirthTurn(int birthTurn)
{
	this->birthTurn = birthTurn;
}

int OrganismLifeInfo::getDeathTurn()
{
	return this->deathTurn;
}

void OrganismLifeInfo::setDeathTurn(int deathTurn)
{
	this->deathTurn = deathTurn;
}

void OrganismLifeInfo::write(fstream& my_file)
{
	int data;
	data = getBirthTurn();
	my_file.write((char*)&data, sizeof(int));
	data = getDeathTurn();
	my_file.write((char*)&data, sizeof(int));
}

void OrganismLifeInfo::read(fstream& my_file)
{
	int data;
	my_file.read((char*)&data, sizeof(int));
	setBirthTurn(data);

	my_file.read((char*)&data, sizeof(int));
	setDeathTurn(data);
}

string OrganismLifeInfo::toString()
{
	return "Birth turn:" + to_string(this->getBirthTurn()) + 
		", death turn:" + to_string(this->getDeathTurn());
}
