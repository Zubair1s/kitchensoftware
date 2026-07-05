#include "CatalogPanel.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QFont>
#include <QTreeWidgetItem>

CatalogPanel::CatalogPanel(QWidget* parent) : QWidget(parent) {
    applyStyle();
    setMinimumWidth(220);

    QVBoxLayout* layout = new QVBoxLayout(this);
    layout->setSpacing(4);
    layout->setContentsMargins(6, 6, 6, 6);

    // ── Title ──
    QLabel* title = new QLabel("🏠  Cabinet Catalog");
    title->setStyleSheet(
        "font-size: 13px; font-weight: bold;"
        "color: #CCCCCC; padding: 4px 0;");
    layout->addWidget(title);

    // ── Search box ──
    mSearch = new QLineEdit();
    mSearch->setPlaceholderText("🔍  Search cabinets...");
    mSearch->setStyleSheet(R"(
        QLineEdit {
            background: #2A2A2A;
            border: 1px solid #444;
            border-radius: 5px;
            color: #CCC;
            padding: 6px 10px;
            font-size: 12px;
        }
        QLineEdit:focus {
            border-color: #0078D4;
        }
    )");
    layout->addWidget(mSearch);
    connect(mSearch, &QLineEdit::textChanged,
            this, &CatalogPanel::onSearchChanged);

    // ── Filter buttons ──
    QHBoxLayout* filterRow = new QHBoxLayout();
    filterRow->setSpacing(3);
    QString btnStyle = R"(
        QPushButton {
            background: #2A2A2A;
            border: 1px solid #444;
            border-radius: 4px;
            color: #AAA;
            font-size: 10px;
            padding: 3px 5px;
        }
        QPushButton:hover { background: #3A3A3A; color: white; }
        QPushButton:checked {
            background: #0078D4;
            border-color: #0078D4;
            color: white;
        }
    )";
    auto makeFilter = [&](const QString& label) -> QPushButton* {
        QPushButton* b = new QPushButton(label);
        b->setCheckable(true);
        b->setStyleSheet(btnStyle);
        b->setFixedHeight(24);
        filterRow->addWidget(b);
        return b;
    };
    mBtnAll  = makeFilter("All");   mBtnAll->setChecked(true);
    mBtnBase = makeFilter("Base");
    mBtnWall = makeFilter("Wall");
    mBtnTall = makeFilter("Tall");
    mBtnAppl = makeFilter("Appl");
    layout->addLayout(filterRow);

    // ── Catalog tree ──
    mTree = new QTreeWidget();
    mTree->setHeaderHidden(true);
    mTree->setRootIsDecorated(true);
    mTree->setAlternatingRowColors(false);
    mTree->setIndentation(16);
    mTree->setAnimated(true);
    mTree->setStyleSheet(R"(
        QTreeWidget {
            background-color: #1E1E1E;
            color: #CCCCCC;
            border: 1px solid #333;
            border-radius: 5px;
            font-size: 12px;
            outline: 0;
        }
        QTreeWidget::item {
            padding: 5px 4px;
            border-radius: 3px;
        }
        QTreeWidget::item:hover {
            background-color: #2A2A2A;
        }
        QTreeWidget::item:selected {
            background-color: #0078D4;
            color: white;
        }
        QTreeWidget::branch {
            background: #1E1E1E;
        }
        QTreeWidget::branch:has-children:closed {
            image: none;
        }
    )");
    layout->addWidget(mTree, 1);

    connect(mTree, &QTreeWidget::itemDoubleClicked,
            this, &CatalogPanel::onItemDoubleClicked);

    // ── Hint label ──
    QLabel* hint = new QLabel("Double-click to place  ·  Drag to canvas");
    hint->setStyleSheet(
        "color: #555; font-size: 10px; padding: 4px 2px;");
    hint->setAlignment(Qt::AlignCenter);
    layout->addWidget(hint);

    buildCatalog();
}

void CatalogPanel::addCategory(const QString& name,
                               const QString& icon,
                               const QList<QStringList>& items) {
    // Category header item
    QTreeWidgetItem* cat = new QTreeWidgetItem(mTree);
    cat->setText(0, icon + "  " + name);
    QFont f = cat->font(0);
    f.setBold(true);
    f.setPointSize(11);
    cat->setFont(0, f);
    cat->setForeground(0, QColor("#0078D4"));
    cat->setBackground(0, QColor("#252525"));
    cat->setFlags(cat->flags() & ~Qt::ItemIsSelectable);

    for (const QStringList& item : items) {
        // item = {id, name, dimensions, price}
        QTreeWidgetItem* child = new QTreeWidgetItem(cat);

        // Cabinet name
        child->setText(0, "  " + item[1]);
        child->setData(0, Qt::UserRole, item[0]); // id
        child->setData(0, Qt::UserRole + 1, item[2]); // dims
        child->setData(0, Qt::UserRole + 2, item[3]); // price

        // Tooltip showing dimensions and price
        child->setToolTip(0,
                          QString("<b>%1</b><br>"
                                  "Dimensions: %2<br>"
                                  "Price: Rs. %3")
                              .arg(item[1]).arg(item[2]).arg(item[3]));
    }
    cat->setExpanded(true);
}

