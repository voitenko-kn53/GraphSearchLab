#pragma once

#include "AuditGraph.h"
#include "AuditComponents.h"
#include "AuditIsolated.h"
#include "AuditCycles.h"
#include "AuditShortestPath.h"
#include "AuditOracle.h"

#include <cassert>
#include <algorithm>
#include <iostream>
#include <stdexcept>
#include <vector>
#include <random>

// Перевіряю, чи містить результат очікувані компоненти.
inline bool checkComponents(const ComponentsResult& result, std::vector<std::vector<int>> expected)
{
    std::vector<std::vector<int>> actual = result.components;

    // Сортую вершини всередині кожної компоненти.
    for (auto& component : actual)
    {
        std::sort(component.begin(), component.end());
    }

    for (auto& component : expected)
    {
        std::sort(component.begin(), component.end());
    }

    // Сортую самі компоненти для незалежності від порядку обходу.
    std::sort(actual.begin(), actual.end());
    std::sort(expected.begin(), expected.end());

    return result.count == static_cast<int>(expected.size()) && actual == expected;
}

// Перевіряю, чи знайдена послідовність утворює справжній простий цикл.
inline bool isValidCycle(const AuditGraph& graph, const std::vector<int>& cycle)
{
    if (cycle.size() < 4 || cycle.front() != cycle.back())
    {
        return false;
    }

    std::vector<bool> visited(graph.getVertexCount(), false);

    for (size_t i = 0; i + 1 < cycle.size(); i++)
    {
        int vertex = cycle[i];
        int next = cycle[i + 1];

        if (vertex < 0 || vertex >= graph.getVertexCount() ||
            next < 0 || next >= graph.getVertexCount())
        {
            return false;
        }

        if (visited[vertex] || !graph.hasEdge(vertex, next))
        {
            return false;
        }

        visited[vertex] = true;
    }

    return true;
}

// Перевіряю маршрут та його фактичну сумарну вартість.
inline bool isValidAuditPath(const AuditGraph& graph, const AuditPathResult& result, int start, int target)
{
    if (!result.reachable || result.path.empty())
    {
        return false;
    }

    if (result.path.front() != start || result.path.back() != target)
    {
        return false;
    }

    long long actualCost = 0;

    for (size_t i = 1; i < result.path.size(); i++)
    {
        int from = result.path[i - 1];
        int to = result.path[i];

        if (!graph.hasEdge(from, to))
        {
            return false;
        }

        for (const auto& edge : graph.getNeighbors(from))
        {
            if (edge.first == to)
            {
                actualCost += edge.second;
                break;
            }
        }
    }

    return actualCost == result.totalCost;
}

// Перевіряю створення графа та додавання ребер.
inline void testAuditGraphStructure()
{
    AuditGraph graph(4);

    graph.addEdge(0, 1, 5);
    graph.addEdge(1, 2, 3);

    assert(graph.getVertexCount() == 4);
    assert(graph.getEdgeCount() == 2);
    assert(graph.hasEdge(0, 1));
    assert(graph.hasEdge(1, 0));
    assert(!graph.hasEdge(0, 3));
    assert(graph.isIsolated(3));

    std::cout << "[PASS] Graph structure\n";
}

// Перевіряю порожній граф.
inline void testEmptyAuditGraph()
{
    AuditGraph graph(0);

    assert(graph.getVertexCount() == 0);
    assert(graph.getEdgeCount() == 0);
    assert(findComponentsBFS(graph).count == 0);
    assert(findComponentsDFS(graph).count == 0);
    assert(findIsolatedVertices(graph).empty());
    assert(!detectCycle(graph).hasCycle);

    std::cout << "[PASS] Empty graph\n";
}

