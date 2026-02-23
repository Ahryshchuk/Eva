#ifndef ADDITEMDIALOG_H
#define ADDITEMDIALOG_H

#include <QDialog>
#include <QVBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>

class AddItemDialog : public QDialog
{
    Q_OBJECT
public:
    AddItemDialog(QWidget* parent = nullptr);

signals:
    void addItem(const QString &name, const int amount, const double price);

private slots:
    void onAddItemButtonClicked();

private:
    void setupLayout();

    QVBoxLayout* m_mainLayout = nullptr;
    QGridLayout* m_gridLayout = nullptr;
    QLabel* m_nameLabel = nullptr;
    QLabel* m_amountLabel = nullptr;
    QLabel* m_priceLabel = nullptr;
    QLineEdit* m_nameLineEdit = nullptr;
    QLineEdit* m_amountLineEdit = nullptr;
    QLineEdit* m_priceLineEdit = nullptr;
    QPushButton* m_addItemPushButton = nullptr;
};

#endif // ADDITEMDIALOG_H
