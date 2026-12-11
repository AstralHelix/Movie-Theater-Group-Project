// Name: Inventory.cpp - Leopold Relatic
// Date: 12/11/2026
// E-mail: lrelatic@dmacc.edu
// Overview: Section 3 - Inventory and Data Management.
//           Implements inventory tracking and stock management.

#include "Inventory.h"
#include <iostream>

using namespace std;

Inventory::Inventory() {
}

// Initializes stock quantities using the available menu products.
void Inventory::loadInventory(const vector<ConcessionItem*>& items) {
    stock.clear();

    const map<string, int> defaultQuantities = {
        {"Ticket", 100},
        {"Popcorn", 50},
        {"Drink", 50},
        {"Candy", 30},
        {"Food", 25}
    };

    for (const auto* item : items) {
        if (item == nullptr) {
            continue;
        }

        const string name = item->getName();
        const string category = item->getCategory();

        auto it = defaultQuantities.find(category);
        int quantity = (it != defaultQuantities.end()) ? it->second : 25;

        // Bottled water has a different starting quantity.
        if (name == "Bottled Water") {
            quantity = 40;
        }

        stock[name] = quantity;
    }
}

// Returns the available quantity of a product.
int Inventory::checkInventory(const string& product) const {
    auto it = stock.find(product);

    if (it != stock.end()) {
        return it->second;
    }

    return 0;
}

// Deducts stock if sufficient inventory is available.
bool Inventory::updateInventory(const string& product, int quantity) {
    if (quantity <= 0 || checkInventory(product) < quantity) {
        return false;
    }

    stock[product] -= quantity;
    return true;
}

// Replenishes the stock of an existing product.
void Inventory::restockInventory(const string& product, int quantity) {
    auto it = stock.find(product);

    if (quantity > 0 && it != stock.end()) {
        it->second += quantity;
    }
}

// Displays current inventory quantities.
void Inventory::displayInventory() const {
    cout << "\n--- Current Inventory ---\n";

    if (stock.empty()) {
        cout << "No inventory records available.\n";
        return;
    }

    for (const auto& item : stock) {
        cout << item.first << ": " << item.second;

        if (item.second == 0) {
            cout << " (Out of stock)";
        }

        cout << '\n';
    }
}
