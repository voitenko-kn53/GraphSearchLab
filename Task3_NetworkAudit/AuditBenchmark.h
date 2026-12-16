#pragma once

#include "AuditGraph.h"
#include "AuditGraphGenerator.h"
#include "AuditComponents.h"
#include "AuditShortestPath.h"
#include "AuditIsolated.h"
#include "AuditCycles.h"

#include <vector>
#include <chrono>
#include <algorithm>
#include <fstream>
#include <iostream>
#include <string>
#include <stdexcept>
#include <cstddef>
#include <iomanip>
#include <limits>
#include <numeric>
#include <cmath>

// Зберігаю результати експериментального вимірювання.
struct AuditBenchmarkResult
{
    int vertices = 0;
    long long edges = 0;
    std::string graphType;
    std::string algorithm;
    double timeMs = 0.0;
    long long memoryBytes = 0;
    bool valid = false;
};

// Обчислюю медіану часу виконання.
inline double auditMedian(std::vector<double> values)
{
    if (values.empty())
    {
        throw std::invalid_argument("Empty measurements");
    }

    std::sort(values.begin(), values.end());

    size_t middle = values.size() / 2;

    if (values.size() % 2 == 0)
    {
        return (values[middle - 1] + values[middle]) / 2.0;
    }

    return values[middle];
}

// Нормалізую компоненти для порівняння незалежно від порядку обходу.
inline std::vector<std::vector<int>> normalizeAuditComponents(const ComponentsResult& result)
{
    std::vector<std::vector<int>> components = result.components;

    for (auto& component : components)
    {
        std::sort(component.begin(), component.end());
    }

    std::sort(components.begin(), components.end());

    return components;
}

// Перевіряю повноту та унікальність вершин у компонентах.
inline bool checkAuditComponentCoverage(const AuditGraph& graph, const ComponentsResult& result)
{
    int vertices = graph.getVertexCount();

    if (result.count != static_cast<int>(result.components.size()))
    {
        return false;
    }

    std::vector<bool> seen(vertices, false);
    int totalVertices = 0;

    for (const auto& component : result.components)
    {
        if (component.empty())
        {
            return false;
        }

        for (int vertex : component)
        {
            if (vertex < 0 || vertex >= vertices)
            {
                return false;
            }

            if (seen[vertex])
            {
                return false;
            }

            seen[vertex] = true;
            totalVertices++;
        }
    }

    return totalVertices == vertices;
}

// Перевіряю компоненти через незалежну структуру неперетинних множин.
inline bool validateAuditComponents(const AuditGraph& graph, const ComponentsResult& result)
{
    if (!checkAuditComponentCoverage(graph, result))
    {
        return false;
    }

    int vertices = graph.getVertexCount();

    // Створюю множини для кожної вершини.
    std::vector<int> parent(vertices);
    std::vector<int> rank(vertices, 0);

    std::iota(parent.begin(), parent.end(), 0);

    // Знаходжу представника множини зі стисненням шляху.
    auto findRoot = [&](int vertex)
        {
            int root = vertex;

            while (parent[root] != root)
            {
                root = parent[root];
            }

            while (parent[vertex] != vertex)
            {
                int next = parent[vertex];
                parent[vertex] = root;
                vertex = next;
            }

            return root;
        };

    // Об'єдную множини, з'єднані ребрами.
    for (int vertex = 0; vertex < vertices; vertex++)
    {
        for (const auto& edge : graph.getNeighbors(vertex))
        {
            int rootA = findRoot(vertex);
            int rootB = findRoot(edge.first);

            if (rootA == rootB)
            {
                continue;
            }

            if (rank[rootA] < rank[rootB])
            {
                std::swap(rootA, rootB);
            }

            parent[rootB] = rootA;

            if (rank[rootA] == rank[rootB])
            {
                rank[rootA]++;
            }
        }
    }

    // Формую незалежний еталон компонентів зв'язності.
    std::vector<std::vector<int>> expected(vertices);
    for (int vertex = 0; vertex < vertices; vertex++)
    {
        expected[findRoot(vertex)].push_back(vertex);
    }

    ComponentsResult reference;

    for (const auto& component : expected)
    {
        if (!component.empty())
        {
            reference.components.push_back(component);
        }
    }

    reference.count = static_cast<int>(reference.components.size());

    return normalizeAuditComponents(result) == normalizeAuditComponents(reference);
}

