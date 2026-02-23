#include "additemdialog.h"

#include <QIntValidator>
#include <QDoubleValidator>
#include <QRegularExpressionValidator>
#include <QRegularExpression>
#include <QLocale>
#include <QMessageBox>

AddItemDialog::AddItemDialog(QWidget *parent)
    : QDialog(parent)
{
    setAttribute(Qt::WA_DeleteOnClose);
    setWindowTitle("Додавання товару");
    setModal(true);

    m_mainLayout = new QVBoxLayout();
    m_gridLayout = new QGridLayout();
    m_nameLabel = new QLabel("Назва", this);
    m_amountLabel = new QLabel("Кількість", this);
    m_priceLabel = new QLabel("Ціна за одиницю", this);
    m_nameLineEdit = new QLineEdit(this);
    m_amountLineEdit = new QLineEdit(this);
    m_priceLineEdit = new QLineEdit(this);
    m_addItemPushButton = new QPushButton("Додати товар", this);


    QRegularExpression regex("^[\\p{Cyrillic}]+$");
    m_nameLineEdit->setValidator(new QRegularExpressionValidator(regex));
    m_nameLineEdit->setPlaceholderText("Введіть назву товару");
    m_amountLineEdit->setValidator(new QIntValidator(0, 10, this));
    m_amountLineEdit->setPlaceholderText("Введіть кількість товару");
    m_priceLineEdit->setValidator(new QDoubleValidator(0.0, 1000.0, 2, this));
    m_priceLineEdit->setPlaceholderText("Введіть ціну за одиницю");

    connect(m_addItemPushButton, &QPushButton::clicked, this, &AddItemDialog::onAddItemButtonClicked);
    setupLayout();
}

void AddItemDialog::onAddItemButtonClicked()
{
    QLocale locale;
    bool isDoubleConversionSuccessfull = false;

    auto const itemName = m_nameLineEdit->text();
    auto const itemAmount = m_amountLineEdit->text().toInt();
    auto const itemPrice = locale.toDouble(m_priceLineEdit->text(), &isDoubleConversionSuccessfull);

    if(!isDoubleConversionSuccessfull)
    {
        QMessageBox::warning(this, "Помилка", "Невірна ціна");
        return;
    }

    emit addItem(itemName,
                 itemAmount,
                 itemPrice);
    close();
}

void AddItemDialog::setupLayout()
{
    m_mainLayout->addLayout(m_gridLayout);
    m_mainLayout->addWidget(m_addItemPushButton);

    m_gridLayout->addWidget(m_nameLabel);
    m_gridLayout->addWidget(m_nameLineEdit);
    m_gridLayout->addWidget(m_amountLabel);
    m_gridLayout->addWidget(m_amountLineEdit);
    m_gridLayout->addWidget(m_priceLabel);
    m_gridLayout->addWidget(m_priceLineEdit);

    setLayout(m_mainLayout);
}
