#include "Product.h"
#include <iomanip>
#include <sstream>

// Field delimiter used when reading/writing to file
static const char DELIMITER = '|';

Product::Product()
    : productId(0), productName(""), category(""),
      quantity(0), pricePerUnit(0.0), supplierName("") {}

Product::Product(int id, const std::string& name, const std::string& cat,
                 int qty, double price, const std::string& supplier)
    : productId(id), productName(name), category(cat),
      quantity(qty), pricePerUnit(price), supplierName(supplier) {}

int Product::getProductId() const { return productId; }
std::string Product::getProductName() const { return productName; }
std::string Product::getCategory() const { return category; }
int Product::getQuantity() const { return quantity; }
double Product::getPricePerUnit() const { return pricePerUnit; }
std::string Product::getSupplierName() const { return supplierName; }

void Product::setProductId(int id) { productId = id; }
void Product::setProductName(const std::string& name) { productName = name; }
void Product::setCategory(const std::string& cat) { category = cat; }
void Product::setQuantity(int qty) { quantity = qty; }
void Product::setPricePerUnit(double price) { pricePerUnit = price; }
void Product::setSupplierName(const std::string& supplier) { supplierName = supplier; }

void Product::displayRow(int nameWidth, int categoryWidth, int supplierWidth) const {
    std::cout << std::left
              << std::setw(8)  << productId
              << std::setw(nameWidth)     << productName.substr(0, nameWidth - 1)
              << std::setw(categoryWidth) << category.substr(0, categoryWidth - 1)
              << std::setw(10) << quantity
              << std::setw(12) << std::fixed << std::setprecision(2) << pricePerUnit
              << std::setw(supplierWidth) << supplierName.substr(0, supplierWidth - 1)
              << std::endl;
}

std::string Product::toFileString() const {
    std::ostringstream oss;
    oss << productId << DELIMITER
        << productName << DELIMITER
        << category << DELIMITER
        << quantity << DELIMITER
        << pricePerUnit << DELIMITER
        << supplierName;
    return oss.str();
}

Product Product::fromFileString(const std::string& line) {
    Product product;
    std::istringstream iss(line);
    std::string token;
    std::string tokens[6];
    int index = 0;

    // Parse pipe-delimited fields
    while (std::getline(iss, token, DELIMITER) && index < 6) {
        tokens[index++] = token;
    }

    if (index == 6) {
        product.setProductId(std::stoi(tokens[0]));
        product.setProductName(tokens[1]);
        product.setCategory(tokens[2]);
        product.setQuantity(std::stoi(tokens[3]));
        product.setPricePerUnit(std::stod(tokens[4]));
        product.setSupplierName(tokens[5]);
    }

    return product;
}

bool Product::isLowStock(int threshold) const {
    return quantity < threshold;
}
