#include "ViewportWidget.h"
#include <QPainter>
#include <QPainterPath>
#include <QMouseEvent>
#include <QWheelEvent>
#include <QKeyEvent>
#include <QLinearGradient>
#include <QRadialGradient>
#include <QtMath>
#include <QApplication>

ViewportWidget::ViewportWidget(QWidget* parent) : QWidget(parent) {
    setMouseTracking(true);
    setFocusPolicy(Qt::StrongFocus);
    setMinimumSize(600, 400);

    // Center pan initially
    mPan = QPointF(width() / 2.0 - mRoomW * mScale / 2.0,
                   height() / 2.0 - mRoomD * mScale / 2.0);
}

// ─── COORDINATE TRANSFORMS ────────────────────────────────────────────────────
QPointF ViewportWidget::worldToScreen(QPointF w) const {
    return QPointF(w.x() * mScale + mPan.x(),
                   w.y() * mScale + mPan.y());
}
QPointF ViewportWidget::screenToWorld(QPointF s) const {
    return QPointF((s.x() - mPan.x()) / mScale,
                   (s.y() - mPan.y()) / mScale);
}
QRectF ViewportWidget::itemRect(const PlacedItem& item) const {
    QPointF tl = worldToScreen(item.pos);
    return QRectF(tl.x(), tl.y(),
                  item.w * mScale, item.d * mScale);
}
QPointF ViewportWidget::snapToGrid(QPointF p) const {
    return QPointF(
        qRound(p.x() / mGridSize) * mGridSize,
        qRound(p.y() / mGridSize) * mGridSize
        );
}
int ViewportWidget::hitTest(QPointF sp) const {
    for (int i = mItems.size() - 1; i >= 0; i--) {
        if (itemRect(mItems[i]).contains(sp)) return i;
    }
    return -1;
}
QColor ViewportWidget::finishColor(const QString& f) const {
    if (f.contains("Oak"))         return QColor(180, 130, 70);
    if (f.contains("Walnut"))      return QColor(100, 65, 35);
    if (f.contains("Anthracite"))  return QColor(55, 55, 60);
    if (f.contains("Grey"))        return QColor(150, 150, 155);
    if (f.contains("Gloss"))       return QColor(245, 245, 250);
    return QColor(235, 235, 235); // white matt default
}
double ViewportWidget::totalPrice() const {
    double t = 0;
    for (auto& item : mItems) t += item.price;
    return t;
}

// ─── PAINT ────────────────────────────────────────────────────────────────────
void ViewportWidget::paintEvent(QPaintEvent*) {
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);
    p.setRenderHint(QPainter::TextAntialiasing);

    drawBackground(p);
    drawGrid(p);
    drawRoom(p);
    drawItems(p);
    drawDimensions(p);
    if (mPlacing) drawCrosshair(p);
    if (mItems.isEmpty() && !mPlacing) drawHint(p);
}

void ViewportWidget::drawBackground(QPainter& p) {
    if (mMode == Mode3D) {
        // Dark gradient background for 3D feel
        QLinearGradient grad(0, 0, 0, height());
        grad.setColorAt(0, QColor(30, 35, 45));
        grad.setColorAt(1, QColor(18, 20, 28));
        p.fillRect(rect(), grad);
    } else {
        // Light background for 2D floor plan
        p.fillRect(rect(), QColor(245, 245, 240));
    }
}

void ViewportWidget::drawGrid(QPainter& p) {
    double gridPx = mGridSize * mScale;
    if (gridPx < 5) return; // don't draw if too dense

    QColor gridColor = mMode == Mode3D
                           ? QColor(255, 255, 255, 18)
                           : QColor(0, 0, 0, 22);

    p.setPen(QPen(gridColor, 0.5));

    // Vertical lines
    double startX = fmod(mPan.x(), gridPx);
    for (double x = startX; x < width(); x += gridPx)
        p.drawLine(QPointF(x, 0), QPointF(x, height()));

    // Horizontal lines
    double startY = fmod(mPan.y(), gridPx);
    for (double y = startY; y < height(); y += gridPx)
        p.drawLine(QPointF(0, y), QPointF(width(), y));

    // Major grid every 1000mm
    double major = 1000.0 * mScale;
    QColor majorColor = mMode == Mode3D
                            ? QColor(255, 255, 255, 35)
                            : QColor(0, 0, 0, 40);
    p.setPen(QPen(majorColor, 0.8));

    double mstartX = fmod(mPan.x(), major);
    for (double x = mstartX; x < width(); x += major)
        p.drawLine(QPointF(x, 0), QPointF(x, height()));
    double mstartY = fmod(mPan.y(), major);
    for (double y = mstartY; y < height(); y += major)
        p.drawLine(QPointF(0, y), QPointF(width(), y));
}

