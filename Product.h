#ifndef SEARCH_LAB_PRODUCT_H
#define SEARCH_LAB_PRODUCT_H

#include <string>
#include <iostream>
#include <sstream>
#include <vector>
#include <iomanip> // For std::setprecision

/**
 * Represents a product with various attributes and functionalities.
 */
class Product {
public:
    /**
     *
     */
    Product(const std::string& productId, const std::string& name, double price, bool inStock)
        : productId_(productId), name_(name), price_(price), inStock_(inStock) {}

    /**
     *
     */
    Product(const Product& other) = delete;

    /**
     * Overloads the operator to provide custom behavior.
     * @param lhs The left-hand side operand of the operator.
     * @param rhs The right-hand side operand of the operator.
     * @return The result of the operation defined by the overloaded operator.
     */
    Product& operator=(const Product& other) = delete;

    /**
     *
     */
    ~Product() = default;

    /**
     *
     */
    std::string getProductId() const { return productId_; }
    /**
     * Retrieves the name of the product.
     * @return The name of the product as a string.
     */
    std::string getName() const { return name_; }
    /**
     * Retrieves the price of the product.
     * @return The price of the product as a double.
     */
    double getPrice() const { return price_; }
    /**
     * Retrieves the in-stock status of the product.
     *
     * @return true if the product is in stock, false otherwise.
     */
    bool getInStock() const { return inStock_; }

    /**
     *
     */
    std::string toString() const {
        std::stringstream ss;
        ss << "ID: " << productId_
           << ", Name: " << name_
           << ", Price: $" << std::fixed << std::setprecision(2) << price_
           << ", In Stock: " << (inStock_ ? "Yes" : "No");
        return ss.str();
    }

    /**
     *
     */
private:
    std::string productId_;
    /**
     * Holds the name of the product.
     * This variable is a private member of the `Product` class, used to store
     * the name of the product. The name is expected to represent a human-readable
     * description or identifier of the product.
     */
    std::string name_;
    /**
     *
     */
    double price_;
    /**
     *
     */
    bool inStock_;
};

/**
 * Overloads the operator to perform a specific operation.
 * The functionality of this operator depends on its implementation.
 *
 * @param other The operand that this operator will work with.
 * @return The result of the operation performed by this operator.
 */
std::ostream& operator<<(std::ostream& os, const Product& p);

#endif // SEARCH_LAB_PRODUCT_HRODUCT_H