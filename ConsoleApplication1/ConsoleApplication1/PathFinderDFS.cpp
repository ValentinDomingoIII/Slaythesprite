#include <iostream>
#include <string>
#include "PathFinderDFS.h"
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
               int treasures, int mysteries, int enemies){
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

                        if(mostTreasurePath.treasures == -1 || 
                        treasures > mostTreasurePath.treasures){
                            mostTreasurePath = {currentPath, treasures, mysteries, enemies};
                        }
                        if(mostMysteryPath.mysteries == -1 || 
                            mysteries > mostMysteryPath.mysteries){
                            mostMysteryPath = {currentPath, treasures, mysteries, enemies};
                        }
                        if (mostDangerousPath.enemies == -1 ||
                        enemies > mostDangerousPath.enemies){
                            mostDangerousPath = {currentPath, treasures, mysteries, enemies};
                        }
                        if(safestPath.enemies == -1 ||
                        enemies < safestPath.enemies){
                            safestPath = {currentPath, treasures, mysteries, enemies};
                        }
                    }
               }
               else{
                    for(int i = 0; i < connections.size(); i++){
                        const Node* nextNode = getNodeById(connections[i]);
                        dfsHelper(nextNode, currentPath, treasures, mysteries, enemies);
                    }
               }

               currentPath.pop_back();
               }


void PathFinderDFS:: solve(){
    if(map.empty()){
        return;
    }
    for(int j = 0; j < map[0].size(); j++){
        std::vector<int> currentPath;
        dfsHelper(&map[0][j], currentPath, 0, 0, 0);
    }
}

void PathFinderDFS::printResults() const {
    auto printSinglePath = [](const std::string& title, const PathResult& result) {
        std::cout << title << "\n  Path: ";
        if (result.path.empty()) {
            std::cout << "None";
        } else {
            for (int i = 0; i < result.path.size(); i++) {
                std::cout << result.path[i];
                if (i + 1 < result.path.size()) {
                    std::cout << " -> ";
                }
            }
        }
        std::cout << "\n  Stats: "
                  << result.treasures << " Treasures, "
                  << result.mysteries << " Mysteries, "
                  << result.enemies << " Enemies\n\n";
    };

    printSinglePath("Most Treasure Route:", mostTreasurePath);
    printSinglePath("Most Mystery Route:", mostMysteryPath);
    printSinglePath("Safest Route (Least Enemies):", safestPath);
    printSinglePath("Most Dangerous Route (Most Enemies):", mostDangerousPath);
}