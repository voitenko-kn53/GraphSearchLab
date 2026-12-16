#pragma once

#include <vector>
#include <stdexcept>

class Graph 
{
private:
    int vertexCount;
    std::vector<std::vector<int>> adjacencyList;

public:
    Graph(int vertices) 
    {
        if (vertices < 0) 
        {
            throw std::invalid_argument("Invalid vertex count");
        }

        vertexCount = vertices;
        adjacencyList.resize(vertices);
    }

    void addEdge(int u, int v) 
    {
        if (u < 0 || v < 0 || u >= vertexCount || v >= vertexCount) 
        {
            throw std::out_of_range("Invalid vertex");
        }

        adjacencyList[u].push_back(v);
        adjacencyList[v].push_back(u);
    }

    const std::vector<int>& getNeighbors(int v) const 
    {
        if (v < 0 || v >= vertexCount) 
        {
            throw std::out_of_range("Invalid vertex");
        }

        return adjacencyList[v];
    }

    int getVertexCount() const 
    {
        return vertexCount;
    }
};
