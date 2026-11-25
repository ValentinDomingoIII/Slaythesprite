#include "MapGenerator.h"
#include <random>
#include <iostream>
#include <unordered_map>
#include <utility>
#include <algorithm>
#include <cstdlib>
#include <iomanip>
#include <string>
using namespace std;
MapGenerator::MapGenerator(int row, int col)
{
	this->rows = row;
	this->cols = col;
	nextNodeId = 1;
}

//void MapGenerator::GenerateNodeCounts()
//{
//	nodeCounts.clear();
//	std::random_device rd;
//	std::mt19937 gen(rd());
//	std::uniform_int_distribution<> distrib(3, 5); 
//	nodeCounts.push_back( distrib(gen));
//
//	random_device rd2;
//	mt19937 gen2(rd2());
//	uniform_int_distribution<> distrib2(1, 8);
//
//	for (int i = 1; i < rows - 1; i++)
//	{
//		nodeCounts.push_back(distrib2(gen2));
//	}
//	nodeCounts.push_back(distrib(gen));
//	
//}

void MapGenerator::GenerateNodeCounts()
{
	nodeCounts = {
		3, 3, 4, 4, 4, 4,
		4, 4, 4, 4, 3, 3
	};
}


//void MapGenerator::GenerateNodes()
//{
//	
//	map.clear();
//	mt19937 gen(std::random_device{}());
//	
//	for (int i = 0; i < rows; i++)
//	{
//		int count = nodeCounts[i];
//
//		vector<int> columnIndices(cols);
//		for (int j = 0; j < cols; j++)
//		{
//			columnIndices[j] = j;
//		}
//
//		shuffle(columnIndices.begin(), columnIndices.end(), gen);
//		map.push_back(vector<Node>());
//
//		for (int j = 0; j < count; j++)
//		{
//			int colIndex = columnIndices[j];
//			Node node(nextNodeId++, i, colIndex, NodeType::ENEMY);
//			map[i].push_back(node);
//		}
//	}
//
//}


void MapGenerator::GenerateNodes()
{
	map.clear();
	nextNodeId = 1;

	vector<vector<int>> fixedColumns =
	{
		{0,1, 3, 7},
		{1, 4,5, 6},
		{0, 2, 5, 7},
		{1, 3, 5, 7},
		{0, 2, 4, 6},
		{1, 3, 5, 7},
		{0, 2, 4,5, 6},
		{1, 3, 5, 7},
		{0, 2, 5, 7},
		{1, 3, 5, 7},
		{0, 3, 6},
		{1, 4, 7}
	};

	for (int i = 0; i < rows; i++)
	{
		map.push_back(vector<Node>());

		for (int j = 0; j < fixedColumns[i].size(); j++)
		{
			Node node(nextNodeId++, i, fixedColumns[i][j], NodeType::ENEMY);
			map[i].push_back(node);
		}
	}
}

