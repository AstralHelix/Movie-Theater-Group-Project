// Name: Zachary Martin
// Date: 12/12/2026
// E-mail: zamartin1@dmacc.edu
// Overview: Builds the GUI window and connects the buttons to the Menu,
//           Order, Inventory and Payment classes. Every change to the cart
//           refreshes the cart table and the totals; every sale also
//           refreshes the stock counts, the saved receipts list and the
//           sales report.

#include "MainWindow.h"

#include <QAbstractItemView>
#include <QButtonGroup>
#include <QCoreApplication>
#include <QDesktopServices>
#include <QDir>
#include <QDoubleSpinBox>
#include <QFileInfo>
#include <QFontDatabase>
#include <QFormLayout>
#include <QGroupBox>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QLabel>
#include <QListWidget>
#include <QMessageBox>
#include <QPlainTextEdit>
#include <QPushButton>
#include <QRadioButton>
#include <QSpinBox>
#include <QSplitter>
#include <QStatusBar>
#include <QTabWidget>
#include <QTableWidget>
#include <QTreeWidget>
#include <QUrl>
#include <QVBoxLayout>

// Formats a dollar amount, e.g. 4.5 -> "$4.50".
static QString money(double amount) {
    return "$" + QString::number(amount, 'f', 2);
}

static QString qstr(const std::string& text) {
    return QString::fromStdString(text);
}

// A read-only table cell. Numbers are right-aligned like on the receipt.
static QTableWidgetItem* cell(const QString& text, bool number = false) {
    QTableWidgetItem* item = new QTableWidgetItem(text);
    item->setFlags(item->flags() & ~Qt::ItemIsEditable);
    if (number) {
        item->setTextAlignment(Qt::AlignRight | Qt::AlignVCenter);
    }
    return item;
}

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent) {
    menu.loadMenu();
    items = menu.getAllItems();
    inventory.loadInventory(items);

    // Keep receipts next to the program so they're in the same place no
    // matter where it's started from.
    QString receiptFolder = QDir(QCoreApplication::applicationDirPath()).filePath("receipts");
    payment.setReceiptFolder(QDir::toNativeSeparators(receiptFolder).toStdString());

    QTabWidget* tabs = new QTabWidget;
    tabs->addTab(buildRegisterTab(), "Register");
    tabs->addTab(buildInventoryTab(), "Inventory");
    tabs->addTab(buildReceiptsTab(), "Receipts");
    tabs->addTab(buildSalesTab(), "Sales Report");
    setCentralWidget(tabs);

    setWindowTitle("GTG Theaters - Concession Register");
    resize(1150, 700);
    statusBar()->showMessage("Welcome to GTG Theaters!");

    refreshAll();
}

// ---------------------------------------------------------------- layout

