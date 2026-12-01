#include <cassert>
#include <iostream>
#include <list>
#include "Fringe.h"
using T = Tree<int>;
int main(){
    T leaf1(T(),1,T()), leaf2(T(),2,T());
    T a(leaf1, 10, leaf2);
    T b(T(leaf1, 20, T()), 30, T(T(), 40, leaf2));
    T c(leaf2, 10, leaf1);
    T e, single{7};
    T big{45,74,28,32,44,100};

    assert(leaf1.isLeaf() && !a.isLeaf() && !e.isLeaf());
    assert(fringe(e).empty());
    assert(fringe(single) == std::list<int>{7});
    assert(fringe(a) == (std::list<int>{1,2}));
    assert(fringe(b) == (std::list<int>{1,2}));
    assert(fringe(big) == (std::list<int>{100,44}));
    assert(hasSameFringe(a,b));
    assert(!hasSameFringe(a,c));
    assert(hasSameFringe(e,e));
    assert(!hasSameFringe(e,single));
    // Same values inserted in different orders -> different shapes
    T s1{50,30,70}, s2{50,70,30};
    assert(hasSameFringe(s1,s2));
    Tree<int, std::less<int>> lessTree{50,30,70};   // mirror image
    assert(!hasSameFringe(s1, lessTree));
    std::cout << "All fringe tests passed\n";
}
