#pragma once
#include <string>
#include <fstream>

using namespace std;

class OrganismLifeInfo
{
private:
	int birthTurn = 0;
	int deathTurn = -1;
public:
	OrganismLifeInfo() {};
	OrganismLifeInfo(int birthTurn);
	OrganismLifeInfo(const OrganismLifeInfo& other);

	int getBirthTurn();
	void setBirthTurn(int birthTurn);
	int getDeathTurn();
	void setDeathTurn(int birthTurn);

	void write(fstream& my_file);
	void read(fstream& my_file);

	string toString();
};

