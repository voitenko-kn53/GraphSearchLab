#pragma once

#include "AuditGraph.h"

#include <vector>
#include <queue>
#include <stack>

// Зберігаю знайдені компоненти зв'язності.
struct ComponentsResult
{
    std::vector<std::vector<int>> components;
    int count = 0;
};

// Знаходжу компоненти зв'язності обходом у ширину.
inline ComponentsResult findComponentsBFS(const AuditGraph& graph)
{
    int vertices = graph.getVertexCount();

    std::vector<bool> visited(vertices, false);
    ComponentsResult result;

    // Перевіряю кожну вершину як можливий початок компоненти.
    for (int start = 0; start < vertices; start++)
    {
        if (visited[start])
        {
            continue;
        }

        std::vector<int> component;
        std::queue<int> q;

        visited[start] = true;
        q.push(start);

        // Обходжу всі вершини поточної компоненти.
        while (!q.empty())
        {
            int vertex = q.front();
            q.pop();

            component.push_back(vertex);

            for (const auto& edge : graph.getNeighbors(vertex))
            {
                int neighbor = edge.first;

                if (!visited[neighbor])
                {
                    visited[neighbor] = true;
                    q.push(neighbor);
                }
            }
        }

        // Зберігаю знайдену компоненту.
        result.components.push_back(component);
    }

    result.count = static_cast<int>(result.components.size());

    return result;
}

// Знаходжу компоненти зв'язності обходом у глибину.
inline ComponentsResult findComponentsDFS(const AuditGraph& graph)
{
    int vertices = graph.getVertexCount();

    std::vector<bool> visited(vertices, false);
    ComponentsResult result;

    // Перевіряю кожну вершину як можливий початок компоненти.
    for (int start = 0; start < vertices; start++)
    {
        if (visited[start])
        {
            continue;
        }

        std::vector<int> component;
        std::stack<int> st;

        visited[start] = true;
        st.push(start);

        // Обходжу всі вершини поточної компоненти.
        while (!st.empty())
        {
            int vertex = st.top();
            st.pop();

            component.push_back(vertex);

            for (const auto& edge : graph.getNeighbors(vertex))
            {
                int neighbor = edge.first;

                if (!visited[neighbor])
                {
                    visited[neighbor] = true;
                    st.push(neighbor);
                }
            }
        }

        // Зберігаю знайдену компоненту.
        result.components.push_back(component);
    }

    result.count = static_cast<int>(result.components.size());

    return result;
}