#pragma once

#include "WeightedGraph.h"
#include "WeightedSearch.h"
#include "WeightedOracle.h"

#include <cassert>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <vector>

// Перевіряю правильність маршруту та його вартості.
inline bool isWeightedPathValid(
    const WeightedGraph& graph,
    const PathResult& result,
    int start,
    int target)
{
    if (!result.reachable || result.path.empty())
    {
        return false;
    }

    if (result.path.front() != start || result.path.back() != target)
    {
        return false;
    }

    long long cost = 0;

    for (size_t i = 1; i < result.path.size(); i++)
    {
        int from = result.path[i - 1];
        int to = result.path[i];

        bool found = false;

        for (const auto& edge : graph.getNeighbors(from))
        {
            if (edge.first == to)
            {
                cost += edge.second;
                found = true;
                break;
            }
        }

        if (!found)
        {
            return false;
        }
    }

    return cost == result.totalCost;
}

// Запускаю автоматизовані тести алгоритму Дейкстри.
inline void runWeightedTests()
{
    std::cout << "\n--- DIJKSTRA TESTS ---\n";

    // Тест 1. Перевіряю звичайний маршрут.
    {
        WeightedGraph graph(4);

        graph.addEdge(0, 1, 4);
        graph.addEdge(0, 2, 2);
        graph.addEdge(1, 3, 7);
        graph.addEdge(2, 3, 3);

        auto result = Dijkstra(graph, 0, 3);

        assert(result.reachable);
        assert(result.totalCost == 5);
        assert(isWeightedPathValid(graph, result, 0, 3));

        std::cout << "Test 1 passed\n";
    }

    // Тест 2. Перевіряю збіг початкової та цільової вершин.
    {
        WeightedGraph graph(3);

        auto result = Dijkstra(graph, 1, 1);

        assert(result.reachable);
        assert(result.totalCost == 0);
        assert(result.path == std::vector<int>{1});

        std::cout << "Test 2 passed\n";
    }

    // Тест 3. Перевіряю маршрут із нульовою вартістю.
    {
        WeightedGraph graph(3);

        graph.addEdge(0, 1, 0);
        graph.addEdge(1, 2, 0);
        graph.addEdge(0, 2, 10);

        auto result = Dijkstra(graph, 0, 2);

        assert(result.reachable);
        assert(result.totalCost == 0);
        assert(isWeightedPathValid(graph, result, 0, 2));

        std::cout << "Test 3 passed\n";
    }

    // Тест 4. Перевіряю недосяжну ціль.
    {
        WeightedGraph graph(4);

        graph.addEdge(0, 1, 5);
        graph.addEdge(2, 3, 7);

        auto result = Dijkstra(graph, 0, 3);

        assert(!result.reachable);
        assert(result.path.empty());

        std::cout << "Test 4 passed\n";
    }

    // Тест 5. Перевіряю однаково оптимальні маршрути.
    {
        WeightedGraph graph(4);

        graph.addEdge(0, 1, 2);
        graph.addEdge(1, 3, 3);
        graph.addEdge(0, 2, 1);
        graph.addEdge(2, 3, 4);

        auto result = Dijkstra(graph, 0, 3);

        assert(result.reachable);
        assert(result.totalCost == 5);
        assert(isWeightedPathValid(graph, result, 0, 3));

        std::cout << "Test 5 passed\n";
    }

    // Тест 6. Перевіряю роботу з великими вагами.
    {
        WeightedGraph graph(3);

        graph.addEdge(0, 1, 2000000000);
        graph.addEdge(1, 2, 2000000000);

        auto result = Dijkstra(graph, 0, 2);

        assert(result.reachable);
        assert(result.totalCost == 4000000000LL);
        assert(isWeightedPathValid(graph, result, 0, 2));

        std::cout << "Test 6 passed\n";
    }

    // Тест 7. Перевіряю ізольовану вершину.
    {
        WeightedGraph graph(3);

        graph.addEdge(0, 1, 4);

        auto result = Dijkstra(graph, 0, 2);

        assert(!result.reachable);

        std::cout << "Test 7 passed\n";
    }

    // Тест 8. Перевіряю граф з однією вершиною.
    {
        WeightedGraph graph(1);

        auto result = Dijkstra(graph, 0, 0);

        assert(result.reachable);
        assert(result.totalCost == 0);
        assert(result.path == std::vector<int>{0});
        std::cout << "Test 8 passed\n";
    }

    // Тест 9. Перевіряю некоректні номери вершин.
    {
        WeightedGraph graph(3);

        auto result = Dijkstra(graph, -1, 2);

        assert(!result.reachable);
        assert(result.path.empty());

        std::cout << "Test 9 passed\n";
    }

    // Тест 10. Перевіряю заборону від'ємних ваг.
    {
        WeightedGraph graph(2);
        bool exceptionThrown = false;

        try
        {
            graph.addEdge(0, 1, -5);
        }
        catch (const std::invalid_argument&)
        {
            exceptionThrown = true;
        }

        assert(exceptionThrown);

        std::cout << "Test 10 passed\n";
    }

    std::cout << "All weighted tests passed!\n";
}


