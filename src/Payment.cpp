// Name: Zachary Martin
// Date: 12/12/2026
// E-mail: zamartin1@dmacc.edu
// Overview: Section 4 - Payments and Receipts.
//           Checkout flow: check the order isn't empty and everything is still
//           in stock, show the total with tax, collect cash or card, remove the
//           items from inventory, print the receipt, save it for the sales
//           report, and empty the cart.

#include "Payment.h"
#include <algorithm>
#include <cmath>
#include <ctime>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <sstream>

namespace fs = std::filesystem;

// Rounds to the nearest cent so tax and change never show fractions of a cent.
static double roundCents(double amount) {
    return std::round(amount * 100.0) / 100.0;
}

// Formats a dollar amount with two decimals, e.g. 4.5 -> "4.50".
static string to_string_cents(double amount) {
    ostringstream out;
    out << fixed << setprecision(2) << amount;
    return out.str();
}

// The current date and time, e.g. "12/12/2026 11:04 PM".
static string currentTimestamp() {
    time_t now = time(nullptr);
    tm local{};
#ifdef _WIN32
    localtime_s(&local, &now);
#else
    localtime_r(&now, &local);
#endif
    ostringstream out;
    out << put_time(&local, "%m/%d/%Y %I:%M %p");
    return out.str();
}

// Reads the number out of a file name like "receipt_1001.txt".
// Returns -1 if the file isn't a receipt.
static int receiptNumberFromFile(const fs::path& file) {
    const string prefix = "receipt_";
    const string suffix = ".txt";
    string name = file.filename().string();

    if (name.size() <= prefix.size() + suffix.size() ||
        name.compare(0, prefix.size(), prefix) != 0 ||
        name.compare(name.size() - suffix.size(), suffix.size(), suffix) != 0) {
        return -1;
    }
    string digits = name.substr(prefix.size(), name.size() - prefix.size() - suffix.size());
    if (digits.size() > 9 || digits.find_first_not_of("0123456789") != string::npos) {
        return -1;
    }
    return stoi(digits);
}

Payment::Payment() {
    setReceiptFolder("receipts");
}

void Payment::setReceiptFolder(const string& folder) {
    receiptFolder = folder;
    vector<int> saved = listSavedReceipts();
    if (!saved.empty() && saved.front() >= nextReceiptNumber) {
        nextReceiptNumber = saved.front() + 1;
    }
}

string Payment::getReceiptPath(int receiptNumber) const {
    fs::path file = fs::path(receiptFolder) / ("receipt_" + to_string(receiptNumber) + ".txt");
    return file.string();
}

vector<int> Payment::listSavedReceipts() const {
    vector<int> numbers;
    try {
        if (!fs::is_directory(receiptFolder)) {
            return numbers;
        }
        for (const fs::directory_entry& entry : fs::directory_iterator(receiptFolder)) {
            if (!entry.is_regular_file()) {
                continue;
            }
            int number = receiptNumberFromFile(entry.path());
            if (number > 0) {
                numbers.push_back(number);
            }
        }
    } catch (const fs::filesystem_error&) {
        // Folder can't be read: show whatever was found so far.
    }
    sort(numbers.begin(), numbers.end(), greater<int>());   // newest first
    return numbers;
}

string Payment::loadSavedReceipt(int receiptNumber) const {
    ifstream file(getReceiptPath(receiptNumber));
    if (!file) {
        return "";
    }
    ostringstream text;
    text << file.rdbuf();
    return text.str();
}

// Writes the receipt to receipt_<number>.txt. A failed save doesn't undo the
// sale; it's reported through lastReceiptSaved() / getLastSaveMessage().
void Payment::saveReceipt(const Receipt& receipt) {
    string path = getReceiptPath(receipt.receiptNumber);
    std::error_code error;
    fs::create_directories(receiptFolder, error);

    ofstream file(path);
    if (error || !file) {
        lastSaveOk = false;
        lastSaveMessage = "Couldn't save receipt #" + to_string(receipt.receiptNumber)
                          + " to " + path;
        return;
    }
    file << formatReceipt(receipt);
    file.close();

    lastSaveOk = !file.fail();
    lastSaveMessage = lastSaveOk ? "Receipt saved to " + path
                                 : "Couldn't write receipt to " + path;
}

double Payment::calculateTax(double amount) const {
    return roundCents(amount * TAX_RATE);
}

