#pragma once

#include <vector>
#include <utility>
#include <stdexcept>
#include <algorithm>

// Клас для представлення зваженого неорієнтованого графа.
class WeightedGraph
{
private:
    // Список суміжності: вершина та вага ребра.
    std::vector<std::vector<std::pair<int, int>>> adjacencyList;

    int vertexCount;

public:
    // Конструктор графа із заданою кількістю вершин.
    explicit WeightedGraph(int vertices) : vertexCount(vertices)
    {
        if (vertices < 0)
        {
            throw std::invalid_argument("Number of vertices cannot be negative");
        }

        adjacencyList.resize(vertices);
    }

    // Повертає кількість вершин графа.
    int getVertexCount() const
    {
        return vertexCount;
    }

    // Додає ребро між двома вершинами із заданою вагою.
    void addEdge(int from, int to, int weight)
    {
        if (from < 0  || from >= vertexCount || to < 0 || to >= vertexCount)
        {
            throw std::out_of_range("Vertex index is out of range");
        }

        if (weight < 0)
        {
            throw std::invalid_argument("Edge weight cannot be negative");
        }

        if (from == to)
        {
            throw std::invalid_argument("Self-loops are not allowed");
        }

        // Перевіряємо, чи таке ребро вже існує.
        for (const auto& edge : adjacencyList[from])
        {
            if (edge.first == to)
            {
                throw std::invalid_argument("Edge already exists");
            }
        }

        // Граф неорієнтований, тому додаємо обидва напрямки.
        adjacencyList[from].push_back({ to, weight });
        adjacencyList[to].push_back({ from, weight });
    }

    // Повертає сусідів вершини разом із вагами ребер.
    const std::vector<std::pair<int, int>>&
        getNeighbors(int vertex) const
    {
        if (vertex < 0 || vertex >= vertexCount)
        {
            throw std::out_of_range("Vertex index is out of range");
        }

        return adjacencyList[vertex];
    }

    // Перевіряє наявність ребра між двома вершинами.
    bool hasEdge(int from, int to) const
    {
        if (from < 0 || from >= vertexCount || to < 0 || to >= vertexCount)
        {
            return false;
        }

        for (const auto& edge : adjacencyList[from])
        {
            if (edge.first == to)
            {
                return true;
            }
        }

        return false;
    }
};