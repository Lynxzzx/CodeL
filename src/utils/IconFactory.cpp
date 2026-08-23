#include "utils/IconFactory.h"

#include <QPainter>
#include <QPainterPath>

namespace {

QColor g_accent(124, 92, 255);
QColor g_foreground(230, 237, 243);
QColor g_muted(139, 148, 158);

void drawFileShape(QPainter& p, const QRectF& r, const QColor& color)
{
    QPainterPath path;
    const qreal fold = r.width() * 0.34;
    path.moveTo(r.left(), r.top());
    path.lineTo(r.right() - fold, r.top());
    path.lineTo(r.right(), r.top() + fold);
    path.lineTo(r.right(), r.bottom());
    path.lineTo(r.left(), r.bottom());
    path.closeSubpath();
    p.setPen(QPen(color, 1.3, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
    p.setBrush(Qt::NoBrush);
    p.drawPath(path);
    p.drawLine(QPointF(r.right() - fold, r.top()),
               QPointF(r.right() - fold, r.top() + fold));
    p.drawLine(QPointF(r.right() - fold, r.top() + fold),
               QPointF(r.right(), r.top() + fold));
}

} // namespace

void IconFactory::setColors(const QColor& accent, const QColor& foreground, const QColor& muted)
{
    g_accent = accent;
    g_foreground = foreground;
    g_muted = muted;
}

QIcon IconFactory::icon(Kind kind, int size)
{
    return QIcon(paint(kind, size));
}

QPixmap IconFactory::logo(int size)
{
    QPixmap pm(size, size);
    pm.fill(Qt::transparent);

    QPainter p(&pm);
    p.setRenderHint(QPainter::Antialiasing, true);

    const QRectF outer(1.5, 1.5, size - 3.0, size - 3.0);
    p.setPen(QPen(g_accent, qMax(1.6, size / 22.0)));
    p.setBrush(QColor(22, 29, 38));
    p.drawRoundedRect(outer, size * 0.16, size * 0.16);

    const qreal x = size * 0.22;
    const qreal w = size * 0.56;
    p.setPen(QPen(g_foreground, qMax(1.4, size / 28.0), Qt::SolidLine, Qt::RoundCap));
    p.drawLine(QPointF(x, size * 0.36), QPointF(x + w * 0.42, size * 0.36));
    p.drawLine(QPointF(x, size * 0.50), QPointF(x + w, size * 0.50));
    p.drawLine(QPointF(x, size * 0.64), QPointF(x + w * 0.68, size * 0.64));

    QPainterPath fold;
    fold.moveTo(size * 0.68, size * 0.14);
    fold.lineTo(size * 0.86, size * 0.32);
    fold.lineTo(size * 0.68, size * 0.32);
    fold.closeSubpath();
    p.setPen(Qt::NoPen);
    p.setBrush(g_accent);
    p.drawPath(fold);
    return pm;
}

QIcon IconFactory::appIcon()
{
    QIcon icon;
    icon.addPixmap(logo(16));
    icon.addPixmap(logo(24));
    icon.addPixmap(logo(32));
    icon.addPixmap(logo(48));
    icon.addPixmap(logo(64));
    icon.addPixmap(logo(128));
    return icon;
}

QPixmap IconFactory::paint(Kind kind, int size)
{
    if (kind == Kind::App) {
        return logo(size);
    }

    QPixmap pm(size, size);
    pm.fill(Qt::transparent);
    QPainter p(&pm);
    p.setRenderHint(QPainter::Antialiasing, true);
    p.setRenderHint(QPainter::SmoothPixmapTransform, true);

    const QRectF r(1.5, 1.5, size - 3.0, size - 3.0);
    const QPen fg(g_foreground, 1.3, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin);
    const QPen muted(g_muted, 1.3, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin);
    const QPen accent(g_accent, 1.3, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin);

    switch (kind) {
    case Kind::File:
        drawFileShape(p, r, g_muted);
        break;
    case Kind::Folder:
        p.setPen(muted);
        p.setBrush(Qt::NoBrush);
        p.drawRoundedRect(QRectF(r.left(), r.top() + r.height() * 0.22, r.width(), r.height() * 0.70), 1.6, 1.6);
        p.drawLine(QPointF(r.left(), r.top() + r.height() * 0.22),
                   QPointF(r.left() + r.width() * 0.38, r.top() + r.height() * 0.22));
        p.drawLine(QPointF(r.left() + r.width() * 0.38, r.top() + r.height() * 0.22),
                   QPointF(r.left() + r.width() * 0.50, r.top() + r.height() * 0.08));
        p.drawLine(QPointF(r.left() + r.width() * 0.50, r.top() + r.height() * 0.08),
                   QPointF(r.right(), r.top() + r.height() * 0.08));
        break;
    case Kind::NewFile:
        drawFileShape(p, r.adjusted(0, 0, -0.5, 0), g_foreground);
        p.setPen(accent);
        p.drawLine(QPointF(r.center().x(), r.top() + r.height() * 0.48),
                   QPointF(r.center().x(), r.top() + r.height() * 0.82));
        p.drawLine(QPointF(r.center().x() - r.width() * 0.16, r.top() + r.height() * 0.65),
                   QPointF(r.center().x() + r.width() * 0.16, r.top() + r.height() * 0.65));
        break;
    case Kind::Save:
        p.setPen(fg);
        p.setBrush(Qt::NoBrush);
        p.drawRoundedRect(r, 1.8, 1.8);
        p.drawRect(QRectF(r.left() + r.width() * 0.18, r.top(),
                          r.width() * 0.64, r.height() * 0.34));
        p.drawRect(QRectF(r.left() + r.width() * 0.22, r.bottom() - r.height() * 0.36,
                          r.width() * 0.56, r.height() * 0.36));
        break;
    case Kind::Search:
        p.setPen(fg);
        p.setBrush(Qt::NoBrush);
        p.drawEllipse(QRectF(r.left(), r.top(), r.width() * 0.62, r.height() * 0.62));
        p.drawLine(QPointF(r.left() + r.width() * 0.52, r.top() + r.height() * 0.52),
                   QPointF(r.right() - 0.5, r.bottom() - 0.5));
        break;
    case Kind::Close:
        p.setPen(muted);
        p.drawLine(r.topLeft() + QPointF(2, 2), r.bottomRight() - QPointF(2, 2));
        p.drawLine(r.topRight() + QPointF(-2, 2), r.bottomLeft() + QPointF(2, -2));
        break;
    case Kind::Explorer:
        p.setPen(fg);
        p.setBrush(Qt::NoBrush);
        p.drawRoundedRect(r, 2.0, 2.0);
        p.drawLine(QPointF(r.left() + r.width() * 0.34, r.top()),
                   QPointF(r.left() + r.width() * 0.34, r.bottom()));
        break;
    case Kind::OpenFile:
        drawFileShape(p, r, g_foreground);
        break;
    case Kind::OpenFolder:
        p.setPen(fg);
        p.setBrush(Qt::NoBrush);
        p.drawRoundedRect(QRectF(r.left(), r.top() + r.height() * 0.20, r.width(), r.height() * 0.72), 1.6, 1.6);
        p.drawLine(QPointF(r.left() + r.width() * 0.02, r.top() + r.height() * 0.20),
                   QPointF(r.left() + r.width() * 0.40, r.top() + r.height() * 0.20));
        p.drawLine(QPointF(r.left() + r.width() * 0.40, r.top() + r.height() * 0.20),
                   QPointF(r.left() + r.width() * 0.52, r.top()));
        p.drawLine(QPointF(r.left() + r.width() * 0.52, r.top()),
                   QPointF(r.right(), r.top()));
        break;
    case Kind::Refresh: {
        p.setPen(fg);
        p.setBrush(Qt::NoBrush);
        const QRectF arc = r.adjusted(1.5, 1.5, -1.5, -1.5);
        p.drawArc(arc, 40 * 16, 260 * 16);
        QPainterPath head;
        head.moveTo(arc.right() - 1, arc.center().y() - 3);
        head.lineTo(arc.right() + 1, arc.center().y() + 2);
        head.lineTo(arc.right() - 5, arc.center().y() + 1);
        p.setBrush(g_foreground);
        p.setPen(Qt::NoPen);
        p.drawPath(head);
        break;
    }
    case Kind::Plus:
        p.setPen(accent);
        p.drawLine(QPointF(r.center().x(), r.top() + 2), QPointF(r.center().x(), r.bottom() - 2));
        p.drawLine(QPointF(r.left() + 2, r.center().y()), QPointF(r.right() - 2, r.center().y()));
        break;
    case Kind::App:
        break;
    }

    return pm;
}
