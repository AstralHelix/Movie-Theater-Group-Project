// Overview: Movie Theater Ordering System - Go Team Go - Advanced C++ CIS164


#include "Menu.h"
#include "Order.h"
#include "Inventory.h"
#include "Payment.h"
#include <iomanip>
#include <iostream>
#include <limits>
#include <string>
#include <vector>

using namespace std;

//keeps prompting the customer until they enter a number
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

//prints the numbered menu to the customer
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

//shows the customers current order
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

//prints the combo deals to the customer
void printDeals(const Order& order) {
    cout << "\n----- Combo deals -----\n";
    for (const Combo& combo : order.getAvailableCombos()) {
        cout << combo.name << ": " << combo.getDescription() << "\n";
    }
    cout << "Combos are added to your order automatically when it qualifies.\n";
}

//runs when customer chooses option 2 to add an item. prints the menu, asks
//what they would like, checks that it's in stock, and adds it to the order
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

//when the customer chooses option 3 to remove an item, this allows them to make
//changes to the cart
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

int main() {
    cout << fixed << setprecision(2);
    cout << "Welcome to GTG Theaters!";

    Menu menu;
    menu.loadMenu();
    vector<ConcessionItem*> items = menu.getAllItems();

    Inventory inventory;
    inventory.loadInventory(items);

    Payment payment;
    Order order;

    int choice = -1;
    while (choice != 0) {
        cout << "\n===== How can we help you? =====\n"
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
            payment.checkout(order, inventory);
            break;
        case 7:
            inventory.displayInventory();
            break;
        case 0:
            break;
        default:
            cout << "Please choose 0-7.\n";
        }
    }

    payment.printSalesReport();
    cout << "Enjoy Your Movie!\n";
    return 0;
}
