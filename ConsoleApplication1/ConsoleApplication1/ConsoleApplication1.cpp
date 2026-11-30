// ConsoleApplication1.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <chrono>
#include "Node.h"
#include "MapGenerator.h"
#include "PathFinderDFS.h"
#include "BFS.h"

int main()
{
    MapGenerator generator(12, 8);

    generator.GenerateMap();

    const auto& map = generator.getMap();

    // Time each DFS route individually
    DFS::PathFinderDFS dfsSolver(map);

    auto dfsStart = std::chrono::high_resolution_clock::now();
    DFS::PathResult dfsTreasure = dfsSolver.findMostTreasurePath();
    auto dfsEnd = std::chrono::high_resolution_clock::now();
    double dfsTreasureMs = std::chrono::duration<double, std::milli>(dfsEnd - dfsStart).count();

    dfsStart = std::chrono::high_resolution_clock::now();
    DFS::PathResult dfsMystery = dfsSolver.findMostMysteryPath();
    dfsEnd = std::chrono::high_resolution_clock::now();
    double dfsMysteryMs = std::chrono::duration<double, std::milli>(dfsEnd - dfsStart).count();

    dfsStart = std::chrono::high_resolution_clock::now();
    DFS::PathResult dfsSafest = dfsSolver.findSafestPath();
    dfsEnd = std::chrono::high_resolution_clock::now();
    double dfsSafestMs = std::chrono::duration<double, std::milli>(dfsEnd - dfsStart).count();

    dfsStart = std::chrono::high_resolution_clock::now();
    DFS::PathResult dfsDangerous = dfsSolver.findMostDangerousPath();
    dfsEnd = std::chrono::high_resolution_clock::now();
    double dfsDangerousMs = std::chrono::duration<double, std::milli>(dfsEnd - dfsStart).count();

    // Time each BFS route individually
    auto bfsStart = std::chrono::high_resolution_clock::now();
    BFS::PathResult bfsTreasure = BFS::BFS::FindMostTreasurePath(map);
    auto bfsEnd = std::chrono::high_resolution_clock::now();
    double bfsTreasureMs = std::chrono::duration<double, std::milli>(bfsEnd - bfsStart).count();

    bfsStart = std::chrono::high_resolution_clock::now();
    BFS::PathResult bfsMystery = BFS::BFS::FindMostMysteryPath(map);
    bfsEnd = std::chrono::high_resolution_clock::now();
    double bfsMysteryMs = std::chrono::duration<double, std::milli>(bfsEnd - bfsStart).count();

    bfsStart = std::chrono::high_resolution_clock::now();
    BFS::PathResult bfsSafest = BFS::BFS::FindSafestPath(map);
    bfsEnd = std::chrono::high_resolution_clock::now();
    double bfsSafestMs = std::chrono::duration<double, std::milli>(bfsEnd - bfsStart).count();

    bfsStart = std::chrono::high_resolution_clock::now();
    BFS::PathResult bfsDangerous = BFS::BFS::FindMostDangerousPath(map);
    bfsEnd = std::chrono::high_resolution_clock::now();
    double bfsDangerousMs = std::chrono::duration<double, std::milli>(bfsEnd - bfsStart).count();

    auto printDFSResult = [](const char* title, const DFS::PathResult& result, double ms) {
        std::cout << title << "\n  Path: ";
        if (result.path.empty()) {
            std::cout << "None";
        } else {
            for (int i = 0; i < (int)result.path.size(); i++) {
                std::cout << result.path[i];
                if (i + 1 < (int)result.path.size()) {
                    std::cout << " -> ";
                }
            }
        }
        std::cout << "\n  Stats: "
                  << result.treasures << " Treasures, "
                  << result.mysteries << " Mysteries, "
                  << result.enemies << " Enemies\n"
                  << "  Runtime: " << ms << " ms\n\n";
    };

    auto printBFSResult = [](const char* title, const BFS::PathResult& result, double ms) {
        std::cout << title << "\n  Path: ";
        if (result.nodeIds.empty()) {
            std::cout << "None";
        } else {
            for (int i = 0; i < (int)result.nodeIds.size(); i++) {
                std::cout << result.nodeIds[i];
                if (i + 1 < (int)result.nodeIds.size()) {
                    std::cout << " -> ";
                }
            }
        }
        std::cout << "\n  Stats: "
                  << result.treasureCount << " Treasures, "
                  << result.mysteryCount << " Mysteries, "
                  << result.enemyCount << " Enemies\n"
                  << "  Runtime: " << ms << " ms\n\n";
    };

    printDFSResult("Most Treasure Route (DFS):", dfsTreasure, dfsTreasureMs);
    printDFSResult("Most Mystery Route (DFS):", dfsMystery, dfsMysteryMs);
    printDFSResult("Safest Route - Least Enemies (DFS):", dfsSafest, dfsSafestMs);
    printDFSResult("Most Dangerous Route - Most Enemies (DFS):", dfsDangerous, dfsDangerousMs);

    printBFSResult("Most Treasure Route (BFS):", bfsTreasure, bfsTreasureMs);
    printBFSResult("Most Mystery Route (BFS):", bfsMystery, bfsMysteryMs);
    printBFSResult("Safest Route - Least Enemies (BFS):", bfsSafest, bfsSafestMs);
    printBFSResult("Most Dangerous Route - Most Enemies (BFS):", bfsDangerous, bfsDangerousMs);

    return 0;
}

// Run program: Ctrl + F5 or Debug > Start Without Debugging menu
// Debug program: F5 or Debug > Start Debugging menu

// Tips for Getting Started: 
//   1. Use the Solution Explorer window to add/manage files
//   2. Use the Team Explorer window to connect to source control
//   3. Use the Output window to see build output and other messages
//   4. Use the Error List window to view errors
//   5. Go to Project > Add New Item to create new code files, or Project > Add Existing Item to add existing code files to the project
//   6. In the future, to open this project again, go to File > Open > Project and select the .sln file