// Порівнюю результати Дейкстри та Беллмана — Форда.
inline void runAlgorithmComparisonTests()
{
    std::cout << "\n--- ALGORITHM COMPARISON TESTS ---\n";

    // Тест 1. Перевіряю звичайний зважений граф.
    {
        WeightedGraph graph(4);

        graph.addEdge(0, 1, 4);
        graph.addEdge(0, 2, 2);
        graph.addEdge(1, 3, 7);
        graph.addEdge(2, 3, 3);

        auto dijkstra = Dijkstra(graph, 0, 3);
        auto bellman = BellmanFord(graph, 0, 3);

        assert(dijkstra.reachable);
        assert(bellman.reachable);
        assert(dijkstra.totalCost == 5);
        assert(bellman.totalCost == dijkstra.totalCost);
        assert(isWeightedPathValid(graph, bellman, 0, 3));

        std::cout << "Comparison test 1 passed\n";
    }

    // Тест 2. Перевіряю ребра з нульовими вагами.
    {
        WeightedGraph graph(3);

        graph.addEdge(0, 1, 0);
        graph.addEdge(1, 2, 0);
        graph.addEdge(0, 2, 10);

        auto dijkstra = Dijkstra(graph, 0, 2);
        auto bellman = BellmanFord(graph, 0, 2);

        assert(dijkstra.reachable);
        assert(bellman.reachable);
        assert(dijkstra.totalCost == 0);
        assert(bellman.totalCost == 0);
        assert(isWeightedPathValid(graph, bellman, 0, 2));

        std::cout << "Comparison test 2 passed\n";
    }

    // Тест 3. Перевіряю недосяжну вершину.
    {
        WeightedGraph graph(4);

        graph.addEdge(0, 1, 5);
        graph.addEdge(2, 3, 7);

        auto dijkstra = Dijkstra(graph, 0, 3);
        auto bellman = BellmanFord(graph, 0, 3);

        assert(!dijkstra.reachable);
        assert(!bellman.reachable);
        assert(bellman.path.empty());

        std::cout << "Comparison test 3 passed\n";
    }

    // Тест 4. Перевіряю рівноцінні оптимальні маршрути.
    {
        WeightedGraph graph(4);

        graph.addEdge(0, 1, 2);
        graph.addEdge(1, 3, 3);
        graph.addEdge(0, 2, 1);
        graph.addEdge(2, 3, 4);

        auto dijkstra = Dijkstra(graph, 0, 3);
        auto bellman = BellmanFord(graph, 0, 3);

        assert(dijkstra.reachable);
        assert(bellman.reachable);
        assert(dijkstra.totalCost == 5);
        assert(bellman.totalCost == 5);
        assert(isWeightedPathValid(graph, bellman, 0, 3));

        std::cout << "Comparison test 4 passed\n";
    }

    // Тест 5. Перевіряю великі ваги ребер.
    {
        WeightedGraph graph(3);

        graph.addEdge(0, 1, 2000000000);
        graph.addEdge(1, 2, 2000000000);

        auto dijkstra = Dijkstra(graph, 0, 2);
        auto bellman = BellmanFord(graph, 0, 2);

        assert(dijkstra.reachable);
        assert(bellman.reachable);
        assert(dijkstra.totalCost == 4000000000LL);
        assert(bellman.totalCost == 4000000000LL);
        assert(isWeightedPathValid(graph, bellman, 0, 2));

        std::cout << "Comparison test 5 passed\n";
    }

    // Тест 6. Перевіряю маршрут із вершини до самої себе.
    {
        WeightedGraph graph(1);

        auto dijkstra = Dijkstra(graph, 0, 0);
        auto bellman = BellmanFord(graph, 0, 0);

        assert(dijkstra.reachable);
        assert(bellman.reachable);
        assert(dijkstra.totalCost == 0);
        assert(bellman.totalCost == 0);
        assert(bellman.path == std::vector<int>{0});

        std::cout << "Comparison test 6 passed\n";
    }

    std::cout << "All comparison tests passed!\n";
}


