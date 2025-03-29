//---------------------------------------------------------
// pathfinding.h
// implementation of weighted graph pathfinding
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
// Clem pathfinding

#include "entityManager.h"

class PriorityQueue {
public:
	// this basically just a Queue dat put smallest priority val first aka min-heap
	std::priority_queue<std::pair<float, int>, std::vector<std::pair<float, int>>, std::greater<>> elements;

	~PriorityQueue() = default;

	void put(int item, float priority) 
	{
		elements.emplace(priority, item);
	}

	int get() 
	{
		int best = elements.top().second;
		elements.pop();
		return best;
	}

	bool empty() const 
	{
		return elements.empty();
	}
};


class Node {
public:
	AEVec2 pos; // X Y pos of node ( center being 0,0 )
	int id; // 1 to 100++
	bool deleted;

	Node(AEVec2 pos, int id, bool deleted) : pos{ pos }, id{ id }, deleted{ deleted } {} // ctor
};

class Graph {
public:
	int node_num;
	bool visible;
	f32 radius; // fixed radius 
	std::unordered_map<int, std::vector<std::pair<int, float>> > edges;  // note: float here stores is squared dist
	std::vector<Node*> nodes; // all the node ptr, idx 0 being node 1 etc

	Graph() : node_num{ 0 }, visible{ false }, radius{ 8.f } { /*std::cout << "ctor called!\n";*/ }; // ctor

	~Graph()  // dtor
	{ 
		// std::cout << "dtor called!\n";
		for (Node* node : nodes) 
		{
			delete node;
		}
	}

	std::vector<std::pair<int, float>> get_neighbours(int id)
	{
		return edges[id];
	}

	Node* get_node(int id)
	{
		int idx = id - 1;
		if (idx < 0 || idx >= nodes.size()) return nullptr; 
		return nodes[idx];
	}

	void add_node(s32 mouseX = 800, s32 mouseY = 450)
	{
		int id = ++node_num;
		AEVec2 pos = { mouseX - 800.f, -(mouseY - 450.f) };
		Node* new_node = new Node(pos, id, false);
		std::vector<std::pair<int, float>> nei = {};
		edges.insert(std::make_pair(id, nei));
		nodes.push_back(new_node);
	}

	void delete_node(int id)
	{
		if (id < 1 || id > node_num)
			return;

		get_node(id)->deleted = true;
	}

	// src node, dst node, weight
	void link_node(const Node& src_node, const Node& dst_node, f32 weight)
	{
		if (src_node.id == dst_node.id)
			return;

		for (std::pair<int, float > &pair : edges[src_node.id])
			if (pair.first == dst_node.id) // check if src node alr links to dst node
				return; // since linked b4 alr then exit

		// if exit loop means src and dst nvr link b4
		edges[src_node.id].emplace_back(dst_node.id, weight);
		edges[dst_node.id].emplace_back(src_node.id, weight);
	}

	void clearNodes()
	{
		for (Node* node : nodes)
		{
			delete node; 
		}
		nodes.clear();
		edges.clear();
		node_num = 0;
	}

	void saveToFile() 
	{
		const char* filename = "Assets/navMesh1.txt";
		if(currentLevel == 1)
			filename = "Assets/navMesh1.txt";
		else if (currentLevel == 2)
			filename =  "Assets/navMesh2.txt";
		else if (currentLevel == 3)
			filename = "Assets/navMesh3.txt";

		std::ofstream file(filename);
		if (!file) 
		{
			//std::cout << "Error writing file" << std::endl;
			return;
		}
		for (Node* const&node : nodes) 
		{
			file << "id=" << node->id << " ";
			file << "pos=" << node->pos.x << "," << node->pos.y << " ";
			file << "deleted=" << node->deleted << " ";
			file << "nei=";
			if (edges.find(node->id) != edges.end()) 
				for (const std::pair<int, float>&neighbor : edges[node->id])
					file << neighbor.first << "|" << neighbor.second << ",";
			file << "\n";
		}
		file.close();
	}

