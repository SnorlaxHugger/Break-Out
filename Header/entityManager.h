//---------------------------------------------------------
// entityManager.h
// implementation of entity manager
// 
//  Author: Lai Jun Jie Clement ( junjieclement.lai@digipen.edu )
// 
//	Collaborators: 
// 
//---------------------------------------------------------
// MIT License
// 
// Copyright © 2025 DigiPen Institute of Technology
// 
// Permission is hereby granted, free of charge, to any person obtaining a copy
// of this software and associated documentation files(the "Software"), to deal
// in the Software without restriction, including without limitation the rights
// to use, copy, modify, merge, publish, distribute, sublicense, and /or sell
// copies of the Software, and to permit persons to whom the Software is
// furnished to do so, subject to the following conditions :
// 
// The above copyright notice and this permission notice shall be included in all
// copies or substantial portions of the Software.
// 
// THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
// IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
// FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
// AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
// LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
// OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
// SOFTWARE.
//---------------------------------------------------------

#pragma once

/* Tutorial on how use entity manager class
*
*   Entity_Manager* entity_manager;   // <-- as global var
*
*   entity_manager = new Entity_Manager();  // these 2 lines in Init()
*   entity_manager->readFromFile();         //
*
*	to add entity call entities.add() and store output ID <-- for specifics read func comments
*   to delete entity call entities.kill()   <-- for specifics read func comments
*
*   entity_manager->saveToFile();  // these 2 lines in exit()
*   delete entity_manager;         //
*/

// clem entity manager

class Entity {
public:
	AEVec2 pos; // XY pos ( 0,0 ) being center
	f32 radius; // fixed radius
	int id; // 1 to 100+ ( 0 is used as null )
	bool isPlayer; // true means is player, false is enemy
	bool isCCTV; // true means is cctv, false is guards
	bool isDisabled; // true means cctv is not working
	f32 visionDirection; // entity facing direction
	bool exposed;

	Entity(
		int id, bool isPlayer, bool isCCTV, bool isDisabled,
		AEVec2 pos, f32 radius, f32 visionDirection)
		:
		pos{ pos }, radius{ radius },
		id{ id }, isPlayer{ isPlayer },
		isCCTV{ isCCTV },
		visionDirection{ visionDirection },
		isDisabled{ isDisabled},
		exposed{ false } {};

	f32 diameter()
	{
		return radius * 2;
	}
};

enum deadEntityType { VENT, CHEST, BOX, KEY, DOOR, MISC, MISC2 };

class deadEntity {  // might remove
public:
	std::string strID;
	AEVec2 pos; // XY pos ( 0,0 ) being center
	AEVec2 pos2; // specifically for vents
	bool exposed;
	deadEntityType type;
	bool iskey;
	struct Item* item;
	bool pickedup;

	deadEntity(std::string const& strID, AEVec2 pos, bool exposed, deadEntityType type, Item* item, bool iskey = false, bool pickedup = false, AEVec2 pos2 = { 0,0 }) : strID{ strID }, pos{ pos }, exposed{ exposed }, type{ type }, item{ item }, iskey{ iskey }, pickedup{ pickedup }, pos2{ pos2 } {};
};

class Entity_Manager {
public:
	// all below are not stored by index & unsorted/unordered
	std::vector<Entity*> entities;
	std::vector<int> valid_ids;
	std::vector<deadEntity*> dead_entities; // to store items and key installations (doors vents) 

	// no ctor
	~Entity_Manager() // dtor
	{
		for (Entity* e : entities)
			delete e;

		for (deadEntity* de : dead_entities)
			delete de;
	}

	int sizeOfIds()
	{
		return static_cast<int>(valid_ids.size());
	}

	int numOfEntities()
	{
		return static_cast<int>(entities.size());
	}

	bool is_validId(int id)
	{
		return std::find(valid_ids.begin(), valid_ids.end(), id) != valid_ids.end();
	}

	Entity* getEntityById(int id)
	{
		for (Entity* e : entities) {
			if (e->id == id)
				return e;
		}
		return nullptr;
	}

	int getIdByEntity(Entity* en)
	{
		return en->id;
	}

	void add_deadEntity(std::string strID, f32 x, f32 y, deadEntityType type, Item* item, bool iskey = false, AEVec2 pos2 = { 0,0 })
	{
		for (deadEntity* e : dead_entities)
			if (e->strID == strID) // means alr exist
				return;

		deadEntity* newDeadEntity = new deadEntity(strID, { x,y }, false, type, item, iskey, false, pos2);
		dead_entities.push_back(newDeadEntity);
	}

