#ifndef CHECKOUTDIALOG_H
#define CHECKOUTDIALOG_H

#include <QDialog>
#include <QListWidget>
#include <QLabel>
#include <QPushButton>
#include <QDoubleSpinBox>
#include <vector>
#include <memory>

#include "storeitem.h"

class CheckoutDialog : public QDialog
{
    Q_OBJECT
public:
    explicit CheckoutDialog(std::unique_ptr<std::vector<StoreItem>> items,
                            double total,
                            QWidget *parent = nullptr);


private slots:
    void updatePaymentState();

private:
    void populateList();
    void setupLayout();

    QListWidget* m_listWidget = nullptr;
    QLabel* m_totalLabel = nullptr;
    QLabel* m_changeLabel = nullptr;
    QDoubleSpinBox* m_paidSpin = nullptr;
    QPushButton* m_payButton = nullptr;
    QPushButton* m_rejectButton = nullptr;

    std::unique_ptr<std::vector<StoreItem>> m_items;
    double m_total;
};


#endif // CHECKOUTDIALOG_H
