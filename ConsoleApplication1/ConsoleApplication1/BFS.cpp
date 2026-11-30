#include "BFS.h"
#include <queue>

namespace BFS
{

// BFSState
// Holds the state of a single BFS exploration branch:
// - nodeId: the current node's ID
// - row: which row the node is on
// - path: the ordered list of node IDs from start to this node
// - treasureCount/mysteryCount/enemyCount: running counts of each node type on the path
struct BFSState
{
    int nodeId;
    int row;
    vector<int> path;
    int treasureCount;
    int mysteryCount;
    int enemyCount;
};

// CountNodeType
// Increments the appropriate counter based on the node type.
// REST and MERCHANT nodes do not affect any counter.
void BFS::CountNodeType(NodeType type, int& treasure, int& mystery, int& enemy)
{
    if (type == NodeType::TREASURE)
        treasure++;
    else if (type == NodeType::MYSTERY)
        mystery++;
    else if (type == NodeType::ENEMY)
        enemy++;
}

// Selector functions: return true when the candidate path is better than currentBest.

// Most treasure: prefer the path with a higher treasure count.
static bool SelectMostTreasure(const PathResult& cand, const PathResult& cur)
{
    return cand.treasureCount > cur.treasureCount;
}

// Most mystery: prefer the path with a higher mystery count.
static bool SelectMostMystery(const PathResult& cand, const PathResult& cur)
{
    return cand.mysteryCount > cur.mysteryCount;
}

// Safest route: prefer the path with fewer enemy nodes.
static bool SelectSafest(const PathResult& cand, const PathResult& cur)
{
    return cand.enemyCount < cur.enemyCount;
}

// Most dangerous route: prefer the path with more enemy nodes.
static bool SelectMostDangerous(const PathResult& cand, const PathResult& cur)
{
    return cand.enemyCount > cur.enemyCount;
}

// RunBFS
// Performs a complete breadth-first search over the map graph.
// Every route from the first row to the last row is enumerated level by level.
// When a complete path reaches the last row, the selector function decides
// whether it is better than the current best path found so far.
PathResult BFS::RunBFS(
    const vector<vector<Node>>& map,
    bool (*selector)(const PathResult& candidate, const PathResult& currentBest))
{
    PathResult best;
    best.found = false;

    // Guard: empty map or no starting nodes means no path is possible.
    if (map.empty() || map[0].empty())
        return best;

    int lastRow = (int)map.size() - 1;
    queue<BFSState> q;

    // STEP 1: Enqueue every starting node in the first row as an initial BFS state.
    // Each starting node begins its own exploration branch.
    for (int i = 0; i < (int)map[0].size(); i++)
    {
        int t = 0, m = 0, e = 0;
        CountNodeType(map[0][i].getType(), t, m, e);

        BFSState state;
        state.nodeId = map[0][i].getId();
        state.row = 0;
        state.path.push_back(state.nodeId);
        state.treasureCount = t;
        state.mysteryCount = m;
        state.enemyCount = e;
        q.push(state);
    }

    // STEP 2: Process the queue level by level until it is empty.
    while (!q.empty())
    {
        BFSState curr = q.front();
        q.pop();

        // If we reached the last row, this is a complete path from start to end.
        // Evaluate it against the current best using the selector function.
        if (curr.row == lastRow)
        {
            PathResult result;
            result.nodeIds = curr.path;
            result.treasureCount = curr.treasureCount;
            result.mysteryCount = curr.mysteryCount;
            result.enemyCount = curr.enemyCount;
            result.found = true;

            if (!best.found || selector(result, best))
                best = result;
            continue;
        }

        // Locate the current node object in its row so we can read its connections.
        const Node* currNode = NULL;
        for (int i = 0; i < (int)map[curr.row].size(); i++)
        {
            if (map[curr.row][i].getId() == curr.nodeId)
            {
                currNode = &map[curr.row][i];
                break;
            }
        }
        if (currNode == NULL)
            continue;

        // STEP 3: Expand to every connected node in the next row.
        // Each connection creates a new BFS state that continues the path.
        const vector<int>& connections = currNode->getConnections();
        for (int i = 0; i < (int)connections.size(); i++)
        {
            int nextId = connections[i];

            BFSState next;
            next.nodeId = nextId;
            next.row = curr.row + 1;
            next.path = curr.path;
            next.path.push_back(nextId);
            next.treasureCount = curr.treasureCount;
            next.mysteryCount = curr.mysteryCount;
            next.enemyCount = curr.enemyCount;

            // Look up the connected node in the next row to update type counters.
            for (int j = 0; j < (int)map[next.row].size(); j++)
            {
                if (map[next.row][j].getId() == nextId)
                {
                    CountNodeType(map[next.row][j].getType(),
                        next.treasureCount, next.mysteryCount, next.enemyCount);
                    break;
                }
            }

            q.push(next);
        }
    }

    return best;
}

// FindMostTreasurePath: runs BFS and keeps the path with the most treasure nodes.
PathResult BFS::FindMostTreasurePath(const vector<vector<Node>>& map)
{
    return RunBFS(map, SelectMostTreasure);
}

// FindMostMysteryPath: runs BFS and keeps the path with the most mystery nodes.
PathResult BFS::FindMostMysteryPath(const vector<vector<Node>>& map)
{
    return RunBFS(map, SelectMostMystery);
}

// FindSafestPath: runs BFS and keeps the path with the fewest enemy nodes.
PathResult BFS::FindSafestPath(const vector<vector<Node>>& map)
{
    return RunBFS(map, SelectSafest);
}

// FindMostDangerousPath: runs BFS and keeps the path with the most enemy nodes.
PathResult BFS::FindMostDangerousPath(const vector<vector<Node>>& map)
{
    return RunBFS(map, SelectMostDangerous);
}

} // namespace BFS
