#pragma once
#include <vector>
#include "Node.h"
using namespace std;
class MapGenerator
{
private:
	int rows;
	int cols;
	vector<vector<Node>> map;
	int nextNodeId;
	vector<int> nodeCounts;

public:
	MapGenerator(int rows, int cols);
	void GenerateMap();
	void GenerateNodeCounts();
	void GenerateNodes();
	void AssignNodeTypes();
	void GenerateConnections();
	bool ValidateMap();

	void PrintMap();
	void PrintAdjacencyList();	
	void PrintAdjacencyMatrix();
	
	//a getter so the path finder can read the generated map
	const std::vector<std::vector<Node>>& getMap() const;

};

