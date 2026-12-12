/* Sabrina Reed, slreed6@dmacc.edu, 12/6/2026
*
* Ordering + combo deals
*
* An Order is the customer's cart. It keeps track of what they picked and
* how many of each, and every time the cart changes it works out which
* combo deals save the customer the most money.
*/

#ifndef ORDER_H
#define ORDER_H

#include <string>
#include <vector>

#include "Product.h"   // Pulls in Concession items

using namespace std;

struct Combo {
   string name;
   int popcornNeed;
   int drinkNeed;
   int candyNeed;
   double discount;

   // for showing in the GUI, e.g. "1 Popcorn + 1 Drink + 1 Candy - save $4.00"
   string getDescription() const;
};

// shows one row in the cart. an item and how many of it the customer wants
struct OrderLine {
   ConcessionItem* item;
   int quantity;

   double getLineTotal() const;   // price x quantity
};

class Order {
public:
   Order();

   // Every one of these re-checks the combos automatically

   // adds quantity of an item
   bool addItem(ConcessionItem* item, int quantity = 1);

   // removes the item when the quantity is 0
   bool removeItem(int index);

   // remmoves the whole row at index whatever its quantity.
   bool removeLine(int index);

   // empties the cart after checkout
   void clear();

   // reads the cart
   const vector<OrderLine>& getItems() const;
   bool isEmpty() const;
   int getItemCount() const;
   int getQuantityOf(const ConcessionItem* item) const;

   // handles money functions
   double getSubtotal() const;            // before any discounts
   double getTotalDiscount() const;       // savings from combos
   double getTotalAfterDiscount() const;  // subtotal minues discount (tax gets added at checkout)

   // processes the best combo for the items in the cart
   double processCombos();

   // The combos applied to this order. A combo used twice appears twice.
   const vector<Combo>& getAppliedCombos() const;

   // Every combo our theater offers
   const vector<Combo>& getAvailableCombos() const;

private:
   vector<OrderLine> items;
   vector<Combo> combos;
   vector<Combo> appliedCombos;
   double totalDiscount;

   int findLine(const ConcessionItem* item) const;
};

#endif
