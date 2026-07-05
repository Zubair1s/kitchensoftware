#include "MainWindow.h"
#include "CatalogPanel.h"
#include "PropertiesPanel.h"
#include "ViewportWidget.h"
#include "PriceBar.h"

#include <QMenuBar>
#include <QMenu>
#include <QDockWidget>
#include <QSplitter>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QMessageBox>
#include <QFileDialog>
#include <QLabel>
#include <QStatusBar>
#include <QApplication>

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent) {
    setWindowTitle("Italian Kitchen Designer  —  v1.0");
    setMinimumSize(1280, 768);
    resize(1440, 900);

    applyStylesheet();
    setupMenuBar();
    setupMainToolbar();
    setupViewToolbar();
    setupDrawToolbar();
    setupCentralArea();
    setupDocks();
    setupStatusBar();
}

// ─── STYLESHEET ───────────────────────────────────────────────────────────────
void MainWindow::applyStylesheet() {
    setStyleSheet(R"(
        /* ── Main window background ── */
        QMainWindow {
            background-color: #2B2B2B;
        }

        /* ── Menu bar ── */
        QMenuBar {
            background-color: #1E1E1E;
            color: #CCCCCC;
            font-size: 13px;
            padding: 2px 0;
            border-bottom: 1px solid #3A3A3A;
        }
        QMenuBar::item {
            padding: 6px 14px;
            background: transparent;
        }
        QMenuBar::item:selected {
            background-color: #0078D4;
            color: white;
            border-radius: 4px;
        }

        /* ── Dropdown menus ── */
        QMenu {
            background-color: #252525;
            color: #CCCCCC;
            border: 1px solid #444;
            font-size: 13px;
            padding: 4px 0;
        }
        QMenu::item {
            padding: 6px 28px 6px 24px;
        }
        QMenu::item:selected {
            background-color: #0078D4;
            color: white;
        }
        QMenu::separator {
            height: 1px;
            background: #3A3A3A;
            margin: 4px 8px;
        }

        /* ── Toolbars ── */
        QToolBar {
            background-color: #1E1E1E;
            border-bottom: 1px solid #3A3A3A;
            spacing: 2px;
            padding: 3px 6px;
        }
        QToolBar::separator {
            width: 1px;
            background: #3A3A3A;
            margin: 4px 6px;
        }
        QToolButton {
            background: transparent;
            color: #CCCCCC;
            border: none;
            border-radius: 5px;
            padding: 5px 10px;
            font-size: 12px;
            min-width: 32px;
            min-height: 32px;
        }
        QToolButton:hover {
            background-color: #3A3A3A;
            color: white;
        }
        QToolButton:pressed {
            background-color: #0078D4;
            color: white;
        }
        QToolButton:checked {
            background-color: #0078D4;
            color: white;
        }

        /* ── Dock widgets ── */
        QDockWidget {
            color: #CCCCCC;
            font-size: 13px;
            titlebar-close-icon: none;
        }
        QDockWidget::title {
            background-color: #252525;
            padding: 6px 10px;
            border-bottom: 1px solid #3A3A3A;
            font-weight: bold;
            color: #AAAAAA;
            text-transform: uppercase;
            font-size: 11px;
            letter-spacing: 1px;
        }

        /* ── Status bar ── */
        QStatusBar {
            background-color: #1E1E1E;
            color: #888888;
            font-size: 12px;
            border-top: 1px solid #3A3A3A;
        }
        QStatusBar::item { border: none; }
    )");
}

