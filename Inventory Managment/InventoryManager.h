#ifndef INVENTORY_MANAGER_H
#define INVENTORY_MANAGER_H

#include "Product.h"
#include <vector>
#include <string>

/**
 * InventoryManager - Central controller for all inventory operations.
 * Handles CRUD, search, low-stock alerts, and file persistence.
 */
class InventoryManager {
private:
    std::vector<Product> products;
    std::string dataFilePath;
    int lowStockThreshold;

    // Find product index by ID; returns -1 if not found
    int findProductIndex(int productId) const;

    // Check if a product ID already exists
    bool productIdExists(int productId) const;

    // Generate the next available product ID
    int generateNextId() const;

    // Print table header for product listings
    void printTableHeader() const;

public:
    InventoryManager(const std::string& filePath, int stockThreshold = 10);

    // Load products from file on startup
    bool loadFromFile();

    // Save all products to file
    bool saveToFile() const;

    // CRUD operations
    bool addProduct(const Product& product);
    bool updateProduct(int productId, const Product& updatedProduct);
    bool deleteProduct(int productId);

    // Display and search
    void displayAllProducts() const;
    void searchById(int productId) const;
    void searchByName(const std::string& name) const;

    // Low-stock alert: lists products below threshold
    void displayLowStockAlert() const;

    // Accessors
    int getLowStockThreshold() const;
    void setLowStockThreshold(int threshold);
    int getProductCount() const;
    int getNextProductId() const;
};

#endif // INVENTORY_MANAGER_H