	void readFromFile()
	{
		clearNodes();

		const char* filename = "Assets/navMesh1.txt";
		if (currentLevel == 1)
			filename = "Assets/navMesh1.txt";
		else if (currentLevel == 2)
			filename = "Assets/navMesh2.txt";
		else if (currentLevel == 3)
			filename = "Assets/navMesh3.txt";

		std::ifstream file(filename);
		if (!file) 
		{
			//std::cout << "Error reading file" << std::endl;
			return;
		}

		std::string line;
		while (std::getline(file, line)) 
		{
			std::istringstream iss(line);
			std::string token;
			int id = 0;
			float x = 0.f, y = 0.f;
			bool deleted = false;
			std::vector<std::pair<int, float>> neighbors;

			while (iss >> token) 
				if (token.find("id=") == 0)
					id = std::stoi(token.substr(3));
				else if (token.find("pos=") == 0)
					sscanf_s(token.c_str(), "pos=%f,%f", &x, &y);
				else if (token.find("deleted=") == 0)
					deleted = (token.substr(8) == "1");
				else if (token.find("nei=") == 0) {
					std::string neiStr = token.substr(4); // Skip "nei="
					std::istringstream neiStream(neiStr);
					std::string neiToken;

					while (std::getline(neiStream, neiToken, ','))
					{
						int neighborId;
						float weight;
						if (sscanf_s(neiToken.c_str(), "%d|%f", &neighborId, &weight) == 2)
							neighbors.emplace_back(neighborId, weight);
					}
				}

			Node* newNode = new Node(AEVec2{ x, y }, id, deleted);
			nodes.push_back(newNode);
			edges[id] = neighbors;
			++node_num;
		}
		file.close();
	}

	void draw_line(f32 p1_x, f32 p1_y, f32 p2_x, f32 p2_y)
	{
		AEVec2 pt1 = World_to_NormalisedCoordinate(p1_x, p1_y);
		AEVec2 pt2 = World_to_NormalisedCoordinate(p2_x, p2_y);

		AEGfxSetRenderMode(AE_GFX_RM_COLOR);
		AEGfxSetBlendMode(AE_GFX_BM_NONE);
		AEGfxSetColorToMultiply(0.f, 0.f, 0.f, 1.0f); // black line
		
		AEGfxMeshStart();
		AEGfxVertexAdd(pt1.x, pt1.y, 0xFFFFFFFF, 0.0f, 0.0f);
		AEGfxVertexAdd(pt2.x, pt2.y, 0xFFFFFFFF, 0.0f, 0.0f);
		AEGfxVertexList* line = AEGfxMeshEnd();

		AEMtx33 scale = { 0 };
		AEMtx33Scale(&scale, AEGfxGetWindowWidth() * 0.5f, AEGfxGetWindowHeight() * 0.5f);
		AEGfxSetTransform(scale.m);

		AEGfxMeshDraw(line, AE_GFX_MDM_LINES);

		AEGfxMeshFree(line);

		AEGfxSetBlendMode(AE_GFX_BM_BLEND);
	}

	void draw(AEGfxVertexList* mesh, AEGfxTexture* tex, s8& font, bool& draw_weight) // draw nav mesh
	{
		if (node_num <= 0)
			return;

		for (int id = 1; id <= node_num; ++id) // start from 1 cos i reserved id 0 for null
		{
			if (visible) // render graph
			{
				Node* curr_node = get_node(id);

				if (curr_node->deleted)
					continue;

				AEGfxSetRenderMode(AE_GFX_RM_TEXTURE);
				AEGfxTextureSet(tex, 0.f, 0.f);

				AEMtx33 scale = { 0 };
				AEMtx33Scale(&scale, radius, radius);
				AEMtx33 translate = { 0 };
				AEMtx33Trans(&translate, static_cast<f32>(curr_node->pos.x), static_cast<f32>(curr_node->pos.y));
				AEMtx33 transform = { 0 };
				AEMtx33Concat(&transform, &translate, &scale);
				AEGfxSetTransform(transform.m);
				
				AEGfxSetColorToMultiply(1.0f, 0.f, 0.f, 1.0f); // red
				AEGfxMeshDraw(mesh, AE_GFX_MDM_TRIANGLES);
				AEGfxSetColorToMultiply(1.f, 1.f, 1.f, 1.0f); // reset

				// draw line bwt its neighbours if have
				for (std::pair<int, float> nei : edges[curr_node->id])
				{
					Node* nei_node = get_node(nei.first);

					if (nei_node->deleted)
						continue;

					draw_line(abs(curr_node->pos.x + 800.f), abs(curr_node->pos.y - 450.f), abs(nei_node->pos.x + 800.f), abs(nei_node->pos.y - 450.f));

					if (draw_weight) // not showing weights increases perf cos nvr run sqrt :D
					{
						// update weight number for clarity
						AEVec2 midptn = Calc_MidPoint(curr_node->pos.x, curr_node->pos.y, nei_node->pos.x, nei_node->pos.y);
						AEVec2 norm_midptn = World_to_NormalisedCoordinate(abs(midptn.x + 800.f), abs(midptn.y - 450.f));

						char weight_text[32];
						sprintf_s(weight_text, "%.f", sqrt(nei.second)); // <-- sqrt is expensive 

						AEGfxPrint(font, weight_text, norm_midptn.x, norm_midptn.y, 0.2f, 1.f, 1.f, 1.f, 1.f);
					}

				}
			}
		}
	}

