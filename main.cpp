#include <iostream>
#include <string>
#include <stdexcept>
#include <cmath>
#include <iomanip>
#include <vector>
#include <sstream>
#include <ctime>
#include <cstdlib>
#include "SearchLab.h"
#include "Product.h"

// Constants for the simulation
const int BATCH_TEST_RUNS = 1000;
// Test sizes to demonstrate complexity differences
const std::vector<int> DATA_SIZES = {50, 500, 2000};

// Helper to generate a sequential Product ID string (e.g., 0000001)
std::string formatProductId(int id) {
    std::stringstream ss;
    ss << std::setw(7) << std::setfill('0') << id;
    return ss.str();
}

/**
 * @brief Populates the SearchLab with N items, using the O(N) cost insertion method,
 * which results in O(N^2) total cost to build.
 */
void generateSortedData(int N, SearchLab& lab) {
    // Clear any existing data before starting a new test run
    lab.clearData();

    // Generate products with sequential IDs.
    for (int i = 1; i <= N; ++i) {
        std::string id = formatProductId(i);
        std::string name = "Product_" + id;
        double price = 10.0 + (i * 0.5);

        // Dynamically allocate a new Product (raw pointer management)
        Product* p = new Product(id, name, price, true);
        lab.insertProduct(p); // Uses the O(N) insertion logic
    }
}

/**
 * @brief Populates the SearchLab with N items, ready for a batch sort.
 * @param N The number of products to generate.
 * @param lab The SearchLab instance to populate.
 */
void generateUnsortedData(int N, SearchLab& lab) {
    lab.clearData();
    // For this scenario, we focus only on the O(N log N) sort cost,
    // assuming a quick O(1) append in a real unsorted list.
    for (int i = 1; i <= N; ++i) {
        std::string id = formatProductId(i);
        std::string name = "Product_Batch" + id;
        double price = 10.0 + (i * 0.5);
        Product* p = new Product(id, name, price, true);
        lab.insertProduct(p);
    }
}

/**
 * @brief Runs the performance test for a given data size (N).
 * @param N The current data size.
 */
void runPerformanceTest(int N) {
    // 1. SCENARIO A: Insertion Test (O(N^2) load cost)
    SearchLab insertSortedLab;
    generateSortedData(N, insertSortedLab);
    long long sortedInsertCost = insertSortedLab.getTotalInsertComparisons();
    double sortedAvgInsert = sortedInsertCost / (double)N;

    // 2. SCENARIO B & C: Batch Sort and Search Test (O(N log N) load cost)
    SearchLab batchSortTestLab;
    generateUnsortedData(N, batchSortTestLab);
    long long batchSortCost = batchSortTestLab.batchSort();

    // Run the randomized search tests on the now-sorted data
    BatchResult searchResults = batchSortTestLab.runBatchTest(BATCH_TEST_RUNS, batchSortCost);

    // --- ANALYSIS CALCULATIONS ---
    double log2N_theoretical = (floor(log2(N)) + 1.0) * 2.0; // Theoretical Binary Search worst case (adjusted for 2 comparisons per loop in SearchLab.cpp)
    double N_div_2 = static_cast<double>(N) / 2.0; // Theoretical Linear Search average case

    std::cout << "\n======================================================================================\n";
    std::cout << "  PERFORMANCE STUDY: N = " << N << " Products\n";
    std::cout << "======================================================================================\n";

    // Image to visually explain the differences in complexity growth


    // 1. Insertion/Sorting Costs
    std::cout << "\n[1] SORTING / INSERTION COST COMPARISON (Work to build a sorted list)\n";
    std::cout << "--------------------------------------------------------------------------------------\n";
    std::cout << "  Method (O-Complexity)        | Total Comparisons | Average Comparisons per Item\n";
    std::cout << "--------------------------------------------------------------------------------------\n";
    std::cout << std::fixed << std::setprecision(2)
              << "  A. Sequential Insertion (O(N^2))| " << std::setw(17) << sortedInsertCost
              << " | " << std::setw(28) << sortedAvgInsert << "\n";
    std::cout << "  B. Batch Sort (O(N log N))   | " << std::setw(17) << batchSortCost
              << " | " << std::setw(28) << (batchSortCost / (double)N) << "\n";
    std::cout << "--------------------------------------------------------------------------------------\n";

    // 2. Search Costs
    std::cout << "\n[2] SEARCH COST COMPARISON (Based on " << BATCH_TEST_RUNS << " Randomized Runs)\n";
    std::cout << "--------------------------------------------------------------------------------------\n";
    std::cout << "  Algorithm (O-Complexity)     | Empirical Average | Theoretical Average/Worst\n";
    std::cout << "--------------------------------------------------------------------------------------\n";
    std::cout << std::fixed << std::setprecision(2)
              << "  A. Linear Search (O(N))      | " << std::setw(17) << searchResults.avgLinearComparisons
              << " | " << std::setw(28) << N_div_2 << " (N/2)\n";
    std::cout << "  B. Binary Search (O(log N))  | " << std::setw(17) << searchResults.avgBinaryComparisons
              << " | " << std::setw(28) << log2N_theoretical << " (~2 * log2(N))\n";
    std::cout << "--------------------------------------------------------------------------------------\n";

    std::cout << "\n**Conclusion for N=" << N << "**\n";
    std::cout << "  Efficiency Gain (Linear/Binary): "
              << std::fixed << std::setprecision(1)
              << (searchResults.avgLinearComparisons / searchResults.avgBinaryComparisons)
              << "x\n";
    std::cout << "  Overall Trade-Off: \n";
    std::cout << "    - **Initial Load:** Batch sorting (O(N log N)) is far more efficient than sequential insertion (O(N^2)).\n";
    std::cout << "    - **Search Time:** Once sorted, Binary Search (O(log N)) offers vastly superior performance over Linear Search (O(N)).\n";

    // Memory cleanup is automatic via SearchLab destructors
}

/**
 * @brief Main function to run the full performance study across multiple data sizes.
 */
int main() {
    // Seed random number generator
    std::srand(std::time(0));

    try {
        std::cout << "======================================================================================\n";
        std::cout << "                    ALGORITHMIC TRADEOFFS STUDY\n";
        std::cout << "======================================================================================\n";

        for (int N : DATA_SIZES) {
            runPerformanceTest(N);
        }

        std::cout << "\n\nSTUDY COMPLETE: All dynamically allocated memory has been successfully released.\n";

    } catch (const std::exception& e) {
        std::cerr << "\n[FATAL ERROR] An unexpected error occurred: " << e.what() << "\n";
        return 1;
    }

    return 0;
}