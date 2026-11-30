// Name: Inventory.cpp - Leopold Relatic
// Date: 11/29/2026
// E-mail: lrelatic@dmacc.edu
// Overview: Section 3 - Inventory and Data Management.
//           Implements inventory tracking and stock management.

#include "Inventory.h"
#include <iostream>

// Returns the available quantity of a product.
int Inventory::checkInventory(const std::string& product) const {
    auto it = stock.find(product);

    if (it != stock.end()) {
        return it->second;
    }

    return 0;
}

// Deducts stock if sufficient inventory is available.
bool Inventory::updateInventory(const std::string& product, int quantity) {
    if (quantity <= 0 || checkInventory(product) < quantity) {
        return false;
    }

    stock[product] -= quantity;
    return true;
}

void Inventory::restockInventory(const std::string& product, int quantity) {
    if (quantity > 0) {
        stock[product] += quantity;
    }
}

void Inventory::displayInventory() const {
    std::cout << "\n--- Current Inventory ---\n";

    if (stock.empty()) {
        std::cout << "No inventory records available.\n";
        return;
    }

    for (const auto& item : stock) {
        std::cout << item.first << ": " << item.second;

        if (item.second == 0) {
            std::cout << " (Out of stock)";
        }

        std::cout << '\n';
    }
}
