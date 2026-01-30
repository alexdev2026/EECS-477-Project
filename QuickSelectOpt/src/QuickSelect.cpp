#include "QuickSelect.hpp"
#include <cstdlib>
#include <iostream>
#include <algorithm>
#include <utility>
#include <cmath> // For std::log2

long long QuickSelect::comparisonCount = 0;

void QuickSelect::resetComparisonCount() {
    comparisonCount = 0;
}

long long QuickSelect::getComparisonCount() {
    return comparisonCount;
}

// Shared Helper: Median of small group
int QuickSelect::findMedianOfGroup(std::vector<int>& arr, int left, int right) {
    std::sort(arr.begin() + left, arr.begin() + right + 1);
    return arr[left + (right - left) / 2];
}

// ==========================================
// 1. RANDOMIZED QUICKSELECT
// ==========================================

int QuickSelect::findKthSmallestRandom(std::vector<int>& data, int k) {
    if (k < 1 || k > data.size()) return -1; 
    return quickSelectRandom(data, 0, data.size() - 1, k - 1);
}

int QuickSelect::quickSelectRandom(std::vector<int>& arr, int left, int right, int k) {
    if (left == right) return arr[left];

    int pivotIndex = left + rand() % (right - left + 1);
    
    // Uses standard 2-way partition (Fast but vulnerable)
    pivotIndex = partition2Way(arr, left, right, pivotIndex);

    if (k == pivotIndex) {
        return arr[k];
    } else if (k < pivotIndex) {
        return quickSelectRandom(arr, left, pivotIndex - 1, k);
    } else {
        return quickSelectRandom(arr, pivotIndex + 1, right, k);
    }
}

// ==========================================
// 2. UNOPTIMIZED MEDIAN OF MEDIANS
// ==========================================

int QuickSelect::findKthSmallestMoM_Unopt(std::vector<int>& data, int k) {
    if (k < 1 || k > data.size()) return -1;
    return quickSelectMoM_Unopt(data, 0, data.size() - 1, k - 1);
}

int QuickSelect::quickSelectMoM_Unopt(std::vector<int>& arr, int left, int right, int k) {
    if (left == right) return arr[left];

    int pivotValue = getPivotMoM_Unopt(arr, left, right);

    // Find first index of pivot
    int pivotIndex = -1;
    for(int i = left; i <= right; ++i) {
        if(arr[i] == pivotValue) {
            pivotIndex = i;
            break;
        }
    }
    
    // Uses 2-way partition
    pivotIndex = partition2Way(arr, left, right, pivotIndex);

    if (k == pivotIndex) {
        return arr[k];
    } else if (k < pivotIndex) {
        return quickSelectMoM_Unopt(arr, left, pivotIndex - 1, k);
    } else {
        return quickSelectMoM_Unopt(arr, pivotIndex + 1, right, k);
    }
}

int QuickSelect::getPivotMoM_Unopt(std::vector<int>& arr, int left, int right) {
    int n = right - left + 1;
    if (n <= 5) return findMedianOfGroup(arr, left, right);

    int medianIndex = left;
    for (int i = left; i <= right; i += 5) {
        int groupRight = std::min(i + 4, right);
        int medianVal = findMedianOfGroup(arr, i, groupRight);
        for (int j = i; j <= groupRight; j++) {
            if (arr[j] == medianVal) {
                std::swap(arr[medianIndex], arr[j]);
                break;
            }
        }
        medianIndex++;
    }
    return quickSelectMoM_Unopt(arr, left, medianIndex - 1, left + (medianIndex - left) / 2);
}

// ==========================================
// 3. OPTIMIZED MEDIAN OF MEDIANS (3-Way)
// ==========================================

int QuickSelect::findKthSmallestMoM_Opt(std::vector<int>& data, int k) {
    if (k < 1 || k > data.size()) return -1;
    return quickSelectMoM_Opt(data, 0, data.size() - 1, k - 1);
}

