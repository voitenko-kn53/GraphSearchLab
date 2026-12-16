#pragma once

#include "Graph.h"
#include <random>
#include <stdexcept>
#include <unordered_set>
#include <cstdint>

inline Graph generateGraph(
    int vertices,
    int edges,
    unsigned int seed = 42)
{
    if (vertices < 0 || edges < 0)
    {
        throw std::invalid_argument("Negative graph size");
    }

    long long maxEdges = 1LL * vertices * (vertices - 1) / 2;

    if (edges > maxEdges)
    {
        throw std::invalid_argument("Too many edges");
    }

    Graph graph(vertices);

    std::mt19937 rng(seed);

    if (vertices == 0)
    {
        return graph;
    }

    std::uniform_int_distribution<int> dist(0, vertices - 1);

    std::unordered_set<std::uint64_t> usedEdges;

    while (static_cast<int>(usedEdges.size()) < edges)
    {
        int u = dist(rng);
        int v = dist(rng);

        if (u == v)
        {
            continue;
        }

        if (u > v)
        {
            std::swap(u, v);
        }

        std::uint64_t key =
            (static_cast<std::uint64_t>(u) << 32) |
            static_cast<std::uint32_t>(v);

        if (usedEdges.insert(key).second)
        {
            graph.addEdge(u, v);
        }
    }

    return graph;
}
