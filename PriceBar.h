#pragma once
#include <QWidget>
#include <QLabel>
#include <QTableWidget>

class PriceBar : public QWidget {
    Q_OBJECT
public:
    explicit PriceBar(QWidget* parent = nullptr);

public slots:
    void addItem(const QString& name, int price);
    void removeItem(const QString& id);
    void clearAll();
    void updateTotal(double total);

private:
    QLabel*       mTotalLabel;
    QLabel*       mCountLabel;
    QLabel*       mVatLabel;
    QTableWidget* mTable;
    double        mTotal = 0;
};