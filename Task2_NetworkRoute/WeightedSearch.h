#pragma once

#include "WeightedGraph.h"

#include <vector>
#include <queue>
#include <limits>
#include <algorithm>
#include <functional>
#include <utility>
#include <cstddef>
// Результат пошуку найкоротшого маршруту.
struct PathResult
{
    std::vector<int> path;
    long long totalCost = -1;
    bool reachable = false;

    // Зберігаю оцінку пам'яті службових структур у байтах.
    size_t memoryBytes = 0;

    // Зберігаю максимальну кількість записів у черзі.
    size_t maxQueueSize = 0;
};

// Алгоритм Дейкстри з використанням черги з пріоритетами.
inline PathResult Dijkstra(
    const WeightedGraph& graph,
    int start,
    int target)
{
    int n = graph.getVertexCount();

    // Перевіряю коректність початкової та кінцевої вершин.
    if (start < 0 || start >= n || target < 0 || target >= n)
    {
        return {};
    }

    const long long INF = std::numeric_limits<long long>::max();

    // Зберігаю мінімальну відому вартість до кожної вершини.
    std::vector<long long> distance(n, INF);

    // Зберігаю попередників для відновлення маршруту.
    std::vector<int> parent(n, -1);

    // Черга з пріоритетами: (вартість, вершина).
    using QueueItem = std::pair<long long, int>;

    std::priority_queue<
        QueueItem,
        std::vector<QueueItem>,
        std::greater<QueueItem>
    > pq;

    distance[start] = 0;
    pq.push({ 0, start });

    // Зберігаю максимальну кількість записів у черзі.
    size_t maxQueueSize = pq.size();

    while (!pq.empty())
    {
        auto [currentDistance, current] = pq.top();
        pq.pop();

        // Пропускаю застарілі записи в черзі.
        if (currentDistance != distance[current])
        {
            continue;
        }

        // Якщо досягнули цілі, пошук можна завершити.
        if (current == target)
        {
            break;
        }

        // Перевіряю всі сусідні вершини.
        for (const auto& edge : graph.getNeighbors(current))
        {
            int neighbor = edge.first;
            int weight = edge.second;

            // Захищаюся від переповнення під час додавання.
            if (currentDistance > INF - weight)
            {
                continue;
            }

            long long newDistance = currentDistance + weight;

            // Оновлюю маршрут, якщо знайшли дешевший.
            if (newDistance < distance[neighbor])
            {
                distance[neighbor] = newDistance;
                parent[neighbor] = current;

                pq.push({ newDistance, neighbor });

                // Оновлюю максимальний розмір черги.
                maxQueueSize = std::max(maxQueueSize, pq.size());
            }
        }
    }

    // Якщо ціль недосяжна, повертаю порожній результат.
    if (distance[target] == INF)
    {
        return {};
    }

    PathResult result;
    result.totalCost = distance[target];
    result.reachable = true;

    // Відновлюю шлях від цілі до початкової вершини.
    for (int v = target; v != -1; v = parent[v])
    {
        result.path.push_back(v);
    }

    // Перевертаю шлях у правильному напрямку.
    std::reverse(result.path.begin(), result.path.end());

    // Зберігаю максимальну кількість записів у черзі.
    result.maxQueueSize = maxQueueSize;

    // Оцінюю пам'ять масивів відстаней і попередників.
    size_t arraysMemory = distance.size() * sizeof(long long) + parent.size() * sizeof(int);

    // Оцінюю пам'ять записів у черзі з пріоритетами.
    size_t queueMemory =
        maxQueueSize * sizeof(QueueItem);

    // Обчислюю загальну оцінку службової пам'яті.
    result.memoryBytes = arraysMemory + queueMemory;

    return result;
}


// Знаходжу найкоротший маршрут алгоритмом Беллмана — Форда.
inline PathResult BellmanFord(
    const WeightedGraph& graph,
    int start,
    int target)
{
    int n = graph.getVertexCount();

    // Перевіряю коректність початкової та кінцевої вершин.
    if (start < 0  || start >= n || target < 0 || target >= n)
    {
        return {};
    }

    const long long INF = std::numeric_limits<long long>::max();

    // Зберігаю мінімальні вартості та попередників вершин.
    std::vector<long long> distance(n, INF);
    std::vector<int> parent(n, -1);

    distance[start] = 0;

    // Виконую не більше n - 1 проходів по всіх ребрах.
    for (int iteration = 0; iteration < n - 1; iteration++)
    {
        bool updated = false;

        // Перебираю всі вершини графа.
        for (int vertex = 0; vertex < n; vertex++)
        {
            // Пропускаю вершини, до яких маршрут ще не знайдено.
            if (distance[vertex] == INF)
            {
                continue;
            }

            // Перевіряю можливість покращити відстані до сусідів.
            for (const auto& edge : graph.getNeighbors(vertex))
            {
                int neighbor = edge.first;
                int weight = edge.second;

                // Запобігаю переповненню під час додавання ваги.
                if (distance[vertex] > INF - weight)
                {
                    continue;
                }

                long long newDistance =
                    distance[vertex] + weight;

                if (newDistance < distance[neighbor])
                {
                    distance[neighbor] = newDistance;
                    parent[neighbor] = vertex;
                    updated = true;
                }
            }
        }

        // Завершую пошук, якщо відстані більше не змінюються.
        if (!updated)
        {
            break;
        }
    }

    // Перевіряю, чи вдалося досягти цільової вершини.
    if (distance[target] == INF)
    {
        return {};
    }

    PathResult result;
    result.reachable = true;
    result.totalCost = distance[target];

    // Відновлюю маршрут за масивом попередників.
    for (int vertex = target;
        vertex != -1;
        vertex = parent[vertex])
    {
        result.path.push_back(vertex);
    }

    // Перевертаю маршрут у напрямку від початку до цілі.
    std::reverse(result.path.begin(), result.path.end());

    // Оцінюю пам'ять масиву найкоротших відстаней.
    size_t distanceMemory = distance.size() * sizeof(long long);

    // Оцінюю пам'ять масиву попередників.
    size_t parentMemory =  parent.size() * sizeof(int);

    // Обчислюю загальну оцінку службової пам'яті.
    result.memoryBytes = distanceMemory + parentMemory;

    // У Беллмана — Форда черга з пріоритетами відсутня.
    result.maxQueueSize = 0;

    return result;
}