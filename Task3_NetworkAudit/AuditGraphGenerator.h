#pragma once

#include "AuditGraph.h"

#include <random>
#include <vector>
#include <numeric>
#include <algorithm>
#include <stdexcept>
#include <limits>
#include <utility>

// Визначаю тип щільності графа.
enum class AuditGraphType
{
    Sparse,
    Dense
};

// Генерую випадковий неорієнтований зважений граф.
inline AuditGraph generateAuditGraph(int vertices, AuditGraphType type, unsigned int seed)
{
    // Перевіряю коректність кількості вершин.
    if (vertices < 0)
    {
        throw std::invalid_argument("Negative vertex count");
    }

    AuditGraph graph(vertices);

    // Повертаю порожній граф або граф з однією вершиною.
    if (vertices <= 1)
    {
        return graph;
    }

    // Використовую фіксоване зерно для відтворюваності.
    std::mt19937 generator(seed);
    std::uniform_int_distribution<int> weightDistribution(1, 100);

    // Обчислюю максимально можливу кількість ребер.
    long long maxEdges = 1LL * vertices * (vertices - 1) / 2;

    long long targetEdges = 0;

    if (type == AuditGraphType::Sparse)
    {
        // Створюю розріджений граф із приблизно двома ребрами на вершину.
        targetEdges = std::min(maxEdges, 2LL * vertices);
    }
    else
    {
        // Створюю щільний граф із приблизно 40% можливих ребер.
        targetEdges = maxEdges * 40 / 100;
    }

    // Забезпечую можливість зв'язного графа для експериментів.
    targetEdges = std::max(targetEdges, static_cast<long long>(vertices - 1));

    // Створюю випадковий порядок вершин.
    std::vector<int> order(vertices);
    std::iota(order.begin(), order.end(), 0);
    std::shuffle(order.begin(), order.end(), generator);

    // Формую випадкове остовне дерево для зв'язності графа.
    for (int i = 1; i < vertices; i++)
    {
        std::uniform_int_distribution<int> parentDistribution(0, i - 1);

        int from = order[i];
        int to = order[parentDistribution(generator)];
        int weight = weightDistribution(generator);

        graph.addEdge(from, to, weight);
    }

    // Додаю випадкові ребра до заданої щільності.
    std::uniform_int_distribution<int> vertexDistribution(0, vertices - 1);

    while (graph.getEdgeCount() < targetEdges)
    {
        int from = vertexDistribution(generator);
        int to = vertexDistribution(generator);

        if (from == to || graph.hasEdge(from, to))
        {
            continue;
        }

        int weight = weightDistribution(generator);
        graph.addEdge(from, to, weight);
    }

    return graph;
}