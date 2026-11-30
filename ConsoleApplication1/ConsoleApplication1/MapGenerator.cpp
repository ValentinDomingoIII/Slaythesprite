
#include "MapGenerator.h"
#include <random>
#include <iostream>
#include <unordered_map>
#include <utility>
#include <algorithm>
#include <cstdlib>

using namespace std;

// Constructor: Initializes the map dimensions and starting node ID.
MapGenerator::MapGenerator(int row, int col)
{
    this->rows = row;
    this->cols = col;
    nextNodeId = 1;
}

// RANDOMIZED VERSION OF GenerateNodeCounts() 
void MapGenerator::GenerateNodeCounts()
{
	nodeCounts.clear();
	std::random_device rd;
	std::mt19937 gen(rd());
	std::uniform_int_distribution<> distrib(3, 5); 
	nodeCounts.push_back( distrib(gen));

	random_device rd2;
	mt19937 gen2(rd2());
	uniform_int_distribution<> distrib2(1, 8);

	for (int i = 1; i < rows - 1; i++)
	{
		nodeCounts.push_back(distrib2(gen2));
	}
	nodeCounts.push_back(distrib(gen));
	
}


// RANDOMIZED
void MapGenerator::GenerateNodes()
{
	
	map.clear();
    nextNodeId = 1;

	mt19937 gen(std::random_device{}());
   
	for (int i = 0; i < rows; i++)
	{
		int count = nodeCounts[i];

		vector<int> columnIndices(cols);
		for (int j = 0; j < cols; j++)
		{
			columnIndices[j] = j;
		}

		shuffle(columnIndices.begin(), columnIndices.end(), gen);
		map.push_back(vector<Node>());

		for (int j = 0; j < count; j++)
		{
			int colIndex = columnIndices[j];
			Node node(nextNodeId++, i, colIndex, NodeType::ENEMY);
			map[i].push_back(node);
		}
	}

}