// ─── MENU BAR ────────────────────────────────────────────────────────────────
void MainWindow::setupMenuBar() {
    // File
    QMenu* fileMenu = menuBar()->addMenu("&File");
    mActNew     = fileMenu->addAction("New Project",       this, &MainWindow::onNew,       QKeySequence::New);
    mActOpen    = fileMenu->addAction("Open Project...",   this, &MainWindow::onOpen,      QKeySequence::Open);
    fileMenu->addSeparator();
    mActSave    = fileMenu->addAction("Save",              this, &MainWindow::onSave,      QKeySequence::Save);
    mActSaveAs  = fileMenu->addAction("Save As...",        this, &MainWindow::onSaveAs,    QKeySequence::SaveAs);
    fileMenu->addSeparator();
    mActExportPDF = fileMenu->addAction("Export PDF Quote...", this, &MainWindow::onExportPDF);
    fileMenu->addAction("Print Floor Plan...");
    fileMenu->addSeparator();
    fileMenu->addAction("Recent Projects")->setEnabled(false);
    fileMenu->addSeparator();
    fileMenu->addAction("Exit", qApp, &QApplication::quit, QKeySequence::Quit);

    // Edit
    QMenu* editMenu = menuBar()->addMenu("&Edit");
    mActUndo   = editMenu->addAction("Undo", this, &MainWindow::onUndo, QKeySequence::Undo);
    mActRedo   = editMenu->addAction("Redo", this, &MainWindow::onRedo, QKeySequence::Redo);
    editMenu->addSeparator();
    editMenu->addAction("Cut",   QKeySequence::Cut);
    editMenu->addAction("Copy",  QKeySequence::Copy);
    editMenu->addAction("Paste", QKeySequence::Paste);
    mActDelete = editMenu->addAction("Delete", this, &MainWindow::onDelete, QKeySequence::Delete);
    editMenu->addSeparator();
    editMenu->addAction("Select All", QKeySequence::SelectAll);

    // View
    QMenu* viewMenu = menuBar()->addMenu("&View");
    mAct2D = viewMenu->addAction("2D Floor Plan");
    mAct2D->setCheckable(true);
    mAct3D = viewMenu->addAction("3D View");
    mAct3D->setCheckable(true);
    mAct3D->setChecked(true);
    viewMenu->addSeparator();
    mActTop   = viewMenu->addAction("Top View",       this, &MainWindow::onViewTop);
    mActFront = viewMenu->addAction("Front View",     this, &MainWindow::onViewFront);
    mActIso   = viewMenu->addAction("Isometric View", this, &MainWindow::onViewIso);
    viewMenu->addSeparator();
    mActZoomIn  = viewMenu->addAction("Zoom In",   this, &MainWindow::onZoomIn,  QKeySequence::ZoomIn);
    mActZoomOut = viewMenu->addAction("Zoom Out",  this, &MainWindow::onZoomOut, QKeySequence::ZoomOut);
    mActZoomFit = viewMenu->addAction("Fit All",   this, &MainWindow::onZoomFit, Qt::Key_F);
    viewMenu->addSeparator();
    viewMenu->addAction("Show Grid")->setCheckable(true);
    viewMenu->addAction("Show Dimensions")->setCheckable(true);
    viewMenu->addAction("Show Measurements")->setCheckable(true);

    // Insert
    QMenu* insertMenu = menuBar()->addMenu("&Insert");
    insertMenu->addAction("Base Cabinet");
    insertMenu->addAction("Wall Cabinet");
    insertMenu->addAction("Tall Unit");
    insertMenu->addAction("Corner Cabinet");
    insertMenu->addSeparator();
    insertMenu->addAction("Sink");
    insertMenu->addAction("Refrigerator");
    insertMenu->addAction("Oven / Hob");
    insertMenu->addAction("Dishwasher");
    insertMenu->addSeparator();
    insertMenu->addAction("Door");
    insertMenu->addAction("Window");
    insertMenu->addSeparator();
    insertMenu->addAction("Countertop");
    insertMenu->addAction("Backsplash");

    // Tools
    QMenu* toolsMenu = menuBar()->addMenu("&Tools");
    toolsMenu->addAction("Room Setup...");
    toolsMenu->addAction("Material Manager...");
    toolsMenu->addAction("Price Calculator...");
    toolsMenu->addSeparator();
    toolsMenu->addAction("Preferences...", this, &MainWindow::onSettings);

    // Help
    QMenu* helpMenu = menuBar()->addMenu("&Help");
    helpMenu->addAction("Documentation");
    helpMenu->addAction("Keyboard Shortcuts");
    helpMenu->addSeparator();
    helpMenu->addAction("About", this, &MainWindow::onAbout);
}

