#define _CRTDBG_MAP_ALLOC
#include <stdlib.h>  
#include <crtdbg.h> 

#include <iostream>
#include "Position.h"
#include "Organism.h"
#include "OrganismLifeInfo.h"
#include "Plant.h"
#include "Animal.h"
#include "World.h"
#include "Grass.h"
#include "Dandelion.h"
#include "Toadstool.h"
#include "Sheep.h"
#include "Wolf.h"



using namespace std;

int main()
{
	{
		// World test
		World world;
		Position pos1{ 4, 5 };
		Position pos2{ 5, 4 };
		Position pos3{ 3, 2 };
		Position pos4{ 2, 5 };
		Position pos5{ 6, 6 };
		Position pos6{ 1, 1 };

		auto g1_ptr = make_shared<Grass>(pos1);
		auto g2_ptr = make_shared<Grass>(pos2);
		auto t1_ptr = make_shared<Toadstool>(pos3);
		auto s1_ptr = make_shared<Sheep>(pos4);
		auto s2_ptr = make_shared<Sheep>(pos5);
		auto w1_ptr = make_shared<Wolf>(pos6);

		/*world.addOrganism(g1_ptr);
		world.addOrganism(g2_ptr);*/
		world.addOrganism(t1_ptr);
		/*world.addOrganism(s1_ptr);
		world.addOrganism(s2_ptr);
		world.addOrganism(w1_ptr);*/

		cout << world.toString() << endl;

		for (int i = 1; i <= 10; i++)
		{
			world.makeTurn();
			cout << world.toString() << endl;
			if (i == 9) world.writeWorld("world.bin");
		}
		
		// powrot do Tury 5
		world.readWorld("world.bin");
		cout << world.toString() << endl;

	}
	_CrtDumpMemoryLeaks();

	return 0;
}