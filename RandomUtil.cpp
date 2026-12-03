#include "RandomUtil.h"
#include "FEHRandom.h"
#include <vector>
#include <stdexcept>

int RandomUtil::randIntRange(int min, int max) {
    if (max - min >= 32768) {
        throw std::logic_error("randIntRange: range too large (max-min < 32768)");
    }
    if (min > max) {
        throw std::logic_error("randIntRange: min greater than max");
    }
    return min + Random.RandInt() % (max - min + 1);
}

int RandomUtil::pickWeightedIndex(const std::vector<int>& vec) {
    int totalWeight = 0;
    if (vec.empty()) {
        throw std::logic_error("cannot pickWeightedIndex on empty vector");
    }
    for (int weight : vec) {
        if (weight < 0) {
            throw std::logic_error("weights cannot be negative");
        }
        totalWeight += weight;
    }
    if (totalWeight < 1) {
        throw std::logic_error("weights must add to at least 1");
    }
    int roll = randIntRange(1, totalWeight); // [1, totalWeight]
    totalWeight = 0;
    for (int i = 0; i < static_cast<int>(vec.size()); i++) {
        totalWeight += vec.at(i);
        if (roll <= totalWeight) return i;
    }
    throw std::logic_error("weight function malfunction: reached end without return");
}