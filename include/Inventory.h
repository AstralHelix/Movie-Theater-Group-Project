// Name: Inventory.h
// Date: 29/11/26
// E-mail: lrelatic@dmacc.edu
// Overview: Section 3 - Inventory and Data Management (Leo).
//           Stock counts, restocking, out-of-stock checks.

#ifndef INVENTORY_H
#define INVENTORY_H

#include <string>
#include <map>

class Inventory {
private:
    std::map<std::string, int> stock;

public:
    Inventory();

    int checkInventory(const std::string& product) const;
    bool updateInventory(const std::string& product, int quantity);
    void restockInventory(const std::string& product, int quantity);
    void displayInventory() const;
};

#endif
