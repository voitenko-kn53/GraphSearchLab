#pragma once

#include "AuditGraph.h"

#include <vector>

// Знаходжу всі ізольовані вершини мережі.
inline std::vector<int> findIsolatedVertices(const AuditGraph& graph)
{
    std::vector<int> isolatedVertices;

    // Перевіряю кожну вершину на відсутність з'єднань.
    for (int vertex = 0; vertex < graph.getVertexCount(); vertex++)
    {
        if (graph.isIsolated(vertex))
        {
            isolatedVertices.push_back(vertex);
        }
    }

    return isolatedVertices;
}