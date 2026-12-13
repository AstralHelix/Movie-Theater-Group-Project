// Name: Menu.cpp - AZ
// Date: 12/12/26
// E-mail: azimmerman3@dmacc.edu
// Overview: Section 1 - Define menu functions for loading, look-up and management of products


#include "Menu.h"

//Constructor - starts empty, filled by loadMenu()
Menu::Menu(){

}
//Destructor - free up memory from loaded products
Menu::~Menu(){
    for (int i = 0; i<items.size(); i++){
        delete items[i];
    }
}

// creates the starting products and adds them to the menu. Names must be unique
void Menu::loadMenu(){

    // Tickets: name, description, price, ticket type
    items.push_back(new Ticket("Adult Ticket", "Ages 13-64", 12.00, "Adult"));
    items.push_back(new Ticket("Senior Ticket", "Ages 65+", 8.00, "Senior"));
    items.push_back(new Ticket("Child Ticket", "Ages 3-12", 9.00, "Child"));

    //Popcorn: name, descriptoin, price, size
    items.push_back(new Popcorn("Small Popcorn", "Buttered Popcorn", 6.00, "Small"));
    items.push_back(new Popcorn("Medium Popcorn", "Buttered Popcorn", 7.00, "Medium"));
    items.push_back(new Popcorn("Large Popcorn", "Buttered Popcorn", 8.00, "Large"));

    // Drinks: name, description, price, size, soda type
    items.push_back(new Drink("Small Fountain", "Fountain Beverage", 4.00, "Small", "Fountain"));
    items.push_back(new Drink("Medium Fountain", "Fountain Beverage", 5.00, "Medium", "Fountain"));
    items.push_back(new Drink("Large Fountain", "Fountain Beverage", 6.00, "Large", "Fountain"));
    items.push_back(new Drink("Bottled Water", "Bottled Water", 3.00, "Single", "Bottled"));

    //Candy: name, description, price, brand
    items.push_back(new Candy("Reese's PB Chocolate", "PB Chocolate", 2.50, "Reese's"));
    items.push_back(new Candy("Sour Patch Kids", "Gummy", 2.00, "Sour Patch Kids"));
    items.push_back(new Candy("Milk Duds", "Chocolate Carmel", 2.50, "Milk Duds"));

    // Food: name, description, price
    items.push_back(new Food("Hot Dog", "All-beef Hot Dog", 5.00));
    items.push_back(new Food("Nachos", "Tortilla Chips w Cheese", 6.50));
    items.push_back(new Food("Pretzel", "Soft pretzel w Salt", 4.50));

}

//Returns items vector. Holds the products pointers from the menu
vector<ConcessionItem*> Menu::getAllItems() {
    return items;
}

// Loops through products and keeps ones belonging to the specified category ("Drink"). Returns matching products
vector<ConcessionItem*>Menu::getItemsByCategory(string category) {
    vector<ConcessionItem*> result;
    for (int i = 0; i< items.size(); i++) {
        if (items[i]->getCategory() == category)
            result.push_back(items[i]);
    }
    return result;
}

//Returns the 5 categories on the menu, in the order they show.
vector<string> Menu::getCategories() {
    vector<string> categories;
    categories.push_back("Ticket");
    categories.push_back("Popcorn");
    categories.push_back("Drink");
    categories.push_back("Candy");
    categories.push_back("Food");
    return categories;
}

// Search for the product by name ("Large Popcorn"), return product pointer. Nullptr if no match
ConcessionItem* Menu::findItem(string name) {
    for (int i=0; i<items.size(); i++) {
        if (items[i]->getName() == name) {
            return items[i];
        }
    }
    return nullptr;
}

// Find product by name and change price. Return true if product found, false if not
bool Menu::updatePrice(string name, double newPrice){
    ConcessionItem* item = findItem(name);
    if (item == nullptr)
        return false;
    item->setPrice(newPrice);
    return true;
}

// Finds products by name and sets availability. Return true if product found, false if not.
bool Menu::setAvailability(string name, bool flag){
    ConcessionItem* item = findItem(name);
    if (item == nullptr)
        return false;
    item -> setAvailable(flag);
    return true;
}