QWidget* MainWindow::buildRegisterTab() {
    // Left: the menu, grouped by category.
    menuTree = new QTreeWidget;
    menuTree->setColumnCount(3);
    menuTree->setHeaderLabels({"Item", "Price", "In stock"});
    menuTree->header()->setSectionResizeMode(0, QHeaderView::Stretch);
    menuTree->header()->setSectionResizeMode(1, QHeaderView::ResizeToContents);
    menuTree->header()->setSectionResizeMode(2, QHeaderView::ResizeToContents);
    menuTree->setRootIsDecorated(true);

    quantitySpin = new QSpinBox;
    quantitySpin->setRange(1, 20);
    addButton = new QPushButton("Add to order");

    QHBoxLayout* addRow = new QHBoxLayout;
    addRow->addWidget(new QLabel("Quantity:"));
    addRow->addWidget(quantitySpin);
    addRow->addStretch();
    addRow->addWidget(addButton);

    // The combo deals the theater offers, so the cashier can point them out.
    QString deals;
    for (const Combo& combo : order.getAvailableCombos()) {
        deals += "<b>" + qstr(combo.name).toHtmlEscaped() + "</b>: "
                 + qstr(combo.getDescription()).toHtmlEscaped() + "<br>";
    }
    deals += "<i>Combos are applied automatically.</i>";
    QLabel* dealsLabel = new QLabel(deals);
    dealsLabel->setWordWrap(true);
    QGroupBox* dealsBox = new QGroupBox("Combo deals");
    QVBoxLayout* dealsLayout = new QVBoxLayout(dealsBox);
    dealsLayout->addWidget(dealsLabel);

    QGroupBox* menuBox = new QGroupBox("Menu");
    QVBoxLayout* menuLayout = new QVBoxLayout(menuBox);
    menuLayout->addWidget(menuTree);
    menuLayout->addLayout(addRow);

    QWidget* left = new QWidget;
    QVBoxLayout* leftLayout = new QVBoxLayout(left);
    leftLayout->setContentsMargins(0, 0, 0, 0);
    leftLayout->addWidget(menuBox, 1);
    leftLayout->addWidget(dealsBox);

    // Middle: the cart, totals and payment.
    cartTable = new QTableWidget(0, 4);
    cartTable->setHorizontalHeaderLabels({"Item", "Qty", "Price", "Line total"});
    cartTable->horizontalHeader()->setSectionResizeMode(0, QHeaderView::Stretch);
    cartTable->verticalHeader()->setVisible(false);
    cartTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    cartTable->setSelectionMode(QAbstractItemView::SingleSelection);

    removeOneButton = new QPushButton("Remove one");
    removeLineButton = new QPushButton("Remove line");
    clearButton = new QPushButton("Clear order");
    QHBoxLayout* cartButtons = new QHBoxLayout;
    cartButtons->addWidget(removeOneButton);
    cartButtons->addWidget(removeLineButton);
    cartButtons->addStretch();
    cartButtons->addWidget(clearButton);

    subtotalLabel = new QLabel;
    combosLabel = new QLabel;
    taxLabel = new QLabel;
    totalLabel = new QLabel;
    QFont bold = totalLabel->font();
    bold.setBold(true);
    bold.setPointSize(bold.pointSize() + 3);
    totalLabel->setFont(bold);
    subtotalLabel->setAlignment(Qt::AlignRight);
    combosLabel->setAlignment(Qt::AlignRight);
    taxLabel->setAlignment(Qt::AlignRight);
    totalLabel->setAlignment(Qt::AlignRight);

    QFormLayout* totals = new QFormLayout;
    totals->addRow("Subtotal:", subtotalLabel);
    totals->addRow("Combos:", combosLabel);
    totals->addRow("Tax (7%):", taxLabel);
    totals->addRow("Total:", totalLabel);

    QGroupBox* cartBox = new QGroupBox("Current order");
    QVBoxLayout* cartLayout = new QVBoxLayout(cartBox);
    cartLayout->addWidget(cartTable, 1);
    cartLayout->addLayout(cartButtons);
    cartLayout->addLayout(totals);

    cashRadio = new QRadioButton("Cash");
    cardRadio = new QRadioButton("Card");
    cashRadio->setChecked(true);
    QButtonGroup* methodGroup = new QButtonGroup(this);
    methodGroup->addButton(cashRadio);
    methodGroup->addButton(cardRadio);

    cashSpin = new QDoubleSpinBox;
    cashSpin->setPrefix("$");
    cashSpin->setDecimals(2);
    cashSpin->setRange(0.0, 1000.0);
    cashSpin->setSingleStep(1.0);
    exactButton = new QPushButton("Exact");
    changeLabel = new QLabel;

    QHBoxLayout* methodRow = new QHBoxLayout;
    methodRow->addWidget(cashRadio);
    methodRow->addWidget(cardRadio);
    methodRow->addStretch();

    QHBoxLayout* cashRow = new QHBoxLayout;
    cashRow->addWidget(new QLabel("Cash tendered:"));
    cashRow->addWidget(cashSpin, 1);
    cashRow->addWidget(exactButton);

    payButton = new QPushButton("Pay");
    payButton->setFont(bold);
    payButton->setMinimumHeight(40);

    QGroupBox* payBox = new QGroupBox("Checkout");
    QVBoxLayout* payLayout = new QVBoxLayout(payBox);
    payLayout->addLayout(methodRow);
    payLayout->addLayout(cashRow);
    payLayout->addWidget(changeLabel);
    payLayout->addWidget(payButton);

    QWidget* middle = new QWidget;
    QVBoxLayout* middleLayout = new QVBoxLayout(middle);
    middleLayout->setContentsMargins(0, 0, 0, 0);
    middleLayout->addWidget(cartBox, 1);
    middleLayout->addWidget(payBox);

    // Right: the receipt for the last sale, in the same layout as the console.
    receiptView = new QPlainTextEdit;
    receiptView->setReadOnly(true);
    receiptView->setFont(QFontDatabase::systemFont(QFontDatabase::FixedFont));
    receiptView->setPlaceholderText("The receipt appears here after a sale.");
    QGroupBox* receiptBox = new QGroupBox("Last receipt");
    QVBoxLayout* receiptLayout = new QVBoxLayout(receiptBox);
    receiptLayout->addWidget(receiptView);

    QSplitter* splitter = new QSplitter;
    splitter->addWidget(left);
    splitter->addWidget(middle);
    splitter->addWidget(receiptBox);
    splitter->setStretchFactor(0, 4);
    splitter->setStretchFactor(1, 4);
    splitter->setStretchFactor(2, 3);

    connect(addButton, &QPushButton::clicked, this, &MainWindow::addSelectedItem);
    connect(menuTree, &QTreeWidget::itemDoubleClicked, this, &MainWindow::addSelectedItem);
    connect(removeOneButton, &QPushButton::clicked, this, &MainWindow::removeOne);
    connect(removeLineButton, &QPushButton::clicked, this, &MainWindow::removeLine);
    connect(clearButton, &QPushButton::clicked, this, &MainWindow::clearOrder);
    connect(cashRadio, &QRadioButton::toggled, this, &MainWindow::paymentMethodChanged);
    connect(cashSpin, QOverload<double>::of(&QDoubleSpinBox::valueChanged),
            this, &MainWindow::cashAmountChanged);
    connect(exactButton, &QPushButton::clicked, this, &MainWindow::payExact);
    connect(payButton, &QPushButton::clicked, this, &MainWindow::pay);

    QWidget* page = new QWidget;
    QVBoxLayout* pageLayout = new QVBoxLayout(page);
    pageLayout->addWidget(splitter);
    return page;
}