void CatalogPanel::buildCatalog() {
    // Format: {id, display name, dimensions (W×H×D mm), price PKR}
    addCategory("Base Cabinets", "🟫", {
                                         {"BC_400",  "Base Cabinet 400mm",  "400 × 720 × 560 mm",  "9,800"},
                                         {"BC_500",  "Base Cabinet 500mm",  "500 × 720 × 560 mm",  "10,500"},
                                         {"BC_600",  "Base Cabinet 600mm",  "600 × 720 × 560 mm",  "12,500"},
                                         {"BC_800",  "Base Cabinet 800mm",  "800 × 720 × 560 mm",  "15,800"},
                                         {"BC_1000", "Base Cabinet 1000mm", "1000 × 720 × 560 mm", "18,200"},
                                         {"BC_DR",   "Base w/ Drawer",      "600 × 720 × 560 mm",  "14,000"},
                                         {"BC_SINK", "Sink Base Cabinet",   "800 × 720 × 560 mm",  "13,500"},
                                         {"BC_CORN", "Corner Base",         "900 × 720 × 900 mm",  "22,000"},
                                         });

    addCategory("Wall Cabinets", "🟦", {
                                         {"WC_400",  "Wall Cabinet 400mm",  "400 × 600 × 320 mm",  "7,200"},
                                         {"WC_500",  "Wall Cabinet 500mm",  "500 × 600 × 320 mm",  "8,100"},
                                         {"WC_600",  "Wall Cabinet 600mm",  "600 × 600 × 320 mm",  "9,400"},
                                         {"WC_800",  "Wall Cabinet 800mm",  "800 × 600 × 320 mm",  "11,800"},
                                         {"WC_CORN", "Wall Corner Cabinet", "600 × 600 × 600 mm",  "14,500"},
                                         {"WC_OPEN", "Open Wall Shelf",     "600 × 400 × 320 mm",  "6,500"},
                                         });

    addCategory("Tall Units", "🟩", {
                                      {"TU_600",  "Tall Unit 600mm",     "600 × 2100 × 560 mm", "28,000"},
                                      {"TU_900",  "Tall Unit 900mm",     "900 × 2100 × 560 mm", "34,000"},
                                      {"TU_OVN",  "Oven Housing Unit",   "600 × 2100 × 560 mm", "32,000"},
                                      {"TU_PAN",  "Pantry Unit",         "600 × 2100 × 560 mm", "29,500"},
                                      });

    addCategory("Appliances", "⚙️", {
                                     {"AP_SINK",  "Stainless Sink",     "800 × 200 × 500 mm",  "18,000"},
                                     {"AP_HOB",   "Gas Hob 4-Burner",   "600 × 50  × 500 mm",  "22,000"},
                                     {"AP_OVN",   "Built-in Oven",      "600 × 595 × 560 mm",  "45,000"},
                                     {"AP_DW",    "Dishwasher",         "600 × 820 × 560 mm",  "55,000"},
                                     {"AP_FRIDGE","Refrigerator",       "700 × 1800 × 700 mm", "75,000"},
                                     {"AP_MWV",   "Microwave",          "550 × 350 × 400 mm",  "18,000"},
                                     });

    addCategory("Countertops", "⬜", {
                                       {"CT_GRN",  "Granite Countertop",  "Per linear meter",    "8,500/m"},
                                       {"CT_MRB",  "Marble Countertop",   "Per linear meter",    "12,000/m"},
                                       {"CT_LAM",  "Laminate Countertop", "Per linear meter",    "4,500/m"},
                                       {"CT_QTZ",  "Quartz Countertop",   "Per linear meter",    "15,000/m"},
                                       });

    addCategory("Accessories", "🔩", {
                                       {"AC_HANDLE","Cabinet Handle",     "128mm hole center",   "350 ea"},
                                       {"AC_HINGE", "Soft-close Hinge",   "Standard 35mm",       "180 ea"},
                                       {"AC_DRAWER","Drawer Slide 450mm", "Full extension",      "650 ea"},
                                       });
}

void CatalogPanel::onItemDoubleClicked(QTreeWidgetItem* item, int) {
    QString id = item->data(0, Qt::UserRole).toString();
    if (id.isEmpty()) return; // clicked category header

    QString name  = item->text(0).trimmed();
    QString dims  = item->data(0, Qt::UserRole + 1).toString();
    QString price = item->data(0, Qt::UserRole + 2).toString();

    // Parse dimensions roughly
    int w = 600, h = 720, d = 560;
    QStringList parts = dims.split("×");
    if (parts.size() >= 3) {
        w = parts[0].trimmed().toInt();
        h = parts[1].trimmed().toInt();
        d = parts[2].trimmed().replace(" mm","").toInt();
    }
    int priceInt = price.remove(",").toInt();

    emit cabinetSelected(id, name, w, h, d, priceInt);
}

void CatalogPanel::onSearchChanged(const QString& text) {
    for (int i = 0; i < mTree->topLevelItemCount(); i++) {
        QTreeWidgetItem* cat = mTree->topLevelItem(i);
        bool catVisible = false;
        for (int j = 0; j < cat->childCount(); j++) {
            QTreeWidgetItem* child = cat->child(j);
            bool match = text.isEmpty() ||
                         child->text(0).contains(text, Qt::CaseInsensitive);
            child->setHidden(!match);
            if (match) catVisible = true;
        }
        cat->setHidden(!catVisible && !text.isEmpty());
        if (catVisible) cat->setExpanded(true);
    }
}

void CatalogPanel::onCategoryFilter(int) {}

void CatalogPanel::applyStyle() {
    setStyleSheet(R"(
        CatalogPanel {
            background-color: #1A1A1A;
        }
    )");
}