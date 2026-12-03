#include "SearchLab.h"
#include <sstream>
#include <algorithm>
#include <stdexcept>
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <iomanip>

// --- Rule of Three Implementation ---
/**
 * Destructor for the `SearchLab` class.
 *
 * This destructor ensures proper cleanup of the resources used by the `SearchLab`
 * instance. It calls the `clearData` method to delete all dynamically allocated
 * `Product` objects and release any other resources owned by the instance.
 *
 * The destructor is responsible for:
 * - Deleting the objects stored in the `products_` vector to prevent memory leaks.
 * - Clearing the `products_` container.
 * - Resetting the `totalInsertComparisons_` counter to its initial state (0).
 *
 * This ensures that the `SearchLab` object is safely and completely destroyed,
 * avoiding resource leaks and leaving the heap in a clean state.
 */
SearchLab::~SearchLab() {
    clearData();
}

/**
 *
 */
void SearchLab::clearData() {
    for (Product* p : products_) {
        delete p; // CRITICAL: Explicitly delete the raw pointer
    }
    products_.clear();
    totalInsertComparisons_ = 0;
}

// --- Data Insertion and Sorting ---

/**
 * Inserts a Product pointer into the `products_` container in sorted order
 * based on the `ProductId` of the Product. Uses a linear search to determine
 * the correct insertion point and tracks the number of comparisons made
 * during the process.
 *
 * @param product A pointer to the Product object to be inserted. The ownership
 *                of the Product object is not transferred; it is assumed that
 *                the SearchLab class manages the memory of the inserted Product.
 */
void SearchLab::insertProduct(Product *product) {
    // We use linear search to find the insertion point and track the comparisons.
    auto it = products_.begin();
    
    // Linear search for insertion point
    while (it != products_.end()) {
        totalInsertComparisons_++; // Count the comparison
        if ((*it)->getProductId() >= product->getProductId()) {
            break;
        }
        ++it;
    }
    
    // Insert the product pointer at the found position
    products_.insert(it, product);
}

/**
 * Sorts the `products_` container in ascending order based on the `ProductId`
 * of each `Product` object. The sorting is performed using `std::sort` with a
 * custom comparator that also counts the number of comparisons made during the
 * sorting process.
 *
 * @return The total number of comparisons made during the sorting operation.
 */
long long SearchLab::batchSort() {
    long long comparisons = 0;
    
    // std::sort is typically O(N log N)
    std::sort(products_.begin(), products_.end(),
        [&comparisons](const Product* a, const Product* b) {
            comparisons++; // Count the comparison
            return a->getProductId() < b->getProductId();
        });
    return comparisons;
}

// --- Search Implementations ---

/**
 * Performs a linear search on the `products_` container to find a product with the given `targetId`.
 *
 * The method iterates through each product in the `products_` vector, performing
 * one comparison per element until a match is found or the end of the vector is reached.
 * If a product with the specified `targetId` is found, it is returned within a `SearchResult` object.
 * Otherwise, the method returns a `SearchResult` with a null `product` pointer and the number of comparisons made.
 *
 * @param targetId The product ID to search for in the `products_` container.
 * @return A `SearchResult` object containing the matched product (if found) and the number of comparisons performed.
 */
SearchResult SearchLab::linearSearch(const std::string& targetId) const {
    SearchResult result;
    result.comparisons = 0;

    for (const Product* p : products_) {
        // This is one comparison
        result.comparisons++;
        if (p->getProductId() == targetId) {
            result.product = p;
            return result; // Found the item
        }
    }
    // Item not found
    return result;
}

/**
 *
 */
SearchResult SearchLab::binarySearch(const std::string& targetId) const {
    SearchResult result;
    result.comparisons = 0;

    int low = 0;
    int high = products_.size() - 1;

    while (low <= high) {
        int mid = low + (high - low) / 2;
        const std::string& midId = products_[mid]->getProductId();

        // Comparison 1: Check if we found the target
        result.comparisons++;
        if (midId == targetId) {
            result.product = products_[mid];
            return result; // Found the item
        }

        // Comparison 2: Decide which half to search
        result.comparisons++;
        if (midId < targetId) {
            // Target is in the upper half
            low = mid + 1;
        } else {
            // Target is in the lower half
            high = mid - 1;
        }
    }
    // Item not found
    return result;
}

/**
 * @brief Executes a batch of search tests using both linear and binary search methods.
 *
 * This method runs a specified number of test iterations (`numRuns`) to analyze the
 * performance of both linear and binary search algorithms. Each test involves randomly
 * selecting a target product from the dataset and performing both search algorithms to
 * measure the number of comparisons made during each search. Additionally, this method
 * includes the cost of sorting the dataset (`batchSortCost`) into the results.
 *
 * @param numRuns The number of search tests to run in the batch. Must be greater than zero.
 * @param batchSortCost The number of comparisons needed to sort the dataset for binary search.
 *                      Represents the cost of preparing the dataset for binary search.
 * @return A BatchResult object containing metrics such as the total number of runs, average
 *         comparisons for linear and binary searches, total and average insertion comparisons,
 *         and the batch sorting cost.
 */
BatchResult SearchLab::runBatchTest(int numRuns, long long batchSortCost) const {
    if (products_.empty() || numRuns <= 0) {
        return {0, 0.0, 0.0, 0, 0.0, 0};
    }

    long long totalLinearComparisons = 0;
    long long totalBinaryComparisons = 0;
    
    // Perform searches by randomly selecting a product from the list
    for (int i = 0; i < numRuns; ++i) {
        // Generate a random index to select a product to search for
        int randomIndex = std::rand() % products_.size();
        std::string targetId = products_[randomIndex]->getProductId();

        // Run Linear Search
        SearchResult linear = linearSearch(targetId);
        totalLinearComparisons += linear.comparisons;

        // Run Binary Search (data must be sorted prior to calling this function)
        SearchResult binary = binarySearch(targetId);
        totalBinaryComparisons += binary.comparisons;
    }

    BatchResult result;
    result.totalRuns = numRuns;
    result.avgLinearComparisons = static_cast<double>(totalLinearComparisons) / numRuns;
    result.avgBinaryComparisons = static_cast<double>(totalBinaryComparisons) / numRuns;
    result.totalInsertComparisons = totalInsertComparisons_;
    result.avgInsertComparisons = totalInsertComparisons_ / static_cast<double>(products_.size());
    result.batchSortComparisons = batchSortCost;

    return result;
}