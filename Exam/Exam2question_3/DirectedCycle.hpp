//
// File:    DirectedCycle.hpp
// Purpose: Detect a cycle in a directed Graph<T> with a depth-first traversal.
//
#pragma once

#include "Graph.hpp"

#include <algorithm>
#include <vector>

namespace detail {

// Colors used during the depth-first traversal.
//   White: not visited yet
//   Gray:  on the current DFS path (visit started, not finished)
//   Black: finished; every node reachable from it has been explored
enum class Color { White, Gray, Black };

// Visits vertex v and everything reachable from it.
// Returns true as soon as an edge leads back to a Gray vertex (a back edge),
// because that vertex is an ancestor of v on the current path: a cycle.
template <typename T>
bool dfsFindsCycle(Graph<T>& g, const std::vector<T>& nodes,
                   std::vector<Color>& color, int v)
{
    color[v] = Color::Gray;

    for (const T& neighbor : g.neighbors(nodes[v])) {
        int w = static_cast<int>(std::find(nodes.begin(), nodes.end(), neighbor) - nodes.begin());
        if (w >= static_cast<int>(nodes.size())) continue;

        if (color[w] == Color::Gray) {
            return true;                       // back edge (includes a self loop v -> v)
        }
        if (color[w] == Color::White && dfsFindsCycle(g, nodes, color, w)) {
            return true;
        }
        // Black: already fully explored, no cycle through it from here
    }

    color[v] = Color::Black;
    return false;
}

} // namespace detail

//
// hasDirectedCycle
// Precondition:  aDirectedGraph is a valid directed graph (possibly empty).
// Postcondition: Returns true if the graph contains a directed cycle,
//                including a self loop (an edge from a node to itself);
//                otherwise false. The graph is not changed.
//
// A depth-first traversal is started from every unvisited node, so cycles in
// parts of the graph that are not reachable from the first node are found too.
//
template <typename T>
bool hasDirectedCycle(Graph<T>& aDirectedGraph)
{
    const std::vector<T> nodes = aDirectedGraph.getNodes();
    std::vector<detail::Color> color(nodes.size(), detail::Color::White);

    for (int v = 0; v < static_cast<int>(nodes.size()); ++v) {
        if (color[v] == detail::Color::White &&
            detail::dfsFindsCycle(aDirectedGraph, nodes, color, v)) {
            return true;
        }
    }
    return false;
}
