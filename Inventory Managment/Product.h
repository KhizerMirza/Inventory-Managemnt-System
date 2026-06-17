#ifndef PRODUCT_H
#define PRODUCT_H

#include <string>
#include <iostream>

/**
 * Product - Represents a single inventory item with all required attributes.
 * Encapsulates data and provides methods for display and file serialization.
 */
class Product {
private:
    int productId;
    std::string productName;
    std::string category;
    int quantity;
    double pricePerUnit;
    std::string supplierName;

public:
    // Default constructor
    Product();

    // Parameterized constructor
    Product(int id, const std::string& name, const std::string& cat,
            int qty, double price, const std::string& supplier);

    // Getters
    int getProductId() const;
    std::string getProductName() const;
    std::string getCategory() const;
    int getQuantity() const;
    double getPricePerUnit() const;
    std::string getSupplierName() const;

    // Setters
    void setProductId(int id);
    void setProductName(const std::string& name);
    void setCategory(const std::string& cat);
    void setQuantity(int qty);
    void setPricePerUnit(double price);
    void setSupplierName(const std::string& supplier);

    // Display a single product as a formatted table row
    void displayRow(int nameWidth = 20, int categoryWidth = 15,
                    int supplierWidth = 20) const;

    // Serialize product data to a delimited string for file storage
    std::string toFileString() const;

    // Deserialize product data from a delimited string
    static Product fromFileString(const std::string& line);

    // Check if quantity is below the given threshold
    bool isLowStock(int threshold) const;
};

#endif // PRODUCT_H
