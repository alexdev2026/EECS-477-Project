#include "DataGenerator.hpp"
#include <fstream>
#include <iostream>
#include <random>
#include <algorithm>
#include <numeric> // For std::iota

void DataGenerator::generateFile(const std::string& filename, size_t n, DistributionType type) {
    std::ofstream outFile("data/" + filename);
    if (!outFile.is_open()) {
        std::cerr << "Error: Could not open file for writing: " << filename << std::endl;
        return;
    }

    std::cout << "Generating " << n << " items for " << filename << "..." << std::endl;

    std::random_device rd;
    std::mt19937 gen(rd());

    switch (type) {
        case UNIFORM_RANDOM: {
            std::uniform_int_distribution<> dist(0, 100000);
            for (size_t i = 0; i < n; ++i) outFile << dist(gen) << "\n";
            break;
        }
        case SORTED: {
            for (size_t i = 0; i < n; ++i) outFile << i << "\n";
            break;
        }
        case REVERSE_SORTED: {
            for (size_t i = 0; i < n; ++i) outFile << (n - i) << "\n";
            break;
        }
        case REAL_WORLD_LATENCY: {
            std::lognormal_distribution<> dist(4.0, 1.0); 
            for (size_t i = 0; i < n; ++i) {
                int val = static_cast<int>(dist(gen));
                outFile << (val > 0 ? val : 1) << "\n";
            }
            break;
        }
    }

    outFile.close();
    std::cout << "Done." << std::endl;
}

void DataGenerator::generateAdversarialFile(const std::string& filename, size_t n, unsigned int seed) {
    std::ofstream outFile("data/" + filename);
    if (!outFile.is_open()) return;
    
    std::cout << "Generating Adversarial " << n << " items (Seed " << seed << ")..." << std::endl;

    // 1. Reset RNG to the KNOWN seed to predict the future
    std::srand(seed);

    // 2. Track logical positions
    // positions[i] = "Where is the i-th element of the current sub-array located in the real array?"
    std::vector<int> result(n);
    std::vector<int> positions(n);
    std::iota(positions.begin(), positions.end(), 0); // Fills with 0, 1, 2, ... n-1

    // 3. Simulate the recursion and plant "bad" values
    // We want to force the algorithm to pick the LARGEST element as pivot every time,
    // assuming we are looking for the k=1 (smallest) element. 
    // This forces the partition to put N-1 elements on the left side, causing O(N^2).
    for (size_t i = 0; i < n; i++) {
        size_t currentSize = n - i;
        
        // Predict the random offset the algorithm will choose
        int randOffset = std::rand() % currentSize;

        // The algorithm swaps the pivot candidate to the end (rightmost)
        // We simulate that swap in our tracker
        std::swap(positions[randOffset], positions[currentSize - 1]);

        // The algorithm will use the element at positions[currentSize - 1] as the pivot.
        // We place the LARGEST AVAILABLE value (n - 1 - i) there.
        // This ensures it is larger than everything else remaining.
        int realIndex = positions[currentSize - 1];
        result[realIndex] = (n - 1 - i); 
    }

    for (int x : result) {
        outFile << x << "\n";
    }
    outFile.close();
    std::cout << "Done." << std::endl;
}

std::vector<int> DataGenerator::loadFile(const std::string& filename) {
    std::vector<int> data;
    std::ifstream inFile("data/" + filename);
    
    if (!inFile.is_open()) return data;

    int value;
    while (inFile >> value) {
        data.push_back(value);
    }
    return data;
}