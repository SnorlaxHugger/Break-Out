#pragma once

// Clem pathfinding

class Node {
public:
	AEVec2 pos; // X Y pos of node
	int id; // 1 to 100++

	Node(AEVec2 pos, int id) : pos{ pos }, id{ id } {} // ctor
};

class Graph {
public:
	int node_num;
	bool visible;
	f32 radius; // fixed radius 
	std::unordered_map<int, std::vector<std::pair<int, float>> > edges;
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

	void add_node()
	{
		int id = ++node_num;
		AEVec2 pos = { 0.f, 0.f };
		Node* new_node = new Node(pos, id);
		std::vector<std::pair<int, float>> nei = {};
		edges.insert(std::make_pair(id, nei));
		nodes.push_back(new_node);
	}

	void delete_node(int id)
	{
		if (id < 1 || id > node_num)
			return;

		edges.erase(id); // remove id(key) item

		// remove node from other node neighbours
		for (std::pair< int, std::vector<std::pair<int, float>> > pair : edges)
		{
			std::vector<std::pair<int, float>> nei = pair.second;
			nei.erase(std::remove_if(nei.begin(), nei.end(), [id](const std::pair<int, float>& edge) { return edge.first == id; }), nei.end());
		}

		// delete node from nodes vectorlist
		delete nodes[id - 1];
		nodes.erase(nodes.begin() + (id - 1));

		--node_num;
		 
		// "shift" edit other nodes id to fill gap
		for (int i = 0; i < nodes.size(); ++i) {
			nodes[i]->id = i + 1;
		}
	}

	void handle_Dragging(Node* node, bool& isDragging, bool& isHovered, Node*& draggedNode , s32& mouseX, s32& mouseY)
	{
		if (isHovered && AEInputCheckCurr(AEVK_LBUTTON)) // left click is held
		{
			if (!isDragging)
			{
				isDragging = true;
				draggedNode = node;
			}
		}
		else if (isDragging && !AEInputCheckCurr(AEVK_LBUTTON))
		{
			isDragging = false;
			draggedNode = nullptr;
		}

		if (isDragging && draggedNode == node) {
			draggedNode->pos.x = static_cast<f32>((mouseX - 800.f));
			draggedNode->pos.y = static_cast<f32>(-(mouseY - 450.f));
		}
	}

	void link_node(Node& src_node, Node& dst_node, f32 weight)
	{
		for (std::pair<int, float > pair : edges[src_node.id])
		{
			if (pair.first == dst_node.id) // check if src node alr links to dst node
			{
				return; // since linked b4 alr then exit
			}
		}
		// if exit loop means src and dst nvr link b4
		edges[src_node.id].push_back({ dst_node.id, weight }); // link src to dst
	}

	void draw_line(f32 p1_x, f32 p1_y, f32 p2_x, f32 p2_y)
	{
		AEGfxSetRenderMode(AE_GFX_RM_COLOR);
		AEGfxSetBlendMode(AE_GFX_BM_NONE);
		AEGfxSetColorToMultiply(0.f, 0.f, 0.f, 1.0f); // black line
		
		AEGfxMeshStart();
		AEGfxVertexAdd(p1_x, p1_y, 0xFFFFFFFF, 0.0f, 0.0f);
		AEGfxVertexAdd(p2_x, p2_y, 0xFFFFFFFF, 0.0f, 0.0f);
		AEGfxVertexList* line = AEGfxMeshEnd();

		AEGfxMeshDraw(line, AE_GFX_MDM_LINES);

		AEGfxMeshFree(line);
	}

	void draw(AEGfxVertexList* mesh, AEGfxTexture* tex) // draw graph
	{
		if (node_num == 0)
			return;

		for (int id = 1; id <= node_num; ++id)
		{
			if (visible && nodes.size() > 0) // draw visible graph
			{
				Node* curr_node = nodes[id - 1];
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

				// draw line bwt its neighbours
				for (std::pair<int, float> nei : edges[curr_node->id])
				{
					Node* nei_node = get_node(nei.first);

					draw_line(curr_node->pos.x, curr_node->pos.y, nei_node->pos.x, nei_node->pos.y);
				}
			}
			else         // draw invisible graph
			{
				// ------------------------------------- (todo) read from file for coordinates
				return;
			}
		}
	}

};

////