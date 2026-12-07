#ifndef RANDOMUTIL_H
#define RANDOMUTIL_H

#include <vector>
/*
RandomUtil (namespace)
Author: Tyler (all functions)

Groups functions useful for random generation, adapting FEHRandom into
functions with easier usability.

Sources: 
    https://u.osu.edu/fehproteus/programming-syntax/random/
    https://www.w3schools.com/cpp/cpp_vectors.asp
    https://www.geeksforgeeks.org/cpp/namespace-in-c/
    https://en.cppreference.com/cpp/header/stdexcept
*/
namespace RandomUtil {
    /*
    returns a random int in [min, max]
    requires: 
        min <= max, and max - min < 32768
    ensures:
        (assuming FEHRandom distribution is uniform) 
        returns an int uniformly distributed between [min, max]
    */
    int randIntRange(int min, int max);

    /*
    returns an int corresponding to a
    index in vec based on the weight corresponding
    to the index in the vector
    requires: 
        vec is not empty 
        for r in vec, r >= 0
        total weight in vec > 0
    ensures:
        returns 0 <= index < vec.size()
        index is returned (vec.at(index)/sum of all elements in vec) of the time
    */
    int pickWeightedIndex(const std::vector<int>& vec);
}

#endif