// Оцінюю додаткову пам'ять пошуку компонентів.
inline long long estimateAuditComponentsMemory(int vertices, const ComponentsResult& result, bool bfs)
{
    // Оцінюю масив відвіданих вершин.
    long long visitedBytes = static_cast<long long>(vertices) * sizeof(bool);

    // Оцінюю пам'ять для збереження результату.
    long long resultBytes = 0;

    for (const auto& component : result.components)
    {
        resultBytes += static_cast<long long>(component.size()) * sizeof(int);
    }

    // Оцінюю максимальний можливий розмір черги або стека.
    long long containerBytes = static_cast<long long>(vertices) * sizeof(int);

    // Не враховую накладні витрати контейнерів та алокатора.
    return visitedBytes + resultBytes + containerBytes;
}

// Вимірюю роботу BFS або DFS на одному графі.
inline AuditBenchmarkResult benchmarkAuditComponents(const AuditGraph& graph, const std::string& graphType, bool bfs, int repetitions)
{
    if (repetitions <= 0)
    {
        throw std::invalid_argument("Repetitions must be positive");
    }

    AuditBenchmarkResult result;

    result.vertices = graph.getVertexCount();
    result.edges = graph.getEdgeCount();
    result.graphType = graphType;
    result.algorithm = bfs ? "BFS" : "DFS";

    std::vector<double> measurements;
    measurements.reserve(repetitions);

    ComponentsResult lastResult;

    // Повторюю вимірювання для отримання стабільнішого часу.
    for (int repeat = 0; repeat < repetitions; repeat++)
    {
        auto start = std::chrono::steady_clock::now();

        if (bfs)
        {
            lastResult = findComponentsBFS(graph);
        }
        else
        {
            lastResult = findComponentsDFS(graph);
        }

        auto finish = std::chrono::steady_clock::now();

        double elapsed = std::chrono::duration<double, std::milli>(finish - start).count();

        measurements.push_back(elapsed);
    }

    result.timeMs = auditMedian(measurements);
    result.memoryBytes = estimateAuditComponentsMemory(result.vertices, lastResult, bfs);

    // Перевіряю компоненти незалежним алгоритмом DSU.
    result.valid = validateAuditComponents(graph, lastResult);

    return result;
}

