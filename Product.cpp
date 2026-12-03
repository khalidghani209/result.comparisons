#include "Product.h"
#include <iomanip>

/**
 * Overloads the operator for custom functionality.
 *
 * @param lhs The left-hand side operand for the operator.
 * @param rhs The right-hand side operand for the operator.
 * @return The result of the custom operation defined for the operator.
 */
std::ostream& operator<<(std::ostream& os, const Product& p) {
    os << p.toString();
    return os;
}