#pragma once
#include <vector>
#include "Node.h"

struct PathResult
{
    std::vector<int> path;
    int treasures = -1;
    int mysteries = -1;
    int enemies = -1;
};


class PathFinderDFS{
private:
const std::vector<std::vector<Node>>& map;
const Node* getNodeById(int id) const;

PathResult mostTreasurePath, mostMysteryPath;
PathResult safestPath, mostDangerousPath;

void dfsHelper(const Node* currentNode,
               std::vector<int>& currentPath,
               int treasures, int mysteries, int enemies);

public:
PathFinderDFS(const std::vector<std::vector<Node>>& map);
void solve();
void printResults() const;
};