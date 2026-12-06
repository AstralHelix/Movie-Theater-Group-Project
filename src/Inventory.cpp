// Name: Inventory.cpp - Leopold Relatic
// Date: 11/29/2026
// E-mail: lrelatic@dmacc.edu
// Overview: Section 3 - Inventory and Data Management.
//           Implements inventory tracking and stock management.

#include "Inventory.h"
#include <iostream>

// Initializes inventory with the movie theater's available products.
Inventory::Inventory() {
    stock = {
        // Tickets
        {"Adult Ticket", 100},
        {"Child Ticket", 100},
        {"Senior Ticket", 100},

        // Popcorn
        {"Small Popcorn", 50},
        {"Medium Popcorn", 50},
        {"Large Popcorn", 50},

        // Drinks
        {"Small Drink", 50},
        {"Medium Drink", 50},
        {"Large Drink", 50},
        {"Bottled Water", 40},

        // Candy
        {"Reese's", 30},
        {"Sour Patch Kids", 30},
        {"Milk Duds", 30},

        // Food
        {"Hot Dog", 25},
        {"Nachos", 25},
        {"Pretzel", 25}
    };
}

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