// Перевіряю граф з однією ізольованою вершиною.
inline void testSingleAuditVertex()
{
    AuditGraph graph(1);

    assert(checkComponents(findComponentsBFS(graph), { { 0 } }));
    assert(checkComponents(findComponentsDFS(graph), { { 0 } }));
    assert(findIsolatedVertices(graph) == std::vector<int>({ 0 }));
    assert(!detectCycle(graph).hasCycle);

    AuditPathResult result = findShortestPathDijkstra(graph, 0, 0);

    assert(result.reachable);
    assert(result.totalCost == 0);
    assert(result.path == std::vector<int>({ 0 }));

    std::cout << "[PASS] Single vertex\n";
}
// Перевіряю граф, у якому всі вершини ізольовані.
inline void testAllIsolatedVertices()
{
    AuditGraph graph(4);

    std::vector<std::vector<int>> expected = { { 0 },{ 1 },{ 2 },{ 3 } };

    assert(checkComponents(findComponentsBFS(graph), expected));
    assert(checkComponents(findComponentsDFS(graph), expected));
    assert(findIsolatedVertices(graph) == std::vector<int>({ 0, 1, 2, 3 }));
    assert(!detectCycle(graph).hasCycle);

    std::cout << "[PASS] All isolated vertices\n";
}

// Перевіряю кілька компонентів зв'язності.
inline void testAuditComponents()
{
    AuditGraph graph(6);

    graph.addEdge(0, 1, 4);
    graph.addEdge(1, 2, 2);
    graph.addEdge(3, 4, 5);

    std::vector<std::vector<int>> expected = { { 0, 1, 2 },{ 3, 4 },{ 5 } };

    assert(checkComponents(findComponentsBFS(graph), expected));
    assert(checkComponents(findComponentsDFS(graph), expected));

    std::cout << "[PASS] Connected components\n";
}

// Перевіряю граф без циклів.
inline void testAcyclicAuditGraph()
{
    AuditGraph graph(5);

    graph.addEdge(0, 1, 1);
    graph.addEdge(1, 2, 1);
    graph.addEdge(2, 3, 1);
    graph.addEdge(3, 4, 1);

    CycleResult result = detectCycle(graph);

    assert(!result.hasCycle);
    assert(result.cycle.empty());

    std::cout << "[PASS] Acyclic graph\n";
}

// Перевіряю виявлення та відновлення циклу.
inline void testAuditCycle()
{
    AuditGraph graph(4);

    graph.addEdge(0, 1, 2);
    graph.addEdge(1, 2, 3);
    graph.addEdge(2, 0, 4);

    CycleResult result = detectCycle(graph);

    assert(result.hasCycle);
    assert(isValidCycle(graph, result.cycle));

    std::cout << "[PASS] Cycle detection\n";
}

// Перевіряю граф із кількома циклами.
inline void testMultipleAuditCycles()
{
    AuditGraph graph(6);

    graph.addEdge(0, 1, 1);
    graph.addEdge(1, 2, 1);
    graph.addEdge(2, 0, 1);

    graph.addEdge(3, 4, 1);
    graph.addEdge(4, 5, 1);
    graph.addEdge(5, 3, 1);

    CycleResult result = detectCycle(graph);

    assert(result.hasCycle);
    assert(isValidCycle(graph, result.cycle));

    std::cout << "[PASS] Multiple cycles\n";
}

// Перевіряю оптимальний маршрут за відомою відповіддю.
inline void testAuditShortestPath()
{
    AuditGraph graph(4);

    graph.addEdge(0, 1, 2);
    graph.addEdge(1, 3, 3);
    graph.addEdge(0, 2, 4);
    graph.addEdge(2, 3, 5);
    graph.addEdge(0, 3, 10);

    AuditPathResult result = findShortestPathDijkstra(graph, 0, 3);

    assert(result.reachable);
    assert(result.totalCost == 5);
    assert(result.path == std::vector<int>({ 0, 1, 3 }));
    assert(isValidAuditPath(graph, result, 0, 3));

    std::cout << "[PASS] Shortest path\n";
}

