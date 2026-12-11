// Name: Menu.cpp
// Date:
// E-mail:
// Overview: Section 1 - Menu and Product Management (Austin).

#include "Menu.h"

Menu::Menu(){

}

Menu::~Menu(){
    for (int i = 0; i<items.size(); i++){
        delete items[i];
    }
}

void Menu::loadMenu(){


    items.push_back(new Ticket("Adult Ticket", "Ages 13-64", 12.00, "Adult"));
    items.push_back(new Ticket("Senior Ticket", "Ages 65+", 8.00, "Senior"));
    items.push_back(new Ticket("Child Ticket", "Ages 3-12", 9.00, "Child"));

    items.push_back(new Popcorn("Small Popcorn", "Buttered Popcorn", 6.00, "Small"));
    items.push_back(new Popcorn("Medium Popcorn", "Buttered Popcorn", 7.00, "Medium"));
    items.push_back(new Popcorn("Large Popcorn", "Buttered Popcorn", 8.00, "Large"));

    items.push_back(new Drink("Small Fountain", "Fountain Beverage", 4.00, "Small", "Fountain"));
    items.push_back(new Drink("Medium Fountain", "Fountain Beverage", 5.00, "Medium", "Fountain"));
    items.push_back(new Drink("Large Fountain", "Fountain Beverage", 6.00, "Large", "Fountain"));
    items.push_back(new Drink("Bottled Water", "Bottled Water", 3.00, "Single", "Bottled"));

    items.push_back(new Candy("Reese's PB Chocolate", "PB Chocolate", 2.50, "Reese's"));
    items.push_back(new Candy("Sour Patch Kids", "Gummy", 2.00, "Sour Patch Kids"));
    items.push_back(new Candy("Milk Duds", "Chocolate Carmel", 2.50, "Milk Duds"));

    items.push_back(new Food("Hot Dog", "All-beef Hot Dog", 5.00));
    items.push_back(new Food("Nachos", "Tortilla Chips w Cheese", 6.50));
    items.push_back(new Food("Pretzel", "Soft pretzel w Salt", 4.50));

}

vector<ConcessionItem*> Menu::getAllItems() {
    return items;
}

vector<ConcessionItem*>Menu::getItemsByCategory(string category) {
    vector<ConcessionItem*> result;
    for (int i = 0; i< items.size(); i++) {
        if (items[i]->getCategory() == category)
            result.push_back(items[i]);
    }
    return result;
}

vector<string> Menu::getCategories() {
    vector<string> categories;
    categories.push_back("Ticket");
    categories.push_back("Popcorn");
    categories.push_back("Drink");
    categories.push_back("Candy");
    categories.push_back("Food");
    return categories;
}

ConcessionItem* Menu::findItem(string name) {
    for (int i=0; i<items.size(); i++) {
        if (items[i]->getName() == name) {
            return items[i];
        }
    }
    return nullptr;
}

bool Menu::updatePrice(string name, double newPrice){
    ConcessionItem* item = findItem(name);
    if (item == nullptr)
        return false;
    item->setPrice(newPrice);
    return true;
}

bool Menu::setAvailability(string name, bool flag){
    ConcessionItem* item = findItem(name);
    if (item == nullptr)
        return false;
    item -> setAvailable(flag);
    return true;
}