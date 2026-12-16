#pragma once

#include "AuditGraph.h"

#include <vector>
#include <queue>
#include <limits>
#include <algorithm>
#include <functional>
#include <utility>
#include <stdexcept>

// Зберігаю результат пошуку найдешевшого маршруту.
struct AuditPathResult
{
    bool reachable = false;
    long long totalCost = 0;
    std::vector<int> path;
};

// Знаходжу маршрут мінімальної вартості алгоритмом Дейкстри.
inline AuditPathResult findShortestPathDijkstra(const AuditGraph& graph, int start, int target)
{
    int vertices = graph.getVertexCount();

    // Перевіряю коректність початкової та кінцевої вершин.
    if (start < 0 || start >= vertices || target < 0 || target >= vertices)
    {
        throw std::out_of_range("Invalid start or target vertex");
    }

    const long long INF = std::numeric_limits<long long>::max();

    // Зберігаю мінімальні відомі відстані та попередників.
    std::vector<long long> distance(vertices, INF);
    std::vector<int> parent(vertices, -1);

    // Створюю пріоритетну чергу з мінімальною відстанню на вершині.
    using QueueItem = std::pair<long long, int>;

    std::priority_queue<QueueItem, std::vector<QueueItem>, std::greater<QueueItem>> pq;

    distance[start] = 0;
    pq.push({ 0, start });

    // Обробляю вершини в порядку зростання відстані.
    while (!pq.empty())
    {
        long long currentDistance = pq.top().first;
        int vertex = pq.top().second;
        pq.pop();

        // Пропускаю застарілі записи в черзі.
        if (currentDistance != distance[vertex])
        {
            continue;
        }

        // Завершую пошук після досягнення цільової вершини.
        if (vertex == target)
        {
            break;
        }

        // Перевіряю можливість покращення відстаней до сусідів.
        for (const auto& edge : graph.getNeighbors(vertex))
        {
            int neighbor = edge.first;
            int weight = edge.second;

            // Захищаю обчислення від переповнення.
            if (currentDistance > INF - weight)
            {
                continue;
            }

            long long newDistance = currentDistance + weight;

            if (newDistance < distance[neighbor])
            {
                distance[neighbor] = newDistance;
                parent[neighbor] = vertex;

                pq.push({ newDistance, neighbor });
            }
        }
    }

    AuditPathResult result;

    // Перевіряю, чи існує маршрут до цільової вершини.
    if (distance[target] == INF)
    {
        return result;
    }

    result.reachable = true;
    result.totalCost = distance[target];

    // Відновлюю маршрут за масивом попередників.
    for (int vertex = target; vertex != -1; vertex = parent[vertex])
    {
        result.path.push_back(vertex);
    }

    // Розвертаю маршрут від початкової вершини до кінцевої.
    std::reverse(result.path.begin(), result.path.end());

    return result;
}