//
// File:    test_shortest_path.cpp
// Purpose: Tests for shortestPath() on both the adjacency list and the
//          adjacency matrix graphs.
//
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>
#include "AdjListGraph.hpp"
#include "AdjMatrixGraph.hpp"
#include "ShortestPath.hpp"

static int passed = 0, failed = 0;
#define CHECK(c) do { if (c) ++passed; else { ++failed; \
    std::cerr << "  FAILED line " << __LINE__ << ": " #c "\n"; } } while (0)

template <class N>
bool throwsOutOfRange(Graph<N>& g, int a, int b) {
    try { shortestPath(g, a, b); }
    catch (const std::out_of_range&) { return true; }
    return false;
}

// True if every step of the path is an edge in the graph.
template <class N>
bool isRealPath(Graph<N>& g, const std::vector<int>& p) {
    std::vector<N> nodes = g.getNodes();
    for (size_t i = 0; i + 1 < p.size(); ++i)
        if (!g.adjacent(nodes[p[i]], nodes[p[i + 1]])) return false;
    return true;
}

template <template <class> class G>
void runTests(const std::string& name) {
    const int before = failed;

    // Vertices 0..9 added in order, so vertex number == node value.
    // Two shortest routes 0 -> 8 of 3 edges (0,1,2,8 and 0,3,7,8),
    // one longer route 0,1,9,6,5,8, and 4 can reach 0 but not the reverse.
    G<int> g;
    for (int i = 0; i < 10; ++i) g.addNode(i);
    g.addEdge(0, 1); g.addEdge(1, 2); g.addEdge(2, 8);
    g.addEdge(0, 3); g.addEdge(3, 7); g.addEdge(7, 8);
    g.addEdge(1, 9); g.addEdge(9, 6); g.addEdge(6, 5); g.addEdge(5, 8);
    g.addEdge(4, 0);

    std::vector<int> p = shortestPath(g, 0, 8);
    CHECK(p.size() == 4);                       // 3 edges, not the 5-edge route
    CHECK(p.front() == 0 && p.back() == 8);
    CHECK(isRealPath(g, p));

    CHECK((shortestPath(g, 0, 7) == std::vector<int>{0, 3, 7}));   // only route
    CHECK((shortestPath(g, 0, 1) == std::vector<int>{0, 1}));      // one edge
    CHECK((shortestPath(g, 5, 5) == std::vector<int>{5}));         // start == destination
    CHECK(shortestPath(g, 0, 4).empty());                          // edges are one-way
    CHECK(shortestPath(g, 8, 0).empty());                          // 8 has no out-edges
    CHECK(shortestPath(g, 4, 8).size() == 5);                      // 4,0,...,8

    // Out of range
    CHECK(throwsOutOfRange(g, -1, 3));
    CHECK(throwsOutOfRange(g, 0, 10));
    CHECK(throwsOutOfRange(g, 10, 10));

    // A cycle must not loop forever
    G<int> c;
    c.addEdge(0, 1); c.addEdge(1, 2); c.addEdge(2, 0); c.addNode(3);
    CHECK((shortestPath(c, 2, 1) == std::vector<int>{2, 0, 1}));
    CHECK(shortestPath(c, 0, 3).empty());

    // Non-int node type: vertex numbers are positions in getNodes()
    G<std::string> s;                 // nodes: A=0, B=1, C=2, D=3
    s.addEdge("A", "B"); s.addEdge("B", "C"); s.addEdge("A", "D"); s.addEdge("D", "C");
    std::vector<int> sp = shortestPath(s, 0, 2);
    CHECK(sp.size() == 3 && sp.front() == 0 && sp.back() == 2);
    CHECK(isRealPath(s, sp));

    // Empty graph: every vertex is out of range
    G<int> e;
    CHECK(throwsOutOfRange(e, 0, 0));

    std::cout << (failed == before ? "  PASS  " : "  FAIL  ") << name << "\n";
}

int main() {
    std::cout << "shortestPath tests\n";
    runTests<AdjListGraph>("AdjListGraph");
    runTests<AdjMatrixGraph>("AdjMatrixGraph");
    std::cout << "\n" << passed << " checks passed, " << failed << " failed\n";
    return failed == 0 ? 0 : 1;
}
