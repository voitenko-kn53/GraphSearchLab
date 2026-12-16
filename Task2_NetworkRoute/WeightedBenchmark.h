#pragma once

#include "WeightedGraph.h"
#include "WeightedGraphGenerator.h"
#include "WeightedSearch.h"
#include "WeightedTests.h"

#include <iostream>
#include <fstream>
#include <chrono>
#include <vector>
#include <string>
#include <iomanip>
#include <stdexcept>
#include <cstddef>

// Зберігаю результати одного експерименту.
struct WeightedBenchmarkResult
{
    int vertices = 0;
    long long edges = 0;
    std::string graphType;
    std::string algorithm;

    double averageTimeMs = 0.0;

    // Зберігаю оцінку додаткової пам'яті алгоритму в байтах.
    size_t memoryBytes = 0;

    long long totalCost = -1;
    bool valid = false;
};

// Підраховую кількість ребер неорієнтованого графа.
inline long long countWeightedEdges(const WeightedGraph& graph)
{
    long long edges = 0;

    for (int vertex = 0; vertex < graph.getVertexCount(); vertex++)
    {
        edges += graph.getNeighbors(vertex).size();
    }

    return edges / 2;
}

// Вимірюю середній час виконання одного алгоритму.
inline WeightedBenchmarkResult measureWeightedAlgorithm(
    const WeightedGraph& graph,
    const std::string& graphType,
    const std::string& algorithm,
    int repetitions = 5)
{
    if (repetitions <= 0)
    {
        throw std::invalid_argument(
            "Repetitions must be positive");
    }

    if (graph.getVertexCount() <= 0)
    {
        throw std::invalid_argument(
            "Graph must contain vertices");
    }

    if (algorithm != "Dijkstra" &&
        algorithm != "BellmanFord")
    {
        throw std::invalid_argument(
            "Unknown algorithm");
    }

    int start = 0;
    int target = graph.getVertexCount() - 1;

    double totalTimeMs = 0.0;
    PathResult result;

    // Повторюю вимірювання для зменшення випадкових коливань.
    for (int i = 0; i < repetitions; i++)
    {
        auto begin = std::chrono::steady_clock::now();

        if (algorithm == "Dijkstra")
        {
            result = Dijkstra(graph, start, target);
        }
        else
        {
            result = BellmanFord(graph, start, target);
        }

        auto end = std::chrono::steady_clock::now();

        // Обчислюю час одного запуску в мілісекундах.
        double elapsedMs = 
            std::chrono::duration<double, std::milli>(end - begin).count();

        totalTimeMs += elapsedMs;
    }

    // Перевіряю існування всіх ребер маршруту
    // та відповідність сумарної вартості.
    bool valid = isWeightedPathValid(
        graph,
        result,
        start,
        target
    );

    // Формую результат експерименту.
    WeightedBenchmarkResult benchmarkResult;

    benchmarkResult.vertices = graph.getVertexCount();
    benchmarkResult.edges = countWeightedEdges(graph);
    benchmarkResult.graphType = graphType;
    benchmarkResult.algorithm = algorithm;

    // Зберігаю середній час виконання.
    benchmarkResult.averageTimeMs =
        totalTimeMs / repetitions;

    // Зберігаю оцінку пам'яті останнього запуску.
    benchmarkResult.memoryBytes = result.memoryBytes;

    // Зберігаю вартість маршруту та результат перевірки.
    benchmarkResult.totalCost = result.totalCost;
    benchmarkResult.valid = valid;

    return benchmarkResult;
}

// Записую результат одного експерименту у CSV.
inline void writeWeightedBenchmarkCsv(
    std::ofstream& csv,
    const WeightedBenchmarkResult& result)
{
    csv << result.vertices << ","
        << result.edges << ","
        << result.graphType << ","
        << result.algorithm << ","
        << std::fixed << std::setprecision(6)
        << result.averageTimeMs << ","
        << result.memoryBytes << ","
        << result.totalCost << ","
        << (result.valid ? "YES" : "NO")
        << "\n";
}

// Виводжу результат одного експерименту в консоль.
inline void printWeightedBenchmarkResult(
    const WeightedBenchmarkResult& result)
{
    std::cout << std::left
        << std::setw(12) << result.vertices
        << std::setw(12) << result.edges
        << std::setw(12) << result.graphType
        << std::setw(16) << result.algorithm
        << std::fixed << std::setprecision(6)
        << std::setw(15) << result.averageTimeMs
        << std::setw(16) << result.memoryBytes
        << std::setw(12) << result.totalCost
        << std::setw(10) << (result.valid ? "YES" : "NO")
        << "\n";
}

// Запускаю серію експериментів і зберігаю результати.
inline void runWeightedBenchmark()
{
    std::ofstream csv("weighted_benchmark_results.csv");

    if (!csv.is_open())
    {
        throw std::runtime_error(
            "Cannot open benchmark CSV file");
    }

    // Записую заголовки стовпців CSV.
    csv << "Vertices,Edges,Type,Algorithm,"
        << "AverageTimeMs,MemoryBytes,TotalCost,Valid\n";

    // Обираю розміри графів для порівняння.
    const std::vector<int> sparseSizes =
    {
        100, 250, 500, 1000, 2000
    };

    const std::vector<int> denseSizes =
    {
        50, 100, 150, 200, 300
    };

    std::cout
        << "\n================ WEIGHTED BENCHMARK ================\n";

    // Виводжу заголовки консольної таблиці.
    std::cout << std::left
        << std::setw(12) << "Vertices"
        << std::setw(12) << "Edges"
        << std::setw(12) << "Type"
        << std::setw(16) << "Algorithm"
        << std::setw(15) << "Time (ms)"
        << std::setw(16) << "Memory (B)"
        << std::setw(12) << "Total Cost"
        << std::setw(10) << "Valid"
        << "\n";

    std::cout << std::string(105, '-') << "\n";

    // Проводжу вимірювання на розріджених графах.
    for (int vertices : sparseSizes)
    {
        WeightedGraph graph =
            WeightedGraphGenerator::generateSparse(vertices);

        for (const std::string& algorithm :
            { "Dijkstra", "BellmanFord" })
        {
            // Вимірюю показники вибраного алгоритму.
            WeightedBenchmarkResult result =
                measureWeightedAlgorithm(
                    graph,
                    "Sparse",
                    algorithm
                );

            // Зберігаю результат у CSV.
            writeWeightedBenchmarkCsv(csv, result);

            // Виводжу результат у консоль.
            printWeightedBenchmarkResult(result);
        }
    }

    // Проводжу вимірювання на щільних графах.
    for (int vertices : denseSizes)
    {
        WeightedGraph graph =
            WeightedGraphGenerator::generateDense(vertices);

        for (const std::string& algorithm :
            { "Dijkstra", "BellmanFord" })
        {
            // Вимірюю показники вибраного алгоритму.
            WeightedBenchmarkResult result =
                measureWeightedAlgorithm(
                    graph,
                    "Dense",
                    algorithm
                );

            // Зберігаю результат у CSV.
            writeWeightedBenchmarkCsv(csv, result);

            // Виводжу результат у консоль.
            printWeightedBenchmarkResult(result);
        }
    }

    csv.close();

    std::cout
        << "\nResults saved to weighted_benchmark_results.csv\n";
}