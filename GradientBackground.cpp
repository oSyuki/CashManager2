#include "GradientBackground.h"

#include <QPainter>
#include <QRadialGradient>
#include <QResizeEvent>

GradientBackground::GradientBackground(QWidget *parent)
    : QWidget(parent)
{
    setAttribute(Qt::WA_TransparentForMouseEvents);
    setAttribute(Qt::WA_NoSystemBackground);

    if (parent) {
        parent->installEventFilter(this);
        setGeometry(parent->rect());
        lower();
    }
}

void GradientBackground::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);

    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);

    // Fundo base
    painter.fillRect(rect(), QColor("#0B1120"));

    const qreal radius = qMin(width(), height()) * 0.75;

    auto drawGlow = [&](QPointF center, QColor color) {
        QRadialGradient gradient(center, radius);

        color.setAlpha(85);
        gradient.setColorAt(0.0, color);
        gradient.setColorAt(1.0, QColor(0, 0, 0, 0));

        painter.fillRect(rect(), gradient);
    };

    // Quatro pontos de iluminação
    drawGlow(QPointF(0, 0), QColor("#34D399"));
    drawGlow(QPointF(width(), 0), QColor("#60A5FA"));
    drawGlow(QPointF(0, height()), QColor("#FB7185"));
    drawGlow(QPointF(width(), height()), QColor("#64748B"));
}

bool GradientBackground::eventFilter(QObject *watched, QEvent *event)
{
    if (watched == parentWidget() && event->type() == QEvent::Resize) {
        setGeometry(parentWidget()->rect());
    }

    return QWidget::eventFilter(watched, event);
}