//Name: Product.h - AZ
//Date: 12/12/26
//Email: azimmerman3@dmacc.edu
//Overview: Declares ConcessionItem class and subsequent products as child classes.


#ifndef PRODUCT_H
#define PRODUCT_H


#include <string>
using namespace std;

//Base class for all menu items. Concession Item pointers integrate with Order Inventory and Payment sections
//for product handling
class ConcessionItem{
public:

    //Constructor sets up a product. All products have name, description, price, and a category.
    ConcessionItem(string name, string description, double price, string category);
    virtual ~ConcessionItem() {}

    //Getters - returns the value of each variable
    string getName() const;
    string getDescription() const;
    double getPrice() const;

    string getCategory() const;
    bool isAvailable() const;

    //setters - sets the value of associated variables
    void setPrice(double newPrice);
    void setAvailable(bool flag);

    //Returns one line of text to show the menu item. Overrideable by child classes
    virtual string getDisplayText() const;

protected:
    string name;
    string description;
    double price;
    string category;
    bool available;

};

//Movie Ticket
class Ticket : public ConcessionItem {
public:

    //Ticket types: Adult, Senior, Child
    Ticket(string name, string description, double price, string ticketType);
    string getTicketType() const;
    string getShowtime() const; // currently set to any
    string getDisplayText() const; // Adult Ticket (Adult) - $12.00

private:
    string ticketType;
    string showtime;
};

//Popcorn
class Popcorn : public ConcessionItem {
public:
    //Popcorn sizes: Small, Medium, Large
    Popcorn(string name, string description, double price, string size);
    string getSize() const;
    string getDisplayText() const; // Large Popcorn (Large) - $8.00

private:
    string size;
};

// Drink
class Drink : public ConcessionItem {
public:
    //Soda Types: Fountain, Bottled
    //Soda Sizes: small, Medium, Large, Single
    Drink(string name, string description, double price, string size, string sodaType);
    string getSize() const;
    string getSodaType() const;
    string getDisplayText() const; // Small Founatin (Fountain) - $4.00

private:
    string size;
    string sodaType;
};

// Candy
class Candy : public ConcessionItem {
public:
    //Brand - name of candy brand
    Candy(string name, string description, double price, string brand);
    string getBrand() const;
    string getDisplayText() const; // Milk Duds (Milk Duds) - $2.50

private:
    string brand;
};

// Food - uses default ConcessionItems getDisplayText()
class Food : public ConcessionItem {
public:
    Food(string name, string description, double price);
};

#endif // PRODUCT_H