void MapGenerator::AssignNodeTypes()
{
	random_device randomType;
	mt19937 gen(randomType());

	for (int i = rows - 1; i >= 0; i--)
	{
		if (i == 0)
		{
			for (int j = 0; j < map[i].size(); j++)
			{
				map[i][j].setNodeType(NodeType::ENEMY);
			}
		}
		else if (i == rows - 1)
		{
			for (int j = 0; j < map[i].size(); j++)
			{
				map[i][j].setNodeType(NodeType::REST);
			}
		}
		else
		{
			for (int j = 0; j < map[i].size(); j++)
			{
				Node& currentNode = map[i][j];

				// Store the types of all connected nodes
				vector<NodeType> connectedTypes;
				bool treasureForbidden = false;
				bool restForbidden = false;
				bool merchantForbidden = false;

				const vector<int>& connections = currentNode.getConnections();

				for (int checkconnectionindex = 0;
					checkconnectionindex < connections.size();
					checkconnectionindex++)
				{
					int connectionID = connections[checkconnectionindex];

					for (int m = 0; m < map[i + 1].size(); m++)
					{
						Node& connectedNode = map[i + 1][m];

						if (connectedNode.getId() == connectionID)
						{
							connectedTypes.push_back(connectedNode.getType());
							//debugs
							//cout << "Current Node: " << currentNode.getId()
							//	<< " Connected Node: " << connectedNode.getId()
							//	<< " Connected Type: " << static_cast<int>(connectedNode.getType())
							//	<< endl;

							break;
						}
					}
				}

				for (int k = 0; k < connectedTypes.size(); k++)
				{
					if (connectedTypes[k] == NodeType::TREASURE)
						treasureForbidden = true;

					else if (connectedTypes[k] == NodeType::REST)
						restForbidden = true;

					else if (connectedTypes[k] == NodeType::MERCHANT)
						merchantForbidden = true;


				}
				vector<double> weights =
				{
					40.0,
					25.0,
					treasureForbidden ? 0.0 : 15.0,
					restForbidden ? 0.0 : 15.0,
					merchantForbidden ? 0.0 : 5.0
				};
				//debugs
				//cout << "Node " << currentNode.getId()
				//	<< " Merchant forbidden: " << merchantForbidden
				//	<< " Merchant weight: " << weights[4]
				//	<< endl;
				discrete_distribution<int> typeDistribution(weights.begin(), weights.end());
				int result = typeDistribution(gen);
				if (result == 0)
					currentNode.setNodeType(NodeType::ENEMY);
				else if (result == 1)
					currentNode.setNodeType(NodeType::MYSTERY);
				else if (result == 2)
					currentNode.setNodeType(NodeType::TREASURE);
				else if (result == 3)
					currentNode.setNodeType(NodeType::REST);
				else if (result == 4)
					currentNode.setNodeType(NodeType::MERCHANT);
				

			}
		}
	}
}

void MapGenerator::GenerateConnections()
{
	vector<pair<int, int>> possibleConnections;
	vector<pair<int, int>> acceptedConnections;

	// Step 1: Collect all possible connections
	for (int i = 0; i < rows - 1; i++)
	{
		int nextRow = i + 1;

		for (int j = 0; j < map[i].size(); j++)
		{
			Node& currentNode = map[i][j];

			for (int k = 0; k < map[nextRow].size(); k++)
			{
				Node& nextNode = map[nextRow][k];

				if (abs(currentNode.getCol() - nextNode.getCol()) > 2)
					continue;

				possibleConnections.push_back(
					make_pair(currentNode.getId(), nextNode.getId()));
			}
		}
	}

	// Step 2: Check each candidate against accepted connections
	for (int l = 0; l < possibleConnections.size(); l++)
	{
		int starting1 = possibleConnections[l].first;
		int ending1 = possibleConnections[l].second;

		bool intersectionFound = false;

		for (int n = 0; n < acceptedConnections.size(); n++)
		{
			int starting2 = acceptedConnections[n].first;
			int ending2 = acceptedConnections[n].second;

			Node* var1 = nullptr;
			Node* var2 = nullptr;
			Node* var3 = nullptr;
			Node* var4 = nullptr;

			// Find all four nodes
			for (int r = 0; r < map.size(); r++)
			{
				for (int m = 0; m < map[r].size(); m++)
				{
					Node& current = map[r][m];

					if (current.getId() == starting1)
						var1 = &current;

					if (current.getId() == ending1)
						var2 = &current;

					if (current.getId() == starting2)
						var3 = &current;

					if (current.getId() == ending2)
						var4 = &current;
				}
			}

			// Check that all nodes were found
			if (var1 != nullptr && var2 != nullptr &&
				var3 != nullptr && var4 != nullptr)
			{
				// Only compare connections between the same two rows
				if (var1->getRow() == var3->getRow() &&
					var2->getRow() == var4->getRow())
				{
					int startDifference = var1->getCol() - var3->getCol();
					int endDifference = var2->getCol() - var4->getCol();

					if (startDifference * endDifference < 0)
					{
						intersectionFound = true;
						break;
					}
				}
			}
		}

		// Step 3: Accept the candidate if it doesn't intersect
		if (!intersectionFound)
		{
			acceptedConnections.push_back(possibleConnections[l]);
		}
	}

	// Step 4: Add accepted connections to their source nodes
	for (int i = 0; i < acceptedConnections.size(); i++)
	{
		int startingID = acceptedConnections[i].first;
		int endingID = acceptedConnections[i].second;

		for (int r = 0; r < map.size(); r++)
		{
			for (int m = 0; m < map[r].size(); m++)
			{
				if (map[r][m].getId() == startingID)
				{
					map[r][m].addConnection(endingID);
					break;
				}
			}
		}
	}
}