// Перевіряю відсутність маршруту між компонентами.
inline void testUnreachableAuditPath()
{
    AuditGraph graph(4);

    graph.addEdge(0, 1, 2);
    graph.addEdge(2, 3, 3);

    AuditPathResult result = findShortestPathDijkstra(graph, 0, 3);

    assert(!result.reachable);
    assert(result.path.empty());

    std::cout << "[PASS] Unreachable path\n";
}

// Перевіряю маршрут із вершини до самої себе.
inline void testSameAuditVertexPath()
{
    AuditGraph graph(3);

    graph.addEdge(0, 1, 4);

    AuditPathResult result = findShortestPathDijkstra(graph, 1, 1);

    assert(result.reachable);
    assert(result.totalCost == 0);
    assert(result.path == std::vector<int>({ 1 }));

    std::cout << "[PASS] Same start and target\n";
}

// Перевіряю кілька однаково оптимальних маршрутів.
inline void testEqualCostAuditPaths()
{
    AuditGraph graph(4);

    graph.addEdge(0, 1, 2);
    graph.addEdge(1, 3, 3);
    graph.addEdge(0, 2, 2);
    graph.addEdge(2, 3, 3);

    AuditPathResult result = findShortestPathDijkstra(graph, 0, 3);

    assert(result.reachable);
    assert(result.totalCost == 5);
    assert(isValidAuditPath(graph, result, 0, 3));

    std::cout << "[PASS] Equal-cost paths\n";
}

// Перевіряю правильність обробки нульових ваг.
inline void testZeroWeightAuditPath()
{
    AuditGraph graph(3);

    graph.addEdge(0, 1, 0);
    graph.addEdge(1, 2, 0);
    graph.addEdge(0, 2, 5);
    AuditPathResult result = findShortestPathDijkstra(graph, 0, 2);

    assert(result.reachable);
    assert(result.totalCost == 0);
    assert(isValidAuditPath(graph, result, 0, 2));

    std::cout << "[PASS] Zero-weight edges\n";
}

// Перевіряю заборону некоректних ребер.
inline void testInvalidAuditEdges()
{
    AuditGraph graph(3);
    bool exceptionCaught = false;

    try
    {
        graph.addEdge(0, 0, 1);
    }
    catch (const std::invalid_argument&)
    {
        exceptionCaught = true;
    }

    assert(exceptionCaught);

    exceptionCaught = false;

    try
    {
        graph.addEdge(0, 1, -1);
    }
    catch (const std::invalid_argument&)
    {
        exceptionCaught = true;
    }

    assert(exceptionCaught);

    graph.addEdge(0, 1, 2);

    exceptionCaught = false;

    try
    {
        graph.addEdge(1, 0, 3);
    }
    catch (const std::invalid_argument&)
    {
        exceptionCaught = true;
    }

    assert(exceptionCaught);

    std::cout << "[PASS] Invalid edges\n";
}

// Перевіряю некоректні номери вершин.
inline void testInvalidAuditVertices()
{
    AuditGraph graph(3);
    bool exceptionCaught = false;

    try
    {
        findShortestPathDijkstra(graph, -1, 2);
    }
    catch (const std::out_of_range&)
    {
        exceptionCaught = true;
    }

    assert(exceptionCaught);

    exceptionCaught = false;

    try
    {
        graph.getNeighbors(3);
    }
    catch (const std::out_of_range&)
    {
        exceptionCaught = true;
    }

    assert(exceptionCaught);

    std::cout << "[PASS] Invalid vertices\n";
}