void ViewportWidget::drawRoom(QPainter& p) {
    QPointF tl = worldToScreen({0, 0});
    QPointF br = worldToScreen({mRoomW, mRoomD});
    QRectF roomRect(tl, br);

    if (mMode == Mode3D) {
        // Floor — light gray
        p.fillRect(roomRect, QColor(200, 195, 185));

        // Floor tile pattern
        p.setPen(QPen(QColor(180, 175, 165), 0.5));
        double tileSize = 600 * mScale;
        if (tileSize > 8) {
            for (double x = tl.x(); x < br.x(); x += tileSize)
                p.drawLine(QPointF(x, tl.y()), QPointF(x, br.y()));
            for (double y = tl.y(); y < br.y(); y += tileSize)
                p.drawLine(QPointF(tl.x(), y), QPointF(br.x(), y));
        }

        // Walls — thick dark lines
        double wallPx = 100 * mScale; // 100mm wall thickness
        p.setPen(Qt::NoPen);
        p.setBrush(QColor(80, 75, 70));
        // North wall
        p.drawRect(QRectF(tl.x(), tl.y() - wallPx, roomRect.width(), wallPx));
        // South wall
        p.drawRect(QRectF(tl.x(), br.y(), roomRect.width(), wallPx));
        // West wall
        p.drawRect(QRectF(tl.x() - wallPx, tl.y() - wallPx, wallPx, roomRect.height() + wallPx * 2));
        // East wall
        p.drawRect(QRectF(br.x(), tl.y() - wallPx, wallPx, roomRect.height() + wallPx * 2));

        // Wall highlights
        p.setBrush(QColor(100, 95, 90));
        p.drawRect(QRectF(tl.x(), tl.y() - wallPx + 2, roomRect.width(), 3));

    } else {
        // 2D mode — white floor, black walls
        p.fillRect(roomRect, Qt::white);
        double wallPx = 100 * mScale;
        p.setPen(Qt::NoPen);
        p.setBrush(QColor(40, 40, 40));
        p.drawRect(QRectF(tl.x() - wallPx, tl.y() - wallPx,
                          roomRect.width() + wallPx*2, wallPx));
        p.drawRect(QRectF(tl.x() - wallPx, br.y(),
                          roomRect.width() + wallPx*2, wallPx));
        p.drawRect(QRectF(tl.x() - wallPx, tl.y() - wallPx,
                          wallPx, roomRect.height() + wallPx*2));
        p.drawRect(QRectF(br.x(), tl.y() - wallPx,
                          wallPx, roomRect.height() + wallPx*2));
    }

    // Room border
    p.setPen(QPen(mMode == Mode3D ? QColor(60,55,50) : QColor(20,20,20), 1.5));
    p.setBrush(Qt::NoBrush);
    p.drawRect(roomRect);
}