	void handle_Dragging(Node* n, bool& isDragging, bool& isHovered, Node*& draggedNode, s32& mouseX, s32& mouseY)
	{
		if (isHovered && AEInputCheckCurr(AEVK_LBUTTON)) // left click is held
		{
			if (!isDragging)
			{
				isDragging = true;
				draggedNode = n;
			}
		}
		else if (isDragging && !AEInputCheckCurr(AEVK_LBUTTON))
		{
			isDragging = false;
			draggedNode = nullptr;
		}

		if (isDragging && draggedNode == n) {
			draggedNode->pos.x = static_cast<f32>((mouseX - 800.f));
			draggedNode->pos.y = static_cast<f32>(-(mouseY - 450.f));
		}
	}

	void handle_Linking(Node* n, Node*& link_src_node, bool& isLinking, bool& isHovered, s32& mouseX, s32& mouseY)
	{
		if (AEInputCheckCurr(AEVK_RBUTTON) && isHovered && (!isLinking || link_src_node == nullptr))
		{
			isLinking = true;
			link_src_node = n;
			//std::cout << "Source node selected: " << link_src_node->id << "\n";
		}
		else if (!AEInputCheckCurr(AEVK_RBUTTON) && isHovered && link_src_node != n)
		{
			if (link_src_node != nullptr)
			{
				//std::cout << "Destination node selected: " << n->id << "\n";
				f32 weight = Calc_Dist_P2P(link_src_node->pos.x, link_src_node->pos.y, n->pos.x, n->pos.y);
				link_node(*link_src_node, *n, weight);

				isLinking = false;
				link_src_node = nullptr;
			}
		}

		if (isLinking && link_src_node)
			draw_line(static_cast<f32>(mouseX), static_cast<f32>(mouseY), abs(link_src_node->pos.x + 800.f), abs(link_src_node->pos.y - 450.f));

	}

	// func that call everything!!! ...just feed it wat it wants its hungry asf
	// draw, add, delete, drag & drop, link
	void handle_all(AEGfxVertexList* mesh, AEGfxTexture* tex, s8 &font, Node*& draggedNode, Node*& link_src_node, bool& isDragging, bool& isLinking, bool& draw_weight, s32& mouseX, s32& mouseY)
	{
		draw(mesh, tex, font, draw_weight); 

		// clicking " + / = " to add node
		if (AEInputCheckTriggered(AEVK_EQUAL))
			add_node(mouseX, mouseY); 


		for (Node* n : nodes)
		{
			if (n->deleted)
				continue;

			bool isHovered = IsCircleHovered(n->pos.x, n->pos.y, radius, (mouseX - 800), -(mouseY - 450));

			// Dragging and Dropping of nodes
			handle_Dragging(n, isDragging, isHovered, draggedNode, mouseX, mouseY);

			// clicking " - / _ "  to delete node
			if (isHovered && AEInputCheckTriggered(AEVK_MINUS))
				delete_node(n->id);

			// linking of nodes by Right-Click on src and releasing on dst node 
			handle_Linking(n, link_src_node, isLinking, isHovered, mouseX, mouseY);

		}
	}