void MapGenerator::AssignNodeTypes()
{
    random_device randomType;
    mt19937 gen(randomType());

    // Traverse from the last row toward the first row.
    for (int i = rows - 1; i >= 0; i--)
    {
        // All starting nodes must be ENEMY nodes.
        if (i == 0)
        {
            for (int j = 0; j < map[i].size(); j++)
            {
                map[i][j].setNodeType(NodeType::ENEMY);
            }
        }

        // All ending nodes must be REST nodes.
        else if (i == rows - 1)
        {
            for (int j = 0; j < map[i].size(); j++)
            {
                map[i][j].setNodeType(NodeType::REST);
            }
        }

        // Assign weighted random types to intermediate nodes.
        else
        {
            for (int j = 0; j < map[i].size(); j++)
            {
                Node& currentNode = map[i][j];

                // Store the types of all nodes connected to the current node.
                vector<NodeType> connectedTypes;

                // These flags determine which node types are forbidden.
                bool treasureForbidden = false;
                bool restForbidden = false;
                bool merchantForbidden = false;

                const vector<int>& connections = currentNode.getConnections();

                // Examine every connection of the current node.
                for (int checkconnectionindex = 0;
                    checkconnectionindex < connections.size();
                    checkconnectionindex++)
                {
                    int connectionID = connections[checkconnectionindex];

                    // Find the connected node in the next row using its ID.
                    for (int m = 0; m < map[i + 1].size(); m++)
                    {
                        Node& connectedNode = map[i + 1][m];

                        if (connectedNode.getId() == connectionID)
                        {
                            connectedTypes.push_back(connectedNode.getType());
                            break;
                        }
                    }
                }

                // Determine which types cannot be assigned to this node.
                for (int k = 0; k < connectedTypes.size(); k++)
                {
                    if (connectedTypes[k] == NodeType::TREASURE)
                        treasureForbidden = true;

                    else if (connectedTypes[k] == NodeType::REST)
                        restForbidden = true;

                    else if (connectedTypes[k] == NodeType::MERCHANT)
                        merchantForbidden = true;
                }

                // Assign weights to each possible node type.
                // A weight of 0 prevents that type from being selected.
                vector<double> weights =
                {
                    40.0,
                    25.0,
                    treasureForbidden ? 0.0 : 15.0,
                    restForbidden ? 0.0 : 15.0,
                    merchantForbidden ? 0.0 : 5.0
                };

                // Randomly select a node type based on the assigned weights.
                discrete_distribution<int> typeDistribution(weights.begin(), weights.end());

                int result = typeDistribution(gen);

                // Convert the selected result into its corresponding NodeType.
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
    // Stores every possible connection that satisfies the column-distance rule.
    vector<pair<int, int>> possibleConnections;

    // Stores connections that have been accepted after intersection checking.
    vector<pair<int, int>> acceptedConnections;

    // STEP 1: Collect all possible connections.
    for (int i = 0; i < rows - 1; i++)
    {
        int nextRow = i + 1;

        for (int j = 0; j < map[i].size(); j++)
        {
            Node& currentNode = map[i][j];

            for (int k = 0; k < map[nextRow].size(); k++)
            {
                Node& nextNode = map[nextRow][k];

                // Reject connections with a column distance greater than 2.
                if (abs(currentNode.getCol() - nextNode.getCol()) > 2)
                    continue;

                // Store the source and destination node IDs.
                possibleConnections.push_back(
                    make_pair(currentNode.getId(), nextNode.getId()));
            }
        }
    }

    // STEP 2: Check each candidate connection against previously accepted edges.
    for (int l = 0; l < possibleConnections.size(); l++)
    {
        int starting1 = possibleConnections[l].first;
        int ending1 = possibleConnections[l].second;

        bool intersectionFound = false;

        for (int n = 0; n < acceptedConnections.size(); n++)
        {
            int starting2 = acceptedConnections[n].first;
            int ending2 = acceptedConnections[n].second;

            // Pointers used to locate the four nodes involved in the comparison.
            Node* var1 = nullptr;
            Node* var2 = nullptr;
            Node* var3 = nullptr;
            Node* var4 = nullptr;

            // Find all four nodes by their unique IDs.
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

            // Make sure all four nodes were successfully found.
            if (var1 != nullptr && var2 != nullptr &&
                var3 != nullptr && var4 != nullptr)
            {
                // Only compare edges that connect the same pair of rows.
                if (var1->getRow() == var3->getRow() &&
                    var2->getRow() == var4->getRow())
                {
                    // Compare the horizontal direction of both edges.
                    // Opposite directions indicate that the edges cross.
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

        // STEP 3: Accept the candidate if it does not intersect another edge.
        if (!intersectionFound)
        {
            acceptedConnections.push_back(possibleConnections[l]);
        }
    }

    // STEP 4: Add accepted connections to their corresponding source nodes.
    for (int i = 0; i < acceptedConnections.size(); i++)
    {
        int startingID = acceptedConnections[i].first;
        int endingID = acceptedConnections[i].second;

        // Locate the source node and add the destination node ID to its connections.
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
    bool isValid = false;
    int failCount = 0;

    while (!isValid)
    {
        GenerateNodeCounts();
        GenerateNodes();
        GenerateConnections();
        AssignNodeTypes();

        isValid = ValidateMap();

        if (isValid)
        {
            cout << "Map is valid!" << endl;
            PrintMap();
            PrintAdjacencyList();
            PrintAdjacencyMatrix();
        }
        else
        {
            cout << "Map is invalid! Regenerating..." << endl;
			failCount++;
			cout << "Failed attempts: " << failCount << endl;
        }
    }
}

bool MapGenerator::ValidateMap()
{
    // Prevent accessing invalid rows in an empty map.
    if (map.empty() || map.front().empty() || map.back().empty())
        return false;

    int lastRow = map.size() - 1;

    // CHECK 1: Validate connections between consecutive restricted node types
    // and check the maximum column distance.
    for (int i = 0; i < lastRow; i++)
    {
        for (int j = 0; j < map[i].size(); j++)
        {
            Node& currentNode = map[i][j];

            const vector<int>& connections = currentNode.getConnections();

            for (int k = 0; k < connections.size(); k++)
            {
                // Search for the connected node in the next row.
                for (int m = 0; m < map[i + 1].size(); m++)
                {
                    Node& connectedNode = map[i + 1][m];

                    if (connectedNode.getId() == connections[k])
                    {
                        // Check whether the connected nodes are too far apart.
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

                        // Treasure, Rest, and Merchant nodes cannot connect
                        // directly to another node of the same type.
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

    // CHECK 2: Verify that every starting node can reach the last row.

    // Stores whether each node has a path to at least one ending node.
    unordered_map<int, bool> canReachEnd;

    // Every node in the last row is considered an ending node.
    for (int j = 0; j < map[lastRow].size(); j++)
    {
        canReachEnd[map[lastRow][j].getId()] = true;
    }

    // Traverse backward, determining which nodes can reach an ending node.
    for (int i = lastRow - 1; i >= 0; i--)
    {
        for (int j = 0; j < map[i].size(); j++)
        {
            Node& currentNode = map[i][j];

            const vector<int>& connections = currentNode.getConnections();

            bool reachable = false;

            // A node is reachable if at least one of its connected nodes
            // can eventually reach the last row.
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

    // Every starting node must have at least one path to the last row.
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

            // Display None if the node has no outgoing connections.
            if (connections.empty())
            {
                cout << "None";
            }
            else
            {
                // Display every connected node ID.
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

void MapGenerator::PrintAdjacencyMatrix(){
    cout << "\n========== ADJACENCY MATRIX =========="<<endl;

    int totalNodes = nextNodeId - 1;
    vector <vector<int>> matrix(totalNodes+1, vector<int>(totalNodes +1, 0));
    
    for(int i = 0; i < map.size(); i++){
        for(int j = 0; j < map[i].size(); j++){
            Node& currentNode = map[i][j];
            const vector<int>& connections = currentNode.getConnections();
            for(int k = 0; k < connections.size(); k++){
                matrix[currentNode.getId()][connections[k]] = 1;
            }
            }
        }

    for(int i = 1; i < matrix.size(); i++){
        for(int j = 1; j < matrix[i].size(); j++){
            cout<< matrix[i][j]<<" ";
        }
        cout<<endl;
    }
}

const std::vector<std::vector<Node>>& MapGenerator::getMap() const
{
    return map;
}