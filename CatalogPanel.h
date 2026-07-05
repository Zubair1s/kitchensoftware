
#pragma once
#include <QWidget>
#include <QTreeWidget>
#include <QLineEdit>
#include <QPushButton>
#include <QLabel>

class CatalogPanel : public QWidget {
    Q_OBJECT
public:
    explicit CatalogPanel(QWidget* parent = nullptr);

signals:
    void cabinetSelected(const QString& id,
                         const QString& name,
                         int w, int h, int d, int price);

private slots:
    void onItemDoubleClicked(QTreeWidgetItem* item, int col);
    void onSearchChanged(const QString& text);
    void onCategoryFilter(int index);

private:
    void buildCatalog();
    void addCategory(const QString& name, const QString& icon,
                     const QList<QStringList>& items);
    void applyStyle();

    QLineEdit*   mSearch;
    QTreeWidget* mTree;
    QPushButton* mBtnAll;
    QPushButton* mBtnBase;
    QPushButton* mBtnWall;
    QPushButton* mBtnTall;
    QPushButton* mBtnAppl;
};