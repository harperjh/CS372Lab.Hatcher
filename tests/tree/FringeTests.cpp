//
// File:    FringeTests.cpp
// Purpose: Unit tests for isLeaf(), fringe() and hasSameFringe().
//
#include <gtest/gtest.h>
#include <functional>
#include <list>
#include "Fringe.h"

using IntTree = Tree<int>;

// Test: isLeaf() is true only for a non-empty node with no children.
// Precondition: an empty tree, a single node, and a node with children.
// Postcondition: only the single node is a leaf.
TEST(Fringe, IsLeaf) {
    IntTree empty;
    IntTree leaf{ 1 };
    IntTree parent{ 10, 5 };
    EXPECT_FALSE(empty.isLeaf());
    EXPECT_TRUE(leaf.isLeaf());
    EXPECT_FALSE(parent.isLeaf());
}

// Test: The fringe of an empty tree is empty.
TEST(Fringe, EmptyTree) {
    IntTree t;
    EXPECT_TRUE(fringe(t).empty());
}

// Test: A single-node tree is its own fringe.
TEST(Fringe, SingleNode) {
    IntTree t{ 7 };
    EXPECT_EQ(fringe(t), (std::list<int>{ 7 }));
}

// Test: Leaves come out in level order, left to right.
// Precondition: Tree {45,74,28,32,44,100}; with std::greater larger values
//               go left, so leaf 100 is on level 2 and leaf 44 on level 3.
// Postcondition: fringe is 100, 44.
TEST(Fringe, LevelOrder) {
    IntTree t{ 45, 74, 28, 32, 44, 100 };
    EXPECT_EQ(fringe(t), (std::list<int>{ 100, 44 }));
}

// Test: Trees with different shapes can have the same fringe.
// Precondition: a = (1, 10, 2); b puts 1 and 2 one level deeper.
// Postcondition: hasSameFringe(a, b) is true.
TEST(Fringe, DifferentShapesSameFringe) {
    IntTree leaf1{ 1 }, leaf2{ 2 };
    IntTree a(leaf1, 10, leaf2);
    IntTree b(IntTree(leaf1, 20, IntTree()), 30, IntTree(IntTree(), 40, leaf2));
    EXPECT_EQ(fringe(a), (std::list<int>{ 1, 2 }));
    EXPECT_EQ(fringe(b), (std::list<int>{ 1, 2 }));
    EXPECT_TRUE(hasSameFringe(a, b));
}

// Test: Same leaves in a different order are a different fringe.
TEST(Fringe, OrderMatters) {
    IntTree leaf1{ 1 }, leaf2{ 2 };
    IntTree a(leaf1, 10, leaf2);
    IntTree c(leaf2, 10, leaf1);
    EXPECT_FALSE(hasSameFringe(a, c));
}

// Test: Empty trees compare equal; empty vs non-empty do not.
TEST(Fringe, EmptyComparisons) {
    IntTree e1, e2, single{ 7 };
    EXPECT_TRUE(hasSameFringe(e1, e2));
    EXPECT_FALSE(hasSameFringe(e1, single));
}

// Test: The same values inserted in different orders.
TEST(Fringe, InsertionOrder) {
    IntTree s1{ 50, 30, 70 }, s2{ 50, 70, 30 };
    EXPECT_TRUE(hasSameFringe(s1, s2));
}

// Test: A std::less tree is the mirror image of a std::greater tree,
//       so its leaves come out in the opposite order.
TEST(Fringe, DifferentComparators) {
    IntTree g{ 50, 30, 70 };
    Tree<int, std::less<int>> l{ 50, 30, 70 };
    EXPECT_FALSE(hasSameFringe(g, l));
}
