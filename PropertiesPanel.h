
#pragma once
#include <QWidget>
#include <QLabel>
#include <QSpinBox>
#include <QDoubleSpinBox>
#include <QComboBox>
#include <QPushButton>
#include <QGroupBox>

class PropertiesPanel : public QWidget {
    Q_OBJECT
public:
    explicit PropertiesPanel(QWidget* parent = nullptr);
    void showObject(const QString& name, int w, int h, int d,
                    int price, const QString& finish = "White");
    void clearSelection();

private:
    void buildNoSelectionView();
    void buildSelectionView();
    void applyStyle();

    // No selection
    QLabel* mNoSelLabel;

    // Selection info
    QGroupBox*   mGrpInfo;
    QLabel*      mLblName;
    QLabel*      mLblId;

    // Dimensions
    QGroupBox*   mGrpDims;
    QSpinBox*    mSpinW;
    QSpinBox*    mSpinH;
    QSpinBox*    mSpinD;
    QDoubleSpinBox* mSpinRot;

    // Position
    QGroupBox*   mGrpPos;
    QDoubleSpinBox* mSpinX;
    QDoubleSpinBox* mSpinY;

    // Material
    QGroupBox*   mGrpMat;
    QComboBox*   mCmbFinish;
    QComboBox*   mCmbHandle;

    // Price
    QGroupBox*   mGrpPrice;
    QLabel*      mLblPrice;

    // Action buttons
    QPushButton* mBtnRotate;
    QPushButton* mBtnMirror;
    QPushButton* mBtnDuplicate;
    QPushButton* mBtnDelete;

    QWidget* mSelWidget;
};