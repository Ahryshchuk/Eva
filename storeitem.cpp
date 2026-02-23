#include "storeitem.h"

StoreItem::StoreItem() {}

StoreItem::StoreItem(const QString name, const int amount, const double price):
    m_itemName(name), m_itemAmount(amount), m_itemPrice(price)
{
    m_totalPrice = m_itemAmount * m_itemPrice;
}

StoreItem::StoreItem(const QString name, const int amount, const double price, const double total):
    m_itemName(name), m_itemAmount(amount), m_itemPrice(price), m_totalPrice(total)
{}

QString StoreItem::itemName() const
{
    return m_itemName;
}

void StoreItem::setItemName(const QString &newItemName)
{
    m_itemName = newItemName;
}

int StoreItem::itemAmount() const
{
    return m_itemAmount;
}

void StoreItem::setItemAmount(const int newItemAmount)
{
    m_itemAmount = newItemAmount;
    recalculateTotal();
}

double StoreItem::itemPrice() const
{
    return m_itemPrice;
}

void StoreItem::setItemPrice(const double newItemPrice)
{
    m_itemPrice = newItemPrice;
    recalculateTotal();
}

double StoreItem::totalPrice() const
{
    return m_totalPrice;
}

void StoreItem::recalculateTotal()
{
    m_totalPrice = m_itemAmount*m_itemPrice;
}