// ─── MAIN TOOLBAR ─────────────────────────────────────────────────────────────
void MainWindow::setupMainToolbar() {
    mMainToolbar = addToolBar("Main");
    mMainToolbar->setObjectName("MainToolbar");
    mMainToolbar->setMovable(false);
    mMainToolbar->setToolButtonStyle(Qt::ToolButtonTextUnderIcon);
    mMainToolbar->setIconSize(QSize(24, 24));

    // File operations
    auto addBtn = [&](const QString& icon, const QString& label,
                      const QString& tip, auto slot) -> QAction* {
        QAction* a = mMainToolbar->addAction(icon + "\n" + label);
        a->setToolTip(tip);
        connect(a, &QAction::triggered, this, slot);
        return a;
    };

    addBtn("🆕", "New",    "New project (Ctrl+N)", &MainWindow::onNew);
    addBtn("📂", "Open",   "Open project (Ctrl+O)", &MainWindow::onOpen);
    addBtn("💾", "Save",   "Save project (Ctrl+S)", &MainWindow::onSave);
    addBtn("📄", "PDF",    "Export PDF quote",      &MainWindow::onExportPDF);
    mMainToolbar->addSeparator();

    // Edit operations
    addBtn("↩️", "Undo",   "Undo (Ctrl+Z)", &MainWindow::onUndo);
    addBtn("↪️", "Redo",   "Redo (Ctrl+Y)", &MainWindow::onRedo);
    mMainToolbar->addSeparator();

    // Transform
    addBtn("🔄", "Rotate", "Rotate 90°",   &MainWindow::onRotate);
    addBtn("🪞", "Mirror", "Mirror object", &MainWindow::onMirror);
    addBtn("🗑️", "Delete", "Delete selected (Del)", &MainWindow::onDelete);
    mMainToolbar->addSeparator();

    // View toggle — 2D / 3D
    mAct2D = mMainToolbar->addAction("🗺️\n2D Plan");
    mAct2D->setCheckable(true);
    mAct2D->setToolTip("Switch to 2D floor plan view");
    connect(mAct2D, &QAction::triggered, this, [this]{ onToggle2D3D(false); });

    mAct3D = mMainToolbar->addAction("🧊\n3D View");
    mAct3D->setCheckable(true);
    mAct3D->setChecked(true);
    mAct3D->setToolTip("Switch to 3D rendered view");
    connect(mAct3D, &QAction::triggered, this, [this]{ onToggle2D3D(true); });
    mMainToolbar->addSeparator();

    // Zoom
    addBtn("🔍+", "Zoom In",  "Zoom in",    &MainWindow::onZoomIn);
    addBtn("🔍-", "Zoom Out", "Zoom out",   &MainWindow::onZoomOut);
    addBtn("⊡",   "Fit All",  "Fit all (F)", &MainWindow::onZoomFit);
    mMainToolbar->addSeparator();

    // Settings
    addBtn("⚙️", "Settings", "Preferences", &MainWindow::onSettings);
}

// ─── VIEW TOOLBAR ─────────────────────────────────────────────────────────────
void MainWindow::setupViewToolbar() {
    mViewToolbar = addToolBar("View Controls");
    mViewToolbar->setObjectName("ViewToolbar");
    mViewToolbar->setMovable(false);
    mViewToolbar->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);

    QLabel* viewLabel = new QLabel("  View: ");
    viewLabel->setStyleSheet("color: #888; font-size: 12px;");
    mViewToolbar->addWidget(viewLabel);

    mActTop   = mViewToolbar->addAction("⬆ Top");
    mActFront = mViewToolbar->addAction("⬛ Front");
    mActIso   = mViewToolbar->addAction("◈ Isometric");
    mActTop->setCheckable(true);
    mActFront->setCheckable(true);
    mActIso->setCheckable(true);
    mActIso->setChecked(true);

    connect(mActTop,   &QAction::triggered, this, &MainWindow::onViewTop);
    connect(mActFront, &QAction::triggered, this, &MainWindow::onViewFront);
    connect(mActIso,   &QAction::triggered, this, &MainWindow::onViewIso);

    mViewToolbar->addSeparator();

    QLabel* gridLabel = new QLabel("  Snap: ");
    gridLabel->setStyleSheet("color: #888; font-size: 12px;");
    mViewToolbar->addWidget(gridLabel);

    QAction* snapGrid = mViewToolbar->addAction("Grid");
    snapGrid->setCheckable(true);
    snapGrid->setChecked(true);
    QAction* snapWall = mViewToolbar->addAction("Wall");
    snapWall->setCheckable(true);
    snapWall->setChecked(true);
    QAction* snapCorner = mViewToolbar->addAction("Corner");
    snapCorner->setCheckable(true);
    snapCorner->setChecked(true);

    mViewToolbar->addSeparator();

    QLabel* showLabel = new QLabel("  Show: ");
    showLabel->setStyleSheet("color: #888; font-size: 12px;");
    mViewToolbar->addWidget(showLabel);

    QAction* showDim = mViewToolbar->addAction("Dimensions");
    showDim->setCheckable(true);
    showDim->setChecked(true);
    QAction* showPrice = mViewToolbar->addAction("Prices");
    showPrice->setCheckable(true);
}

