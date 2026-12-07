// Movie Theater Ordering System - Go Team Go (CIS164).
// Entry point that ties the four sections together.

#include "Menu.h"
#include "Order.h"
#include "Inventory.h"
#include "Payment.h"
#include <cmath>
#include <iomanip>
#include <iostream>
#include <limits>
#include <string>
#include <vector>

using namespace std;

int readNumber() {
    int number;
    while (!(cin >> number)) {
        if (cin.eof()) {
            return 0;
        }
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Please enter a number: ";
    }
    return number;
}

double readMoney() {
    double amount;
    while (!(cin >> amount)) {
        if (cin.eof()) {
            return 0.0;
        }
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Please enter an amount: $";
    }
    return amount;
}

void printMenu(const vector<ConcessionItem*>& items, Inventory& inventory) {
    string lastCategory;
    for (size_t i = 0; i < items.size(); ++i) {
        if (items[i]->getCategory() != lastCategory) {
            lastCategory = items[i]->getCategory();
            cout << "\n" << lastCategory << ":\n";
        }

        bool soldOut = !items[i]->isAvailable() ||
                       inventory.checkInventory(items[i]->getName()) <= 0;

        cout << "  " << right << setw(2) << (i + 1) << ") "
             << left << setw(18) << items[i]->getDisplayText()
             << right << "$" << items[i]->getPrice()
             << (soldOut ? "  SOLD OUT" : "") << "\n";
    }
}

void printCart(const Order& order) {
    if (order.isEmpty()) {
        cout << "\nYour order is empty.\n";
        return;
    }

    cout << "\n----- Your order -----\n";
    const vector<OrderLine>& lines = order.getItems();
    for (size_t i = 0; i < lines.size(); ++i) {
        cout << "  " << (i + 1) << ") " << lines[i].quantity << " x "
             << left << setw(18) << lines[i].item->getName()
             << right << "$" << lines[i].getLineTotal() << "\n";
    }
    cout << "Subtotal: $" << order.getSubtotal() << "\n";
    for (const Combo& combo : order.getAppliedCombos()) {
        cout << combo.name << ": -$" << combo.discount << "\n";
    }
    cout << "Total before tax: $" << order.getTotalAfterDiscount() << "\n";
    cout << "----------------------\n";
}

void printDeals(const Order& order) {
    cout << "\n----- Combo deals -----\n";
    for (const Combo& combo : order.getAvailableCombos()) {
        cout << combo.name << ": " << combo.getDescription() << "\n";
    }
    cout << "Combos are added to your order automatically when it qualifies.\n";
}

void addItemToOrder(Order& order, const vector<ConcessionItem*>& items, Inventory& inventory) {
    printMenu(items, inventory);
    cout << "\nItem number to add (0 to go back): ";
    int pick = readNumber();

    if (pick == 0) {
        return;
    }
    if (pick < 1 || pick > static_cast<int>(items.size())) {
        cout << "There's no item " << pick << ".\n";
        return;
    }

    ConcessionItem* item = items[pick - 1];

    int inStock = inventory.checkInventory(item->getName());
    if (order.getQuantityOf(item) >= inStock) {
        if (inStock <= 0) {
            cout << "Sorry, " << item->getName() << " is sold out.\n";
        } else {
            cout << "Sorry, we only have " << inStock << " " << item->getName()
                 << " left, and they're all in your order.\n";
        }
        return;
    }

    if (order.addItem(item)) {
        cout << "Added " << item->getName() << ".\n";
        printCart(order);
    } else {
        cout << "Sorry, " << item->getName() << " isn't available right now.\n";
    }
}

void removeItemFromOrder(Order& order) {
    if (order.isEmpty()) {
        cout << "\nYour order is empty.\n";
        return;
    }

    printCart(order);
    cout << "\nRow number to remove one of (0 to go back): ";
    int row = readNumber();

    if (row == 0) {
        return;
    }
    if (row < 1 || row > static_cast<int>(order.getItems().size())) {
        cout << "There's no row " << row << ".\n";
        return;
    }

    string name = order.getItems()[row - 1].item->getName();
    order.removeItem(row - 1);
    cout << "Removed one " << name << ".\n";
    printCart(order);
}

void manageInventory(const vector<ConcessionItem*>& items, Inventory& inventory) {
    cout << "\n===== Inventory =====\n";
    inventory.displayInventory();

    cout << "\nRestock an item? Enter its menu number (0 to go back): ";
    int pick = readNumber();

    if (pick == 0) {
        return;
    }
    if (pick < 1 || pick > static_cast<int>(items.size())) {
        cout << "There's no item " << pick << ".\n";
        return;
    }

    cout << "How many " << items[pick - 1]->getName() << " to add: ";
    int amount = readNumber();
    if (amount < 1) {
        cout << "Nothing added.\n";
        return;
    }

    inventory.restockInventory(items[pick - 1]->getName(), amount);
}

void checkout(Order& order, Inventory& inventory, Payment& payment) {
    if (order.isEmpty()) {
        cout << "\nYour order is empty.\n";
        return;
    }

    printCart(order);
    double afterDiscount = order.getTotalAfterDiscount();
    double tax = payment.calculateTax(afterDiscount);
    double total = afterDiscount + tax;
    cout << "Tax: $" << tax << "\n";
    cout << "Total: $" << total << "\n";

    cout << "\nPay with 1) Cash  2) Card  (0 to go back): ";
    int method = readNumber();

    string paymentType;
    double amountPaid = 0.0;

    if (method == 1) {
        paymentType = "Cash";
        cout << "Amount given: $";
        amountPaid = readMoney();

        if (lround(amountPaid * 100) < lround(total * 100)) {
            cout << "Not enough money. The total is $" << total
                 << ". Your order is still saved.\n";
            return;
        }
    } else if (method == 2) {
        paymentType = "Card";
        amountPaid = total;
    } else {
        if (method != 0) {
            cout << "Please choose 1 or 2.\n";
        }
        cout << "Checkout canceled. Your order is still saved.\n";
        return;
    }

    for (const OrderLine& line : order.getItems()) {
        inventory.updateInventory(line.item->getName(), line.quantity);
    }

    int receiptNumber = payment.recordSale(total);
    payment.printReceipt(order, receiptNumber, paymentType, amountPaid);

    order.clear();
}

int main() {
    cout << fixed << setprecision(2);
    cout << "Movie Theater Ordering System\n";

    Menu menu;
    menu.loadMenu();
    vector<ConcessionItem*> items = menu.getAllItems();

    Inventory inventory;
    inventory.loadInventory(items);

    Payment payment;
    Order order;

    int choice = -1;
    while (choice != 0) {
        cout << "\n===== Main Menu =====\n"
             << "1) View the menu\n"
             << "2) Add an item\n"
             << "3) Remove an item\n"
             << "4) View my order\n"
             << "5) View combo deals\n"
             << "6) Check out\n"
             << "7) Inventory (manager)\n"
             << "0) Quit\n"
             << "Choose: ";
        choice = readNumber();

        switch (choice) {
            case 1:
                printMenu(items, inventory);
                break;
            case 2:
                addItemToOrder(order, items, inventory);
                break;
            case 3:
                removeItemFromOrder(order);
                break;
            case 4:
                printCart(order);
                break;
            case 5:
                printDeals(order);
                break;
            case 6:
                checkout(order, inventory, payment);
                break;
            case 7:
                manageInventory(items, inventory);
                break;
            case 0:
                break;
            default:
                cout << "Please choose 0-7.\n";
        }
    }

    payment.printSalesReport();
    cout << "Goodbye!\n";
    return 0;
}
