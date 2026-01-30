#pragma once
#include <vector>
#include <algorithm>
#include <utility> // For std::pair

class QuickSelect {
public:
    // ==========================================
    // Public Interface
    // ==========================================

    // 1. Randomized QuickSelect (Standard)
    static int findKthSmallestRandom(std::vector<int>& data, int k);

    // 2. Unoptimized MoM (Vulnerable to duplicates)
    static int findKthSmallestMoM_Unopt(std::vector<int>& data, int k);

    // 3. Optimized MoM (3-Way Partition - Handles duplicates)
    static int findKthSmallestMoM_Opt(std::vector<int>& data, int k);

    // 4. Introselect (Hybrid: Random + Fallback to MoM)
    static int findKthSmallestIntroselect(std::vector<int>& data, int k);

    // Analysis Helpers
    static long long getComparisonCount();
    static void resetComparisonCount();

private:
    static long long comparisonCount;

    // --- Helpers ---
    static int findMedianOfGroup(std::vector<int>& arr, int left, int right);
    static int partition2Way(std::vector<int>& arr, int left, int right, int pivotIndex);
    static std::pair<int, int> partition3Way(std::vector<int>& arr, int left, int right, int pivotIndex);

    // --- Implementation Workers ---
    static int quickSelectRandom(std::vector<int>& arr, int left, int right, int k);
    
    static int quickSelectMoM_Unopt(std::vector<int>& arr, int left, int right, int k);
    static int getPivotMoM_Unopt(std::vector<int>& arr, int left, int right);

    static int quickSelectMoM_Opt(std::vector<int>& arr, int left, int right, int k);
    static int getPivotMoM_Opt(std::vector<int>& arr, int left, int right);

    static int quickSelectIntro(std::vector<int>& arr, int left, int right, int k, int depthLimit);
};