QWidget* MainWindow::buildInventoryTab() {
    inventoryTable = new QTableWidget(0, 3);
    inventoryTable->setHorizontalHeaderLabels({"Item", "Category", "In stock"});
    inventoryTable->horizontalHeader()->setSectionResizeMode(0, QHeaderView::Stretch);
    inventoryTable->verticalHeader()->setVisible(false);
    inventoryTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    inventoryTable->setSelectionMode(QAbstractItemView::SingleSelection);

    restockSpin = new QSpinBox;
    restockSpin->setRange(1, 500);
    restockSpin->setValue(10);
    QPushButton* restockButton = new QPushButton("Restock selected");
    connect(restockButton, &QPushButton::clicked, this, &MainWindow::restockSelected);

    QHBoxLayout* restockRow = new QHBoxLayout;
    restockRow->addStretch();
    restockRow->addWidget(new QLabel("Add:"));
    restockRow->addWidget(restockSpin);
    restockRow->addWidget(restockButton);

    QWidget* page = new QWidget;
    QVBoxLayout* layout = new QVBoxLayout(page);
    layout->addWidget(inventoryTable);
    layout->addLayout(restockRow);
    return page;
}

QWidget* MainWindow::buildReceiptsTab() {
    receiptList = new QListWidget;
    receiptList->setMinimumWidth(260);
    savedReceiptView = new QPlainTextEdit;
    savedReceiptView->setReadOnly(true);
    savedReceiptView->setFont(QFontDatabase::systemFont(QFontDatabase::FixedFont));
    savedReceiptView->setPlaceholderText("Pick a receipt to view it.");

    QPushButton* refreshButton = new QPushButton("Refresh");
    QPushButton* folderButton = new QPushButton("Open receipts folder");
    connect(receiptList, &QListWidget::currentRowChanged, this, &MainWindow::showSavedReceipt);
    connect(refreshButton, &QPushButton::clicked, this, &MainWindow::refreshReceiptList);
    connect(folderButton, &QPushButton::clicked, this, &MainWindow::openReceiptFolder);

    QHBoxLayout* buttons = new QHBoxLayout;
    buttons->addWidget(refreshButton);
    buttons->addWidget(folderButton);

    QWidget* left = new QWidget;
    QVBoxLayout* leftLayout = new QVBoxLayout(left);
    leftLayout->setContentsMargins(0, 0, 0, 0);
    leftLayout->addWidget(receiptList, 1);
    leftLayout->addLayout(buttons);

    QSplitter* splitter = new QSplitter;
    splitter->addWidget(left);
    splitter->addWidget(savedReceiptView);
    splitter->setStretchFactor(1, 1);

    QWidget* page = new QWidget;
    QVBoxLayout* layout = new QVBoxLayout(page);
    layout->addWidget(splitter);
    return page;
}

