

#pragma once
#include <QWidget>
#include <QPoint>
#include <QList>

struct PlacedItem {
    QString id, name;
    int w, h, d, price;
    QPointF pos;
    double rotation = 0;
    QString finish = "White";
    QColor color;
};

class ViewportWidget : public QWidget {
    Q_OBJECT
public:
    enum Mode { Mode2D, Mode3D };

    explicit ViewportWidget(QWidget* parent = nullptr);

    void setMode(Mode m);
    void placeItem(const QString& id, const QString& name,
                   int w, int h, int d, int price);
    void zoomIn();
    void zoomOut();
    void fitAll();

signals:
    void itemSelected(const QString& id, const QString& name,
                      int w, int h, int d, int price);
    void itemDeselected();
    void coordinatesChanged(double x, double y);
    void totalPriceChanged(double total);

protected:
    void paintEvent(QPaintEvent*) override;
    void mousePressEvent(QMouseEvent*) override;
    void mouseMoveEvent(QMouseEvent*) override;
    void mouseReleaseEvent(QMouseEvent*) override;
    void wheelEvent(QWheelEvent*) override;
    void keyPressEvent(QKeyEvent*) override;
    void resizeEvent(QResizeEvent*) override;

private:
    void drawBackground(class QPainter& p);
    void drawGrid(QPainter& p);
    void drawRoom(QPainter& p);
    void drawItems(QPainter& p);
    void drawDimensions(QPainter& p);
    void drawCrosshair(QPainter& p);
    void drawHint(QPainter& p);
    void draw3DEffect(QPainter& p, const PlacedItem& item,
                      const QRectF& rect);

    QPointF worldToScreen(QPointF world) const;
    QPointF screenToWorld(QPointF screen) const;
    QRectF  itemRect(const PlacedItem& item) const;
    int     hitTest(QPointF screenPt) const;
    QColor  finishColor(const QString& finish) const;
    double  totalPrice() const;

    Mode    mMode = Mode3D;
    double  mScale = 0.12;       // pixels per mm
    QPointF mPan;                 // pan offset in pixels
    QPointF mMouseWorld;          // current mouse in world mm

    // Room dimensions (mm)
    double mRoomW = 4000;
    double mRoomD = 3000;
    double mWallH = 2400;

    // Placed items
    QList<PlacedItem> mItems;
    int    mSelectedIdx = -1;

    // Drag state
    bool   mIsDragging = false;
    bool   mIsPanning  = false;
    QPoint mLastMouse;
    QPointF mDragOffset;

    // Pending placement
    bool    mPlacing = false;
    PlacedItem mPending;

    // Snap
    double mGridSize = 100.0; // 100mm grid
    QPointF snapToGrid(QPointF p) const;

    // Animation / hover
    int    mHoverIdx = -1;
};