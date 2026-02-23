#include "storetable.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QTableWidgetItem>

#include "storeitem.h"

const int NAME = 0;
const int AMOUNT = 1;
const int PRICE = 2;
const int TOTAL_PRICE = 3;

StoreTable::StoreTable(QWidget *parent)
    : QWidget(parent)
{
    m_table = new QTableWidget(this);
    m_addButton = new QPushButton("Додати товар", this);
    m_removeButton = new QPushButton("Видалити вибране", this);

    setupTable();

    auto *mainLayout = new QVBoxLayout(this);
    mainLayout->addWidget(m_table);

    auto *buttonLayout = new QHBoxLayout();
    buttonLayout->addWidget(m_addButton);
    buttonLayout->addWidget(m_removeButton);

    mainLayout->addLayout(buttonLayout);

    connect(m_addButton, &QPushButton::clicked,
             this, &StoreTable::openAddItemDialog);
    connect(m_removeButton, &QPushButton::clicked,
            this, &StoreTable::removeSelected);

    insertRow("Яблуко", 10, 1.25);
    insertRow("Молоко", 5, 2.40);
}

void StoreTable::setupTable()
{
    m_table->setColumnCount(4);
    m_table->setHorizontalHeaderLabels({"Назва", "Кількість", "Ціна", "Cума"});

    m_table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    m_table->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_table->setFocusPolicy(Qt::StrongFocus);
}

void StoreTable::openAddItemDialog()
{
    m_addItemDialog = new AddItemDialog(this);
    connect(m_addItemDialog, &AddItemDialog::addItem, this, &StoreTable::insertRow);
    m_addItemDialog->show();
}

void StoreTable::insertRow(const QString &name, const int amount, const double price)
{
    const int row = m_table->rowCount();
    m_table->insertRow(row);

    auto *nameItem = new QTableWidgetItem();
    nameItem->setData(Qt::DisplayRole, name);
    nameItem->setTextAlignment(Qt::AlignRight | Qt::AlignVCenter);

    auto *amountItem = new QTableWidgetItem();
    amountItem->setData(Qt::EditRole, amount);
    amountItem->setTextAlignment(Qt::AlignRight | Qt::AlignVCenter);

    auto *priceItem = new QTableWidgetItem();
    priceItem->setData(Qt::EditRole, price);
    priceItem->setTextAlignment(Qt::AlignRight | Qt::AlignVCenter);

    auto *totalPriceItem = new QTableWidgetItem();
    double total = amount*price;
    totalPriceItem->setData(Qt::EditRole, total);
    totalPriceItem->setTextAlignment(Qt::AlignRight | Qt::AlignVCenter);

    m_table->setItem(row, NAME, nameItem);
    m_table->setItem(row, AMOUNT, amountItem);
    m_table->setItem(row, PRICE, priceItem);
    m_table->setItem(row, TOTAL_PRICE, totalPriceItem);
}

void StoreTable::clearTable()
{
  m_table->setRowCount(0);
}

void StoreTable::removeSelected()
{
    const int row = m_table->currentRow();
    if (row >= 0) {
        m_table->removeRow(row);
    }
}

void StoreTable::getItems(std::vector<StoreItem>& items, double& finalPrice) const
{
    items.clear();
    finalPrice = 0;

    const int rows = m_table->rowCount();

    for (int row = 0; row < rows; ++row)
    {
        const QString name =
            m_table->item(row, NAME)->text();

        const int amount =
            m_table->item(row, AMOUNT)->data(Qt::EditRole).toInt();

        const double price =
            m_table->item(row, PRICE)->data(Qt::EditRole).toDouble();

        const double total =
            m_table->item(row, TOTAL_PRICE)->data(Qt::EditRole).toDouble();

        finalPrice+=total;
        items.emplace_back(name, amount, price, total);
    }
}
