#pragma once

#include "WeightedGraph.h"

#include <random>
#include <stdexcept>
#include <algorithm>
#include <numeric>
#include <vector>
#include <utility>

// Генерую випадкові зважені графи для експериментів.
class WeightedGraphGenerator
{
public:

    // Створюю розріджений зв'язний граф.
    static WeightedGraph generateSparse(
        int vertices,
        unsigned int seed = 42)
    {
        if (vertices <= 0)
        {
            throw std::invalid_argument(
                "Vertex count must be positive");
        }

        WeightedGraph graph(vertices);
        std::mt19937 rng(seed);

        std::uniform_int_distribution<int> weightDist(1, 100);

        // Створюю випадкове остовне дерево для зв'язності графа.
        std::vector<int> order(vertices);
        std::iota(order.begin(), order.end(), 0);
        std::shuffle(order.begin(), order.end(), rng);

        for (int i = 1; i < vertices; i++)
        {
            std::uniform_int_distribution<int> parentDist(0, i - 1);

            int parent = order[parentDist(rng)];
            int current = order[i];

            graph.addEdge(parent, current, weightDist(rng));
        }

        // Додаю додаткові ребра, щоб отримати приблизно 2V ребер.
        long long maxEdges =
            1LL * vertices * (vertices - 1) / 2;

        long long targetEdges =
            std::min(2LL * vertices, maxEdges);

        long long currentEdges = vertices - 1;

        std::uniform_int_distribution<int> vertexDist(0, vertices - 1);

        while (currentEdges < targetEdges)
        {
            int from = vertexDist(rng);
            int to = vertexDist(rng);

            if (from == to || graph.hasEdge(from, to))
            {
                continue;
            }

            graph.addEdge(from, to, weightDist(rng));
            currentEdges++;
        }

        return graph;
    }

 
    // Створюю щільний зв'язний граф.
    static WeightedGraph generateDense(
        int vertices,
        unsigned int seed = 42)
    {
        if (vertices <= 0)
        {
            throw std::invalid_argument(
                "Vertex count must be positive");
        }

        WeightedGraph graph(vertices);
        std::mt19937 rng(seed);

        // Генерую випадкові ваги від 1 до 100.
        std::uniform_int_distribution<int> weightDist(1, 100);

        // Визначаю ймовірність появи додаткового ребра.
        std::bernoulli_distribution edgeDist(0.5);

        // Створюю ланцюг для забезпечення зв'язності графа.
        for (int i = 1; i < vertices; i++)
        {
            graph.addEdge(i - 1, i, weightDist(rng));
        }

        // Перебираю всі можливі пари вершин без повторень.
        for (int from = 0; from < vertices; from++)
        {
            for (int to = from + 1; to < vertices; to++)
            {
                // Пропускаю ребра, які вже створив у ланцюгу.
                if (to == from + 1)
                {
                    continue;
                }

                // Випадково додаю ребро з імовірністю 50%.
                if (edgeDist(rng))
                {
                    graph.addEdge(from, to, weightDist(rng));
                }
            }
        }

        return graph;
    }

};