#pragma once

#include "Graph.h"
#include "SearchStats.h"

#include <vector>
#include <queue>
#include <algorithm>

// BFS - пошук у ширину
inline std::vector<int> BFS(
    const Graph& graph,
    int start,
    int target,
    SearchStats* stats = nullptr)
{
    if (stats)
    {
        *stats = SearchStats{};
    }

    int n = graph.getVertexCount();

    if (start < 0  || start >= n || target < 0 || target >= n)
    {
        return {};
    }

    std::vector<bool> visited(n, false);
    std::vector<int> parent(n, -1);
    std::queue<int> q;

    visited[start] = true;
    q.push(start);

    if (stats)
    {
        stats->visitedCount = 1;
        stats->maxQueueSize = 1;
    }

    while (!q.empty())
    {
        int current = q.front();
        q.pop();

        if (current == target)
        {
            break;
        }

        for (int neighbor : graph.getNeighbors(current))
        {
            if (!visited[neighbor])
            {
                visited[neighbor] = true;
                parent[neighbor] = current;
                q.push(neighbor);

                if (stats)
                {
                    stats->visitedCount++;

                    stats->maxQueueSize = std::max(
                        stats->maxQueueSize,
                        q.size()
                    );
                }
            }
        }
    }

    if (!visited[target])
    {
        return {};
    }

    std::vector<int> path;

    for (int v = target; v != -1; v = parent[v])
    {
        path.push_back(v);
    }

    std::reverse(path.begin(), path.end());

    return path;
}


// DFS - рекурсивний пошук у глибину
inline bool DFSVisit(
    const Graph& graph,
    int current,
    int target,
    std::vector<bool>& visited,
    std::vector<int>& parent,
    SearchStats* stats,
    size_t depth)
{
    visited[current] = true;

    if (stats)
    {
        stats->visitedCount++;

        stats->maxRecursionDepth = std::max(
            stats->maxRecursionDepth, depth);
    }

    if (current == target)
    {
        return true;
    }

    for (int neighbor : graph.getNeighbors(current))
    {
        if (!visited[neighbor])
        {
            parent[neighbor] = current;

            if (DFSVisit(
                graph,
                neighbor,
                target,
                visited,
                parent,
                stats,
                depth + 1))
            {
                return true;
            }
        }
    }

    return false;
}


// DFS - запуск пошуку та відновлення шляху
inline std::vector<int> DFS(
    const Graph& graph,
    int start,
    int target,
    SearchStats* stats = nullptr)
{
    if (stats)
    {
        *stats = SearchStats{};
    }

    int n = graph.getVertexCount();

    if (start < 0 || start >= n || target < 0 || target >= n)
    {
        return {};
    }

    std::vector<bool> visited(n, false);
    std::vector<int> parent(n, -1);

    if (!DFSVisit(
        graph,
        start,
        target,
        visited,
        parent,
        stats,
        1))
    {
        return {};
    }

    std::vector<int> path;

    for (int v = target; v != -1; v = parent[v])
    {
        path.push_back(v);
    }

    std::reverse(path.begin(), path.end());

    return path;
}