	// func that call everything!!! ...just feed it wat it wants its hungry asf
	// no draw, add, delete, drag & drop, link
	void handle_all_client()
	{
		for (Node* n : nodes)
		{
			if (n->deleted)
				continue;

			for (std::pair<int, float>& pair : edges[n->id]) // update weight dynamically
			{
				pair.second = Calc_Dist_P2P(get_node(pair.first)->pos.x, get_node(pair.first)->pos.y, n->pos.x, n->pos.y);
			}
		}
	}

	// eats start(src) and end(dst) ids and Player& of chaser and runner with dt
	void AStar(std::pair<int, f32> src, std::pair<int, f32> dst, Entity* srcEntity, f32 dt, Entity* targetsrcEntity) 
	{   
		int srcID = src.first; int dstID = dst.first;
		if (srcID < 0 || dstID < 0) // means invalid node
			return; 

		std::unordered_map<int, float> costSoFar;
		std::unordered_map<int, int> cameFrom;
		PriorityQueue frontier;
		std::vector<int> path;

		frontier.put(srcID, 0);
		cameFrom[srcID] = -1;
		costSoFar[srcID] = 0;

		static int currTargetIdx = 0;

		// can change these var below if needed 
		const float speed = 100.f; // speed of path threader
		const float dist2escape = 100.f;
		const float nodeReachThreshold = 5.f;
		const float chaser2farThreshold = 100.f * 100.f;
		float squaredDistChaser2node = src.second;

		while (!frontier.empty())
		{
			int curr = frontier.get();
			
			if (curr == dstID) // dst reached
			{
				for (int at = dstID; at != srcID; at = cameFrom[at]) // build path
					path.push_back(at);
				path.push_back(srcID);
				std::reverse(path.begin(), path.end()); // reverses so its start to end
			}
			else
				for (const std::pair<int, float>& pair : edges[curr])  // visit neighbours .-.
				{
					int neiID = pair.first;
					float edgeCost = pair.second;
				
					float newCost = costSoFar[curr] + edgeCost;
					if (!costSoFar.count(neiID) || newCost < costSoFar[neiID])
					{
						costSoFar[neiID] = newCost;
						float heuristicCost = Calc_Dist_P2P(get_node(neiID)->pos.x, get_node(neiID)->pos.y, get_node(dstID)->pos.x, get_node(dstID)->pos.y);
						float priority = newCost + heuristicCost;
						frontier.put(neiID, priority);
						cameFrom[neiID] = curr;
					}
				}
		}

		if (currTargetIdx < path.size()) // move to node
		{
			Node* targetNode = get_node(path[currTargetIdx]);
			if (targetNode)
			{
				float dirX = targetNode->pos.x - srcEntity->pos.x;
				float dirY = targetNode->pos.y - srcEntity->pos.y;

				float dist = sqrt(Calc_Dist_P2P(abs(srcEntity->pos.x + 800.f), abs(srcEntity->pos.y - 450.f), abs(targetNode->pos.x + 800.f), abs(targetNode->pos.y - 450.f)));

				if (dist >= nodeReachThreshold) // if srcEntity hvaent reached
				{
					if (dist > 0)
					{
						float normX = dirX / dist;
						float normY = dirY / dist;

						srcEntity->pos.x += normX * speed * dt;
						srcEntity->pos.y += normY * speed * dt;
						//moveEnemy(srcEntity, normX, normY, speed, dt);
					}
				}
				else // reached
					++currTargetIdx;
			}
		}
		else  // Move towards the Target srcEntity after reaching target node
		{
			float dirX = targetsrcEntity->pos.x - srcEntity->pos.x;
			float dirY = targetsrcEntity->pos.y - srcEntity->pos.y;

			float dist2targetsrcEntity = sqrt(Calc_Dist_P2P(srcEntity->pos.x, srcEntity->pos.y, targetsrcEntity->pos.x, targetsrcEntity->pos.y));

			if (dist2targetsrcEntity > srcEntity->radius)
				if (dist2targetsrcEntity > dist2escape)
				{
					if (currTargetIdx > 0)
						--currTargetIdx; // goes back to prev node
				}
				else
					if (dist2targetsrcEntity > 0) // move to player
					{
						if (squaredDistChaser2node < chaser2farThreshold)
						{
							float normX = dirX / dist2targetsrcEntity;
							float normY = dirY / dist2targetsrcEntity;

							srcEntity->pos.x += normX * speed * dt;
							srcEntity->pos.y += normY * speed * dt;
							//moveEnemy(srcEntity, normX, normY, speed, dt);
						}
						else
						{
							if (currTargetIdx > 0)
								--currTargetIdx; // goes back to prev node
						}
					}
		}
	}


