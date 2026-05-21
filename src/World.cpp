#include "World.h"

World::World(int worldX, int worldY)
{
	setWorldX(worldX);
	setWorldY(worldY);
}
World::~World()
{
	/*for (Organism* org : organisms)
	{
		cout << org->toString();
	}
	for (OrganismLifeInfo* info : organismsLifeInfo)
	{
		cout << info->toString();
	}*/
	/*for (auto& pointer : organisms)
	{
		delete pointer;
		pointer = nullptr;
	}*/
	//organisms.clear();
	//organismsLifeInfo.clear();
}

shared_ptr<Organism> World::getOrganismFromPosition(int x, int y)
{
	for (shared_ptr<Organism> org : organisms)
		if (org->getPosition().getX() == x && org->getPosition().getY() == y)
			return org;
	return nullptr;
}
bool World::isPositionOnWorld(int x, int y)
{
	return (x >= 0 && y >= 0 && x < getWorldX() && y < getWorldY());
}
bool World::isPositionFree(Position position) {
	return this->getOrganismFromPosition(position.getX(), position.getY()) == nullptr;
}
vector<Position> World::getVectorOfFreePositionsAround(Position position)
{
	int pos_x = position.getX(), pos_y = position.getY();
	vector<Position> result;
	for (int x = -1; x < 2; ++x)
		for (int y = -1; y < 2; ++y)
			if ((x != 0 || y != 0) &&
				isPositionOnWorld(pos_x + x, pos_y + y))
			{
				result.push_back(Position(pos_x + x, pos_y + y));
			}
	auto iter = remove_if(result.begin(), result.end(),
		[this](Position pos) { return !isPositionFree(pos); });
	result.erase(iter, result.end());

	return result;
}
vector<Position> World::getVectorOfBusyPositionsAround(Position position)
{
	int pos_x = position.getX(), pos_y = position.getY();
	vector<Position> result;
	for (int x = -1; x < 2; ++x)
		for (int y = -1; y < 2; ++y)
			if ((x != 0 || y != 0) &&
				isPositionOnWorld(pos_x + x, pos_y + y))
			{
				result.push_back(Position(pos_x + x, pos_y + y));
			}
	auto iter = remove_if(result.begin(), result.end(),
		[this](Position pos) { return isPositionFree(pos); });
	result.erase(iter, result.end());

	return result;
}
shared_ptr<Position> World::getRandomNeighboringPosition(shared_ptr<Organism> organism)
{
	vector<Position> newPositions;
	int numberOfNewPositions;
	int randomIndex;
	srand(time(0));

	newPositions = getVectorOfFreePositionsAround(organism->getPosition());
	numberOfNewPositions = newPositions.size();
	if (numberOfNewPositions == 0) return nullptr;
	randomIndex = rand() % numberOfNewPositions;
	return make_shared<Position>(newPositions[randomIndex]);
}
int World::findIndexInLifeInfo(shared_ptr<OrganismLifeInfo> ptr)
{
	for (int i = 0; i < organismsLifeInfo.size(); i++)
	{
		if (organismsLifeInfo[i] == ptr)
		{
			return i;
		}
	}
	return -1;
}

int World::getWorldX()
{
	return this->worldX;
}
void World::setWorldX(int worldX)
{
	this->worldX = worldX;
}
int World::getWorldY()
{
	return this->worldY;
}
void World::setWorldY(int worldY)
{
	this->worldY = worldY;
}

int World::getTurn()
{
	return this->turn;
}

