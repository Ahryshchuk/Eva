#include "checkoutdialog.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLocale>

CheckoutDialog::CheckoutDialog(std::unique_ptr<std::vector<StoreItem>> items, double total, QWidget *parent)
    : QDialog(parent), m_items(std::move(items)), m_total(total)
{
    setWindowTitle("Оплата");
    setAttribute(Qt::WA_DeleteOnClose);
    setModal(true);

    m_listWidget = new QListWidget(this);
    m_listWidget->setSelectionMode(QAbstractItemView::NoSelection);
    m_listWidget->setFocusPolicy(Qt::NoFocus);

    m_totalLabel = new QLabel(this);
    m_changeLabel = new QLabel(this);
    m_paidSpin = new QDoubleSpinBox(this);
    m_payButton = new QPushButton("Провести оплату", this);
    m_rejectButton = new QPushButton("Скасувати оплату", this);

    m_paidSpin->setRange(0.0, 1'000'000.0);
    m_paidSpin->setDecimals(2);
    m_paidSpin->setSingleStep(1.0);

    m_changeLabel->hide();
    m_payButton->setEnabled(false);

    populateList();

    QString totalStr =
        QLocale(QLocale::Ukrainian).toCurrencyString(m_total, "₴");

    m_totalLabel->setText("Загальна сума: " + totalStr);

    setupLayout();

    connect(m_paidSpin, QOverload<double>::of(&QDoubleSpinBox::valueChanged), this, &CheckoutDialog::updatePaymentState);
    connect(m_payButton, &QPushButton::clicked, this, [this]() {
        accept();
    });
    connect(m_rejectButton, &QPushButton::clicked, this, [this]() {
        reject();
    });
}


void CheckoutDialog::setupLayout()
{
    QVBoxLayout* mainLayout = new QVBoxLayout(this);

    mainLayout->addWidget(m_listWidget);
    mainLayout->addWidget(m_totalLabel);

    QHBoxLayout* paymentLayout = new QHBoxLayout();
    paymentLayout->addWidget(new QLabel("Сплачено:", this));
    paymentLayout->addWidget(m_paidSpin);

    mainLayout->addLayout(paymentLayout);
    mainLayout->addWidget(m_changeLabel);
    mainLayout->addWidget(m_payButton);
    mainLayout->addWidget(m_rejectButton);
}

void CheckoutDialog::populateList()
{
    for (const auto& item : *m_items)
    {
        QString line =
            item.itemName() + " | " +
            QString::number(item.itemAmount()) + " x " +
            QLocale().toCurrencyString(item.itemPrice(), "₴") +
            " = " +
            QLocale().toCurrencyString(item.totalPrice(), "₴");

        m_listWidget->addItem(line);
    }
}

void CheckoutDialog::updatePaymentState()
{
    double paid = m_paidSpin->value();
    m_changeLabel->show();

    if (paid < m_total)
    {
        m_payButton->setEnabled(false);
        m_changeLabel->setText("Покупець надав недостатньо коштів");
    }
    else
    {
        m_payButton->setEnabled(true);

        double change = paid - m_total;

        QString changeStr =
            QLocale(QLocale::Ukrainian).toCurrencyString(change, "₴");

        m_changeLabel->setText("Здача: " + changeStr);
    }
}
