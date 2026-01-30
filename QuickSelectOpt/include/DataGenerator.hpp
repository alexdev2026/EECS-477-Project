#pragma once
#include <vector>
#include <string>

enum DistributionType {
    UNIFORM_RANDOM,
    SORTED,
    REVERSE_SORTED,
    REAL_WORLD_LATENCY // Log-normal distribution
};

class DataGenerator {
public:
    // Generates a dataset and writes it to a file
    static void generateFile(const std::string& filename, size_t n, DistributionType type);

    // Generates a "Killer" dataset designed to break Randomized QuickSelect
    static void generateAdversarialFile(const std::string& filename, size_t n, unsigned int seed);

    // Reads a dataset from a file into memory
    static std::vector<int> loadFile(const std::string& filename);
};