// Перевіряю правильність ребер та вартості маршруту.
inline bool validateAuditPathStructure(const AuditGraph& graph, const AuditPathResult& result, int start, int target)
{
    if (!result.reachable || result.path.empty())
    {
        return false;
    }

    if (result.path.front() != start || result.path.back() != target)
    {
        return false;
    }

    long long calculatedCost = 0;
    int vertices = graph.getVertexCount();

    // Перевіряю кожну вершину та кожне ребро маршруту.
    for (size_t i = 0; i < result.path.size(); i++)
    {
        int vertex = result.path[i];

        if (vertex < 0 || vertex >= vertices)
        {
            return false;
        }

        if (i == 0)
        {
            continue;
        }

        int from = result.path[i - 1];
        int to = result.path[i];

        bool edgeFound = false;

        for (const auto& edge : graph.getNeighbors(from))
        {
            if (edge.first == to)
            {
                if (calculatedCost > std::numeric_limits<long long>::max() - edge.second)
                {
                    return false;
                }

                calculatedCost += edge.second;
                edgeFound = true;
                break;
            }
        }

        if (!edgeFound)
        {
            return false;
        }
    }

    return calculatedCost == result.totalCost;
}
// Незалежно знаходжу мінімальну вартість маршруту алгоритмом Беллмана — Форда.
inline long long auditBellmanFordCost(const AuditGraph& graph, int start, int target)
{
    int vertices = graph.getVertexCount();

    const long long INF = std::numeric_limits<long long>::max();

    std::vector<long long> distance(vertices, INF);
    distance[start] = 0;

    // Послідовно покращую відстані до всіх вершин.
    for (int iteration = 0; iteration < vertices - 1; iteration++)
    {
        bool changed = false;

        for (int vertex = 0; vertex < vertices; vertex++)
        {
            if (distance[vertex] == INF)
            {
                continue;
            }

            for (const auto& edge : graph.getNeighbors(vertex))
            {
                int neighbor = edge.first;
                int weight = edge.second;

                if (distance[vertex] > INF - weight)
                {
                    continue;
                }

                long long newDistance = distance[vertex] + weight;

                if (newDistance < distance[neighbor])
                {
                    distance[neighbor] = newDistance;
                    changed = true;
                }
            }
        }

        if (!changed)
        {
            break;
        }
    }

    return distance[target];
}

// Перевіряю структуру та оптимальність маршруту.
inline bool validateAuditShortestPath(const AuditGraph& graph, const AuditPathResult& result, int start, int target)
{
    const long long INF = std::numeric_limits<long long>::max();

    // Отримую незалежно обчислену мінімальну вартість.
    long long referenceCost = auditBellmanFordCost(graph, start, target);

    if (referenceCost == INF)
    {
        return !result.reachable && result.path.empty();
    }

    if (!validateAuditPathStructure(graph, result, start, target))
    {
        return false;
    }

    return result.totalCost == referenceCost;
}

// Оцінюю додаткову пам'ять алгоритму Дейкстри.
inline long long estimateAuditDijkstraMemory(int vertices, long long edges)
{
    // Оцінюю масив відстаней та масив попередників.
    long long distanceBytes = static_cast<long long>(vertices) * sizeof(long long);
    long long parentBytes = static_cast<long long>(vertices) * sizeof(int);

    // Використовую верхню оцінку кількості записів у пріоритетній черзі.
    long long queueBytes = (2LL * edges + 1) * sizeof(std::pair<long long, int>);

    return distanceBytes + parentBytes + queueBytes;
}

// Вимірюю роботу алгоритму Дейкстри.
inline AuditBenchmarkResult benchmarkAuditDijkstra(const AuditGraph& graph, const std::string& graphType, int repetitions)
{
    if (repetitions <= 0)
    {
        throw std::invalid_argument("Repetitions must be positive");
    }

    if (graph.getVertexCount() == 0)
    {
        throw std::invalid_argument("Benchmark requires a non-empty graph");
    }

    AuditBenchmarkResult result;

    result.vertices = graph.getVertexCount();
    result.edges = graph.getEdgeCount();
    result.graphType = graphType;
    result.algorithm = "Dijkstra";

    std::vector<double> measurements;
    measurements.reserve(repetitions);

    AuditPathResult lastResult;

    int startVertex = 0;
    int targetVertex = graph.getVertexCount() - 1;

    // Повторюю вимірювання пошуку маршруту.
    for (int repeat = 0; repeat < repetitions; repeat++)
    {
        auto start = std::chrono::steady_clock::now();

        lastResult = findShortestPathDijkstra(graph, startVertex, targetVertex);

        auto finish = std::chrono::steady_clock::now();

        double elapsed = std::chrono::duration<double, std::milli>(finish - start).count();

        measurements.push_back(elapsed);
    }

    result.timeMs = auditMedian(measurements);
    result.memoryBytes = estimateAuditDijkstraMemory(result.vertices, result.edges);

    // Перевіряю маршрут і його оптимальність поза вимірюванням часу.
    result.valid = validateAuditShortestPath(graph, lastResult, startVertex, targetVertex);

    return result;
}
// Зберігаю результати вимірювань у CSV.
inline void saveAuditBenchmarkCSV(const std::vector<AuditBenchmarkResult>& results, const std::string& filename)
{
    std::ofstream file(filename);

    if (!file.is_open())
    {
        throw std::runtime_error("Cannot open CSV file");
    }

    file << "Vertices,Edges,GraphType,Algorithm,TimeMs,EstimatedMemoryBytes,Valid\n";

    file << std::fixed << std::setprecision(6);

    for (const auto& result : results)
    {
        file << result.vertices << ","
            << result.edges << ","
            << result.graphType << ","
            << result.algorithm << ","
            << result.timeMs << ","
            << result.memoryBytes << ","
            << (result.valid ? "YES" : "NO") << "\n";
    }

    if (!file)
    {
        throw std::runtime_error("Failed to write CSV file");
    }
}