QWidget* MainWindow::buildSalesTab() {
    reportView = new QPlainTextEdit;
    reportView->setReadOnly(true);
    reportView->setFont(QFontDatabase::systemFont(QFontDatabase::FixedFont));

    QWidget* page = new QWidget;
    QVBoxLayout* layout = new QVBoxLayout(page);
    layout->addWidget(reportView);
    return page;
}

// ---------------------------------------------------------------- refresh

void MainWindow::refreshMenu() {
    // Remember which item was selected so a refresh doesn't lose it.
    ConcessionItem* selected = selectedMenuItem();

    menuTree->clear();
    for (const std::string& category : menu.getCategories()) {
        QTreeWidgetItem* group = new QTreeWidgetItem(menuTree, {qstr(category)});
        group->setFlags(group->flags() & ~Qt::ItemIsSelectable);

        for (size_t i = 0; i < items.size(); ++i) {
            ConcessionItem* item = items[i];
            if (item->getCategory() != category) {
                continue;
            }
            int inStock = inventory.checkInventory(item->getName());
            bool soldOut = !item->isAvailable() || inStock <= 0;

            QTreeWidgetItem* row = new QTreeWidgetItem(group);
            row->setText(0, qstr(item->getName()));
            row->setText(1, money(item->getPrice()));
            row->setText(2, soldOut ? "SOLD OUT" : QString::number(inStock));
            row->setTextAlignment(1, Qt::AlignRight | Qt::AlignVCenter);
            row->setTextAlignment(2, Qt::AlignRight | Qt::AlignVCenter);
            row->setToolTip(0, qstr(item->getDescription()));
            row->setData(0, Qt::UserRole, static_cast<int>(i));
            if (soldOut) {
                row->setDisabled(true);
            }
            if (item == selected) {
                menuTree->setCurrentItem(row);
            }
        }
    }
    menuTree->expandAll();
}

void MainWindow::refreshCart() {
    int keepRow = selectedCartRow();
    const std::vector<OrderLine>& lines = order.getItems();

    cartTable->setRowCount(static_cast<int>(lines.size()));
    for (int i = 0; i < static_cast<int>(lines.size()); ++i) {
        const OrderLine& line = lines[i];
        cartTable->setItem(i, 0, cell(qstr(line.item->getName())));
        cartTable->setItem(i, 1, cell(QString::number(line.quantity), true));
        cartTable->setItem(i, 2, cell(money(line.item->getPrice()), true));
        cartTable->setItem(i, 3, cell(money(line.getLineTotal()), true));
    }
    cartTable->resizeColumnsToContents();
    cartTable->horizontalHeader()->setSectionResizeMode(0, QHeaderView::Stretch);

    if (keepRow >= cartTable->rowCount()) {
        keepRow = cartTable->rowCount() - 1;
    }
    if (keepRow >= 0) {
        cartTable->selectRow(keepRow);
    }

    bool hasItems = !order.isEmpty();
    removeOneButton->setEnabled(hasItems);
    removeLineButton->setEnabled(hasItems);
    clearButton->setEnabled(hasItems);
    payButton->setEnabled(hasItems);
    exactButton->setEnabled(hasItems && cashRadio->isChecked());

    refreshTotals();
}

