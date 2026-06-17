#include "InventoryManager.h"
#include <fstream>
#include <iostream>
#include <iomanip>
#include <algorithm>
#include <cctype>

InventoryManager::InventoryManager(const std::string& filePath, int stockThreshold)
    : dataFilePath(filePath), lowStockThreshold(stockThreshold) {}

int InventoryManager::findProductIndex(int productId) const {
    for (size_t i = 0; i < products.size(); ++i) {
        if (products[i].getProductId() == productId) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

bool InventoryManager::productIdExists(int productId) const {
    return findProductIndex(productId) != -1;
}

int InventoryManager::generateNextId() const {
    if (products.empty()) {
        return 1;
    }

    int maxId = 0;
    for (const auto& product : products) {
        if (product.getProductId() > maxId) {
            maxId = product.getProductId();
        }
    }
    return maxId + 1;
}

void InventoryManager::printTableHeader() const {
    const int nameWidth = 20;
    const int categoryWidth = 15;
    const int supplierWidth = 20;

    std::cout << std::string(85, '-') << std::endl;
    std::cout << std::left
              << std::setw(8)  << "ID"
              << std::setw(nameWidth)     << "Product Name"
              << std::setw(categoryWidth) << "Category"
              << std::setw(10) << "Quantity"
              << std::setw(12) << "Price"
              << std::setw(supplierWidth) << "Supplier"
              << std::endl;
    std::cout << std::string(85, '-') << std::endl;
}

bool InventoryManager::loadFromFile() {
    std::ifstream inFile(dataFilePath);
    if (!inFile.is_open()) {
        // File may not exist on first run — not an error
        return true;
    }

    products.clear();
    std::string line;

    while (std::getline(inFile, line)) {
        if (line.empty()) {
            continue;
        }
        products.push_back(Product::fromFileString(line));
    }

    inFile.close();
    return true;
}

bool InventoryManager::saveToFile() const {
    std::ofstream outFile(dataFilePath);
    if (!outFile.is_open()) {
        std::cerr << "Error: Unable to save data to file.\n";
        return false;
    }

    for (const auto& product : products) {
        outFile << product.toFileString() << std::endl;
    }

    outFile.close();
    return true;
}

bool InventoryManager::addProduct(const Product& product) {
    if (productIdExists(product.getProductId())) {
        std::cout << "Error: Product ID " << product.getProductId()
                  << " already exists.\n";
        return false;
    }

    products.push_back(product);
    saveToFile();
    std::cout << "Product added successfully.\n";
    return true;
}

bool InventoryManager::updateProduct(int productId, const Product& updatedProduct) {
    int index = findProductIndex(productId);
    if (index == -1) {
        std::cout << "Error: Product ID " << productId << " not found.\n";
        return false;
    }

    // Prevent changing ID to one that already belongs to another product
    if (updatedProduct.getProductId() != productId &&
        productIdExists(updatedProduct.getProductId())) {
        std::cout << "Error: New product ID " << updatedProduct.getProductId()
                  << " is already in use.\n";
        return false;
    }

    products[index] = updatedProduct;
    saveToFile();
    std::cout << "Product updated successfully.\n";
    return true;
}

bool InventoryManager::deleteProduct(int productId) {
    int index = findProductIndex(productId);
    if (index == -1) {
        std::cout << "Error: Product ID " << productId << " not found.\n";
        return false;
    }

    products.erase(products.begin() + index);
    saveToFile();
    std::cout << "Product deleted successfully.\n";
    return true;
}

void InventoryManager::displayAllProducts() const {
    if (products.empty()) {
        std::cout << "\nNo products in inventory.\n";
        return;
    }

    std::cout << "\n=== ALL PRODUCTS ===\n";
    printTableHeader();

    for (const auto& product : products) {
        product.displayRow();
    }

    std::cout << std::string(85, '-') << std::endl;
    std::cout << "Total products: " << products.size() << std::endl;
}

void InventoryManager::searchById(int productId) const {
    int index = findProductIndex(productId);
    if (index == -1) {
        std::cout << "\nNo product found with ID: " << productId << std::endl;
        return;
    }

    std::cout << "\n=== SEARCH RESULT (By ID) ===\n";
    printTableHeader();
    products[index].displayRow();
    std::cout << std::string(85, '-') << std::endl;
}

void InventoryManager::searchByName(const std::string& name) const {
    std::vector<Product> matches;

    // Case-insensitive partial match search
    std::string searchTerm = name;
    std::transform(searchTerm.begin(), searchTerm.end(), searchTerm.begin(),
                   [](unsigned char c) { return std::tolower(c); });

    for (const auto& product : products) {
        std::string productName = product.getProductName();
        std::transform(productName.begin(), productName.end(), productName.begin(),
                       [](unsigned char c) { return std::tolower(c); });

        if (productName.find(searchTerm) != std::string::npos) {
            matches.push_back(product);
        }
    }

    if (matches.empty()) {
        std::cout << "\nNo products found matching name: \"" << name << "\"\n";
        return;
    }

    std::cout << "\n=== SEARCH RESULTS (By Name) ===\n";
    printTableHeader();

    for (const auto& product : matches) {
        product.displayRow();
    }

    std::cout << std::string(85, '-') << std::endl;
    std::cout << "Matches found: " << matches.size() << std::endl;
}

void InventoryManager::displayLowStockAlert() const {
    std::vector<Product> lowStockItems;

    for (const auto& product : products) {
        if (product.isLowStock(lowStockThreshold)) {
            lowStockItems.push_back(product);
        }
    }

    std::cout << "\n=== LOW STOCK ALERT (Threshold: " << lowStockThreshold << ") ===\n";

    if (lowStockItems.empty()) {
        std::cout << "All products are sufficiently stocked.\n";
        return;
    }

    printTableHeader();

    for (const auto& product : lowStockItems) {
        // Highlight low-stock rows with a warning marker
        std::cout << "[!] ";
        product.displayRow();
    }

    std::cout << std::string(85, '-') << std::endl;
    std::cout << "Low-stock items: " << lowStockItems.size() << std::endl;
}

int InventoryManager::getLowStockThreshold() const {
    return lowStockThreshold;
}

void InventoryManager::setLowStockThreshold(int threshold) {
    if (threshold >= 0) {
        lowStockThreshold = threshold;
    }
}

int InventoryManager::getProductCount() const {
    return static_cast<int>(products.size());
}

int InventoryManager::getNextProductId() const {
    return generateNextId();
}
