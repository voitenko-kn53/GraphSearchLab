#pragma once

#include "Graph.h"
#include "GraphSearch.h"
#include <iostream>
#include <vector>
#include <cassert>
#include <functional>
#include <limits>

inline bool isValidPath(
    const Graph& graph,
    const std::vector<int>& path,
    int start,
    int target)
{
    if (path.empty()) 
    {
        return false;
    }

    if (path.front() != start || path.back() != target) 
    {
        return false;
    }

    for (size_t i = 1; i < path.size(); i++) 
    {
        int previous = path[i - 1];
        int current = path[i];

        if (previous < 0 || previous >= graph.getVertexCount() || current < 0 || current >= graph.getVertexCount()) 
        {
            return false;
        }

        const auto& neighbors = graph.getNeighbors(previous);

        if (std::find(neighbors.begin(), neighbors.end(), current) == neighbors.end()) 
        {
            return false;
        }
    }

    return true;
}

inline int findShortestPathBruteForce(
    const Graph& graph,
    int start,
    int target)
{
    int n = graph.getVertexCount();

    if (start < 0 || start >= n || target < 0 || target >= n)
    {
        return -1;
    }

    int shortest = std::numeric_limits<int>::max();
    std::vector<bool> visited(n, false);

    std::function<void(int, int)> search =
        [&](int current, int length)
        {
            if (current == target)
            {
                shortest = std::min(shortest, length);
                return;
            }

            visited[current] = true;

            for (int neighbor : graph.getNeighbors(current))
            {
                if (!visited[neighbor] &&
                    length + 1 < shortest)
                {
                    search(neighbor, length + 1);
                }
            }

            visited[current] = false;
        };

    search(start, 0);

    if (shortest == std::numeric_limits<int>::max())
    {
        return -1;
    }

    return shortest;
}

inline void runTests() {
    // Tест 1: Початок дорівнює цілі
    {
        Graph graph(3);
        graph.addEdge(0, 1);

        assert((BFS(graph, 0, 0) == std::vector<int>{0}));
        assert((DFS(graph, 0, 0) == std::vector<int>{0}));

        std::cout << "Test 1 passed\n";
    }

    // Tест 2: Пряме з’єднання
    {
        Graph graph(2);
        graph.addEdge(0, 1);

        assert((BFS(graph, 0, 1) == std::vector<int>{0, 1}));
        assert((DFS(graph, 0, 1) == std::vector<int>{0, 1}));

        std::cout << "Test 2 passed\n";
    }

    // Tест 3: Кілька можливих шляхів
    {
        Graph graph(5);

        graph.addEdge(0, 1);
        graph.addEdge(1, 2);
        graph.addEdge(2, 4);
        graph.addEdge(0, 3);
        graph.addEdge(3, 4);

        auto bfsPath = BFS(graph, 0, 4);
        auto dfsPath = DFS(graph, 0, 4);

        assert(isValidPath(graph, bfsPath, 0, 4));
        assert(isValidPath(graph, dfsPath, 0, 4));

        assert(bfsPath.size() == 3);
        assert(dfsPath.size() == 4);

        std::cout << "Test 3 passed\n";
    }

    // Teст 4: Ціль пропущено
    {
        Graph graph(3);
        graph.addEdge(0, 1);

        assert(BFS(graph, 0, 5).empty());
        assert(DFS(graph, 0, 5).empty());

        std::cout << "Test 4 passed\n";
    }

    // Teст 5: Недосяжна ціль
    {
        Graph graph(4);
        graph.addEdge(0, 1);
        graph.addEdge(2, 3);

        assert(BFS(graph, 0, 3).empty());
        assert(DFS(graph, 0, 3).empty());

        std::cout << "Test 5 passed\n";
    }

    // Teст 6: Граф із циклом
    {
        Graph graph(4);
        graph.addEdge(0, 1);
        graph.addEdge(1, 2);
        graph.addEdge(2, 0);
        graph.addEdge(2, 3);

        auto bfsPath = BFS(graph, 0, 3);
        auto dfsPath = DFS(graph, 0, 3);

        assert(isValidPath(graph, bfsPath, 0, 3));
        assert(isValidPath(graph, dfsPath, 0, 3));

        assert(bfsPath.size() == 3);

        std::cout << "Test 6 passed\n";
    }

    // Тест 7: незалежна перевірка оптимальності BFS
    {
        Graph graph(6);

        graph.addEdge(0, 1);
        graph.addEdge(1, 2);
        graph.addEdge(2, 5);

        graph.addEdge(0, 3);
        graph.addEdge(3, 5);

        graph.addEdge(1, 4);
        graph.addEdge(4, 5);

        auto bfsPath = BFS(graph, 0, 5);

        int expectedLength =
            findShortestPathBruteForce(graph, 0, 5);

        assert(isValidPath(graph, bfsPath, 0, 5));

        assert(expectedLength == 2);

        assert(static_cast<int>(bfsPath.size()) - 1 == expectedLength);

        std::cout << "Test 7 passed\n";
    }

    std::cout << "\nAll tests passed!\n";
}
