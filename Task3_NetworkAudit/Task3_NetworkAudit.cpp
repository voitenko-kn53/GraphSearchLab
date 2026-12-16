#include "AuditGraph.h"
#include "AuditComponents.h"
#include "AuditIsolated.h"
#include "AuditCycles.h"
#include "AuditShortestPath.h"
#include "AuditTests.h"
#include "AuditBenchmark.h"

#include <iostream>
#include <stdexcept>
#include <vector>

// Виводжу структуру мережі та ваги її з'єднань.
void printAuditGraph(const AuditGraph& graph)
{
    std::cout << "--- NETWORK STRUCTURE ---\n";

    for (int vertex = 0; vertex < graph.getVertexCount(); vertex++)
    {
        std::cout << "Vertex " << vertex << ": ";

        for (const auto& edge : graph.getNeighbors(vertex))
        {
            std::cout << "(" << edge.first << ", " << edge.second << ") ";
        }

        std::cout << "\n";
    }
}

// Виводжу знайдені компоненти зв'язності.
void printComponents(const ComponentsResult& result, const char* algorithm)
{
    std::cout << "\n--- " << algorithm << " COMPONENTS ---\n";
    std::cout << "Component count: " << result.count << "\n";

    for (size_t i = 0; i < result.components.size(); i++)
    {
        std::cout << "Component " << i + 1 << ": ";

        for (int vertex : result.components[i])
        {
            std::cout << vertex << " ";
        }

        std::cout << "\n";
    }
}

// Перевіряю основні методи класу AuditGraph.
void testAuditGraph(const AuditGraph& graph)
{
    std::cout << "\n--- NETWORK AUDIT DEMONSTRATION ---\n";

    printAuditGraph(graph);

    std::cout << "\nVertices: " << graph.getVertexCount() << "\n";
    std::cout << "Edges: " << graph.getEdgeCount() << "\n";

    std::cout << "Edge 0-1: " << (graph.hasEdge(0, 1) ? "YES" : "NO") << "\n";
    std::cout << "Edge 0-4: " << (graph.hasEdge(0, 4) ? "YES" : "NO") << "\n";

    // Виводжу ізольовані вершини.
    std::cout << "\nIsolated vertices: ";

    for (int vertex = 0; vertex < graph.getVertexCount(); vertex++)
    {
        if (graph.isIsolated(vertex))
        {
            std::cout << vertex << " ";
        }
    }

    std::cout << "\n";
}

// Виводжу результат пошуку маршруту мінімальної вартості.
void printShortestPath(const AuditGraph& graph, int start, int target)
{
    AuditPathResult result = findShortestPathDijkstra(graph, start, target);

    std::cout << "\n--- DIJKSTRA SHORTEST PATH ---\n";
    std::cout << "Start: " << start << "\n";
    std::cout << "Target: " << target << "\n";

    // Перевіряю, чи існує маршрут між вершинами.
    if (!result.reachable)
    {
        std::cout << "Reachable: NO\n";
        std::cout << "Path: NONE\n";
        return;
    }

    std::cout << "Reachable: YES\n";
    std::cout << "Total cost: " << result.totalCost << "\n";

    // Виводжу знайдений маршрут від початку до кінця.
    std::cout << "Path: ";

    for (size_t i = 0; i < result.path.size(); i++)
    {
        if (i > 0)
        {
            std::cout << " -> ";
        }

        std::cout << result.path[i];
    }

    std::cout << "\n";
}

int main()
{
    try
    {
        // Запускаю автоматизовані тести аудиту мережі.
        runAuditTests();

        // Створюю тестову мережу з шести вершин.
        AuditGraph graph(6);

        // Створюю цикл між вершинами 0, 1 та 2.
        graph.addEdge(0, 1, 4);
        graph.addEdge(1, 2, 2);
        graph.addEdge(2, 0, 3);

        // Створюю окрему компоненту з двох вершин.
        graph.addEdge(3, 4, 5);

        // Залишаю вершину 5 ізольованою.
        testAuditGraph(graph);

        // Знаходжу компоненти зв'язності двома алгоритмами.
        ComponentsResult bfsResult = findComponentsBFS(graph);
        ComponentsResult dfsResult = findComponentsDFS(graph);

        // Виводжу результати обох алгоритмів.
        printComponents(bfsResult, "BFS");
        printComponents(dfsResult, "DFS");

        // Знаходжу всі ізольовані вершини мережі.
        std::vector<int> isolatedVertices = findIsolatedVertices(graph);

        std::cout << "\n--- ISOLATED VERTICES ---\n";
        std::cout << "Count: " << isolatedVertices.size() << "\n";

        // Виводжу номери знайдених ізольованих вершин.
        std::cout << "Vertices: ";
        for (int vertex : isolatedVertices)
        {
            std::cout << vertex << " ";
        }

        std::cout << "\n";

        // Перевіряю наявність циклів у мережі.
        CycleResult cycleResult = detectCycle(graph);

        std::cout << "\n--- CYCLE DETECTION ---\n";
        std::cout << "Cycle exists: "
            << (cycleResult.hasCycle ? "YES" : "NO") << "\n";

        if (cycleResult.hasCycle)
        {
            // Виводжу знайдений цикл.
            std::cout << "Cycle: ";

            for (size_t i = 0; i < cycleResult.cycle.size(); i++)
            {
                if (i > 0)
                {
                    std::cout << " -> ";
                }

                std::cout << cycleResult.cycle[i];
            }

            std::cout << "\n";
        }

        // Перевіряю маршрут між вершинами однієї компоненти.
        printShortestPath(graph, 0, 2);

        // Перевіряю маршрут між різними компонентами.
        printShortestPath(graph, 0, 4);

        // Перевіряю маршрут із вершини до самої себе.
        printShortestPath(graph, 3, 3);

        // Запускаю експериментальне дослідження алгоритмів.
        runAuditBenchmark();
    }
    catch (const std::exception& error)
    {
        std::cerr << "Error: " << error.what() << "\n";
        return 1;
    }

    return 0;
}
