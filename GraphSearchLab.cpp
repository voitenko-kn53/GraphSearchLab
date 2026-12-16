#include "Benchmark.h"
#include "GraphGenerator.h"
#include "Tests.h"
#include <iostream>
#include <vector>
#include "Graph.h"
#include "GraphSearch.h"

void printPath(const std::vector<int>& path) {
    if (path.empty()) {
        std::cout << "Path not found\n";
        return;
    }

    for (size_t i = 0; i < path.size(); i++) {
        std::cout << char('A' + path[i]);

        if (i + 1 < path.size()) {
            std::cout << " -> ";
        }
    }

    std::cout << "\nPath length: "
        << path.size() - 1 << "\n";
}

int main() {
    Graph graph(6);

    graph.addEdge(0, 1); // A - B
    graph.addEdge(0, 3); // A - D
    graph.addEdge(1, 2); // B - C
    graph.addEdge(1, 4); // B - E
    graph.addEdge(2, 5); // C - F
    graph.addEdge(3, 4); // D - E

    int start = 0;
    int target = 5;

    std::cout << "BFS:\n";
    printPath(BFS(graph, start, target));

    std::cout << "\nDFS:\n";
    printPath(DFS(graph, start, target));

    std::cout << "\n--- AUTOMATED TESTS ---\n";
    runTests();


    std::cout << "\n--- GRAPH GENERATOR TEST ---\n";

    Graph generatedGraph = generateGraph(10, 15);

    std::cout << "Vertices: " << generatedGraph.getVertexCount() << "\n";

    int edgeCount = 0;

    for (int i = 0; i < generatedGraph.getVertexCount(); i++)
    {
        edgeCount += static_cast<int>(
            generatedGraph.getNeighbors(i).size());
    }

    std::cout << "Edges: " << edgeCount / 2 << "\n";

    std::cout << "BFS path from 0 to 9: ";

    auto generatedPath = BFS(generatedGraph, 0, 9);

    if (generatedPath.empty())
    {
        std::cout << "Not found\n";
    }
    else
    {
        for (int v : generatedPath)
        {
            std::cout << v << " ";
        }

        std::cout << "\n";
    }

    std::cout << "\n--- PERFORMANCE EXPERIMENT ---\n";
    runBenchmark();


    std::cout << "\n--- MEMORY STATISTICS ---\n";

    Graph memoryGraph = generateGraph(1000, 2000, 42);

    SearchStats bfsStats;
    SearchStats dfsStats;

    auto bfsResult = BFS(memoryGraph, 0, 999, &bfsStats);
    auto dfsResult = DFS(memoryGraph, 0, 999, &dfsStats);

    std::cout << "BFS visited: "
        << bfsStats.visitedCount << "\n";

    std::cout << "BFS max queue: "
        << bfsStats.maxQueueSize << "\n";

    std::cout << "DFS visited: "
        << dfsStats.visitedCount << "\n";

    std::cout << "DFS max recursion depth: "
        << dfsStats.maxRecursionDepth << "\n";

    return 0;
}