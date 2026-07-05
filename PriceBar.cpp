#include "PriceBar.h"

#include <QVBoxLayout>
#include <QHeaderView>

PriceBar::PriceBar(QWidget *parent)
    : QWidget(parent), mTotal(0)
{
    // Create table
    mTable = new QTableWidget(this);
    mTable->setColumnCount(2);
    mTable->setHorizontalHeaderLabels({"Item", "Price"});
    mTable->horizontalHeader()->setStretchLastSection(true);
    mTable->verticalHeader()->setVisible(false);
    mTable->setEditTriggers(QAbstractItemView::NoEditTriggers);

    // Create labels
    mCountLabel = new QLabel("Items: 0", this);
    mVatLabel = new QLabel("VAT: 0", this);
    mTotalLabel = new QLabel("Total: 0", this);

    // Layout
    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->addWidget(mTable);
    layout->addWidget(mCountLabel);
    layout->addWidget(mVatLabel);
    layout->addWidget(mTotalLabel);

    setLayout(layout);
}

void PriceBar::addItem(const QString &name, int price)
{
    int row = mTable->rowCount();
    mTable->insertRow(row);

    mTable->setItem(row, 0, new QTableWidgetItem(name));
    mTable->setItem(row, 1, new QTableWidgetItem(QString::number(price)));

    mTotal += price;

    mCountLabel->setText("Items: " + QString::number(mTable->rowCount()));
    mVatLabel->setText("VAT: " + QString::number(mTotal * 0.15));
    mTotalLabel->setText("Total: " + QString::number(mTotal));
}

void PriceBar::removeItem(const QString &id)
{
    for (int row = 0; row < mTable->rowCount(); row++)
    {
        if (mTable->item(row, 0)->text() == id)
        {
            int price = mTable->item(row, 1)->text().toInt();
            mTotal -= price;

            mTable->removeRow(row);

            mCountLabel->setText("Items: " + QString::number(mTable->rowCount()));
            mVatLabel->setText("VAT: " + QString::number(mTotal * 0.15));
            mTotalLabel->setText("Total: " + QString::number(mTotal));
            return;
        }
    }
}

void PriceBar::clearAll()
{
    mTable->setRowCount(0);

    mTotal = 0;

    mCountLabel->setText("Items: 0");
    mVatLabel->setText("VAT: 0");
    mTotalLabel->setText("Total: 0");
}

void PriceBar::updateTotal(double total)
{
    mTotal = total;

    mVatLabel->setText("VAT: " + QString::number(mTotal * 0.15));
    mTotalLabel->setText("Total: " + QString::number(mTotal));
}