#pragma once

#include "AuditGraph.h"

#include <vector>
#include <limits>
#include <stdexcept>

// Зберігаю результат незалежного пошуку оптимального маршруту.
struct AuditOracleResult
{
    bool reachable = false;
    long long totalCost = 0;
    std::vector<int> path;
};

// Перебираю всі прості шляхи між двома вершинами.
inline void bruteForceAuditDFS(const AuditGraph& graph, int vertex,
    int target, long long currentCost, std::vector<bool>& visited, 
    std::vector<int>& currentPath, AuditOracleResult& result)
{
    // Перевіряю, чи досягнуто кінцевої вершини.
    if (vertex == target)
    {
        // Оновлюю найкращий маршрут, якщо знайшов дешевший.
        if (!result.reachable || currentCost < result.totalCost)
        {
            result.reachable = true;
            result.totalCost = currentCost;
            result.path = currentPath;
        }

        return;
    }

    // Перевіряю всіх сусідів поточної вершини.
    for (const auto& edge : graph.getNeighbors(vertex))
    {
        int neighbor = edge.first;
        int weight = edge.second;

        // Пропускаю вже відвідані вершини.
        if (visited[neighbor])
        {
            continue;
        }

        // Перевіряю можливість переповнення вартості.
        if (currentCost > std::numeric_limits<long long>::max() - weight)
        {
            continue;
        }

        long long newCost = currentCost + weight;

        // Пропускаю маршрути, які вже не можуть покращити результат.
        if (result.reachable && newCost >= result.totalCost)
        {
            continue;
        }

        // Додаю сусіда до поточного маршруту.
        visited[neighbor] = true;
        currentPath.push_back(neighbor);

        // Продовжую пошук із наступної вершини.
        bruteForceAuditDFS(graph, neighbor, target, newCost, visited, currentPath, result);

        // Повертаюся до попереднього стану для перевірки інших шляхів.
        currentPath.pop_back();
        visited[neighbor] = false;
    }
}

// Знаходжу мінімальну вартість маршруту повним перебором.
inline AuditOracleResult findShortestPathBruteForce(const AuditGraph& graph, int start, int target)
{
    int vertices = graph.getVertexCount();

    // Перевіряю коректність номерів вершин.
    if (start < 0 || start >= vertices || target < 0 || target >= vertices)
    {
        throw std::out_of_range("Invalid start or target vertex");
    }

    AuditOracleResult result;

    // Створюю масив відвіданих вершин і початковий маршрут.
    std::vector<bool> visited(vertices, false);
    std::vector<int> currentPath;

    visited[start] = true;
    currentPath.push_back(start);

    // Запускаю незалежний перебір усіх простих маршрутів.
    bruteForceAuditDFS(graph, start, target, 0, visited, currentPath, result);

    return result;
}