	// adds an entity returns id of entity created
	int add(int id = 1, bool isPlayer = false, bool isCCTV = false, bool isDisabled = false, AEVec2 pos = { 50.f,50.f }, f32 radius = 10.f, f32 visionDirection = 0.f)
	{
		int id2use = id;
		while (std::find(valid_ids.begin(), valid_ids.end(), id2use) != valid_ids.end() && id2use > 0) // gives you a valid id that isnt used
			++id2use;

		Entity* newEntity = new Entity(id2use, isPlayer, isCCTV, isDisabled, pos, radius, visionDirection);
		entities.push_back(newEntity);
		valid_ids.push_back(id2use);
		return id2use;
	}

	// deletes entity of given id
	void kill(int id)
	{
		if (!is_validId(id)) return;

		for (std::vector<Entity*>::iterator it = entities.begin(); it != entities.end();)
		{
			if ((*it)->id == id)
			{
				delete* it;
				it = entities.erase(it);
			}
			else
				++it;
		}
		valid_ids.erase(std::remove(valid_ids.begin(), valid_ids.end(), id), valid_ids.end()); // removes from valid ids
	}

	// makes entity of given id a player entity
	void make_player(int id)
	{
		for (Entity*& e : entities)
		{
			if (e->id == id)
			{
				e->isPlayer = true;
				return;
			}
		}
	}

	void saveToFile()
	{
		const char* filename = "Assets/entity1.txt";
		if (currentLevel == 1)
			filename = "Assets/entity1.txt";
		else if (currentLevel == 2)
			filename = "Assets/entity2.txt";
		else if (currentLevel == 3)
			filename = "Assets/entity3.txt";

		std::ofstream file(filename);
		if (!file)
		{
			//std::cerr << "Error writing file" << std::endl;
			return;
		}
		for (Entity*& e : entities)
		{
			if (!is_validId(e->id)) continue; // dont store invalid ids

			file << "id=" << e->id << " ";
			file << "pos=" << e->pos.x << "," << e->pos.y << " ";
			file << "size=" << e->radius << " ";
			file << "playable=" << e->isPlayer << " ";
			file << "cctv=" << e->isCCTV << " ";
			file << "disabled=" << e->isDisabled << " ";
			file << "direction=" << e->visionDirection << "\n";
		}
		file.close();
	}

	void readFromFile()
	{
		clean();

		const char* filename = "Assets/entity1.txt";
		if (currentLevel == 1)
			filename = "Assets/entity1.txt";
		else if (currentLevel == 2)
			filename = "Assets/entity2.txt";
		else if (currentLevel == 3)
			filename = "Assets/entity3.txt";

		std::ifstream file(filename);
		if (!file)
		{
			//std::cerr << "Error reading file" << std::endl;
			return;
		}

		std::string line;
		while (std::getline(file, line))
		{
			std::istringstream iss(line);
			std::string token;
			AEVec2 pos = { 0,0 };
			f32 radius = 0.f;
			int id = 0;
			bool isPlayer = false;
			bool isCCTV = false;
			bool isDisabled = false;
			f32 visionDirection = 0.f;

			while (iss >> token)
			{
				if (token.find("id=") == 0)
					id = std::stoi(token.substr(3));
				else if (token.find("pos=") == 0)
					sscanf_s(token.c_str(), "pos=%f,%f", &pos.x, &pos.y);
				else if (token.find("size=") == 0)
					sscanf_s(token.c_str(), "size=%f", &radius);
				else if (token.find("playable=") == 0)
					isPlayer = (token.substr(9) == "1");
				else if (token.find("cctv=") == 0)
					isCCTV = (token.substr(5) == "1");
				else if (token.find("disabled=") == 0)
					isDisabled = (token.substr(9) == "1");
				else if (token.find("direction=") == 0)
					sscanf_s(token.c_str(), "direction=%f", &visionDirection);;
			}

			Entity* newEntity = new Entity(id, isPlayer, isCCTV, isDisabled, pos, radius, visionDirection);
			entities.push_back(newEntity);
			valid_ids.push_back(id);

		}
		file.close();
	}

	void clean()
	{
		for (Entity* e : entities)
			delete e;
		entities.clear();
		valid_ids.clear();
	}

	Entity* getplayer()
	{
		for (Entity*& e : entities)
		{
			if (e->isPlayer)
				return e;
		}
		return nullptr;
	}
};

