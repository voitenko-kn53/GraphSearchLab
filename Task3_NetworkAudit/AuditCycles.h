#pragma once

#include "AuditGraph.h"

#include <vector>
#include <algorithm>

// Зберігаю результат перевірки графа на цикли.
struct CycleResult
{
    bool hasCycle = false;
    std::vector<int> cycle;
};

// Виконую DFS і намагаюся знайти цикл.
inline bool findCycleDFS(const AuditGraph& graph, int vertex, int parentVertex,
    std::vector<int>& state, std::vector<int>& parent, std::vector<int>& cycle)
{
    // Позначаю вершину як активну в поточному обході.
    state[vertex] = 1;

    for (const auto& edge : graph.getNeighbors(vertex))
    {
        int neighbor = edge.first;

        // Пропускаю ребро, яким прийшов до поточної вершини.
        if (neighbor == parentVertex)
        {
            continue;
        }

        if (state[neighbor] == 0)
        {
            // Запам'ятовую батьківську вершину.
            parent[neighbor] = vertex;

            if (findCycleDFS(graph, neighbor, vertex, state, parent, cycle))
            {
                return true;
            }
        }
        else if (state[neighbor] == 1)
        {
            // Відновлюю цикл за масивом батьків.
            cycle.push_back(neighbor);

            int current = vertex;

            while (current != neighbor)
            {
                cycle.push_back(current);
                current = parent[current];
            }

            cycle.push_back(neighbor);

            // Розвертаю послідовність у напрямку обходу.
            std::reverse(cycle.begin(), cycle.end());

            return true;
        }
    }

    // Позначаю вершину як повністю оброблену.
    state[vertex] = 2;

    return false;
}

// Перевіряю весь граф на наявність циклу.
inline CycleResult detectCycle(const AuditGraph& graph)
{
    int vertices = graph.getVertexCount();

    std::vector<int> state(vertices, 0);
    std::vector<int> parent(vertices, -1);

    CycleResult result;

    // Перевіряю всі компоненти зв'язності.
    for (int start = 0; start < vertices; start++)
    {
        if (state[start] != 0)
        {
            continue;
        }

        if (findCycleDFS(graph, start, -1, state, parent, result.cycle))
        {
            result.hasCycle = true;
            return result;
        }
    }

    return result;
}