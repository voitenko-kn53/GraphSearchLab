#pragma once

#include <vector>
#include <utility>
#include <stdexcept>
#include <cstddef>

// Створюю модель неорієнтованої зваженої мережі.
class AuditGraph
{
private:
    // Зберігаю список суміжності для кожної вершини.
    std::vector<std::vector<std::pair<int, int>>> adjacencyList_;

    // Перевіряю, чи існує вершина з указаним номером.
    void validateVertex(int vertex) const
    {
        if (vertex < 0 || vertex >= getVertexCount())
        {
            throw std::out_of_range("Invalid vertex");
        }
    }

public:
    // Створюю граф із заданою кількістю вершин.
    explicit AuditGraph(int vertices)
    {
        if (vertices < 0)
        {
            throw std::invalid_argument("Negative vertex count");
        }

        adjacencyList_.resize(vertices);
    }

    // Повертаю кількість вершин графа.
    int getVertexCount() const
    {
        return static_cast<int>(adjacencyList_.size());
    }

    // Перевіряю наявність ребра між двома вершинами.
    bool hasEdge(int from, int to) const
    {
        validateVertex(from);
        validateVertex(to);

        for (const auto& edge : adjacencyList_[from])
        {
            if (edge.first == to)
            {
                return true;
            }
        }

        return false;
    }

    // Додаю неорієнтоване ребро із заданою вагою.
    void addEdge(int from, int to, int weight)
    {
        validateVertex(from);
        validateVertex(to);

        // Забороняю від'ємні ваги.
        if (weight < 0)
        {
            throw std::invalid_argument("Negative edge weight");
        }

        // Забороняю петлі.
        if (from == to)
        {
            throw std::invalid_argument("Self-loops are not allowed");
        }

        // Забороняю повторне додавання того самого ребра.
        if (hasEdge(from, to))
        {
            throw std::invalid_argument("Duplicate edge");
        }

        // Додаю зв'язок в обох напрямках.
        adjacencyList_[from].push_back({ to, weight });
        adjacencyList_[to].push_back({ from, weight });
    }

    // Повертаю сусідів заданої вершини.
    const std::vector<std::pair<int, int>>& getNeighbors(int vertex) const
    {
        validateVertex(vertex);
        return adjacencyList_[vertex];
    }

    // Повертаю кількість ребер неорієнтованого графа.
    long long getEdgeCount() const
    {
        long long total = 0;

        for (const auto& neighbors : adjacencyList_)
        {
            total += static_cast<long long>(neighbors.size());
        }

        // Враховую, що кожне ребро зберігається двічі.
        return total / 2;
    }

    // Перевіряю, чи вершина не має жодного з'єднання.
    bool isIsolated(int vertex) const
    {
        validateVertex(vertex);
        return adjacencyList_[vertex].empty();
    }
};