void ViewportWidget::drawItems(QPainter& p) {
    for (int i = 0; i < mItems.size(); i++) {
        const PlacedItem& item = mItems[i];
        QRectF r = itemRect(item);

        bool selected = (i == mSelectedIdx);
        bool hovered  = (i == mHoverIdx);

        if (mMode == Mode3D) {
            draw3DEffect(p, item, r);
        } else {
            // 2D — simple filled rectangle
            QColor fill = finishColor(item.finish);
            p.setBrush(fill);
            p.setPen(QPen(fill.darker(140), 1.2));
            p.drawRect(r);

            // Door swing arc for base cabinets
            double doorW = qMin((double)item.w, item.d * 1.0) * mScale;
            p.setPen(QPen(QColor(100, 100, 100, 120), 0.8, Qt::DashLine));
            p.setBrush(Qt::NoBrush);
            p.drawArc(QRectF(r.left(), r.bottom() - doorW,
                             doorW, doorW),
                      0, -90 * 16);

            // Cabinet label
            p.setPen(QColor(60, 60, 60));
            p.setFont(QFont("Arial", qMax(7.0, mScale * 60)));
            p.drawText(r.adjusted(4, 4, -4, -4),
                       Qt::AlignCenter | Qt::TextWordWrap,
                       item.name.section(' ', -2));
        }

        // Selection highlight
        if (selected) {
            p.setPen(QPen(QColor(0, 150, 255), 2.5,
                          Qt::DashLine));
            p.setBrush(Qt::NoBrush);
            p.drawRect(r.adjusted(-3, -3, 3, 3));

            // Corner handles
            p.setBrush(QColor(0, 150, 255));
            p.setPen(Qt::NoPen);
            double hs = 6;
            for (auto& corner : {r.topLeft(), r.topRight(),
                                 r.bottomLeft(), r.bottomRight()}) {
                p.drawRect(QRectF(corner.x()-hs/2, corner.y()-hs/2, hs, hs));
            }
        } else if (hovered) {
            p.setPen(QPen(QColor(255, 200, 0, 180), 1.5));
            p.setBrush(Qt::NoBrush);
            p.drawRect(r.adjusted(-2, -2, 2, 2));
        }
    }

    // Pending placement ghost
    if (mPlacing) {
        QRectF pr(worldToScreen(snapToGrid(mMouseWorld)),
                  QSizeF(mPending.w * mScale, mPending.d * mScale));
        QColor ghost = finishColor(mPending.finish);
        ghost.setAlpha(140);
        p.setBrush(ghost);
        p.setPen(QPen(QColor(0, 200, 120), 1.5, Qt::DashLine));
        p.drawRect(pr);

        // Label on ghost
        p.setPen(QColor(200, 255, 200));
        p.setFont(QFont("Arial", 9, QFont::Bold));
        p.drawText(pr, Qt::AlignCenter, mPending.name.section(' ', 0, 1));
    }
}

void ViewportWidget::draw3DEffect(QPainter& p, const PlacedItem& item,
                                  const QRectF& rect) {
    QColor base  = finishColor(item.finish);
    QColor top   = base.lighter(120);
    QColor side  = base.darker(115);
    QColor dark  = base.darker(140);

    double depth3D = qMin(rect.height() * 0.22, 18.0);
    double sx = depth3D * 0.7;
    double sy = -depth3D * 0.5;

    // Top face (slightly offset to fake 3D)
    QPolygonF topFace;
    topFace << rect.topLeft()
            << QPointF(rect.right() + sx, rect.top() + sy)
            << QPointF(rect.right() + sx, rect.bottom() + sy)
            << rect.bottomLeft() + QPointF(0, 0);
    // Simplified: just draw the front face nicely

    // Front face with gradient
    QLinearGradient grad(rect.topLeft(), rect.topRight());
    grad.setColorAt(0, top);
    grad.setColorAt(0.3, base);
    grad.setColorAt(1, side);
    p.setBrush(grad);
    p.setPen(Qt::NoPen);
    p.drawRect(rect);

    // Top edge highlight
    p.setPen(QPen(top.lighter(110), 1.5));
    p.drawLine(rect.topLeft(), rect.topRight());

    // Left edge highlight
    p.setPen(QPen(top.lighter(105), 1.0));
    p.drawLine(rect.topLeft(), rect.bottomLeft());

    // Door panel inset
    QRectF door = rect.adjusted(
        rect.width() * 0.06, rect.height() * 0.05,
        -rect.width() * 0.06, -rect.height() * 0.05);
    p.setPen(QPen(dark, 0.8));
    p.setBrush(Qt::NoBrush);
    p.drawRect(door);

    // Handle
    double hx = rect.center().x();
    double hy = rect.center().y() + rect.height() * 0.1;
    p.setPen(QPen(QColor(180, 180, 180), 2.5, Qt::SolidLine, Qt::RoundCap));
    p.drawLine(QPointF(hx - 8, hy), QPointF(hx + 8, hy));

    // Cabinet name label
    p.setPen(dark.darker(120));
    int fs = qMax(7, int(rect.height() / 5));
    p.setFont(QFont("Arial", fs));
    p.drawText(rect.adjusted(4, 4, -4, -4),
               Qt::AlignCenter | Qt::TextWordWrap,
               item.name.section(' ', -2));

    // Price label at bottom
    if (rect.height() > 40) {
        p.setPen(QColor(60, 60, 60, 180));
        p.setFont(QFont("Arial", qMax(6, fs - 2)));
        p.drawText(rect.adjusted(2, 0, -2, -3),
                   Qt::AlignBottom | Qt::AlignHCenter,
                   QString("Rs.%1").arg(item.price));
    }
}

