#include <iostream>
#include <vector>
#include <chrono>
#include <iomanip>
#include <functional>
#include "DataGenerator.hpp"
#include "QuickSelect.hpp"

const int NUM_TRIALS = 5; 

void runSingleTest(std::string algoName, std::vector<int>& originalData, int k, 
                   std::function<int(std::vector<int>&, int)> func) {
    
    long long totalTime = 0;
    long long totalComps = 0;
    int result = 0;

    for (int t = 0; t < NUM_TRIALS; t++) {
        std::vector<int> dataCopy = originalData;
        QuickSelect::resetComparisonCount();
        
        auto start = std::chrono::high_resolution_clock::now();
        result = func(dataCopy, k);
        auto end = std::chrono::high_resolution_clock::now();
        
        totalTime += std::chrono::duration_cast<std::chrono::microseconds>(end - start).count();
        totalComps += QuickSelect::getComparisonCount();
    }

    std::cout << std::left << std::setw(25) << algoName 
              << std::setw(15) << (totalTime / NUM_TRIALS)
              << std::setw(20) << (totalComps / NUM_TRIALS)
              << result << "\n";
}

void runBenchmark(std::string datasetName, int k_percentile) {
    std::cout << "\n--------------------------------------------------\n";
    std::cout << "Running Benchmark on: " << datasetName << "\n";
    std::cout << "Target: " << k_percentile << "th Percentile (p" << k_percentile << ")\n";
    std::cout << "--------------------------------------------------\n";

    std::vector<int> originalData = DataGenerator::loadFile(datasetName);
    if (originalData.empty()) {
        std::cerr << "Error: Dataset " << datasetName << " not found.\n";
        return;
    }

    int n = originalData.size();
    int k = (n * k_percentile) / 100;
    
    std::cout << std::left << std::setw(25) << "Algorithm" 
              << std::setw(15) << "Avg Time (us)" 
              << std::setw(20) << "Avg Comparisons" 
              << "Result Check" << "\n";
              
    runSingleTest("Randomized", originalData, k, QuickSelect::findKthSmallestRandom);
    runSingleTest("MoM Unoptimized", originalData, k, QuickSelect::findKthSmallestMoM_Unopt);
    runSingleTest("MoM Optimized (3-Way)", originalData, k, QuickSelect::findKthSmallestMoM_Opt);
    runSingleTest("Introselect", originalData, k, QuickSelect::findKthSmallestIntroselect);
}

int main() {
    // 1. Generate Standard Datasets (Uncomment if missing)
    // DataGenerator::generateFile("uniform_1m.txt", 1000000, UNIFORM_RANDOM);
    // DataGenerator::generateFile("sorted_1m.txt", 1000000, SORTED);
    // DataGenerator::generateFile("latency_1m.txt", 1000000, REAL_WORLD_LATENCY);

    // 2. Generate ADVERSARIAL Data (The Trap)
    // We use a smaller N (20k) because O(N^2) is extremely slow.
    const int ADVERSARY_N = 20000;
    const int SEED = 42; 
    DataGenerator::generateAdversarialFile("adversary_20k.txt", ADVERSARY_N, SEED);

    // 3. Run Standard Benchmarks
    runBenchmark("uniform_1m.txt", 50);
    runBenchmark("sorted_1m.txt", 50);
    runBenchmark("latency_1m.txt", 99);

    // 4. Run the ADVERSARIAL Benchmark
    std::cout << "\n==================================================\n";
    std::cout << "THE ADVERSARIAL TEST (N=" << ADVERSARY_N << ")\n";
    std::cout << "Predicting rand() to force O(N^2) behavior\n";
    std::cout << "==================================================\n";

    std::vector<int> advData = DataGenerator::loadFile("adversary_20k.txt");
    int k = 1; // Look for smallest element

    // TEST A: Randomized QuickSelect (Compromised)
    {
        long long totalTime = 0;
        // RESET SEED to match the generator. This simulates the attacker knowing the seed.
        std::srand(SEED); 
        std::vector<int> dataCopy = advData;
        
        auto start = std::chrono::high_resolution_clock::now();
        QuickSelect::findKthSmallestRandom(dataCopy, k);
        auto end = std::chrono::high_resolution_clock::now();
        
        std::cout << std::left << std::setw(25) << "Randomized (Compromised)" 
                  << std::chrono::duration_cast<std::chrono::microseconds>(end - start).count() 
                  << " us\n";
    }

    // TEST B: Introselect (Safe)
    {
        // Even if we reset the seed, Introselect should detect the depth issue
        std::srand(SEED); 
        std::vector<int> dataCopy = advData;
        
        auto start = std::chrono::high_resolution_clock::now();
        QuickSelect::findKthSmallestIntroselect(dataCopy, k);
        auto end = std::chrono::high_resolution_clock::now();
        
        std::cout << std::left << std::setw(25) << "Introselect (Safe)" 
                  << std::chrono::duration_cast<std::chrono::microseconds>(end - start).count() 
                  << " us\n";
    }

    return 0;
}