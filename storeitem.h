#ifndef STOREITEM_H
#define STOREITEM_H

#include <QString>

class StoreItem
{
public:
    StoreItem();
    StoreItem(const QString name, const int amount, const double price);
    StoreItem(const QString name, const int amount, const double price, const double total);

    QString itemName() const;
    void setItemName(const QString &newItemName);

    int itemAmount() const;
    void setItemAmount(int newItemAmount);

    double itemPrice() const;
    void setItemPrice(double newItemPrice);

    double totalPrice() const;

private:
    void recalculateTotal();

    QString m_itemName;
    int m_itemAmount;
    double m_itemPrice;
    double m_totalPrice;
};

#endif // STOREITEM_H
