#pragma once

// Clem pathfinding

class Node {
public:
	AEVec2 pos; // X Y pos of node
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

	// deletes nodes in that are in other neighbours :D
	void deleteFromEdge()
	{
		for (std::pair<const int, std::vector<std::pair<int, float>> >& pair : edges)
		{
			std::vector<std::pair<int, float>> &vec = pair.second;
			for (std::vector<std::pair<int, float>>::iterator it = vec.begin(); it != vec.end(); ) {
				if (get_node(it->first)->deleted) 
					it = vec.erase(it);  // note: this basically ++it cos it deletes so it moves over DONT CHANGE!
				else 
					++it;
			}
		}
	}

	void saveToFile() 
	{
		deleteFromEdge();
		std::ofstream file { "navMesh.txt" };
		if (!file) 
		{
			std::cerr << "Error writing file" << std::endl;
			return;
		}
		for (Node* const&node : nodes) 
		{
			if (node->deleted) // dont store deleted nodes (prevents long usage causing fat af txt files)
				continue;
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

	void readFromFile() {
		std::ifstream file("navMesh.txt");
		if (!file) 
		{
			std::cerr << "Error reading file" << std::endl;
			return;
		}

		clearNodes();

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

	void clearNodes()
	{
		nodes.clear();
		edges.clear();
		node_num = 0;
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
		if (node_num == 0)
			return;

		for (int id = 1; id <= node_num; ++id) // start from 1 cos i reserved id 0 for null
		{
			if (visible) // render graph
			{
				Node* curr_node = nodes[id - 1];

				if (curr_node->deleted)
					continue;

				// ------------------------------------- (todo) read from file for coordinates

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

					if (draw_weight)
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
			else         // no render graph
			{
				// ------------------------------------- (todo) read from file for coordinates
				return;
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
			add_node(mouseX, mouseY); // create node where mouse is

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

			for (std::pair<int, float>& pair : edges[n->id]) // update weight dynamically
			{
				pair.second = Calc_Dist_P2P(get_node(pair.first)->pos.x, get_node(pair.first)->pos.y, n->pos.x, n->pos.y);
			}
		}
	}

};

////