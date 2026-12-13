// Name: Zachary Martin
// Date: 12/12/2026
// E-mail: zamartin1@dmacc.edu
// Overview: Qt GUI for the Movie Theater Ordering System.
//           One window with three tabs:
//             Register  - menu, cart with live combo discounts, cash/card
//                         checkout and the receipt for the last sale
//             Inventory - stock counts and restocking (manager)
//             Receipts  - every saved receipt, including past sessions
//             Sales     - the end-of-session sales report
//           It uses the same Menu, Order, Inventory and Payment classes as
//           the console app, so both follow the same rules.

#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <vector>

#include "Inventory.h"
#include "Menu.h"
#include "Order.h"
#include "Payment.h"

class QDoubleSpinBox;
class QLabel;
class QListWidget;
class QPlainTextEdit;
class QPushButton;
class QRadioButton;
class QSpinBox;
class QTableWidget;
class QTreeWidget;
class QTreeWidgetItem;

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget* parent = nullptr);

private slots:
    void addSelectedItem();
    void removeOne();
    void removeLine();
    void clearOrder();
    void paymentMethodChanged();
    void cashAmountChanged();
    void payExact();
    void pay();
    void restockSelected();
    void showSavedReceipt();
    void openReceiptFolder();

private:
    // The four sections' classes. The window owns them for the session.
    Menu menu;
    Inventory inventory;
    Order order;
    Payment payment;
    std::vector<ConcessionItem*> items;

    // Register tab
    QTreeWidget* menuTree;
    QSpinBox* quantitySpin;
    QPushButton* addButton;
    QTableWidget* cartTable;
    QPushButton* removeOneButton;
    QPushButton* removeLineButton;
    QPushButton* clearButton;
    QLabel* subtotalLabel;
    QLabel* combosLabel;
    QLabel* taxLabel;
    QLabel* totalLabel;
    QRadioButton* cashRadio;
    QRadioButton* cardRadio;
    QDoubleSpinBox* cashSpin;
    QPushButton* exactButton;
    QLabel* changeLabel;
    QPushButton* payButton;
    QPlainTextEdit* receiptView;

    // Inventory tab
    QTableWidget* inventoryTable;
    QSpinBox* restockSpin;

    // Receipts tab
    QListWidget* receiptList;
    QPlainTextEdit* savedReceiptView;

    // Sales tab
    QPlainTextEdit* reportView;

    QWidget* buildRegisterTab();
    QWidget* buildInventoryTab();
    QWidget* buildReceiptsTab();
    QWidget* buildSalesTab();

    void refreshMenu();
    void refreshCart();
    void refreshTotals();
    void refreshInventory();
    void refreshReport();
    void refreshReceiptList();
    void refreshAll();

    ConcessionItem* selectedMenuItem() const;
    int selectedCartRow() const;
};

#endif