void MapGenerator::PrintMap()
{
	for (int i = 0; i < map.size(); i++)
	{
		cout << "Row " << i << ":\n";

		for (int j = 0; j < map[i].size(); j++)
		{
			Node& currentNode = map[i][j];

			cout << "Node " << currentNode.getId()
				<< " (Col " << currentNode.getCol()
				<< ", Type " << static_cast<int>(currentNode.getType())
				<< ") -> ";

			const vector<int>& connections = currentNode.getConnections();

			for (int k = 0; k < connections.size(); k++)
			{
				cout << connections[k];

				if (k < connections.size() - 1)
					cout << ", ";
			}

			cout << endl;
		}

		cout << endl;
	}
}
void MapGenerator::GenerateMap()
{
	GenerateNodeCounts();
	GenerateNodes();
	GenerateConnections();
	AssignNodeTypes();
	//ValidateMap();
	bool isValid = ValidateMap();

	if (isValid)
		cout << "Map is valid!" << endl;
	else
		cout << "Map is invalid!" << endl;
	PrintMap();
	PrintAdjacencyList();
}




bool MapGenerator::ValidateMap()
{
	if (map.empty() || map.front().empty() || map.back().empty())
		return false;

	int lastRow = map.size() - 1;

	// CHECK 1: Consecutive restricted node types.
	for (int i = 0; i < lastRow; i++)
	{
		for (int j = 0; j < map[i].size(); j++)
		{
			Node& currentNode = map[i][j];

			const vector<int>& connections = currentNode.getConnections();

			for (int k = 0; k < connections.size(); k++)
			{
				for (int m = 0; m < map[i + 1].size(); m++)
				{
					Node& connectedNode = map[i + 1][m];

					if (connectedNode.getId() == connections[k])
					{
						int columnDifference = abs(
							currentNode.getCol() - connectedNode.getCol()
						);

						if (columnDifference > 2)
						{
							cout << "Invalid column distance: "
								<< currentNode.getId() << " -> "
								<< connectedNode.getId() << endl;

							return false;
						}
						if (currentNode.getType() == connectedNode.getType())
						{
							NodeType type = currentNode.getType();

							if (type == TREASURE || type == REST || type == MERCHANT)
							{
								cout << "Invalid consecutive node types: "
									<< currentNode.getId() << " -> "
									<< connectedNode.getId() << endl;

								return false;
							}
						}
					}
				}
			}
		}
	}

	// CHECK 2: Reachability.
	unordered_map<int, bool> canReachEnd;

	// All nodes in the last row can reach the end.
	for (int j = 0; j < map[lastRow].size(); j++)
	{
		canReachEnd[map[lastRow][j].getId()] = true;
	}

	// Traverse the map backward.
	for (int i = lastRow - 1; i >= 0; i--)
	{
		for (int j = 0; j < map[i].size(); j++)
		{
			Node& currentNode = map[i][j];

			const vector<int>& connections = currentNode.getConnections();

			bool reachable = false;

			for (int k = 0; k < connections.size(); k++)
			{
				if (canReachEnd[connections[k]])
				{
					reachable = true;
					break;
				}
			}

			canReachEnd[currentNode.getId()] = reachable;
		}
	}

	// Check every starting node.
	for (int j = 0; j < map[0].size(); j++)
	{
		int nodeID = map[0][j].getId();

		if (!canReachEnd[nodeID])
		{
			cout << "Node " << nodeID << " cannot reach the end!" << endl;
			return false;
		}
	}

	return true;
}

void MapGenerator::PrintAdjacencyList()
{
	cout << "\n========== ADJACENCY LIST ==========\n";

	for (int i = 0; i < map.size(); i++)
	{
		for (int j = 0; j < map[i].size(); j++)
		{
			Node& currentNode = map[i][j];

			cout << currentNode.getId() << " -> ";

			const vector<int>& connections =
				currentNode.getConnections();

			if (connections.empty())
			{
				cout << "None";
			}
			else
			{
				for (int k = 0; k < connections.size(); k++)
				{
					cout << connections[k];

					if (k < connections.size() - 1)
						cout << ", ";
				}
			}

			cout << endl;
		}
	}

	cout << "===================================\n";
}