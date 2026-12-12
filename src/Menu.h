#ifndef MENU_H
#define MENU_H

#include <string>
#include <vector>
#include "Product.h"
using namespace std;

class Menu {
public:
    Menu();
    ~Menu();

    void loadMenu();
    vector<ConcessionItem*> getAllItems();
    vector<ConcessionItem*> getItemsByCategory(string category);
    vector<string> getCategories();

    ConcessionItem* findItem(string name);

    bool updatePrice(string name, double newPrice);
    bool setAvailability(string name, bool flag);

private:
    vector<ConcessionItem*> items;

};

#endif // MENU_H