string Payment::checkStock(const Order& order, const Inventory& inventory) const {
    for (const OrderLine& line : order.getItems()) {
        if (inventory.checkInventory(line.item->getName()) < line.quantity) {
            return "Sorry, we don't have enough " + line.item->getName()
                   + " left. Please update your order.";
        }
    }
    return "";
}

Receipt Payment::buildReceipt(const Order& order) const {
    Receipt receipt;
    for (const OrderLine& line : order.getItems()) {
        receipt.lines.push_back({line.item->getName(), line.quantity, line.item->getPrice()});
    }
    receipt.combos   = order.getAppliedCombos();
    receipt.subtotal = roundCents(order.getSubtotal());
    receipt.discount = roundCents(order.getTotalDiscount());
    receipt.tax      = calculateTax(order.getTotalAfterDiscount());
    receipt.total    = roundCents(order.getTotalAfterDiscount() + receipt.tax);
    return receipt;
}

// Payment went through: take the items out of inventory, number and save the
// receipt, and empty the cart.
void Payment::finishSale(Order& order, Inventory& inventory, Receipt& receipt) {
    for (const OrderLine& line : order.getItems()) {
        inventory.updateInventory(line.item->getName(), line.quantity);
    }
    receipt.receiptNumber = nextReceiptNumber++;
    receipt.timestamp = currentTimestamp();
    sales.push_back(receipt);
    saveReceipt(receipt);
    order.clear();
}

bool Payment::completeSale(Order& order, Inventory& inventory, const string& method,
                           double tendered, Receipt& receipt, string& error) {
    if (order.isEmpty()) {
        error = "The order is empty. Add something before checking out.";
        return false;
    }
    error = checkStock(order, inventory);
    if (!error.empty()) {
        return false;
    }

    receipt = buildReceipt(order);
    if (method == "Card") {
        receipt.paymentMethod  = "Card";
        receipt.amountTendered = receipt.total;   // card pays the exact amount
        receipt.change         = 0.0;
    } else if (method == "Cash") {
        if (roundCents(tendered) < receipt.total) {
            error = "That's not enough cash. The total is $" + to_string_cents(receipt.total) + ".";
            return false;
        }
        receipt.paymentMethod  = "Cash";
        receipt.amountTendered = roundCents(tendered);
        receipt.change         = roundCents(tendered - receipt.total);
    } else {
        error = "Choose cash or card.";
        return false;
    }

    finishSale(order, inventory, receipt);
    return true;
}

bool Payment::checkout(Order& order, Inventory& inventory) {
    if (order.isEmpty()) {
        cout << "\nYour order is empty. Add something before checking out.\n";
        return false;
    }

    // Make sure there is still enough stock for every line before taking money.
    string stockError = checkStock(order, inventory);
    if (!stockError.empty()) {
        cout << "\n" << stockError << "\n";
        return false;
    }

    Receipt receipt = buildReceipt(order);

    cout << fixed << setprecision(2);
    cout << "\n----- Checkout -----\n"
         << "Subtotal:  $" << receipt.subtotal << "\n";
    if (receipt.discount > 0) {
        cout << "Combos:   -$" << receipt.discount << "\n";
    }
    cout << "Tax (7%):  $" << receipt.tax << "\n"
         << "Total:     $" << receipt.total << "\n";

    if (!collectPayment(receipt)) {
        cout << "Checkout cancelled. Your order is still in your cart.\n";
        return false;
    }

    finishSale(order, inventory, receipt);
    printReceipt(receipt);
    cout << getLastSaveMessage() << "\n";
    return true;
}

// Asks for cash or card. Returns false if the customer cancels.
bool Payment::collectPayment(Receipt& receipt) {
    while (true) {
        cout << "\nHow would you like to pay?\n"
             << "1) Cash\n"
             << "2) Card\n"
             << "0) Cancel\n"
             << "Choose: ";
        int choice = readChoice();

        if (choice == 0) {
            return false;
        }
        if (choice == 2) {
            receipt.paymentMethod = "Card";
            receipt.amountTendered = receipt.total;   // card pays the exact amount
            receipt.change = 0.0;
            cout << "Card approved.\n";
            return true;
        }
        if (choice == 1) {
            cout << "Cash amount: $";
            double cash = readAmount();
            if (cash < 0) {
                return false;   // input ended
            }
            if (roundCents(cash) < receipt.total) {
                cout << "That's not enough. The total is $" << receipt.total << ".\n";
                continue;
            }
            receipt.paymentMethod = "Cash";
            receipt.amountTendered = roundCents(cash);
            receipt.change = roundCents(cash - receipt.total);
            return true;
        }
        cout << "Please choose 0, 1, or 2.\n";
    }
}

