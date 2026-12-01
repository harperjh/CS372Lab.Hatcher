//
// File:    test_directed_cycle.cpp
// Purpose: Tests for hasDirectedCycle() on both the adjacency list and the
//          adjacency matrix graphs.
//
#include <iostream>
#include <string>
#include "AdjListGraph.hpp"
#include "AdjMatrixGraph.hpp"
#include "DirectedCycle.hpp"

static int passed = 0, failed = 0;
#define CHECK(c) do { if (c) ++passed; else { ++failed; \
    std::cerr << "  FAILED line " << __LINE__ << ": " #c "\n"; } } while (0)

template <template <class> class G>
void runTests(const std::string& name) {
    const int before = failed;

    // Empty graph and a single node: no cycle
    G<int> empty;
    CHECK(!hasDirectedCycle(empty));
    G<int> one;
    one.addNode(1);
    CHECK(!hasDirectedCycle(one));

    // Acyclic graph (a DAG). The diamond 1->2->4, 1->3->4 reaches 4 twice,
    // which is NOT a cycle: an undirected-style "seen before" check would
    // wrongly report one here.
    G<int> dag;
    dag.addEdge(1, 2); dag.addEdge(1, 3);
    dag.addEdge(2, 4); dag.addEdge(3, 4);
    dag.addEdge(4, 5); dag.addEdge(6, 5);
    CHECK(!hasDirectedCycle(dag));

    // A simple chain: acyclic
    G<int> chain;
    chain.addEdge(1, 2); chain.addEdge(2, 3); chain.addEdge(3, 4);
    CHECK(!hasDirectedCycle(chain));

    // Directed graph with a cycle 2 -> 3 -> 4 -> 2
    G<int> cyc;
    cyc.addEdge(1, 2); cyc.addEdge(2, 3);
    cyc.addEdge(3, 4); cyc.addEdge(4, 2);
    cyc.addEdge(4, 5);
    CHECK(hasDirectedCycle(cyc));

    // Two-node cycle 1 <-> 2
    G<int> twoWay;
    twoWay.addEdge(1, 2); twoWay.addEdge(2, 1);
    CHECK(hasDirectedCycle(twoWay));

    // Cycle in a part of the graph not reachable from the first node
    G<int> split;
    split.addEdge(1, 2);                 // acyclic part
    split.addEdge(7, 8); split.addEdge(8, 9); split.addEdge(9, 7);  // cycle
    CHECK(hasDirectedCycle(split));

    // Self loop: 3 -> 3
    G<int> selfLoop;
    selfLoop.addEdge(1, 2); selfLoop.addEdge(2, 3);
    selfLoop.addEdge(3, 3);
    CHECK(hasDirectedCycle(selfLoop));

    // A lone node with only a self loop
    G<int> lone;
    lone.addEdge(5, 5);
    CHECK(hasDirectedCycle(lone));

    // Removing the edge that closes the cycle makes it acyclic again
    cyc.deleteEdge(4, 2);
    CHECK(!hasDirectedCycle(cyc));

    // Non-int node type
    G<std::string> s;
    s.addEdge("A", "B"); s.addEdge("B", "C");
    CHECK(!hasDirectedCycle(s));
    s.addEdge("C", "A");
    CHECK(hasDirectedCycle(s));

    std::cout << (failed == before ? "  PASS  " : "  FAIL  ") << name << "\n";
}

int main() {
    std::cout << "hasDirectedCycle tests\n";
    runTests<AdjListGraph>("AdjListGraph");
    runTests<AdjMatrixGraph>("AdjMatrixGraph");
    std::cout << "\n" << passed << " checks passed, " << failed << " failed\n";
    return failed == 0 ? 0 : 1;
}