// Порівнюю Дейкстру з незалежним перебором на відомому графі.
inline void testAuditOracleKnownGraph()
{
    AuditGraph graph(5);

    graph.addEdge(0, 1, 4);
    graph.addEdge(0, 2, 2);
    graph.addEdge(2, 1, 1);
    graph.addEdge(1, 3, 3);
    graph.addEdge(2, 3, 8);
    graph.addEdge(3, 4, 2);

    AuditPathResult dijkstra = findShortestPathDijkstra(graph, 0, 4);
    AuditOracleResult oracle = findShortestPathBruteForce(graph, 0, 4);

    assert(dijkstra.reachable);
    assert(oracle.reachable);
    assert(dijkstra.totalCost == 8);
    assert(dijkstra.totalCost == oracle.totalCost);
    assert(isValidAuditPath(graph, dijkstra, 0, 4));

    std::cout << "[PASS] Oracle known graph\n";
}

// Перевіряю незалежний алгоритм на недосяжній вершині.
inline void testAuditOracleUnreachable()
{
    AuditGraph graph(4);

    graph.addEdge(0, 1, 3);
    graph.addEdge(2, 3, 5);

    AuditPathResult dijkstra = findShortestPathDijkstra(graph, 0, 3);
    AuditOracleResult oracle = findShortestPathBruteForce(graph, 0, 3);

    assert(!dijkstra.reachable);
    assert(!oracle.reachable);
    assert(dijkstra.path.empty());
    assert(oracle.path.empty());

    std::cout << "[PASS] Oracle unreachable path\n";
}

// Порівнюю алгоритми на випадкових невеликих графах.
inline void testAuditOracleRandomGraphs()
{
    // Використовую фіксоване зерно для відтворюваності тестів.
    std::mt19937 generator(42);

    std::uniform_int_distribution<int> vertexDistribution(2, 7);
    std::uniform_int_distribution<int> weightDistribution(0, 15);
    std::bernoulli_distribution edgeDistribution(0.4);

    const int graphCount = 100;
    int checkedPaths = 0;

    // Генерую сто випадкових графів.
    for (int test = 0; test < graphCount; test++)
    {
        int vertices = vertexDistribution(generator);
        AuditGraph graph(vertices);

        // Додаю випадкові ребра без петель і повторень.
        for (int from = 0; from < vertices; from++)
        {
            for (int to = from + 1; to < vertices; to++)
            {
                if (edgeDistribution(generator))
                {
                    int weight = weightDistribution(generator);
                    graph.addEdge(from, to, weight);
                }
            }
        }

        // Перевіряю маршрути між усіма парами вершин.
        for (int start = 0; start < vertices; start++)
        {
            for (int target = 0; target < vertices; target++)
            {
                AuditPathResult dijkstra = findShortestPathDijkstra(graph, start, target);
                AuditOracleResult oracle = findShortestPathBruteForce(graph, start, target);

                assert(dijkstra.reachable == oracle.reachable);

                if (dijkstra.reachable)
                {
                    assert(dijkstra.totalCost == oracle.totalCost);
                    assert(isValidAuditPath(graph, dijkstra, start, target));
                }
                else
                {
                    assert(dijkstra.path.empty());
                    assert(oracle.path.empty());
                }

                checkedPaths++;
            }
        }
    }

    std::cout << "[PASS] Oracle random graphs ("
        << graphCount << " graphs, "
        << checkedPaths << " paths checked)\n";
}

// Запускаю всі автоматизовані тести задачі 3.
inline void runAuditTests()
{
    std::cout << "\n========== AUDIT TESTS ==========\n";

    testAuditGraphStructure();
    testEmptyAuditGraph();
    testSingleAuditVertex();
    testAllIsolatedVertices();
    testAuditComponents();
    testAcyclicAuditGraph();
    testAuditCycle();
    testMultipleAuditCycles();
    testAuditShortestPath();
    testUnreachableAuditPath();
    testSameAuditVertexPath();
    testEqualCostAuditPaths();
    testZeroWeightAuditPath();
    testInvalidAuditEdges();
    testInvalidAuditVertices();

    // Виконую незалежну перевірку алгоритму Дейкстри.
    testAuditOracleKnownGraph();
    testAuditOracleUnreachable();
    testAuditOracleRandomGraphs();

    std::cout << "\nALL 18 AUDIT TESTS PASSED\n";
}