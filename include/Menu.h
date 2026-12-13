//Name: Menu.h - AZ
//Date: 12/12/26
//Email: azimmerman3@dmacc.edu
//Overview: Declares Menu class which holds every product the theater sells. Serves Menu functions to offer
//  products by category or name.



#ifndef MENU_H
#define MENU_H

#include <string>
#include <vector>
#include "Product.h"
using namespace std;



class Menu {
public:
    //Instantiate an empty menu
    Menu();
    ~Menu();
    //Load producst into menu
    void loadMenu();

    //return pointers for every product on the menu
    vector<ConcessionItem*> getAllItems();

    //returns products in the category specified, empty if no match
    vector<ConcessionItem*> getItemsByCategory(string category);

    //Return list of cateogries
    vector<string> getCategories();

    //look up product by name, return pointer to product or nullptr if not found
    ConcessionItem* findItem(string name);

    // change product price, availability by name. Return bool for success
    bool updatePrice(string name, double newPrice);
    bool setAvailability(string name, bool flag);

private:
    vector<ConcessionItem*> items;

};

#endif // MENU_H