shared_ptr<Organism> World::eatSomething(shared_ptr<Organism> organism)
{
	vector<shared_ptr<Organism>> neighbours;
	vector<Position> organismsAround = 
		getVectorOfBusyPositionsAround(organism->getPosition());
	shared_ptr<Organism> food;
	int eatenOrganismsCount;
	int randomIndex;
	for (Position& position : organismsAround)
	{
		neighbours.push_back(getOrganismFromPosition(position.getX(), position.getY()));
	}
	set<string> eatenOrganisms = organism->getEatenOrganisms();
	neighbours.erase(remove_if(neighbours.begin(), neighbours.end(),
		[&eatenOrganisms](const shared_ptr<Organism>& org)
		{
			return eatenOrganisms.count(org->getSpecies()) == 0;
		}), neighbours.end());
	srand(time(0));
	eatenOrganismsCount = neighbours.size();
	if (eatenOrganismsCount == 0) return nullptr;
	randomIndex = rand() % eatenOrganismsCount;
	food = neighbours[randomIndex];
	if (food->getIsPoisonous())
	{
		organism->setLiveLength(0);
	}
	return food;
}
void World::addOrganism(shared_ptr<Organism> organism)
{
	shared_ptr<OrganismLifeInfo> info = make_shared<OrganismLifeInfo>(this->getTurn());
	organismsLifeInfo.push_back(info);
	shared_ptr<OrganismLifeInfo> selfInfo = organismsLifeInfo.back();
	organism->setSelfLifeInfo(selfInfo);
	this->organisms.push_back(organism);
}
void World::reproduce(shared_ptr<Organism> parent)
{
	shared_ptr<Position> position = getRandomNeighboringPosition(parent);
	if (position == nullptr) return;
	shared_ptr<OrganismLifeInfo> info = make_shared<OrganismLifeInfo>(this->getTurn());
	organismsLifeInfo.push_back(info);
	shared_ptr<OrganismLifeInfo> selfInfo = organismsLifeInfo.back();
	shared_ptr<Organism> organism = parent->clone();
	organism->setSelfLifeInfo(selfInfo);
	organism->addAscentor(parent->getSelfLifeInfo());
	organism->setPosition(*position);
	this->organisms.push_back(organism);
	parent->setPower(parent->getPower() / 2);
}
void World::killOrganism(shared_ptr<Organism> organism)
{
	organism->getSelfLifeInfo()->setDeathTurn(this->getTurn());
	//cout << organism->getPosition().toString() << endl;
	for (auto it = organisms.begin(); it != organisms.end(); ++it)
	{
		if ((*it) == organism)
		{
			// cout << "jest! ";
			organisms.erase(it);
			// cout << "zabity!" << endl;
			break;
		}
	}
}

void World::makeTurn()
{
	shared_ptr<Position> newPosition;
	vector<shared_ptr<Organism>> organismsToReproduce;
	vector<shared_ptr<Organism>> organismsToDie;

	sortWorld();

	for (shared_ptr<Organism> org : organisms)
	{
		// die
		if (org->getLiveLength() <= 0)
		{
			organismsToDie.push_back(org);
			continue;
		}

		// tempus fugit
		org->setPower(org->getPower() + 1);
		org->setLiveLength(org->getLiveLength() - 1);

		// reproduce
		if (org->canReproduce()) organismsToReproduce.push_back(org);

		// eat
		if (!org->getEatenOrganisms().empty())
		{
			shared_ptr<Organism> food = eatSomething(org);
			if (food != nullptr) organismsToDie.push_back(food);
		}

		// move
		newPosition = getRandomNeighboringPosition(org);
		if (newPosition != nullptr)
		{
			org->move(newPosition);
		}
	}

	for (shared_ptr<Organism> org : organismsToDie)
	{
		killOrganism(org);
	}
	for (shared_ptr<Organism> org : organismsToReproduce)
	{
		reproduce(org);
	}

	turn++;
}

void World::sortWorld()
{
	sort(organisms.begin(), organisms.end(),
		[](const std::shared_ptr<Organism>& org1, const std::shared_ptr<Organism>& org2)
		{
			if (org1->getInitiative() != org2->getInitiative())
			{
				return org1->getInitiative() > org2->getInitiative();
			}
			return org1->getPower() > org2->getPower();
		});
}

