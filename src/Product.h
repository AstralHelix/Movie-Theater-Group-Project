#ifndef PRODUCT_H
#define PRODUCT_H



#include <string>
using namespace std;

class ConcessionItem{
public:
    ConcessionItem(string name, string description, double price, string category);
    virtual ~ConcessionItem() {}

    string getName() const;
    string getDescription() const;
    double getPrice() const;

    string getCategory() const;
    bool isAvailable() const;

    void setPrice(double newPrice);
    void setAvailable(bool flag);

    virtual string getDisplayText() const;

protected:
    string name;
    string description;
    double price;
    string category;
    bool available;

};

class Ticket : public ConcessionItem {
public:
    Ticket(string name, string description, double price, string ticketType);
    string getTicketType() const;
    string getShowtime() const;
    string getDisplayText() const;

private:
    string ticketType;
    string showtime;
};

class Popcorn : public ConcessionItem {
public:
    Popcorn(string name, string description, double price, string size);
    string getSize() const;
    string getDisplayText() const;

private:
    string size;
};

class Drink : public ConcessionItem {
public:
    Drink(string name, string description, double price, string size, string sodaType);
    string getSize() const;
    string getSodaType() const;
    string getDisplayText() const;

private:
    string size;
    string sodaType;
};

class Candy : public ConcessionItem {
public:
    Candy(string name, string description, double price, string brand);
    string getBrand() const;
    string getDisplayText() const;

private:
    string brand;
};

class Food : public ConcessionItem {
public:
    Food(string name, string description, double price);
};

#endif // PRODUCT_H