void MainWindow::refreshTotals() {
    // Payment builds the same numbers the receipt will show, so the screen
    // and the receipt can never disagree.
    Receipt preview = payment.buildReceipt(order);

    subtotalLabel->setText(money(preview.subtotal));
    if (preview.combos.empty()) {
        combosLabel->setText("none");
    } else {
        QStringList lines;
        for (const Combo& combo : preview.combos) {
            lines << qstr(combo.name) + "  -" + money(combo.discount);
        }
        combosLabel->setText(lines.join("\n"));
    }
    taxLabel->setText(money(preview.tax));
    totalLabel->setText(money(preview.total));

    cashAmountChanged();
}

void MainWindow::refreshInventory() {
    int keepRow = inventoryTable->currentRow();

    inventoryTable->setRowCount(static_cast<int>(items.size()));
    for (int i = 0; i < static_cast<int>(items.size()); ++i) {
        int inStock = inventory.checkInventory(items[i]->getName());
        inventoryTable->setItem(i, 0, cell(qstr(items[i]->getName())));
        inventoryTable->setItem(i, 1, cell(qstr(items[i]->getCategory())));
        inventoryTable->setItem(i, 2, cell(inStock > 0 ? QString::number(inStock)
                                                       : QString("Out of stock"), true));
    }

    if (keepRow >= 0) {
        inventoryTable->selectRow(keepRow);
    }
}

void MainWindow::refreshReport() {
    reportView->setPlainText(qstr(payment.formatSalesReport()));
}

void MainWindow::refreshReceiptList() {
    // Keep the same receipt selected after a refresh, if it's still there.
    int keepNumber = -1;
    if (receiptList->currentItem() != nullptr) {
        keepNumber = receiptList->currentItem()->data(Qt::UserRole).toInt();
    }

    receiptList->blockSignals(true);
    receiptList->clear();
    for (int number : payment.listSavedReceipts()) {
        QFileInfo file(qstr(payment.getReceiptPath(number)));
        QListWidgetItem* row = new QListWidgetItem(
            "Receipt #" + QString::number(number) + "    "
            + file.lastModified().toString("MM/dd/yyyy h:mm AP"));
        row->setData(Qt::UserRole, number);
        receiptList->addItem(row);
        if (number == keepNumber) {
            receiptList->setCurrentItem(row);
        }
    }
    receiptList->blockSignals(false);

    if (receiptList->count() == 0) {
        savedReceiptView->clear();
        savedReceiptView->setPlaceholderText("No saved receipts yet. They're saved to:\n"
                                             + qstr(payment.getReceiptFolder()));
    } else {
        if (receiptList->currentRow() < 0) {
            receiptList->setCurrentRow(0);   // newest
        }
        showSavedReceipt();
    }
}

void MainWindow::refreshAll() {
    refreshMenu();
    refreshCart();
    refreshInventory();
    refreshReceiptList();
    refreshReport();
}

// ---------------------------------------------------------------- helpers

ConcessionItem* MainWindow::selectedMenuItem() const {
    QTreeWidgetItem* row = menuTree->currentItem();
    if (row == nullptr || row->parent() == nullptr) {
        return nullptr;   // nothing picked, or a category heading
    }
    int index = row->data(0, Qt::UserRole).toInt();
    if (index < 0 || index >= static_cast<int>(items.size())) {
        return nullptr;
    }
    return items[index];
}

int MainWindow::selectedCartRow() const {
    QList<QTableWidgetItem*> picked = cartTable->selectedItems();
    return picked.isEmpty() ? -1 : picked.first()->row();
}

// ---------------------------------------------------------------- slots

void MainWindow::addSelectedItem() {
    ConcessionItem* item = selectedMenuItem();
    if (item == nullptr) {
        statusBar()->showMessage("Pick an item from the menu first.", 4000);
        return;
    }

    // Same check as the console: don't let the cart hold more than we have.
    int wanted = quantitySpin->value();
    int inStock = inventory.checkInventory(item->getName());
    int inCart = order.getQuantityOf(item);
    if (inCart + wanted > inStock) {
        QString message;
        if (inStock <= 0) {
            message = "Sorry, " + qstr(item->getName()) + " is sold out.";
        } else {
            message = "Sorry, we only have " + QString::number(inStock) + " "
                      + qstr(item->getName()) + " left, and "
                      + QString::number(inCart) + " are already in the order.";
        }
        QMessageBox::information(this, "Not enough stock", message);
        return;
    }

    if (order.addItem(item, wanted)) {
        statusBar()->showMessage("Added " + QString::number(wanted) + " x "
                                 + qstr(item->getName()) + ".", 4000);
        quantitySpin->setValue(1);
        refreshCart();
    } else {
        QMessageBox::information(this, "Unavailable",
                                 "Sorry, " + qstr(item->getName()) + " isn't available right now.");
    }
}

