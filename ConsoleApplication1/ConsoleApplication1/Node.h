#pragma once

#include <vector>
#include "NodeType.h"

class Node
{
private:
    int id;
    int row;
    int col;
    NodeType type;
    std::vector<int> connections;

public:
    Node(int id, int row, int col, NodeType type);

    int getId() const;
    int getRow() const;
    int getCol() const;
    NodeType getType() const;

    const std::vector<int>& getConnections() const;

    void addConnection(int connectionId);
    void setNodeType(NodeType type);
};