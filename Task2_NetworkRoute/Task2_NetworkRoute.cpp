#include <iostream>
#include <string>

#include "WeightedGraph.h"
#include "WeightedSearch.h"
#include "WeightedTests.h"
#include "WeightedGraphGenerator.h"
#include "WeightedBenchmark.h"

// Виводжу результат пошуку найкоротшого маршруту.
void printPathResult(
    const std::string& algorithm,
    const PathResult& result)
{
    std::cout << "\n--- " << algorithm << " RESULT ---\n";

    if (!result.reachable)
    {
        std::cout << "Target is unreachable\n";
        return;
    }

    std::cout << "Shortest path: ";

    // Виводжу вершини знайденого маршруту.
    for (size_t i = 0; i < result.path.size(); i++)
    {
        std::cout << result.path[i];

        if (i + 1 < result.path.size())
        {
            std::cout << " -> ";
        }
    }

    std::cout << "\nTotal cost: "
        << result.totalCost << "\n";
}


// Перевіряю генерацію розріджених і щільних графів.
void testGraphGenerator()
{
    const int vertices = 100;

    // Генерую два графи з однаковою кількістю вершин.
    WeightedGraph sparse = WeightedGraphGenerator::generateSparse(vertices);

    WeightedGraph dense = WeightedGraphGenerator::generateDense(vertices);

    // Підраховую кількість ребер у кожному графі.
    auto countEdges = [](const WeightedGraph& graph)
        {
            long long count = 0;

            for (int vertex = 0; vertex < graph.getVertexCount(); vertex++)
            {
                count += graph.getNeighbors(vertex).size();
            }

            // Ділю на два, оскільки граф неорієнтований.
            return count / 2;
        };

    std::cout << "\n--- GRAPH GENERATOR TEST ---\n";

    std::cout << "Sparse graph:\n";
    std::cout << "Vertices: " << sparse.getVertexCount() << "\n";
    std::cout << "Edges: " << countEdges(sparse) << "\n";

    std::cout << "\nDense graph:\n";
    std::cout << "Vertices: " << dense.getVertexCount() << "\n";
    std::cout << "Edges: " << countEdges(dense) << "\n";

    // Перевіряю пошук маршруту на згенерованих графах.
    PathResult sparseResult = Dijkstra(sparse, 0, vertices - 1);
    PathResult denseResult = Dijkstra(dense, 0, vertices - 1);

    std::cout << "\nSparse route cost: "
        << sparseResult.totalCost << "\n";

    std::cout << "Dense route cost: "
        << denseResult.totalCost << "\n";
}

int main()
{
    // Створюю комп'ютерну мережу з чотирьох вузлів.
    WeightedGraph graph(4);

    // Додаю канали зв'язку з відповідними вагами.
    graph.addEdge(0, 1, 4);
    graph.addEdge(0, 2, 2);
    graph.addEdge(1, 3, 7);
    graph.addEdge(2, 3, 3);

    std::cout << "--- NETWORK ROUTE ---\n";

    // Виводжу список суміжності графа.
    for (int vertex = 0; vertex < graph.getVertexCount(); vertex++)
    {
        std::cout << "Vertex " << vertex << ": ";

        for (const auto& edge : graph.getNeighbors(vertex))
        {
            std::cout << "("
                << edge.first << ", "
                << edge.second << ") ";
        }

        std::cout << "\n";
    }

    int start = 0;
    int target = 3;

    // Знаходжу маршрут алгоритмом Дейкстри.
    PathResult dijkstraResult =
        Dijkstra(graph, start, target);

    // Знаходжу маршрут алгоритмом Беллмана — Форда.
    PathResult bellmanResult =
        BellmanFord(graph, start, target);

    // Виводжу результати обох алгоритмів.
    printPathResult("DIJKSTRA", dijkstraResult);
    printPathResult("BELLMAN-FORD", bellmanResult);

    // Запускаю автоматизовані тести Дейкстри.
    runWeightedTests();

    // Порівнюю результати обох алгоритмів.
    runAlgorithmComparisonTests();

    // Перевіряю оптимальність маршрутів методом повного перебору.
    runIndependentValidationTests();

    // Перевіряю роботу генератора зважених графів.
    testGraphGenerator();

    // Вимірюю швидкодію алгоритмів Дейкстри та Беллмана — Форда.
    runWeightedBenchmark();

    return 0;
}