// ─── DRAW TOOLBAR (Left vertical) ────────────────────────────────────────────
void MainWindow::setupDrawToolbar() {
    mDrawToolbar = new QToolBar("Tools", this);
    mDrawToolbar->setObjectName("DrawToolbar");
    mDrawToolbar->setMovable(false);
    mDrawToolbar->setOrientation(Qt::Vertical);
    mDrawToolbar->setToolButtonStyle(Qt::ToolButtonIconOnly);
    mDrawToolbar->setIconSize(QSize(28, 28));
    mDrawToolbar->setStyleSheet(R"(
        QToolBar {
            background-color: #1A1A1A;
            border-right: 1px solid #3A3A3A;
            padding: 6px 4px;
            spacing: 4px;
        }
        QToolButton {
            font-size: 18px;
            min-width: 36px;
            min-height: 36px;
            border-radius: 6px;
            padding: 4px;
        }
    )");
    addToolBar(Qt::LeftToolBarArea, mDrawToolbar);

    auto addTool = [&](const QString& icon, const QString& tip,
                       bool checkable = false) -> QAction* {
        QAction* a = mDrawToolbar->addAction(icon);
        a->setToolTip(tip);
        a->setCheckable(checkable);
        return a;
    };

    // Selection tools
    mActSelect = addTool("↖", "Select objects (S)", true);
    mActSelect->setChecked(true);
    mActMove   = addTool("✥", "Move object (M)", true);
    mDrawToolbar->addSeparator();

    // Room tools
    addTool("⬛", "Draw room / walls (R)", true);
    addTool("🚪", "Place door (D)", true);
    addTool("🪟", "Place window (W)", true);
    mDrawToolbar->addSeparator();

    // Measurement
    mActMeasure = addTool("📏", "Measure distance", true);
    addTool("📐", "Set dimensions", true);
    mDrawToolbar->addSeparator();

    // View helpers
    addTool("🔍", "Zoom window");
    addTool("🖐", "Pan view (hold middle mouse)", true);
    mDrawToolbar->addSeparator();

    // Extras
    addTool("💡", "Toggle lighting");
    addTool("🎨", "Material picker");
}

// ─── CENTRAL AREA ─────────────────────────────────────────────────────────────
void MainWindow::setupCentralArea() {
    mViewport = new ViewportWidget(this);
    setCentralWidget(mViewport);
}

// ─── DOCK PANELS ─────────────────────────────────────────────────────────────
void MainWindow::setupDocks() {
    setDockOptions(QMainWindow::AnimatedDocks |
                   QMainWindow::AllowTabbedDocks);

    // LEFT DOCK — Catalog
    mCatalogPanel = new CatalogPanel(this);
    QDockWidget* leftDock = new QDockWidget("Cabinet Catalog", this);
    leftDock->setObjectName("CatalogDock");
    leftDock->setWidget(mCatalogPanel);
    leftDock->setMinimumWidth(230);
    leftDock->setMaximumWidth(320);
    leftDock->setFeatures(QDockWidget::DockWidgetMovable |
                          QDockWidget::DockWidgetFloatable);
    addDockWidget(Qt::LeftDockWidgetArea, leftDock);

    // RIGHT DOCK — Properties
    mPropertiesPanel = new PropertiesPanel(this);
    QDockWidget* rightDock = new QDockWidget("Properties", this);
    rightDock->setObjectName("PropertiesDock");
    rightDock->setWidget(mPropertiesPanel);
    rightDock->setMinimumWidth(220);
    rightDock->setMaximumWidth(300);
    rightDock->setFeatures(QDockWidget::DockWidgetMovable |
                           QDockWidget::DockWidgetFloatable);
    addDockWidget(Qt::RightDockWidgetArea, rightDock);

    // BOTTOM DOCK — Price bar
    mPriceBar = new PriceBar(this);
    QDockWidget* bottomDock = new QDockWidget("Price Summary", this);
    bottomDock->setObjectName("PriceDock");
    bottomDock->setWidget(mPriceBar);
    bottomDock->setMaximumHeight(140);
    bottomDock->setFeatures(QDockWidget::DockWidgetMovable);
    addDockWidget(Qt::BottomDockWidgetArea, bottomDock);
}

