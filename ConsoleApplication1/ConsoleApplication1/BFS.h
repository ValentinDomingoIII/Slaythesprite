#pragma once
#include <vector>
#include "Node.h"
#include "NodeType.h"
using namespace std;

namespace BFS
{
struct PathResult
{
    vector<int> nodeIds;
    int treasureCount;
    int mysteryCount;
    int enemyCount;
    bool found;
};

class BFS
{
public:
    // Finds the path with the most possible treasure nodes encountered.
    static PathResult FindMostTreasurePath(const vector<vector<Node>>& map);

    // Finds the path with the most possible mystery nodes encountered.
    static PathResult FindMostMysteryPath(const vector<vector<Node>>& map);

    // Finds the safest route (least possible number of enemy nodes encountered).
    static PathResult FindSafestPath(const vector<vector<Node>>& map);

    // Finds the most dangerous route (most possible number of enemy nodes encountered).
    static PathResult FindMostDangerousPath(const vector<vector<Node>>& map);

private:
    // Runs the full BFS traversal once and applies a selector to pick the best path.
    // selector returns true when the candidate path is better than the current best.
    static PathResult RunBFS(
        const vector<vector<Node>>& map,
        bool (*selector)(const PathResult& candidate, const PathResult& currentBest));

    // Increments the appropriate counter based on the node type.
    // Only TREASURE, MYSTERY, and ENEMY affect the tracked metrics;
    // REST and MERCHANT do not change any counter.
    static void CountNodeType(NodeType type, int& treasure, int& mystery, int& enemy);
};
}
