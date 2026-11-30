#include "Node.h"

Node::Node(int id, int row, int col, NodeType type)
{
    this->id = id;
    this->row = row;
    this->col = col;
    this->type = type;
}

int Node::getId() const
{
    return id;
}

int Node::getRow() const
{
    return row;
}

int Node::getCol() const
{
    return col;
}

NodeType Node::getType() const
{
    return type;
}

const std::vector<int>& Node::getConnections() const
{
    return connections;
}

void Node::addConnection(int connectionId)
{
    for (int i = 0; i < connections.size(); i++)
    {
        if (connections[i] == connectionId)
        {
            return;
        }
    }

    connections.push_back(connectionId);
}

void Node::setNodeType(NodeType type)
{
	this->type = type;
}