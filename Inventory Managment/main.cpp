#include "InventoryManager.h"
#include <iostream>
#include <limits>
#include <string>

// Data file path for persistent storage
const std::string DATA_FILE = "data/inventory.txt";
const int DEFAULT_LOW_STOCK_THRESHOLD = 10;

// Clear invalid input from the stream and prompt again
void clearInputBuffer() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

// Read a line of text (allows spaces)
std::string readLine(const std::string& prompt) {
    std::string value;
    std::cout << prompt;
    std::getline(std::cin, value);
    return value;
}

// Read an integer with validation and optional range check
int readInt(const std::string& prompt, int minVal = std::numeric_limits<int>::min(),
            int maxVal = std::numeric_limits<int>::max()) {
    int value;
    while (true) {
        std::cout << prompt;
        if (std::cin >> value && value >= minVal && value <= maxVal) {
            clearInputBuffer();
            return value;
        }
        std::cout << "Invalid input. Please enter a valid number";
        if (minVal != std::numeric_limits<int>::min() || maxVal != std::numeric_limits<int>::max()) {
            std::cout << " between " << minVal << " and " << maxVal;
        }
        std::cout << ".\n";
        clearInputBuffer();
    }
}

// Read a positive double value
double readDouble(const std::string& prompt) {
    double value;
    while (true) {
        std::cout << prompt;
        if (std::cin >> value && value >= 0.0) {
            clearInputBuffer();
            return value;
        }
        std::cout << "Invalid input. Please enter a valid non-negative number.\n";
        clearInputBuffer();
    }
}

// Collect product details from the user (excluding ID)
Product inputProductDetails(int productId) {
    std::string name     = readLine("Enter Product Name: ");
    while (name.empty()) {
        std::cout << "Product name cannot be empty.\n";
        name = readLine("Enter Product Name: ");
    }

    std::string category = readLine("Enter Category: ");
    int quantity         = readInt("Enter Quantity in Stock: ", 0);
    double price         = readDouble("Enter Price per Unit: ");
    std::string supplier = readLine("Enter Supplier Name: ");

    return Product(productId, name, category, quantity, price, supplier);
}

void displayMenu() {
    std::cout << "\n========================================\n";
    std::cout << "     INVENTORY MANAGEMENT SYSTEM\n";
    std::cout << "========================================\n";
    std::cout << "  1. Add New Product\n";
    std::cout << "  2. Update Existing Product\n";
    std::cout << "  3. Delete Product\n";
    std::cout << "  4. View All Products\n";
    std::cout << "  5. Search Product (By ID)\n";
    std::cout << "  6. Search Product (By Name)\n";
    std::cout << "  7. Low Stock Alert\n";
    std::cout << "  8. Change Low Stock Threshold\n";
    std::cout << "  0. Exit\n";
    std::cout << "========================================\n";
}

void handleAddProduct(InventoryManager& manager) {
    std::cout << "\n--- Add New Product ---\n";
    std::cout << "  1. Auto-generate Product ID\n";
    std::cout << "  2. Enter Product ID manually\n";
    int idChoice = readInt("Choose option: ", 1, 2);

    int productId;
    if (idChoice == 1) {
        productId = manager.getNextProductId();
        std::cout << "Auto-generated Product ID: " << productId << std::endl;
    } else {
        productId = readInt("Enter Product ID: ", 1);
    }

    Product product = inputProductDetails(productId);
    manager.addProduct(product);
}

void handleUpdateProduct(InventoryManager& manager) {
    std::cout << "\n--- Update Existing Product ---\n";
    int id = readInt("Enter Product ID to update: ", 1);

    std::cout << "Enter updated details:\n";
    Product updated = inputProductDetails(id);
    manager.updateProduct(id, updated);
}

void handleDeleteProduct(InventoryManager& manager) {
    std::cout << "\n--- Delete Product ---\n";
    int id = readInt("Enter Product ID to delete: ", 1);

    char confirm;
    std::cout << "Are you sure you want to delete product ID " << id << "? (y/n): ";
    std::cin >> confirm;
    clearInputBuffer();

    if (confirm == 'y' || confirm == 'Y') {
        manager.deleteProduct(id);
    } else {
        std::cout << "Deletion cancelled.\n";
    }
}

void handleSearchById(InventoryManager& manager) {
    std::cout << "\n--- Search by ID ---\n";
    int id = readInt("Enter Product ID: ", 1);
    manager.searchById(id);
}

void handleSearchByName(InventoryManager& manager) {
    std::cout << "\n--- Search by Name ---\n";
    std::string name = readLine("Enter Product Name (partial match supported): ");
    if (name.empty()) {
        std::cout << "Error: Search term cannot be empty.\n";
        return;
    }
    manager.searchByName(name);
}

void handleChangeThreshold(InventoryManager& manager) {
    std::cout << "\n--- Change Low Stock Threshold ---\n";
    std::cout << "Current threshold: " << manager.getLowStockThreshold() << std::endl;
    int newThreshold = readInt("Enter new threshold: ", 0);
    manager.setLowStockThreshold(newThreshold);
    std::cout << "Low stock threshold updated to " << newThreshold << ".\n";
}

int main() {
    InventoryManager manager(DATA_FILE, DEFAULT_LOW_STOCK_THRESHOLD);

    std::cout << "Loading inventory data...\n";
    if (!manager.loadFromFile()) {
        std::cerr << "Warning: Could not load inventory file. Starting fresh.\n";
    } else {
        std::cout << "Loaded " << manager.getProductCount() << " product(s).\n";
    }

    int choice = -1;
    while (choice != 0) {
        displayMenu();
        choice = readInt("Enter your choice: ", 0, 8);

        switch (choice) {
            case 1: handleAddProduct(manager);       break;
            case 2: handleUpdateProduct(manager);    break;
            case 3: handleDeleteProduct(manager);    break;
            case 4: manager.displayAllProducts();    break;
            case 5: handleSearchById(manager);       break;
            case 6: handleSearchByName(manager);     break;
            case 7: manager.displayLowStockAlert();  break;
            case 8: handleChangeThreshold(manager);  break;
            case 0:
                std::cout << "\nSaving data and exiting. Goodbye!\n";
                manager.saveToFile();
                break;
            default:
                std::cout << "Invalid choice. Please select 0-8.\n";
                break;
        }
    }

    return 0;
}
