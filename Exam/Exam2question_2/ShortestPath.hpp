//
// File:    ShortestPath.hpp
// Purpose: Breadth-first search shortest path (fewest edges) in a Graph<T>.
//
// Vertex numbering: vertex i is the i-th node returned by aGraph.getNodes(),
// so the valid vertex range is 0 .. getNodes().size() - 1.
//
#pragma once

#include "Graph.hpp"

#include <algorithm>
#include <queue>
#include <stdexcept>
#include <vector>

//
// shortestPath
// Precondition:  aGraph is a valid graph; start and destination are vertex
//                numbers in the range 0 .. getNodes().size() - 1.
// Postcondition: Returns one shortest path (fewest edges) from start to
//                destination, both endpoints included, e.g. {0, 3, 7, 8}.
//                Returns {start} if start == destination, and an empty vector
//                if destination cannot be reached. The graph is not changed.
// Throws:        std::out_of_range if start or destination is out of range.
//
template <typename T>
std::vector<int> shortestPath(Graph<T>& aGraph, int start, int destination)
{
    const std::vector<T> nodes = aGraph.getNodes();
    const int n = static_cast<int>(nodes.size());

    if (start < 0 || start >= n || destination < 0 || destination >= n) {
        throw std::out_of_range("shortestPath: vertex out of range");
    }
    if (start == destination) {
        return { start };
    }

    // Maps a node value back to its vertex number.
    auto indexOf = [&nodes](const T& value) {
        return static_cast<int>(std::find(nodes.begin(), nodes.end(), value) - nodes.begin());
    };

    std::vector<bool> visited(n, false);   // visited structure
    std::vector<int>  parent(n, -1);       // predecessor structure
    std::queue<int>   frontier;            // BFS queue

    visited[start] = true;
    frontier.push(start);

    bool found = false;
    while (!frontier.empty() && !found) {
        int current = frontier.front();
        frontier.pop();

        for (const T& neighbor : aGraph.neighbors(nodes[current])) {
            int next = indexOf(neighbor);
            if (next >= n || visited[next]) continue;

            visited[next] = true;
            parent[next]  = current;
            if (next == destination) {     // BFS reaches it first by a shortest path
                found = true;
                break;
            }
            frontier.push(next);
        }
    }

    if (!found) {
        return {};
    }

    // Rebuild the path by following predecessors back from the destination.
    std::vector<int> path;
    for (int v = destination; v != -1; v = parent[v]) {
        path.push_back(v);
    }
    std::reverse(path.begin(), path.end());
    return path;
}