// ─── STATUS BAR ──────────────────────────────────────────────────────────────
void MainWindow::setupStatusBar() {
    mStatusLabel = new QLabel("  Ready — drag a cabinet from the catalog to begin");
    mStatusLabel->setStyleSheet("color: #888;");

    mCoordLabel = new QLabel("X: 0   Y: 0   Z: 0");
    mCoordLabel->setStyleSheet("color: #666; font-family: monospace;");
    mCoordLabel->setMinimumWidth(180);

    mModeLabel = new QLabel("  3D View  ");
    mModeLabel->setStyleSheet(
        "color: white; background: #0078D4;"
        "padding: 2px 8px; border-radius: 3px;");

    statusBar()->addWidget(mStatusLabel, 1);
    statusBar()->addPermanentWidget(mCoordLabel);
    statusBar()->addPermanentWidget(mModeLabel);
}

// ─── SLOT IMPLEMENTATIONS ─────────────────────────────────────────────────────
void MainWindow::onNew() {
    auto r = QMessageBox::question(this, "New Project",
                                   "Start a new kitchen design? Unsaved changes will be lost.");
    if (r == QMessageBox::Yes)
        updateStatusBar("New project created");
}

void MainWindow::onOpen() {
    QString f = QFileDialog::getOpenFileName(this,
                                             "Open Project", "", "Kitchen Files (*.kitchen);;All Files (*)");
    if (!f.isEmpty())
        updateStatusBar("Opened: " + f);
}

void MainWindow::onSave() {
    updateStatusBar("Project saved");
}

void MainWindow::onSaveAs() {
    QFileDialog::getSaveFileName(this,
                                 "Save Project As", "", "Kitchen Files (*.kitchen)");
}

void MainWindow::onExportPDF() {
    QFileDialog::getSaveFileName(this,
                                 "Export PDF Quote", "", "PDF Files (*.pdf)");
}

void MainWindow::onToggle2D3D(bool is3D) {
    mAct2D->setChecked(!is3D);
    mAct3D->setChecked(is3D);
    mModeLabel->setText(is3D ? "  3D View  " : "  2D Floor Plan  ");
    mModeLabel->setStyleSheet(
        QString("color: white; background: %1;"
                "padding: 2px 8px; border-radius: 3px;")
            .arg(is3D ? "#0078D4" : "#1A6B3C"));
    updateStatusBar(is3D ? "Switched to 3D view" : "Switched to 2D floor plan");
    mViewport->setMode(is3D ? ViewportWidget::Mode3D : ViewportWidget::Mode2D);
}

void MainWindow::onViewTop()   { updateStatusBar("Top view"); }
void MainWindow::onViewFront() { updateStatusBar("Front view"); }
void MainWindow::onViewIso()   { updateStatusBar("Isometric view"); }
void MainWindow::onZoomIn()    { mViewport->zoomIn(); }
void MainWindow::onZoomOut()   { mViewport->zoomOut(); }
void MainWindow::onZoomFit()   { mViewport->fitAll(); }
void MainWindow::onUndo()      { updateStatusBar("Undo"); }
void MainWindow::onRedo()      { updateStatusBar("Redo"); }
void MainWindow::onDelete()    { updateStatusBar("Deleted selected object"); }
void MainWindow::onRotate()    { updateStatusBar("Rotated 90°"); }
void MainWindow::onMirror()    { updateStatusBar("Mirrored object"); }

void MainWindow::onSettings() {
    QMessageBox::information(this, "Settings", "Settings dialog coming soon.");
}

void MainWindow::onAbout() {
    QMessageBox::about(this, "About",
                       "<h3>Italian Kitchen Designer v1.0</h3>"
                       "<p>Built with Qt 6 + Open CASCADE</p>"
                       "<p>Internship / FYP Project — 2026</p>");
}

void MainWindow::updateStatusBar(const QString& msg) {
    mStatusLabel->setText("  " + msg);
}

void MainWindow::updatePrice(double total) {
    // Called from pricing engine
}