void ViewportWidget::drawDimensions(QPainter& p) {
    if (mItems.isEmpty()) return;

    QColor dimColor = mMode == Mode3D
                          ? QColor(220, 220, 220, 200)
                          : QColor(40, 40, 40, 200);
    p.setPen(QPen(dimColor, 0.8));
    p.setFont(QFont("Arial", 9));

    // Room dimension labels
    QPointF tl = worldToScreen({0, 0});
    QPointF br = worldToScreen({mRoomW, mRoomD});

    // Width label top
    QString wLabel = QString("%1 mm").arg(int(mRoomW));
    p.drawText(QRectF(tl.x(), tl.y() - 30, br.x() - tl.x(), 20),
               Qt::AlignCenter, wLabel);
    p.drawLine(tl + QPointF(0, -18), QPointF(br.x(), tl.y() - 18));

    // Depth label left
    p.save();
    p.translate(tl.x() - 30, (tl.y() + br.y()) / 2);
    p.rotate(-90);
    p.drawText(QRectF(-40, -10, 80, 20), Qt::AlignCenter,
               QString("%1 mm").arg(int(mRoomD)));
    p.restore();
}

void ViewportWidget::drawCrosshair(QPainter& p) {
    QPointF sp = worldToScreen(snapToGrid(mMouseWorld));
    QColor cc(0, 220, 120, 200);
    p.setPen(QPen(cc, 1, Qt::DashLine));
    p.drawLine(QPointF(sp.x(), 0), QPointF(sp.x(), height()));
    p.drawLine(QPointF(0, sp.y()), QPointF(width(), sp.y()));

    // Snap indicator circle
    p.setPen(QPen(cc, 2));
    p.setBrush(Qt::NoBrush);
    p.drawEllipse(sp, 6, 6);

    // Coordinate tooltip
    p.setPen(cc);
    p.setFont(QFont("Arial", 9));
    QPointF snapped = snapToGrid(mMouseWorld);
    p.drawText(sp + QPointF(10, -8),
               QString("X: %1  Y: %2")
                   .arg(int(snapped.x()))
                   .arg(int(snapped.y())));
}

void ViewportWidget::drawHint(QPainter& p) {
    p.setPen(QColor(150, 150, 150, 120));
    p.setFont(QFont("Arial", 14));
    p.drawText(rect(), Qt::AlignCenter,
               "Double-click a cabinet in the catalog\n"
               "to start placing it here\n\n"
               "Middle mouse: Pan  |  Scroll: Zoom");
}

// ─── MOUSE EVENTS ─────────────────────────────────────────────────────────────
void ViewportWidget::mousePressEvent(QMouseEvent* e) {
    setFocus();
    mLastMouse = e->pos();

    if (e->button() == Qt::MiddleButton) {
        mIsPanning = true;
        setCursor(Qt::ClosedHandCursor);
        return;
    }

    if (e->button() == Qt::LeftButton) {
        if (mPlacing) {
            // Confirm placement
            PlacedItem item = mPending;
            item.pos = snapToGrid(mMouseWorld);
            item.color = finishColor(item.finish);
            mItems.append(item);
            mPlacing = false;
            mSelectedIdx = mItems.size() - 1;
            setCursor(Qt::ArrowCursor);
            emit totalPriceChanged(totalPrice());
            update();
            return;
        }

        // Check hit
        int idx = hitTest(e->pos());
        if (idx >= 0) {
            mSelectedIdx = idx;
            mIsDragging = true;
            QPointF world = screenToWorld(e->pos());
            mDragOffset = world - mItems[idx].pos;
            emit itemSelected(mItems[idx].id, mItems[idx].name,
                              mItems[idx].w, mItems[idx].h,
                              mItems[idx].d, mItems[idx].price);
        } else {
            mSelectedIdx = -1;
            emit itemDeselected();
        }
        update();
    }

    if (e->button() == Qt::RightButton && mPlacing) {
        mPlacing = false;
        setCursor(Qt::ArrowCursor);
        update();
    }
}