void World::writeWorld(string fileName)
{
	fstream my_file;
	my_file.open(fileName, ios::out | ios::binary);
	if (my_file.is_open()) {

		//world
		my_file.write((char*)&this->worldX, sizeof(int));
		my_file.write((char*)&this->worldY, sizeof(int));
		my_file.write((char*)&this->turn, sizeof(int));

		// organisms history
		int life_infos_size = organismsLifeInfo.size();
		my_file.write((char*)&life_infos_size, sizeof(int));
		for (shared_ptr<OrganismLifeInfo> info : organismsLifeInfo)
		{
			info->write(my_file);
		}

		// organisms
		int orgs_size = this->organisms.size();
		my_file.write((char*)&orgs_size, sizeof(int));
		for (shared_ptr<Organism> org : this->organisms)
		{
			org->write(my_file);

			int self_idx = -1, asc_idx = -1;
			if (org->getSelfLifeInfo() != nullptr)
			{
				self_idx = findIndexInLifeInfo(org->getSelfLifeInfo());
			}
			my_file.write((char*)&self_idx, sizeof(int));
			vector<shared_ptr<OrganismLifeInfo>> asc = org->getAscentors();
			int asc_size = asc.size();
			my_file.write((char*)&asc_size, sizeof(int));
			for (shared_ptr<OrganismLifeInfo> asc_info : asc)
			{
				asc_idx = findIndexInLifeInfo(asc_info);
				my_file.write((char*)&asc_idx, sizeof(int));
			}
		}

		//close
		my_file.close();
	}
}
void World::readWorld(string fileName)
{
	fstream my_file;
	my_file.open(fileName, ios::in | ios::binary);
	if (my_file.is_open()) {

		// world
		int result;
		my_file.read((char*)&result, sizeof(int));
		this->worldX = (int)result;
		my_file.read((char*)&result, sizeof(int));
		this->worldY = (int)result;
		my_file.read((char*)&result, sizeof(int));
		this->turn = (int)result;

		// organisms history
		int orgsLifeInfo_size;
		my_file.read((char*)&orgsLifeInfo_size, sizeof(int));
		vector<shared_ptr<OrganismLifeInfo>> newOrganismsLifeInfo;
		for (int i = 0; i < orgsLifeInfo_size; i++)
		{
			shared_ptr<OrganismLifeInfo> orgLifeInfo = make_shared<OrganismLifeInfo>();
			orgLifeInfo->read(my_file);
			newOrganismsLifeInfo.push_back(orgLifeInfo);
		}

		this->organismsLifeInfo = newOrganismsLifeInfo;

		// organisms
		my_file.read((char*)&result, sizeof(int));
		int orgs_size = (int)result;
		vector<shared_ptr<Organism>> new_organisms;
		for (int i = 0; i < orgs_size; i++)
		{
			int species_size, self_idx, asc_size;
			my_file.read((char*)&species_size, sizeof(int));
			string species(species_size, '\0');
			my_file.read(&species[0], species_size);
			auto createFnIt = organismCreators.find(species);
			if (createFnIt != organismCreators.end())
			{
				shared_ptr<Organism> org = createFnIt->second();
				org->read(my_file);

				// self info
				my_file.read((char*)&self_idx, sizeof(int));
				my_file.read((char*)&asc_size, sizeof(int));
				if (self_idx != -1)
				{
					org->setSelfLifeInfo(organismsLifeInfo[self_idx]);
				}

				// ascentors
				for (int j = 0; j < asc_size; j++)
				{
					int asc_idx;
					my_file.read((char*)&asc_idx, sizeof(int));
					org->addAscentor(organismsLifeInfo[asc_idx]);
				}

				new_organisms.push_back(org);
			}
		}

		this->organisms = new_organisms;

		// close
		my_file.close();
	}
}

string World::toString()
{
	string result = "\nturn: " + to_string(getTurn()) + "\n";
	shared_ptr<Organism> spec;

	for (int wY = 0; wY < getWorldY(); ++wY) {
		for (int wX = 0; wX < getWorldX(); ++wX) {
			spec = getOrganismFromPosition(wX, wY);
			if (spec != nullptr)
				result += spec->getSpecies();
			else
				result += separator;
		};
		result += "\n";
	}
	result += "ancestors\n";
	for (auto& org : organisms)
	{
		result += org->getSpecies() + "\n";
		result += org->getPosition().toString() + "\n";
		for (auto& anc : org->getAscentors())
		{
			result += anc->toString() + "\n";
		}
	}
	/*for (auto& info : organismsLifeInfo)
	{
		result += info->toString() + "\n";
	}*/

	return result;
}