int QuickSelect::quickSelectMoM_Opt(std::vector<int>& arr, int left, int right, int k) {
    if (left >= right) return arr[left];

    int pivotValue = getPivotMoM_Opt(arr, left, right);

    int pivotIndex = -1;
    for(int i = left; i <= right; ++i) {
        if(arr[i] == pivotValue) {
            pivotIndex = i;
            break;
        }
    }
    
    // Uses 3-Way Partition
    std::pair<int, int> range = partition3Way(arr, left, right, pivotIndex);

    if (k >= range.first && k <= range.second) {
        return arr[k];
    } else if (k < range.first) {
        return quickSelectMoM_Opt(arr, left, range.first - 1, k);
    } else {
        return quickSelectMoM_Opt(arr, range.second + 1, right, k);
    }
}

int QuickSelect::getPivotMoM_Opt(std::vector<int>& arr, int left, int right) {
    int n = right - left + 1;
    if (n <= 5) return findMedianOfGroup(arr, left, right);

    int medianIndex = left;
    for (int i = left; i <= right; i += 5) {
        int groupRight = std::min(i + 4, right);
        int medianVal = findMedianOfGroup(arr, i, groupRight);
        for (int j = i; j <= groupRight; j++) {
            if (arr[j] == medianVal) {
                std::swap(arr[medianIndex], arr[j]);
                break;
            }
        }
        medianIndex++;
    }
    return quickSelectMoM_Opt(arr, left, medianIndex - 1, left + (medianIndex - left) / 2);
}

// ==========================================
// 4. INTROSELECT (Hybrid)
// ==========================================

int QuickSelect::findKthSmallestIntroselect(std::vector<int>& data, int k) {
    if (k < 1 || k > data.size()) return -1;
    
    // Depth limit: 2 * log2(n)
    int depthLimit = 2 * static_cast<int>(std::log2(data.size()));
    
    return quickSelectIntro(data, 0, data.size() - 1, k - 1, depthLimit);
}

int QuickSelect::quickSelectIntro(std::vector<int>& arr, int left, int right, int k, int depthLimit) {
    if (left >= right) return arr[left];

    // FALLBACK: If recursion is too deep, switch to deterministic MoM
    if (depthLimit == 0) {
        return quickSelectMoM_Opt(arr, left, right, k);
    }

    // Otherwise use Random Pivot + 3-Way Partition
    int pivotIndex = left + rand() % (right - left + 1);
    
    std::pair<int, int> range = partition3Way(arr, left, right, pivotIndex);

    if (k >= range.first && k <= range.second) {
        return arr[k];
    } else if (k < range.first) {
        return quickSelectIntro(arr, left, range.first - 1, k, depthLimit - 1);
    } else {
        return quickSelectIntro(arr, range.second + 1, right, k, depthLimit - 1);
    }
}

// ==========================================
// PARTITION HELPERS
// ==========================================

int QuickSelect::partition2Way(std::vector<int>& arr, int left, int right, int pivotIndex) {
    int pivotValue = arr[pivotIndex];
    std::swap(arr[pivotIndex], arr[right]);
    int storeIndex = left;
    for (int i = left; i < right; i++) {
        comparisonCount++;
        if (arr[i] < pivotValue) {
            std::swap(arr[i], arr[storeIndex]);
            storeIndex++;
        }
    }
    std::swap(arr[storeIndex], arr[right]);
    return storeIndex;
}

std::pair<int, int> QuickSelect::partition3Way(std::vector<int>& arr, int left, int right, int pivotIndex) {
    int pivotValue = arr[pivotIndex];
    int lt = left;
    int gt = right;
    int i = left;

    while (i <= gt) {
        comparisonCount++;
        if (arr[i] < pivotValue) {
            std::swap(arr[i], arr[lt]);
            lt++;
            i++;
        } else if (arr[i] > pivotValue) {
            std::swap(arr[i], arr[gt]);
            gt--;
        } else {
            i++;
        }
    }
    return {lt, gt};
}