	// eats XY pos where 0,0 is center and top left is ( -800, -450 ) 
	// returns pair of closest node ID and dist to it
	std::pair<int, f32> link_Entity(AEVec2 entityPos, bool enable, s8& font)
	{
		int IDofClosestNode = 1; // default to first
		f32 dist = 0.f;
		if (node_num > 0) // creates link from entity to closest node
		{
			// loop thru all nodes and find close-st node to entity loca
			for (int id = 1; id <= node_num; ++id) // start from 1 cos 0 for null
			{
				Node* closestNode = get_node(IDofClosestNode);
				Node* curr_node = get_node(id);
				if (curr_node->deleted) continue; 

				f32 distcurr = Calc_Dist_P2P(entityPos.x, entityPos.y, curr_node->pos.x, curr_node->pos.y);
				f32 distclosest = Calc_Dist_P2P(entityPos.x, entityPos.y, closestNode->pos.x, closestNode->pos.y);

				if (distclosest > distcurr)
				{
					IDofClosestNode = id;
					dist = distcurr;
				}
				else
				{
					IDofClosestNode = IDofClosestNode;
					dist = distclosest;
				}
			}
			if (enable) // not showing weights increases perf cos nvr run sqrt :D
			{
				Node* n = get_node(IDofClosestNode);

				draw_line(abs(entityPos.x + 800.f), abs(entityPos.y - 450.f), abs(n->pos.x + 800.f), abs(n->pos.y - 450.f));

				AEVec2 midptn = Calc_MidPoint(entityPos.x, entityPos.y, n->pos.x, n->pos.y);
				AEVec2 norm_midptn = World_to_NormalisedCoordinate(abs(midptn.x + 800.f), abs(midptn.y - 450.f));

				char weight_text[16];
				sprintf_s(weight_text, "%.f", sqrt(dist)); // <-- sqrt is expensive 

				AEGfxPrint(font, weight_text, norm_midptn.x, norm_midptn.y, 0.2f, 1.f, 1.f, 1.f, 1.f);

				char id_text[8];
				sprintf_s(id_text, "%d", n->id);
				AEVec2 norm_testptn = World_to_NormalisedCoordinate(abs(n->pos.x + 800.f), abs(n->pos.y - 450.f));

				AEGfxPrint(font, id_text, norm_testptn.x, norm_testptn.y, 0.2f, 0.2f, 0.8f, 0.2f, 1.f);
			}
		}
		else
		{
			//std::cout << "NO HAVE NODES !!!";
		}
		return { IDofClosestNode, dist };
	}


	// to start pathfinding just calll this func 
	// ret nth -- it does all the pathfinding stuff
	void Chaser2Runner(Entity* chaser, Entity* runner, bool enable, s8& font, f32 dt)
	{
		std::pair<int, f32> runnerID = link_Entity(runner->pos, enable, font);
		std::pair<int, f32> chaserID = link_Entity(chaser->pos, enable, font);

		if (node_num > 0)
			AStar(chaserID, runnerID, chaser, dt, runner);
	}

	void Chaser2Runner_client(Entity* chaser, Entity* runner, f32 dt)
	{
		s8 tmp = 0;
		std::pair<int, f32> runnerID = link_Entity(runner->pos, false, tmp);
		std::pair<int, f32> chaserID = link_Entity(chaser->pos, false, tmp);

		if (node_num > 0)
			AStar(chaserID, runnerID, chaser, dt, runner);
	}
};

////