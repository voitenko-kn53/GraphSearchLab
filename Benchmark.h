#pragma once

#include "Graph.h"
#include "GraphSearch.h"
#include "GraphGenerator.h"
#include "SearchStats.h"

#include <iostream>
#include <fstream>
#include <chrono>
#include <vector>
#include <algorithm>
#include <iomanip>
#include <string>
#include <stdexcept>

inline bool isBenchmarkPathValid(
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

    int n = graph.getVertexCount();

    for (int vertex : path)
    {
        if (vertex < 0 || vertex >= n)
        {
            return false;
        }
    }

    for (size_t i = 1; i < path.size(); i++)
    {
        const auto& neighbors =
            graph.getNeighbors(path[i - 1]);

        if (std::find(
            neighbors.begin(),
            neighbors.end(),
            path[i]) == neighbors.end())
        {
            return false;
        }
    }

    return true;
}

// Вимірювання медіанного часу виконання алгоритму.
inline double measureTime(
    const Graph& graph,
    int start,
    int target,
    bool useBFS,
    int repetitions = 10)
{
    if (repetitions <= 0)
    {
        throw std::invalid_argument(
            "Repetitions must be positive"
        );
    }

    std::vector<double> times;
    times.reserve(repetitions);

    for (int i = 0; i < repetitions; i++)
    {
        auto begin = std::chrono::steady_clock::now();

        auto path = useBFS
            ? BFS(graph, start, target)
            : DFS(graph, start, target);

        auto end = std::chrono::steady_clock::now();

        double elapsed =
            std::chrono::duration<double, std::milli>(
                end - begin
            ).count();

        times.push_back(elapsed);
    }

    std::sort(times.begin(), times.end());

    int middle = repetitions / 2;

    if (repetitions % 2 == 0)
    {
        return (
            times[middle - 1] + times[middle]
            ) / 2.0;
    }

    return times[middle];
}

// Проведення експериментів і збереження результатів.
inline void runBenchmark()
{
    std::vector<int> sizes = {
        100, 500, 1000, 2000, 5000
    };

    std::ofstream csv("benchmark_results.csv");

    if (!csv.is_open())
    {
        throw std::runtime_error(
            "Cannot create benchmark_results.csv"
        );
    }

    csv << "Vertices,Edges,Type,Algorithm,"
        << "TimeMs,Visited,QueueDepth,PathLength,Valid\n";

    csv << std::fixed << std::setprecision(6);
    std::cout << std::fixed << std::setprecision(6);

    std::cout << "\n--- BFS vs DFS BENCHMARK ---\n";

    std::cout
        << std::left
        << std::setw(8) << "V"
        << std::setw(10) << "E"
        << std::setw(10) << "Type"
        << std::setw(12) << "Algorithm"
        << std::setw(14) << "Time(ms)"
        << std::setw(12) << "Visited"
        << std::setw(15) << "Queue/Depth"
        << std::setw(12) << "PathLen"
        << "Valid\n";

    for (int vertices : sizes)
    {
        for (int type = 0; type < 2; type++)
        {
            int edges = (type == 0)
                ? vertices * 2
                : vertices * 20;

            int maxEdges =
                vertices * (vertices - 1) / 2;

            edges = std::min(edges, maxEdges);

            Graph graph = generateGraph(
                vertices, edges, 42
            );

            int start = 0;
            int target = vertices - 1;

            for (int algorithm = 0; algorithm < 2; algorithm++)
            {
                bool useBFS = (algorithm == 0);

                SearchStats stats;

                auto path = useBFS
                    ? BFS(graph, start, target, &stats)
                    : DFS(graph, start, target, &stats);

                double time = measureTime(
                    graph, start, target, useBFS
                );

                bool valid = isBenchmarkPathValid(
                    graph, path, start, target
                );
                int pathLength = path.empty()
                    ? -1
                    : static_cast<int>(path.size()) - 1;

                size_t memoryMetric = useBFS
                    ? stats.maxQueueSize
                    : stats.maxRecursionDepth;

                const char* status = valid
                    ? "YES"
                    : (path.empty() ? "NO PATH" : "INVALID");

                const char* graphType =
                    type == 0 ? "Sparse" : "Dense";

                const char* algorithmName =
                    useBFS ? "BFS" : "DFS";

                // Виведення результату в консоль.
                std::cout
                    << std::left
                    << std::setw(8) << vertices
                    << std::setw(10) << edges
                    << std::setw(10) << graphType
                    << std::setw(12) << algorithmName
                    << std::setw(14) << time
                    << std::setw(12) << stats.visitedCount
                    << std::setw(15) << memoryMetric
                    << std::setw(12) << pathLength
                    << status << "\n";

                // Запис того самого результату у CSV.
                csv
                    << vertices << ","
                    << edges << ","
                    << graphType << ","
                    << algorithmName << ","
                    << time << ","
                    << stats.visitedCount << ","
                    << memoryMetric << ","
                    << pathLength << ","
                    << status << "\n";
            }
        }
    }

    csv.close();

    std::cout
        << "\nResults saved to benchmark_results.csv\n";
}