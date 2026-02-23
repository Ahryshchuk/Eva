#ifndef STORETABLE_H
#define STORETABLE_H

#include <QWidget>
#include <QTableWidget>
#include <QPushButton>

#include "additemdialog.h"

class StoreItem;

class StoreTable : public QWidget
{
    Q_OBJECT
public:
    explicit StoreTable(QWidget *parent = nullptr);
    void getItems(std::vector<StoreItem>& items, double& finalPrice) const;

public slots:
    void insertRow(const QString &name, const int amount, const double price);
    void clearTable();

private slots:
    void removeSelected();

private:
    void setupTable();
    void openAddItemDialog();


    QTableWidget* m_table = nullptr;
    QPushButton* m_addButton = nullptr;
    QPushButton* m_removeButton = nullptr;
    AddItemDialog* m_addItemDialog = nullptr;
};

#endif // STORETABLE_H
