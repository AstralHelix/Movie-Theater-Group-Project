// Name: Product.cpp - AZ
// Date: 12/12/26
// E-mail: azimmerman3@dmacc.edu
// Overview: Defines functions for ConcessionItem and child classes

#include"Product.h"
#include <sstream>
#include<iomanip>
using namespace std;

//format helper to turn doubles into a price. Return formatted price as string
string formatPrice(double price){

    //builds string to return
    stringstream out;
    out << "$" << fixed << setprecision(2) << price;
    return out.str();
}
//Constructor base class
ConcessionItem::ConcessionItem(string name, string description, double price, string category){
    this->name = name;
    this->description = description;
    this->price = price;
    this->category = category;
    available = true;
}

//Getters - returns associated variable
string ConcessionItem::getName() const {return name;}
string ConcessionItem::getDescription() const {return description;}
double ConcessionItem::getPrice() const {return price;}
string ConcessionItem::getCategory() const {return category;}
bool ConcessionItem::isAvailable() const {return available;}

//Setters - changes associated variable
void ConcessionItem::setPrice(double newPrice) {
    //If new price is 0 or lower, don't update the price
    if (newPrice >0)
        price = newPrice;
}

void ConcessionItem::setAvailable(bool flag) {available = flag;}

//Default display text
string ConcessionItem::getDisplayText() const {
    return name + " - " + formatPrice(price);
}

//Constructor - child of ConcessionItem.
Ticket::Ticket(string name, string description, double price, string ticketType)
    :ConcessionItem(name, description, price, "Ticket"){
    this->ticketType = ticketType;
    showtime = "Any";
}

string Ticket::getTicketType() const {return ticketType;}
string Ticket::getShowtime() const {return showtime;}

string Ticket::getDisplayText() const {
    return name + " (" + ticketType + ") - " + formatPrice(price); // Adult Ticket (Adult) - $6.50
}
//Construtor - Child of ConcessionItem
Popcorn::Popcorn(string name, string description, double price, string size)
    :ConcessionItem(name, description, price, "Popcorn"){
    this-> size = size;
}

string Popcorn::getSize() const {return size;}
string Popcorn::getDisplayText() const {
    return name + " (" + size + ") - " + formatPrice(price); // Large Popcorn (Large) - $6.50
}

//Constructor - child of ConcessinItem
Drink::Drink(string name, string description, double price, string size, string sodaType)
    :ConcessionItem(name, description, price, "Drink"){
    this->size = size;
    this->sodaType = sodaType;
}

string Drink::getSize() const {return size;}
string Drink::getSodaType() const {return sodaType;}

string Drink::getDisplayText() const {
    return name + " (" + sodaSize + ") - " + formatPrice(price); // Large Fountain (Large) - $6.50
}

//Constructor - child of ConcessionItem
Candy::Candy(string name, string description, double price, string brand)
    :ConcessionItem(name, description, price, "Candy"){
    this-> brand = brand;
}

string Candy::getBrand() const {return brand;}
string Candy::getDisplayText() const {
    return name + " (" + brand + ") - " + formatPrice(price); // Milk Duds (Milk Duds) - $4.00
}

//Constructor - child of ConcessionItem
Food::Food(string name, string description, double price):ConcessionItem(name, description, price, "Food"){}
