// Name: Zachary Martin
// Date: 12/12/2026
// E-mail: zamartin1@dmacc.edu
// Overview: Section 4 - Payments and Receipts.
//           Payment takes the customer's Order at checkout, adds tax, takes
//           cash or card, removes the items from Inventory, prints a receipt,
//           and keeps every receipt for the end-of-session sales report.

#ifndef PAYMENT_H
#define PAYMENT_H

#include "Inventory.h"
#include "Order.h"
#include <map>
#include <string>
#include <vector>

// One line on a receipt. Copies the name and price so the receipt stays
// correct even if the menu changes later.
struct ReceiptLine {
    string name;
    int quantity;
    double unitPrice;
    double lineTotal() const { return unitPrice * quantity; }
};

struct Receipt {
    int receiptNumber = 0;
    vector<ReceiptLine> lines;
    vector<Combo> combos;
    double subtotal = 0.0;
    double discount = 0.0;
    double tax = 0.0;
    double total = 0.0;
    string paymentMethod;
    double amountTendered = 0.0;
    double change = 0.0;
};

class Payment {
public:
    static constexpr double TAX_RATE = 0.07;   // 7% sales tax

    // Runs the whole checkout. Returns true if the sale went through.
    bool checkout(Order& order, Inventory& inventory);

    void printReceipt(const Receipt& receipt) const;
    void printSalesReport() const;

    double calculateTax(double amount) const;
    const vector<Receipt>& getSales() const { return sales; }

    // Checkout in steps, with no console input, so the GUI can use the same
    // rules as the console. checkout() above is built from these too.

    // Returns "" if every line in the order is in stock, otherwise a message.
    string checkStock(const Order& order, const Inventory& inventory) const;

    // Builds a receipt for the order: lines, combos, subtotal, tax and total.
    // It has no receipt number or payment yet.
    Receipt buildReceipt(const Order& order) const;

    // Takes payment and finishes the sale: removes the items from inventory,
    // numbers and saves the receipt, and empties the cart. method is "Cash"
    // or "Card" (tendered is ignored for card). Returns false and sets error
    // if the order is empty, something is out of stock, or the cash is short.
    bool completeSale(Order& order, Inventory& inventory, const string& method,
                      double tendered, Receipt& receipt, string& error);

    // The receipt and sales report as text, for the console or a GUI.
    string formatReceipt(const Receipt& receipt) const;
    string formatSalesReport() const;

private:
    int nextReceiptNumber = 1001;
    vector<Receipt> sales;

    bool collectPayment(Receipt& receipt);
    void finishSale(Order& order, Inventory& inventory, Receipt& receipt);
    static int readChoice();
    static double readAmount();
};

#endif
