#pragma once

// Clem pathfinding

class Node {
public:
	AEVec2 pos; // X Y pos of node
	int id; // 1 to 100++
	float radius = 5.0f; // fixed radius 

	Node(AEVec2 pos, int id) : pos{ pos }, id{ id } {} // ctor
};

class Graph {
public:
	int node_num = 0;

	std::unordered_map<int, std::vector<std::pair<Node*, float>> > edges;

	std::vector<std::pair<Node*, float>> get_neighbours(int id) // ret vector given node id
	{
		return edges[id];
	}

	void add_node(Node& src_node, f32 x, f32 y, f32 weight)
	{
		++node_num;
		Node dst_node ({ x,y }, node_num);
		edges[src_node.id].push_back({ &dst_node, weight });
	}

	void link_node(Node& src_node, Node& dst_node, f32 weight)
	{
		for (std::pair<Node*, float > pair : edges[src_node.id])
		{
			if (pair.first->id == dst_node.id) // check if src node alr links to dst node
			{
				return; // since linked b4 alr then exit
			}
		}
		// if exit loop means src and dst nvr link b4
		edges[src_node.id].push_back({ &dst_node, weight }); // link src to dst
	}
};

////