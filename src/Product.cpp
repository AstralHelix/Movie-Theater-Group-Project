// Name: Product.cpp
// Date:
// E-mail:
// Overview: Section 1 - Menu and Product Management (Austin).

#include"Product.h"
#include <sstream>
#include<iomanip>
using namespace std;

string formatPrice(double price){
    stringstream out;
    out << "$" << fixed << setprecision(2) << price;
    return out.str();
}

ConcessionItem::ConcessionItem(string name, string description, double price, string category){
    this->name = name;
    this->description = description;
    this->price = price;
    this->category = category;
    available = true;
}

string ConcessionItem::getName() const {return name;}
string ConcessionItem::getDescription() const {return description;}
double ConcessionItem::getPrice() const {return price;}
string ConcessionItem::getCategory() const {return category;}
bool ConcessionItem::isAvailable() const {return available;}

void ConcessionItem::setPrice(double newPrice) {
    if (newPrice >0)
        price = newPrice;
}

void ConcessionItem::setAvailable(bool flag) {available = flag;}

string ConcessionItem::getDisplayText() const {
    return name + " - " + formatPrice(price);
}


Ticket::Ticket(string name, string description, double price, string ticketType)
    :ConcessionItem(name, description, price, "Ticket"){
    this->ticketType = ticketType;
    showtime = "Any";
}

string Ticket::getTicketType() const {return ticketType;}
string Ticket::getShowtime() const {return showtime;}

string Ticket::getDisplayText() const {
    return name + " (" + ticketType + ") - " + formatPrice(price);
}

Popcorn::Popcorn(string name, string description, double price, string size)
    :ConcessionItem(name, description, price, "Popcorn"){
    this-> size = size;
}

string Popcorn::getSize() const {return size;}
string Popcorn::getDisplayText() const {
    return name + " (" + size + ") " + formatPrice(price);
}


Drink::Drink(string name, string description, double price, string size, string sodaType)
    :ConcessionItem(name, description, price, "Drink"){
    this->size = size;
    this->sodaType = sodaType;
}

string Drink::getSize() const {return size;}
string Drink::getSodaType() const {return sodaType;}

string Drink::getDisplayText() const {
    return name + " (" + sodaType + ") - " + formatPrice(price);
}

Candy::Candy(string name, string description, double price, string brand)
    :ConcessionItem(name, description, price, "Candy"){
    this-> brand = brand;
}

string Candy::getBrand() const {return brand;}
string Candy::getDisplayText() const {
    return name + " (" + brand + ") - " + formatPrice(price);
}

Food::Food(string name, string description, double price):ConcessionItem(name, description, price, "Food"){}
