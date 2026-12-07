/* Sabrina Reed, slreed6@dmacc.edu, 12/6/2026
 * This portion of our project handles the customer ordering and combo meal deals.
 * When the customer puts an item in their cart, it updates the quantity, if the
 * quantity is 0 it will mark the item unavailable and reject it. Every time
 * the cart changes, the program runs to look for any combo deals. Order passes the
 * subtotal, discount from combo deals, and total after discount to the checkout
 * section.
 */

#include "Order.h"

#include <algorithm>
#include <cmath>
#include <iomanip>
#include <sstream>

using namespace std;

//builds the sentence to display the combo deal to the user
string Combo::getDescription() const {
    vector<string> parts;
    if (popcornNeed > 0) parts.push_back(to_string(popcornNeed) + " Popcorn");
    if (drinkNeed > 0)   parts.push_back(to_string(drinkNeed) + (drinkNeed == 1 ? " Drink" : " Drinks"));
    if (candyNeed > 0)   parts.push_back(to_string(candyNeed) + " Candy");

    ostringstream out;
    for (size_t i = 0; i < parts.size(); ++i) {
        if (i > 0) out << " + ";
        out << parts[i];
    }
    out << " - save $" << fixed << setprecision(2) << discount;
    return out.str();
}

//gets total for one row of the cart, price * how many they want
double OrderLine::getLineTotal() const {
    return item->getPrice() * quantity;
}


//order constructor. this sets up a new empty order with the list of combo deals
Order::Order() : totalDiscount(0.0) {
    //                name                 popcorn  drink  candy   $ off
    combos.push_back({"Family Combo",         2,      2,     1,     6.00});
    combos.push_back({"Ultimate Combo",       1,      1,     1,     4.00});
    combos.push_back({"Classic Combo",        1,      1,     0,     2.50});
    combos.push_back({"Sweet Treat Combo",    0,      1,     1,     1.50});
    combos.push_back({"Popcorn & Candy",      1,      0,     1,     1.50});
}

//puts item in cart and how many. remove takes them out, clear empties the whole cart
bool Order::addItem(ConcessionItem* item, int quantity) {
    if (item == nullptr || quantity < 1 || !item->isAvailable()) {
        return false;
    }

    int row = findLine(item);
    if (row >= 0) {
        items[row].quantity += quantity;          //already in cart: bump the count
    } else {
        items.push_back(OrderLine{item, quantity}); //new row
    }

    processCombos();
    return true;
}

bool Order::removeItem(int index) {
    if (index < 0 || index >= static_cast<int>(items.size())) {
        return false;
    }

    items[index].quantity--;
    if (items[index].quantity <= 0) {
        items.erase(items.begin() + index);
    }

    processCombos();
    return true;
}

bool Order::removeLine(int index) {
    if (index < 0 || index >= static_cast<int>(items.size())) {
        return false;
    }

    items.erase(items.begin() + index);
    processCombos();
    return true;
}

void Order::clear() {
    items.clear();
    processCombos();   // also resets appliedCombos and totalDiscount
}

//reads the cart
const vector<OrderLine>& Order::getItems() const {
    return items;
}
//used to print order is empty if it returns true
bool Order::isEmpty() const {
    return items.empty();
}

//counts every piece in the cart and adds the quantity of each row
int Order::getItemCount() const {
    int count = 0;
    for (const OrderLine& line : items) {
        count += line.quantity;
    }
    return count;
}

//reads how many of one particular item is in the cart
int Order::getQuantityOf(const ConcessionItem* item) const {
    int row = findLine(item);
    return (row >= 0) ? items[row].quantity : 0;
}

//finds the row number for an item
int Order::findLine(const ConcessionItem* item) const {
    for (int i = 0; i < static_cast<int>(items.size()); ++i) {
        if (items[i].item == item) {
            return i;
        }
    }
    return -1;
}

//these three functions give the order's money ammounts: subtotal, discount total, and
//total after the discount from the combo deal

//adds up the cart starting at 0
double Order::getSubtotal() const {
    double subtotal = 0.0;
    for (const OrderLine& line : items) {
        subtotal += line.getLineTotal();
    }
    return subtotal;
}

//returns the discount
double Order::getTotalDiscount() const {
    return totalDiscount;
}

//subtracts the discount from the subtotal
double Order::getTotalAfterDiscount() const {
    //never lets the total go below zero, even with odd test prices
    return max(0.0, getSubtotal() - totalDiscount);
}

//this section processes the different combos available
double Order::processCombos() {
    //count the popcorns, drinks, and candies in the cart
    //tickets, hot dogs, nachos, don't count toward any combo to keep it simpler
    int popcorn = 0;
    int drinks  = 0;
    int candy   = 0;

    for (const OrderLine& line : items) {
        const string category = line.item->getCategory();
        if (category == "Popcorn")     popcorn += line.quantity;
        else if (category == "Drink")  drinks  += line.quantity;
        else if (category == "Candy")  candy   += line.quantity;
    }

    const int P = popcorn + 1;
    const int D = drinks + 1;
    const int C = candy + 1;

    //table
    auto cell = [D, C](int p, int d, int c) { return (p * D + d) * C + c; };

    vector<long> bestCents(P * D * C, 0);   // best savings for each cart size
    vector<int>  firstCombo(P * D * C, -1); // which combo to use first there (-1 = none)

    vector<long> comboCents;
    for (const Combo& combo : combos) {
        comboCents.push_back(lround(combo.discount * 100));
    }

    //looks at each part of the table/cart
    for (int p = 0; p <= popcorn; ++p) {
        for (int d = 0; d <= drinks; ++d) {
            for (int c = 0; c <= candy; ++c) {
                const int here = cell(p, d, c);

                for (int k = 0; k < static_cast<int>(combos.size()); ++k) {
                    const Combo& combo = combos[k];

                    bool needsSomething = combo.popcornNeed + combo.drinkNeed + combo.candyNeed > 0;
                    bool fits = p >= combo.popcornNeed && d >= combo.drinkNeed && c >= combo.candyNeed;
                    if (!needsSomething || !fits) {
                        continue;
                    }

                    int leftover = cell(p - combo.popcornNeed, d - combo.drinkNeed, c - combo.candyNeed);
                    long savings = comboCents[k] + bestCents[leftover];

                    if (savings > bestCents[here]) {
                        bestCents[here]  = savings;
                        firstCombo[here] = k;
                    }
                }
            }
        }
    }

    //walk back through the table to see which combos were used
    vector<int> usedIndexes;
    int p = popcorn, d = drinks, c = candy;
    while (firstCombo[cell(p, d, c)] != -1) {
        int k = firstCombo[cell(p, d, c)];
        usedIndexes.push_back(k);
        p -= combos[k].popcornNeed;
        d -= combos[k].drinkNeed;
        c -= combos[k].candyNeed;
    }

    //list them in menu order so matching combos sit together on the receipt
    sort(usedIndexes.begin(), usedIndexes.end());

    appliedCombos.clear();
    for (int k : usedIndexes) {
        appliedCombos.push_back(combos[k]);
    }

    totalDiscount = bestCents[cell(popcorn, drinks, candy)] / 100.0;
    return getTotalAfterDiscount();
}

const vector<Combo>& Order::getAppliedCombos() const {
    return appliedCombos;
}

const vector<Combo>& Order::getAvailableCombos() const {
    return combos;
}
