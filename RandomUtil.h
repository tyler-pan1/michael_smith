#ifndef RANDOMUTIL_H
#define RANDOMUTIL_H

#include <vector>

namespace RandomUtil {
    // returns a random int in [min, max]
    // requires: min <= max, and max - min < 32768
    int randIntRange(int min, int max);

    // returns an int corresponding to a
    // index in vec based on the weight corresponding
    // to the index in the vector
    // requires: vec is not empty, elements in vec >= 0,
    // totalweight in vec > 0
    int pickWeightedIndex(const std::vector<int>& vec);
}

#endif