#include <iostream>
#include <string>
#include "PathFinderDFS.h"

namespace DFS
{

PathFinderDFS::PathFinderDFS
(const std::vector<std::vector<Node>>& map):
map(map){};

const Node* PathFinderDFS:: getNodeById(int id)const{
    for(int i = 0; i < map.size(); i++){
        for(int j = 0; j < map[i].size(); j++){
            if(map[i][j].getId() == id){
                return &map[i][j];
            }
        }
    }

    return nullptr;
}

void PathFinderDFS::dfsHelper(const Node* currentNode,
               std::vector<int>& currentPath,
               int treasures, int mysteries, int enemies,
               PathResult& best,
               bool (*isBetter)(int candTreasures, int candMysteries, int candEnemies,
                                int bestTreasures, int bestMysteries, int bestEnemies)){
                if(currentNode == nullptr){
                    return;
                }

                currentPath.push_back(currentNode->getId());

                if(currentNode->getType() == ENEMY){
                    enemies++;
                }
                else if(currentNode->getType() == MYSTERY){
                    mysteries++;
                }
                else if(currentNode->getType() == TREASURE){
                    treasures++;
                }

               const std::vector<int>& connections = 
               currentNode->getConnections();
               if(connections.empty()){
                    if (currentNode->getRow() == static_cast<int>(map.size()) - 1) {
                        PathResult candidate;
                        candidate.path = currentPath;
                        candidate.treasures = treasures;
                        candidate.mysteries = mysteries;
                        candidate.enemies = enemies;

                        if(best.treasures == -1 || 
                           isBetter(treasures, mysteries, enemies,
                                    best.treasures, best.mysteries, best.enemies)){
                            best = candidate;
                        }
                    }
               }
               else{
                    for(int i = 0; i < connections.size(); i++){
                        const Node* nextNode = getNodeById(connections[i]);
                        dfsHelper(nextNode, currentPath, treasures, mysteries, enemies, best, isBetter);
                    }
               }

               currentPath.pop_back();
               }

PathResult PathFinderDFS::traverse(bool (*isBetter)(int candTreasures, int candMysteries, int candEnemies,
                                         int bestTreasures, int bestMysteries, int bestEnemies)){
    PathResult best;
    best.treasures = -1;
    best.mysteries = -1;
    best.enemies = -1;

    if(map.empty()){
        return best;
    }

    for(int j = 0; j < map[0].size(); j++){
        std::vector<int> currentPath;
        dfsHelper(&map[0][j], currentPath, 0, 0, 0, best, isBetter);
    }

    return best;
}

// Selector functions: return true when the candidate path is better than current best.

static bool SelectMostTreasure(int candTreasures, int candMysteries, int candEnemies,
                               int bestTreasures, int bestMysteries, int bestEnemies)
{
    return candTreasures > bestTreasures;
}

static bool SelectMostMystery(int candTreasures, int candMysteries, int candEnemies,
                              int bestTreasures, int bestMysteries, int bestEnemies)
{
    return candMysteries > bestMysteries;
}

static bool SelectSafest(int candTreasures, int candMysteries, int candEnemies,
                         int bestTreasures, int bestMysteries, int bestEnemies)
{
    return candEnemies < bestEnemies;
}

static bool SelectMostDangerous(int candTreasures, int candMysteries, int candEnemies,
                                int bestTreasures, int bestMysteries, int bestEnemies)
{
    return candEnemies > bestEnemies;
}

PathResult PathFinderDFS::findMostTreasurePath(){
    return traverse(SelectMostTreasure);
}

PathResult PathFinderDFS::findMostMysteryPath(){
    return traverse(SelectMostMystery);
}

PathResult PathFinderDFS::findSafestPath(){
    return traverse(SelectSafest);
}

PathResult PathFinderDFS::findMostDangerousPath(){
    return traverse(SelectMostDangerous);
}

} // namespace DFS
