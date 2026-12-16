#pragma once

#include "WeightedGraph.h"

#include <vector>
#include <limits>
#include <stdexcept>

// Перевіряю оптимальність маршруту повним перебором простих шляхів.
inline long long bruteForceShortestPath(
    const WeightedGraph& graph,
    int start,
    int target)
{
    int n = graph.getVertexCount();

    // Перевіряю коректність номерів вершин.
    if (start < 0 || start >= n || target < 0 || target >= n)
    {
        throw std::invalid_argument("Invalid vertex");
    }

    const long long INF = std::numeric_limits<long long>::max();

    std::vector<bool> visited(n, false);
    long long bestCost = INF;

    // Перебираю всі прості маршрути без повторного відвідування вершин.
    auto dfs = [&](auto&& self, int vertex, long long cost) -> void
        {
            // Зберігаю найменшу знайдену вартість.
            if (vertex == target)
            {
                if (cost < bestCost)
                {
                    bestCost = cost;
                }
                return;
            }

            visited[vertex] = true;

            for (const auto& edge : graph.getNeighbors(vertex))
            {
                int neighbor = edge.first;
                int weight = edge.second;

                // Не повертаюся до вже відвіданих вершин.
                if (visited[neighbor])
                {
                    continue;
                }

                // Відсікаю маршрути, які не можуть покращити результат.
                if (cost >= bestCost || cost > INF - weight || cost + weight >= bestCost)
                {
                    continue;
                }

                self(self, neighbor, cost + weight);
            }

            visited[vertex] = false;
        };

    dfs(dfs, start, 0);

    // Повертаю -1, якщо маршрут відсутній.
    return bestCost == INF ? -1 : bestCost;
}