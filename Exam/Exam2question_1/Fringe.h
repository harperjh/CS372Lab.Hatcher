//
// File:    Fringe.h
// Purpose: Stand-alone functions that compute the fringe of a Tree.
//
// The fringe of a tree is the list of its leaves in level order
// (top level first, left to right within a level).
//
#pragma once

#include <list>
#include <queue>
#include "Tree.h"

//
// fringe
// Precondition:  t is a valid (possibly empty) Tree.
// Postcondition: Returns a list of the values stored in the leaves of t, in
//                level order, left to right. An empty tree has an empty
//                fringe. t is not modified.
//
// The list is returned by value: a reference to a local list would dangle once
// the function returns, and returning by value moves the list out without a copy.
//
template <typename T, typename Compare>
std::list<T> fringe(const Tree<T, Compare>& t)
{
    std::list<T> leaves;
    if (t.isEmpty()) return leaves;

    // Level-order walk: the queue holds the subtrees still to visit.
    // Copying a Tree only copies a shared_ptr, so this is cheap.
    std::queue<Tree<T, Compare>> pending;
    pending.push(t);

    while (!pending.empty()) {
        Tree<T, Compare> node = pending.front();
        pending.pop();

        if (node.isLeaf()) {
            leaves.push_back(node.root());
        } else {
            if (!node.left().isEmpty())  pending.push(node.left());
            if (!node.right().isEmpty()) pending.push(node.right());
        }
    }
    return leaves;
}

//
// hasSameFringe
// Precondition:  t1 and t2 are valid (possibly empty) Trees.
// Postcondition: Returns true if t1 and t2 have the same leaves in the same
//                level order, otherwise false. Neither tree is modified.
//                The trees may use different comparators.
//
template <typename T, typename C1, typename C2>
bool hasSameFringe(const Tree<T, C1>& t1, const Tree<T, C2>& t2)
{
    return fringe(t1) == fringe(t2);
}
