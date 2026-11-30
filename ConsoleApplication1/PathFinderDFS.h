#pragma once
#include <vector>
#include "Node.h"

namespace DFS
{

struct PathResult
{
    std::vector<int> path;
    int treasures = -1;
    int mysteries = -1;
    int enemies = -1;
};


class PathFinderDFS
{
private:
    const std::vector<std::vector<Node>>& map;
    const Node* getNodeById(int id) const;

    void dfsHelper(const Node* currentNode,
                   std::vector<int>& currentPath,
                   int treasures, int mysteries, int enemies,
                   PathResult& best,
                   bool (*isBetter)(int candTreasures, int candMysteries, int candEnemies,
                                    int bestTreasures, int bestMysteries, int bestEnemies));

    // Internal DFS traversal; selector returns true when the candidate path is better than current best.
    PathResult traverse(bool (*isBetter)(int candTreasures, int candMysteries, int candEnemies,
                                         int bestTreasures, int bestMysteries, int bestEnemies));

public:
    PathFinderDFS(const std::vector<std::vector<Node>>& map);

    PathResult findMostTreasurePath();
    PathResult findMostMysteryPath();
    PathResult findSafestPath();
    PathResult findMostDangerousPath();
};

} // namespace DFS