void MainWindow::removeOne() {
    int row = selectedCartRow();
    if (row < 0) {
        statusBar()->showMessage("Pick a line in the order first.", 4000);
        return;
    }
    order.removeItem(row);
    refreshCart();
}

void MainWindow::removeLine() {
    int row = selectedCartRow();
    if (row < 0) {
        statusBar()->showMessage("Pick a line in the order first.", 4000);
        return;
    }
    order.removeLine(row);
    refreshCart();
}

void MainWindow::clearOrder() {
    if (order.isEmpty()) {
        return;
    }
    if (QMessageBox::question(this, "Clear order", "Remove everything from this order?")
        == QMessageBox::Yes) {
        order.clear();
        refreshCart();
    }
}

void MainWindow::paymentMethodChanged() {
    bool cash = cashRadio->isChecked();
    cashSpin->setEnabled(cash);
    exactButton->setEnabled(cash && !order.isEmpty());
    cashAmountChanged();
}

void MainWindow::cashAmountChanged() {
    if (!cashRadio->isChecked() || order.isEmpty()) {
        changeLabel->clear();
        return;
    }
    double total = payment.buildReceipt(order).total;
    double cash = cashSpin->value();
    if (cash + 0.005 < total) {
        changeLabel->setText("Still owed: " + money(total - cash));
    } else {
        changeLabel->setText("Change: " + money(cash - total));
    }
}

void MainWindow::payExact() {
    cashSpin->setValue(payment.buildReceipt(order).total);
}

void MainWindow::pay() {
    std::string method = cashRadio->isChecked() ? "Cash" : "Card";
    Receipt receipt;
    std::string error;

    if (!payment.completeSale(order, inventory, method, cashSpin->value(), receipt, error)) {
        QMessageBox::warning(this, "Can't check out", qstr(error));
        return;
    }

    receiptView->setPlainText(qstr(payment.formatReceipt(receipt)));
    cashSpin->setValue(0.0);
    refreshAll();

    QString done = "Sale #" + QString::number(receipt.receiptNumber) + " complete.";
    if (receipt.paymentMethod == "Cash") {
        done += " Change due: " + money(receipt.change);
    }
    if (!payment.lastReceiptSaved()) {
        QMessageBox::warning(this, "Receipt not saved",
                             "The sale went through, but the receipt file couldn't be saved.\n\n"
                             + qstr(payment.getLastSaveMessage()));
    }
    statusBar()->showMessage(done);
}

void MainWindow::showSavedReceipt() {
    QListWidgetItem* row = receiptList->currentItem();
    if (row == nullptr) {
        savedReceiptView->clear();
        return;
    }
    int number = row->data(Qt::UserRole).toInt();
    std::string text = payment.loadSavedReceipt(number);
    if (text.empty()) {
        savedReceiptView->setPlainText("Couldn't open " + qstr(payment.getReceiptPath(number)));
    } else {
        savedReceiptView->setPlainText(qstr(text));
    }
}

void MainWindow::openReceiptFolder() {
    QDir folder(qstr(payment.getReceiptFolder()));
    folder.mkpath(".");
    QDesktopServices::openUrl(QUrl::fromLocalFile(folder.absolutePath()));
}

void MainWindow::restockSelected() {
    int row = inventoryTable->currentRow();
    if (row < 0 || row >= static_cast<int>(items.size())) {
        statusBar()->showMessage("Pick an item to restock first.", 4000);
        return;
    }
    int amount = restockSpin->value();
    inventory.restockInventory(items[row]->getName(), amount);
    statusBar()->showMessage("Restocked " + QString::number(amount) + " "
                             + qstr(items[row]->getName()) + ".", 4000);
    refreshMenu();
    refreshInventory();
}