// Перевіряю оптимальність обох алгоритмів незалежним способом.
inline void runIndependentValidationTests()
{
    std::cout << "\n--- INDEPENDENT VALIDATION TESTS ---\n";

    // Тест 1. Перевіряю граф з альтернативними маршрутами.
    {
        WeightedGraph graph(4);

        graph.addEdge(0, 1, 4);
        graph.addEdge(0, 2, 2);
        graph.addEdge(1, 3, 7);
        graph.addEdge(2, 3, 3);

        long long expected = bruteForceShortestPath(graph, 0, 3);

        auto dijkstra = Dijkstra(graph, 0, 3);
        auto bellman = BellmanFord(graph, 0, 3);

        assert(expected == 5);
        assert(dijkstra.totalCost == expected);
        assert(bellman.totalCost == expected);

        std::cout << "Independent test 1 passed\n";
    }

    // Тест 2. Перевіряю маршрут із нульовою вартістю.
    {
        WeightedGraph graph(3);

        graph.addEdge(0, 1, 0);
        graph.addEdge(1, 2, 0);
        graph.addEdge(0, 2, 10);

        long long expected = bruteForceShortestPath(graph, 0, 2);

        auto dijkstra = Dijkstra(graph, 0, 2);
        auto bellman = BellmanFord(graph, 0, 2);

        assert(expected == 0);
        assert(dijkstra.totalCost == expected);
        assert(bellman.totalCost == expected);

        std::cout << "Independent test 2 passed\n";
    }

    // Тест 3. Перевіряю недосяжну цільову вершину.
    {
        WeightedGraph graph(4);

        graph.addEdge(0, 1, 5);
        graph.addEdge(2, 3, 7);

        long long expected = bruteForceShortestPath(graph, 0, 3);

        auto dijkstra = Dijkstra(graph, 0, 3);
        auto bellman = BellmanFord(graph, 0, 3);

        assert(expected == -1);
        assert(!dijkstra.reachable);
        assert(!bellman.reachable);

        std::cout << "Independent test 3 passed\n";
    }

    // Тест 4. Перевіряю випадок, коли початок збігається з ціллю.
    {
        WeightedGraph graph(1);

        long long expected = bruteForceShortestPath(graph, 0, 0);

        auto dijkstra = Dijkstra(graph, 0, 0);
        auto bellman = BellmanFord(graph, 0, 0);

        assert(expected == 0);
        assert(dijkstra.totalCost == expected);
        assert(bellman.totalCost == expected);

        std::cout << "Independent test 4 passed\n";
    }

    // Тест 5. Перевіряю, що локально дешевший крок
    // не обов'язково веде до оптимального маршруту.
    {
        WeightedGraph graph(4);

        graph.addEdge(0, 1, 1);
        graph.addEdge(1, 3, 100);
        graph.addEdge(0, 2, 5);
        graph.addEdge(2, 3, 5);

        long long expected = bruteForceShortestPath(graph, 0, 3);

        auto dijkstra = Dijkstra(graph, 0, 3);
        auto bellman = BellmanFord(graph, 0, 3);

        assert(expected == 10);
        assert(dijkstra.totalCost == expected);
        assert(bellman.totalCost == expected);

        std::cout << "Independent test 5 passed\n";
    }

    std::cout << "All independent validation tests passed!\n";
}