// Writes one money row on the receipt with the amount right-aligned.
static void writeRow(ostream& out, const string& label, double amount, bool negative = false) {
    string money = (negative ? "-$" : "$") + to_string_cents(amount);
    out << " " << left << setw(20) << label << right << setw(9) << money << "\n";
}

string Payment::formatReceipt(const Receipt& receipt) const {
    ostringstream out;
    out << fixed << setprecision(2);
    out << "==============================\n"
        << "        GTG Theaters\n"
        << "      Receipt #" << receipt.receiptNumber << "\n";
    if (!receipt.timestamp.empty()) {
        // Center the date and time under the receipt number.
        size_t pad = receipt.timestamp.size() < 30 ? (30 - receipt.timestamp.size()) / 2 : 0;
        out << string(pad, ' ') << receipt.timestamp << "\n";
    }
    out << "==============================\n";
    for (const ReceiptLine& line : receipt.lines) {
        writeRow(out, to_string(line.quantity) + " x " + line.name, line.lineTotal());
    }
    out << "------------------------------\n";
    writeRow(out, "Subtotal", receipt.subtotal);
    for (const Combo& combo : receipt.combos) {
        writeRow(out, combo.name, combo.discount, true);
    }
    writeRow(out, "Tax (7%)", receipt.tax);
    writeRow(out, "TOTAL", receipt.total);
    out << "------------------------------\n"
        << " Paid by " << receipt.paymentMethod << "\n";
    if (receipt.paymentMethod == "Cash") {
        writeRow(out, "Cash tendered", receipt.amountTendered);
        writeRow(out, "Change", receipt.change);
    }
    out << "==============================\n"
        << "   Thanks for visiting GTG!\n"
        << "==============================\n";
    return out.str();
}

void Payment::printReceipt(const Receipt& receipt) const {
    cout << "\n" << formatReceipt(receipt);
}

string Payment::formatSalesReport() const {
    ostringstream out;
    out << fixed << setprecision(2);
    out << "===== End of Session Sales Report =====\n";
    if (sales.empty()) {
        out << "No sales this session.\n";
        return out.str();
    }

    double subtotal = 0, discounts = 0, tax = 0, revenue = 0, cash = 0, card = 0;
    int itemsSold = 0;
    map<string, int> soldByItem;

    for (const Receipt& r : sales) {
        subtotal  += r.subtotal;
        discounts += r.discount;
        tax       += r.tax;
        revenue   += r.total;
        (r.paymentMethod == "Cash" ? cash : card) += r.total;
        for (const ReceiptLine& line : r.lines) {
            itemsSold += line.quantity;
            soldByItem[line.name] += line.quantity;
        }
    }

    string bestSeller;
    int bestCount = 0;
    for (const auto& pair : soldByItem) {
        if (pair.second > bestCount) {
            bestSeller = pair.first;
            bestCount = pair.second;
        }
    }

    out << "Transactions:      " << sales.size() << "\n"
        << "Items sold:        " << itemsSold << "\n"
        << "Sales before tax:  $" << subtotal << "\n"
        << "Combo discounts:  -$" << discounts << "\n"
        << "Tax collected:     $" << tax << "\n"
        << "Total revenue:     $" << revenue << "\n"
        << "  Cash:            $" << cash << "\n"
        << "  Card:            $" << card << "\n"
        << "Best seller:       " << bestSeller << " (" << bestCount << " sold)\n"
        << "=======================================\n";
    return out.str();
}

void Payment::printSalesReport() const {
    cout << "\n" << formatSalesReport();
}

// Reads a whole number. Returns 0 (cancel) if input ends.
int Payment::readChoice() {
    int value;
    while (!(cin >> value)) {
        if (cin.eof()) {
            return 0;
        }
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Please enter a number: ";
    }
    return value;
}

// Reads a dollar amount. Returns -1 if input ends.
double Payment::readAmount() {
    double value;
    while (!(cin >> value) || value < 0) {
        if (cin.eof()) {
            return -1;
        }
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Please enter a dollar amount: $";
    }
    return value;
}