// Запускаю експерименти на графах різного масштабу.
inline void runAuditBenchmark()
{
    std::vector<int> sizes = { 100, 250, 500, 1000, 2000 };
    std::vector<AuditBenchmarkResult> results;

    const int repetitions = 5;
    const unsigned int seed = 42;

    std::cout << "\n============================ AUDIT BENCHMARK ============================\n\n";

    // Виводжу заголовки таблиці.
    std::cout << std::right
        << std::setw(6) << "V"
        << std::setw(9) << "E"
        << std::setw(11) << "Type"
        << std::setw(14) << "BFS (ms)"
        << std::setw(12) << "DFS (ms)"
        << std::setw(16) << "Dijkstra (ms)"
        << std::setw(10) << "Valid"
        << "\n";

    std::cout << std::string(78, '-') << "\n";

    bool allValid = true;

    // Досліджую розріджені та щільні графи.
    for (int vertices : sizes)
    {
        for (AuditGraphType type : {AuditGraphType::Sparse, AuditGraphType::Dense})
        {
            std::string typeName = type == AuditGraphType::Sparse ? "Sparse" : "Dense";

            // Генерую граф поза вимірюванням часу алгоритмів.
            AuditGraph graph = generateAuditGraph(vertices, type, seed);

            // Вимірюю алгоритми на однаковому графі.
            AuditBenchmarkResult bfs = benchmarkAuditComponents(graph, typeName, true, repetitions);
            AuditBenchmarkResult dfs = benchmarkAuditComponents(graph, typeName, false, repetitions);
            AuditBenchmarkResult dijkstra = benchmarkAuditDijkstra(graph, typeName, repetitions);

            // Зберігаю результати для експорту.
            results.push_back(bfs);
            results.push_back(dfs);
            results.push_back(dijkstra);

            bool rowValid = bfs.valid && dfs.valid && dijkstra.valid;

            if (!rowValid)
            {
                allValid = false;
            }

            // Виводжу результати у форматовану таблицю.
            std::cout << std::fixed << std::setprecision(4)
                << std::setw(6) << vertices
                << std::setw(9) << graph.getEdgeCount()
                << std::setw(11) << typeName
                << std::setw(14) << bfs.timeMs
                << std::setw(12) << dfs.timeMs
                << std::setw(16) << dijkstra.timeMs
                << std::setw(10) << (rowValid ? "YES" : "NO")
                << "\n";
        }
    }

    std::cout << std::string(78, '-') << "\n";

    // Зберігаю всі результати експерименту у CSV.
    saveAuditBenchmarkCSV(results, "audit_benchmark.csv");

    std::cout << "\nBenchmark completed: " << results.size() << " results\n";
    std::cout << "Validation: " << (allValid ? "ALL PASSED" : "FAILED") << "\n";
    std::cout << "Saved to audit_benchmark.csv\n";
    std::cout << "Memory values: theoretical estimates (bytes)\n";
}
