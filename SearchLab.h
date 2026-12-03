#ifndef SEARCH_LAB_SEARCHLAB_H
#define SEARCH_LAB_SEARCHLAB_H

#include "Product.h"
#include <vector>
#include <string>
#include <stdexcept>

/**
 *
 */
struct SearchResult;

/**
 * @struct BatchResult
 * Represents the results of a batch test for analyzing search and insertion performance.
 *
 * This structure is used to store and report aggregated data, including the number of runs,
 * average search/comparison metrics, and total batch sort comparisons, across multiple test cases.
 *
 * Members:
 * - totalRuns: The total number of searches or runs performed in the batch test.
 * - avgLinearComparisons: The average number of comparisons made during linear searches.
 * - avgBinaryComparisons: The average number of comparisons made during binary searches.
 * - totalInsertComparisons: The total number of comparisons performed during insert operations in the batch.
 * - avgInsertComparisons: The average number of comparisons per insertion calculated over all insert operations.
 * - batchSortComparisons: The total number of comparisons required for sorting during a batch test.
 */
struct BatchResult {
    int totalRuns = 0; /**
     *
     */
    double avgLinearComparisons = 0.0;
    /**
     * @brief Represents the average number of comparisons made during binary
     *        search operations over a batch of tests.
     *
     * This variable is used to store the calculated average count of comparisons
     * required to perform binary search on a dataset within a batch test. It is
     * computed as the total number of binary comparisons divided by the number
     * of test runs in the batch.
     */
    double avgBinaryComparisons = 0.0;
    long long totalInsertComparisons = 0; /**
     *
     */
    double avgInsertComparisons = 0.0; /**
     *
     */
    long long batchSortComparisons = 0; /**
     *
     */
};

/**
 *
 */
class SearchLab {
public:
    /**
     *
     */
    ~SearchLab();

    /**
     *
     */
    SearchLab(const SearchLab& other) = delete;

    /**
     *
     */
    SearchLab& operator=(const SearchLab& other) = delete;

    /**
     *
     */
    SearchLab() = default;

    /**
     *
     */
    void insertProduct(Product* p);

    /**
     *
     */
    SearchResult linearSearch(const std::string& targetId) const;

    /**
     *
     */
    SearchResult binarySearch(const std::string& targetId) const;

    /**
     *
     */
    BatchResult runBatchTest(int numRuns, long long batchSortCost) const;

    /**
     * Sorts the `products_` container in ascending order based on the `ProductId`
     * of each `Product` object. The sorting is performed using `std::sort` with a
     * custom comparator. The method also counts the number of comparisons made
     * during the sorting process.
     *
     * @return The total number of comparisons made during the sorting operation.
     */
    long long batchSort();

    /**
     * Clears all data associated with the SearchLab instance.
     *
     * This method deletes all dynamically allocated `Product` objects stored in
     * the `products_` vector and clears the vector. It ensures proper memory
     * management by releasing any resources owned by the instance. Additionally,
     * it resets the `totalInsertComparisons_` counter to 0.
     *
     * Calling this method ensures that the SearchLab instance is in a clean state
     * and prevents memory leaks. However, any existing references to the deleted
     * `Product` objects will become invalid.
     *
     * Note: This method is called internally by the destructor of `SearchLab`.
     */
    void clearData();

    /**
     *
     */
    size_t getProductCount() const { return products_.size(); }
    /**
     * Retrieves the total number of comparisons made during insert operations.
     *
     * @return The total number of insert comparisons as a long long integer.
     */
    long long getTotalInsertComparisons() const { return totalInsertComparisons_; }

    /**
     * A container that holds pointers to `Product` objects.
     *
     * This member variable is a private part of the `SearchLab` class. It stores
     * all the `Product` objects that are inserted into the system. The elements are
     * stored as raw pointers, and their lifetime is explicitly managed by the
     * `SearchLab` class. The `products_` vector is used in various operations, such
     * as insertion, search, and batch processing.
     *
     * Key considerations:
     * - The `SearchLab` class is responsible for managing the memory associated
     *   with the objects in this container, explicitly deleting the raw pointers
     *   when the data is cleared using `clearData()`.
     * - New products are inserted into this vector using the `insertProduct` method,
     *   which ensures the appropriate positioning based on the product ID.
     * - The contents of `products_` are used for both linear and binary searching in
     *   the respective search methods (`linearSearch` and `binarySearch`).
     */
private:
    std::vector<Product*> products_;
    /**
     * Tracks the total number of comparisons performed during the insertion
     * of products into the `products_` vector.
     *
     * This variable is incremented each time a comparison is performed in the
     * `insertProduct` method to determine the correct insertion point for a
     * product. It provides a measure of the computational effort required
     * for maintaining the sorted order of the product collection.
     *
     * This variable is reset to 0 when the `clearData` method is called, which removes
     * all products from the collection.
     */
    long long totalInsertComparisons_ = 0;
};

/**
 * A structure representing the result of a search operation.
 */
struct SearchResult {
    const Product* product = nullptr; /**
     *
     */
    int comparisons = 0;              // The count of comparisons made during the search
};

#endif // SEARCH_LAB_SEARCHLAB_H