void ViewportWidget::mouseMoveEvent(QMouseEvent* e) {
    mMouseWorld = screenToWorld(e->pos());
    emit coordinatesChanged(mMouseWorld.x(), mMouseWorld.y());

    if (mIsPanning) {
        QPoint delta = e->pos() - mLastMouse;
        mPan += QPointF(delta.x(), delta.y());
        mLastMouse = e->pos();
        update();
        return;
    }

    if (mIsDragging && mSelectedIdx >= 0) {
        QPointF newPos = screenToWorld(e->pos()) - mDragOffset;
        mItems[mSelectedIdx].pos = snapToGrid(newPos);
        update();
        return;
    }

    // Hover
    int h = hitTest(e->pos());
    if (h != mHoverIdx) {
        mHoverIdx = h;
        setCursor(h >= 0 ? Qt::SizeAllCursor : Qt::ArrowCursor);
        update();
    }

    if (mPlacing) update();
}

void ViewportWidget::mouseReleaseEvent(QMouseEvent* e) {
    if (e->button() == Qt::MiddleButton) {
        mIsPanning = false;
        setCursor(mPlacing ? Qt::CrossCursor : Qt::ArrowCursor);
    }
    if (e->button() == Qt::LeftButton) {
        mIsDragging = false;
    }
}

void ViewportWidget::wheelEvent(QWheelEvent* e) {
    double factor = e->angleDelta().y() > 0 ? 1.12 : 0.89;
    QPointF before = screenToWorld(e->position());
    mScale *= factor;
    mScale = qBound(0.02, mScale, 1.5);
    QPointF after = worldToScreen(before);
    mPan += e->position() - after;
    update();
}

void ViewportWidget::keyPressEvent(QKeyEvent* e) {
    if (e->key() == Qt::Key_Delete && mSelectedIdx >= 0) {
        mItems.removeAt(mSelectedIdx);
        mSelectedIdx = -1;
        emit itemDeselected();
        emit totalPriceChanged(totalPrice());
        update();
    }
    if (e->key() == Qt::Key_Escape) {
        mPlacing = false;
        mSelectedIdx = -1;
        setCursor(Qt::ArrowCursor);
        update();
    }
    if (e->key() == Qt::Key_R && mSelectedIdx >= 0) {
        mItems[mSelectedIdx].rotation =
            fmod(mItems[mSelectedIdx].rotation + 90.0, 360.0);
        // Swap w and d for visual
        int tmp = mItems[mSelectedIdx].w;
        mItems[mSelectedIdx].w = mItems[mSelectedIdx].d;
        mItems[mSelectedIdx].d = tmp;
        update();
    }
    if (e->key() == Qt::Key_F) fitAll();
}

void ViewportWidget::resizeEvent(QResizeEvent*) {
    mPan = QPointF(width() / 2.0  - mRoomW * mScale / 2.0,
                   height() / 2.0 - mRoomD * mScale / 2.0);
}

// ─── PUBLIC METHODS ───────────────────────────────────────────────────────────
void ViewportWidget::setMode(Mode m) {
    mMode = m;
    update();
}

void ViewportWidget::placeItem(const QString& id, const QString& name,
                               int w, int h, int d, int price) {
    mPending = PlacedItem();
    mPending.id    = id;
    mPending.name  = name;
    mPending.w     = w;
    mPending.h     = h;
    mPending.d     = d;
    mPending.price = price;
    mPending.finish = "White Matt";
    mPlacing = true;
    mSelectedIdx = -1;
    setCursor(Qt::CrossCursor);
    update();
}

void ViewportWidget::zoomIn()  { mScale = qMin(mScale * 1.2, 1.5); update(); }
void ViewportWidget::zoomOut() { mScale = qMax(mScale * 0.8, 0.02); update(); }
void ViewportWidget::fitAll() {
    double sx = (width()  - 100) / mRoomW;
    double sy = (height() - 100) / mRoomD;
    mScale = qMin(sx, sy);
    mPan = QPointF(width()/2.0  - mRoomW*mScale/2.0,
                   height()/2.0 - mRoomD*mScale/2.0);
    update();
}