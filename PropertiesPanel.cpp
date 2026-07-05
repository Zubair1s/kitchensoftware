#include "PropertiesPanel.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QScrollArea>
#include <QStackedWidget>

static QString grpStyle() {
    return R"(
        QGroupBox {
            color: #AAAAAA;
            border: 1px solid #333;
            border-radius: 6px;
            margin-top: 10px;
            font-size: 11px;
            font-weight: bold;
            text-transform: uppercase;
            letter-spacing: 1px;
        }
        QGroupBox::title {
            subcontrol-origin: margin;
            left: 10px;
            padding: 0 4px;
            color: #666;
        }
    )";
}

static QString spinStyle() {
    return R"(
        QSpinBox, QDoubleSpinBox {
            background: #2A2A2A;
            border: 1px solid #444;
            border-radius: 4px;
            color: #CCC;
            padding: 4px 6px;
            font-size: 12px;
        }
        QSpinBox:focus, QDoubleSpinBox:focus {
            border-color: #0078D4;
        }
    )";
}

PropertiesPanel::PropertiesPanel(QWidget* parent) : QWidget(parent) {
    applyStyle();
    setMinimumWidth(210);

    QVBoxLayout* main = new QVBoxLayout(this);
    main->setSpacing(4);
    main->setContentsMargins(6, 6, 6, 6);

    QLabel* title = new QLabel("⚙️  Properties");
    title->setStyleSheet(
        "font-size: 13px; font-weight: bold; color: #CCCCCC; padding: 4px 0;");
    main->addWidget(title);

    // ── Stacked: no selection vs selection ──
    QStackedWidget* stack = new QStackedWidget();
    main->addWidget(stack, 1);

    // Page 0: nothing selected
    QWidget* noSelPage = new QWidget();
    QVBoxLayout* noSelL = new QVBoxLayout(noSelPage);
    noSelL->addStretch();
    mNoSelLabel = new QLabel(
        "No object selected.\n\n"
        "Double-click a cabinet\nfrom the catalog to place it,\n"
        "then click to select it.");
    mNoSelLabel->setAlignment(Qt::AlignCenter);
    mNoSelLabel->setStyleSheet(
        "color: #555; font-size: 12px; padding: 20px;");
    mNoSelLabel->setWordWrap(true);
    noSelL->addWidget(mNoSelLabel);
    noSelL->addStretch();
    stack->addWidget(noSelPage);

    // Page 1: object selected — inside scroll area
    QScrollArea* scroll = new QScrollArea();
    scroll->setWidgetResizable(true);
    scroll->setFrameShape(QFrame::NoFrame);
    scroll->setStyleSheet("background: transparent;");

    mSelWidget = new QWidget();
    QVBoxLayout* selL = new QVBoxLayout(mSelWidget);
    selL->setSpacing(8);
    selL->setContentsMargins(2, 2, 2, 8);

    // Info group
    mGrpInfo = new QGroupBox("Object Info");
    mGrpInfo->setStyleSheet(grpStyle());
    QFormLayout* infoF = new QFormLayout(mGrpInfo);
    infoF->setSpacing(6);
    mLblName = new QLabel("—");
    mLblName->setStyleSheet("color: #CCC; font-weight: bold;");
    mLblId   = new QLabel("—");
    mLblId->setStyleSheet("color: #666; font-size: 11px;");
    infoF->addRow("Name:", mLblName);
    infoF->addRow("ID:",   mLblId);
    selL->addWidget(mGrpInfo);

    // Dimensions group
    mGrpDims = new QGroupBox("Dimensions (mm)");
    mGrpDims->setStyleSheet(grpStyle());
    QFormLayout* dimsF = new QFormLayout(mGrpDims);
    dimsF->setSpacing(6);
    mSpinW = new QSpinBox(); mSpinW->setRange(100, 3000); mSpinW->setSuffix(" mm");
    mSpinH = new QSpinBox(); mSpinH->setRange(100, 3000); mSpinH->setSuffix(" mm");
    mSpinD = new QSpinBox(); mSpinD->setRange(100, 1000); mSpinD->setSuffix(" mm");
    mSpinRot = new QDoubleSpinBox(); mSpinRot->setRange(0, 360); mSpinRot->setSuffix(" °");
    for (auto* s : {mSpinW, mSpinH, mSpinD}) s->setStyleSheet(spinStyle());
    mSpinRot->setStyleSheet(spinStyle());
    dimsF->addRow("Width:",    mSpinW);
    dimsF->addRow("Height:",   mSpinH);
    dimsF->addRow("Depth:",    mSpinD);
    dimsF->addRow("Rotation:", mSpinRot);
    selL->addWidget(mGrpDims);

    // Position group
    mGrpPos = new QGroupBox("Position");
    mGrpPos->setStyleSheet(grpStyle());
    QFormLayout* posF = new QFormLayout(mGrpPos);
    posF->setSpacing(6);
    mSpinX = new QDoubleSpinBox(); mSpinX->setRange(-10000,10000); mSpinX->setSuffix(" mm");
    mSpinY = new QDoubleSpinBox(); mSpinY->setRange(-10000,10000); mSpinY->setSuffix(" mm");
    mSpinX->setStyleSheet(spinStyle());
    mSpinY->setStyleSheet(spinStyle());
    posF->addRow("X:", mSpinX);
    posF->addRow("Y:", mSpinY);
    selL->addWidget(mGrpPos);

    // Material group
    mGrpMat = new QGroupBox("Material & Finish");
    mGrpMat->setStyleSheet(grpStyle());
    QFormLayout* matF = new QFormLayout(mGrpMat);
    matF->setSpacing(6);
    mCmbFinish = new QComboBox();
    mCmbFinish->addItems({"White Matt", "White Gloss", "Light Oak",
                          "Dark Oak", "Walnut", "Anthracite", "Grey Matt"});
    mCmbHandle = new QComboBox();
    mCmbHandle->addItems({"Bar Handle Chrome", "Bar Handle Black",
                          "Knob Round", "Knob Square", "No Handle"});
    QString cmbStyle = R"(
        QComboBox {
            background: #2A2A2A; border: 1px solid #444;
            border-radius: 4px; color: #CCC;
            padding: 4px 8px; font-size: 12px;
        }
        QComboBox::drop-down { border: none; }
        QComboBox QAbstractItemView {
            background: #252525; color: #CCC;
            selection-background-color: #0078D4;
        }
    )";
    mCmbFinish->setStyleSheet(cmbStyle);
    mCmbHandle->setStyleSheet(cmbStyle);
    matF->addRow("Finish:", mCmbFinish);
    matF->addRow("Handle:", mCmbHandle);
    selL->addWidget(mGrpMat);

    // Price group
    mGrpPrice = new QGroupBox("Unit Price");
    mGrpPrice->setStyleSheet(grpStyle());
    QVBoxLayout* priceL = new QVBoxLayout(mGrpPrice);
    mLblPrice = new QLabel("Rs. —");
    mLblPrice->setStyleSheet(
        "color: #4CAF50; font-size: 18px; font-weight: bold; padding: 4px;");
    mLblPrice->setAlignment(Qt::AlignCenter);
    priceL->addWidget(mLblPrice);
    selL->addWidget(mGrpPrice);

    // Action buttons
    QString actBtnStyle = R"(
        QPushButton {
            background: #2A2A2A; border: 1px solid #444;
            border-radius: 5px; color: #CCC;
            padding: 6px; font-size: 12px;
        }
        QPushButton:hover { background: #3A3A3A; color: white; }
        QPushButton:pressed { background: #0078D4; }
    )";
    QGroupBox* grpAct = new QGroupBox("Actions");
    grpAct->setStyleSheet(grpStyle());
    QGridLayout* actG = new QGridLayout(grpAct);
    actG->setSpacing(4);
    mBtnRotate    = new QPushButton("🔄 Rotate 90°");
    mBtnMirror    = new QPushButton("🪞 Mirror");
    mBtnDuplicate = new QPushButton("📋 Duplicate");
    mBtnDelete    = new QPushButton("🗑️ Delete");
    mBtnDelete->setStyleSheet(actBtnStyle +
                              "QPushButton:hover { background: #8B1A1A; color: white; }");
    for (auto* b : {mBtnRotate, mBtnMirror, mBtnDuplicate})
        b->setStyleSheet(actBtnStyle);
    actG->addWidget(mBtnRotate,    0, 0);
    actG->addWidget(mBtnMirror,    0, 1);
    actG->addWidget(mBtnDuplicate, 1, 0);
    actG->addWidget(mBtnDelete,    1, 1);
    selL->addWidget(grpAct);

    selL->addStretch();
    scroll->setWidget(mSelWidget);
    stack->addWidget(scroll);

    // Start on no-selection page
    stack->setCurrentIndex(0);

    // Store reference so showObject can switch pages
    mSelWidget->setProperty("stack", QVariant::fromValue(stack));
}

void PropertiesPanel::showObject(const QString& name, int w, int h,
                                 int d, int price, const QString& finish) {
    auto* stack = mSelWidget->property("stack")
    .value<QStackedWidget*>();
    if (stack) stack->setCurrentIndex(1);

    mLblName->setText(name);
    mSpinW->setValue(w);
    mSpinH->setValue(h);
    mSpinD->setValue(d);
    mSpinRot->setValue(0);
    mSpinX->setValue(0);
    mSpinY->setValue(0);

    int idx = mCmbFinish->findText(finish);
    if (idx >= 0) mCmbFinish->setCurrentIndex(idx);

    mLblPrice->setText(QString("Rs. %1").arg(
        QString::number(price).rightJustified(1, '0')));
}

void PropertiesPanel::clearSelection() {
    auto* stack = mSelWidget->property("stack")
    .value<QStackedWidget*>();
    if (stack) stack->setCurrentIndex(0);
}

void PropertiesPanel::applyStyle() {
    setStyleSheet("PropertiesPanel { background: #1A1A1A; }");
}