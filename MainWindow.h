#pragma once
#include <QMainWindow>
#include <QToolBar>
#include <QStatusBar>
#include <QLabel>
#include <QAction>
#include <QActionGroup>

class CatalogPanel;
class PropertiesPanel;
class ViewportWidget;
class PriceBar;

class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    explicit MainWindow(QWidget* parent = nullptr);

private slots:
    void onNew();
    void onOpen();
    void onSave();
    void onSaveAs();
    void onExportPDF();
    void onToggle2D3D(bool is3D);
    void onViewTop();
    void onViewFront();
    void onViewIso();
    void onZoomIn();
    void onZoomOut();
    void onZoomFit();
    void onUndo();
    void onRedo();
    void onDelete();
    void onRotate();
    void onMirror();
    void onSettings();
    void onAbout();
    void updateStatusBar(const QString& msg);
    void updatePrice(double total);

private:
    void setupMenuBar();
    void setupMainToolbar();
    void setupViewToolbar();
    void setupDrawToolbar();
    void setupCentralArea();
    void setupStatusBar();
    void setupDocks();
    void applyStylesheet();

    // Toolbars
    QToolBar* mMainToolbar;
    QToolBar* mViewToolbar;
    QToolBar* mDrawToolbar;

    // Panels
    CatalogPanel*    mCatalogPanel;
    PropertiesPanel* mPropertiesPanel;
    ViewportWidget*  mViewport;
    PriceBar*        mPriceBar;

    // Status bar labels
    QLabel* mStatusLabel;
    QLabel* mCoordLabel;
    QLabel* mModeLabel;

    // Actions
    QAction* mActNew;
    QAction* mActOpen;
    QAction* mActSave;
    QAction* mActSaveAs;
    QAction* mActExportPDF;
    QAction* mActUndo;
    QAction* mActRedo;
    QAction* mActDelete;
    QAction* mAct2D;
    QAction* mAct3D;
    QAction* mActTop;
    QAction* mActFront;
    QAction* mActIso;
    QAction* mActZoomIn;
    QAction* mActZoomOut;
    QAction* mActZoomFit;
    QAction* mActRotate;
    QAction* mActMirror;
    QAction* mActSelect;
    QAction* mActMove;
    QAction* mActMeasure;
};