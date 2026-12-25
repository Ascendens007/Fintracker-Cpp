#include "charts.h"
#include <QFont>
#include <QLinearGradient>
#include <QMouseEvent>
#include <QPainter>
#include <QPainterPath>
#include <QPen>
#include <QToolTip>
#include <algorithm>
#include <cmath>

namespace {

constexpr double kPi = 3.14159265358979323846;

QString formatCompact(double value) {
    double absVal = std::fabs(value);
    QString sign = value < 0.0 ? "-" : "";
    if (absVal >= 1000000.0) {
        return sign + QString::number(absVal / 1000000.0, 'f', 1) + "M";
    }
    if (absVal >= 1000.0) {
        return sign + QString::number(absVal / 1000.0, 'f', absVal >= 100000.0 ? 0 : 1) + "k";
    }
    return sign + QString::number(absVal, 'f', absVal == std::floor(absVal) ? 0 : 1);
}

QString formatMoney(double value) {
    return QString::number(value, 'f', 2);
}

void drawEmptyState(QPainter& painter, const QRectF& rect, const QString& text) {
    painter.setPen(QColor("#64748b"));
    QFont font = painter.font();
    font.setPointSize(10);
    painter.setFont(font);
    painter.drawText(rect, Qt::AlignCenter, text);
}

}

DonutChartWidget::DonutChartWidget(QWidget* parent) : QWidget(parent) {
    setMinimumSize(320, 215);
    setMouseTracking(true);
}

QColor DonutChartWidget::colorForCategory(const std::string& category, int fallbackIndex) {
    if (category == "Food") {
        return QColor("#f43f5e");
    }
    if (category == "Transport") {
        return QColor("#38bdf8");
    }
    if (category == "Entertainment") {
        return QColor("#a855f7");
    }
    if (category == "Other") {
        return QColor("#f59e0b");
    }
    static const std::vector<QColor> kPalette = {
        QColor("#10b981"), QColor("#ec4899"), QColor("#6366f1"),
        QColor("#14b8a6"), QColor("#fb923c"), QColor("#84cc16")
    };
    return kPalette[static_cast<std::size_t>(fallbackIndex) % kPalette.size()];
}

void DonutChartWidget::setData(const std::vector<CategoryStat>& categories, double totalExpense) {
    items = categories;
    total = totalExpense;
    hoveredIndex = -1;
    slices.clear();

    double currentAngle = 90.0;
    for (std::size_t i = 0; i < items.size(); ++i) {
        double ratio = (total > 0.0) ? (items[i].amount / total) : 0.0;
        double span = -ratio * 360.0;
        SliceAngles slice;
        slice.startDeg = currentAngle;
        slice.spanDeg = span;
        slice.color = colorForCategory(items[i].category, static_cast<int>(i));
        slices.push_back(slice);
        currentAngle += span;
    }

    update();
}

int DonutChartWidget::hitTest(const QPoint& pos) const {
    if (items.empty() || donutRect.isEmpty()) {
        return -1;
    }
    QPointF center = donutRect.center();
    double dx = pos.x() - center.x();
    double dy = pos.y() - center.y();
    double dist = std::hypot(dx, dy);
    double outerR = donutRect.width() * 0.5;
    double innerR = outerR * 0.56;
    if (dist < innerR - 8.0 || dist > outerR + 8.0) {
        return -1;
    }

    double angleFromRight = std::atan2(-dy, dx) * 180.0 / kPi;
    double cwFromTop = std::fmod(90.0 - angleFromRight + 360.0, 360.0);
    double accum = 0.0;
    for (std::size_t i = 0; i < slices.size(); ++i) {
        double absSpan = std::fabs(slices[i].spanDeg);
        if (cwFromTop >= accum && cwFromTop <= accum + absSpan) {
            return static_cast<int>(i);
        }
        accum += absSpan;
    }
    return -1;
}

void DonutChartWidget::paintEvent(QPaintEvent*) {
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing, true);

    if (items.empty() || total <= 0.0) {
        drawEmptyState(painter, rect(), "No expenses in this period");
        return;
    }

    int w = width();
    int h = height();
    int legendWidth = qMin(200, qMax(145, w * 42 / 100));
    int availableSize = qMin(w - legendWidth - 30, h - 24);
    int diameter = qMax(120, availableSize);

    double cx = 16.0 + (w - legendWidth - 30.0) * 0.5;
    double cy = h * 0.5;
    donutRect = QRectF(cx - diameter * 0.5, cy - diameter * 0.5, diameter, diameter);

    double baseThickness = qMax(18.0, diameter * 0.19);
    QRectF arcRect = donutRect.adjusted(
        baseThickness * 0.5,
        baseThickness * 0.5,
        -baseThickness * 0.5,
        -baseThickness * 0.5
    );

    for (std::size_t i = 0; i < slices.size(); ++i) {
        bool hovered = (static_cast<int>(i) == hoveredIndex);
        double thickness = hovered ? baseThickness + 6.0 : baseThickness;
        QColor color = hovered ? slices[i].color.lighter(115) : slices[i].color;
        QPen pen(color, thickness, Qt::SolidLine, Qt::FlatCap);
        painter.setPen(pen);

        double span = slices[i].spanDeg;
        if (slices.size() > 1 && std::fabs(span) > 2.0) {
            span += 1.2;
        }
        painter.drawArc(
            arcRect,
            static_cast<int>(std::round(slices[i].startDeg * 16.0)),
            static_cast<int>(std::round(span * 16.0))
        );
    }

    QString centerTitle = "TOTAL SPENT";
    QString centerValue = formatCompact(total);
    QString centerSub;
    if (hoveredIndex >= 0 && hoveredIndex < static_cast<int>(items.size())) {
        const CategoryStat& cs = items[static_cast<std::size_t>(hoveredIndex)];
        centerTitle = QString::fromStdString(cs.category).toUpper();
        centerValue = formatCompact(cs.amount);
        centerSub = QString::number(cs.percentage, 'f', 1) + "%";
    }

    double innerSize = diameter - baseThickness * 2.0 - 8.0;
    QRectF centerBox(cx - innerSize * 0.5, cy - innerSize * 0.5, innerSize, innerSize);

    QFont titleFont = painter.font();
    titleFont.setPixelSize(10);
    titleFont.setBold(true);
    painter.setFont(titleFont);
    painter.setPen(QColor("#94a3b8"));
    painter.drawText(centerBox.adjusted(0, -18, 0, -18), Qt::AlignCenter, centerTitle);

    QFont valFont = painter.font();
    valFont.setPixelSize(qMax(15, qMin(22, static_cast<int>(innerSize * 0.22))));
    valFont.setBold(true);
    painter.setFont(valFont);
    painter.setPen(QColor("#f8fafc"));
    painter.drawText(centerBox.adjusted(0, 2, 0, 2), Qt::AlignCenter, centerValue);

    if (!centerSub.isEmpty()) {
        QFont subFont = painter.font();
        subFont.setPixelSize(11);
        subFont.setBold(false);
        painter.setFont(subFont);
        painter.setPen(QColor("#cbd5e1"));
        painter.drawText(centerBox.adjusted(0, 22, 0, 22), Qt::AlignCenter, centerSub);
    }

    int legendX = w - legendWidth;
    int rowHeight = (items.size() > 5) ? 32 : 38;
    int totalLegendH = static_cast<int>(items.size()) * rowHeight;
    int startY = qMax(10, (h - totalLegendH) / 2);

    for (std::size_t i = 0; i < items.size(); ++i) {
        int y = startY + static_cast<int>(i) * rowHeight;
        if (y + rowHeight > h - 4) {
            break;
        }
        bool hovered = (static_cast<int>(i) == hoveredIndex);
        if (hovered) {
            painter.setBrush(QColor("#334155"));
            painter.setPen(Qt::NoPen);
            painter.drawRoundedRect(QRectF(legendX - 8, y, legendWidth + 2, rowHeight - 4), 6, 6);
        }

        painter.setBrush(slices[i].color);
        painter.setPen(Qt::NoPen);
        painter.drawEllipse(QPointF(legendX + 4, y + 11), 5, 5);

        QFont catFont = painter.font();
        catFont.setPixelSize(12);
        catFont.setBold(true);
        painter.setFont(catFont);
        painter.setPen(QColor("#f1f5f9"));
        painter.drawText(
            QRectF(legendX + 16, y + 2, legendWidth - 72, 16),
            Qt::AlignLeft | Qt::AlignVCenter,
            QString::fromStdString(items[i].category)
        );

        QFont pctFont = painter.font();
        pctFont.setPixelSize(11);
        pctFont.setBold(true);
        painter.setFont(pctFont);
        painter.setPen(slices[i].color);
        painter.drawText(
            QRectF(legendX + legendWidth - 56, y + 2, 48, 16),
            Qt::AlignRight | Qt::AlignVCenter,
            QString::number(items[i].percentage, 'f', 1) + "%"
        );

        QFont amtFont = painter.font();
        amtFont.setPixelSize(11);
        amtFont.setBold(false);
        painter.setFont(amtFont);
        painter.setPen(QColor("#94a3b8"));
        QString detail = formatMoney(items[i].amount) + " (" + QString::number(items[i].count) + ")";
        painter.drawText(
            QRectF(legendX + 16, y + 17, legendWidth - 24, 15),
            Qt::AlignLeft | Qt::AlignVCenter,
            detail
        );
    }
}

void DonutChartWidget::mouseMoveEvent(QMouseEvent* event) {
    int idx = hitTest(event->pos());
    if (idx != hoveredIndex) {
        hoveredIndex = idx;
        update();
    }
    if (idx >= 0 && idx < static_cast<int>(items.size())) {
        const CategoryStat& cs = items[static_cast<std::size_t>(idx)];
        QString tip = QString("%1\n%2 (%3%)\n%4 %5")
            .arg(QString::fromStdString(cs.category))
            .arg(formatMoney(cs.amount))
            .arg(QString::number(cs.percentage, 'f', 1))
            .arg(cs.count)
            .arg(cs.count == 1 ? "entry" : "entries");
        QToolTip::showText(mapToGlobal(event->pos()), tip, this);
    } else {
        QToolTip::hideText();
    }
}

void DonutChartWidget::leaveEvent(QEvent*) {
    hoveredIndex = -1;
    QToolTip::hideText();
    update();
}

MonthlyBarChartWidget::MonthlyBarChartWidget(QWidget* parent) : QWidget(parent) {
    setMinimumSize(360, 215);
    setMouseTracking(true);
}

void MonthlyBarChartWidget::setData(const std::vector<MonthlyStat>& stats) {
    items = stats;
    hoveredIndex = -1;
    update();
}

int MonthlyBarChartWidget::hitTest(const QPoint& pos) const {
    if (items.empty() || !plotRect.contains(pos)) {
        return -1;
    }
    double groupWidth = plotRect.width() / static_cast<double>(items.size());
    int idx = static_cast<int>((pos.x() - plotRect.left()) / groupWidth);
    if (idx >= 0 && idx < static_cast<int>(items.size())) {
        return idx;
    }
    return -1;
}

void MonthlyBarChartWidget::paintEvent(QPaintEvent*) {
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing, true);

    if (items.empty()) {
        drawEmptyState(painter, rect(), "No monthly data in this period");
        return;
    }

    int leftPad = 52;
    int rightPad = 16;
    int topPad = 32;
    int bottomPad = 34;
    plotRect = QRectF(leftPad, topPad, width() - leftPad - rightPad, height() - topPad - bottomPad);

    QFont legendFont = painter.font();
    legendFont.setPixelSize(11);
    legendFont.setBold(true);
    painter.setFont(legendFont);

    painter.setBrush(QColor("#10b981"));
    painter.setPen(Qt::NoPen);
    painter.drawRoundedRect(QRectF(plotRect.right() - 150, 8, 10, 10), 2, 2);
    painter.setPen(QColor("#cbd5e1"));
    painter.drawText(QRectF(plotRect.right() - 135, 5, 55, 16), Qt::AlignLeft | Qt::AlignVCenter, "Income");

    painter.setBrush(QColor("#f43f5e"));
    painter.setPen(Qt::NoPen);
    painter.drawRoundedRect(QRectF(plotRect.right() - 72, 8, 10, 10), 2, 2);
    painter.setPen(QColor("#cbd5e1"));
    painter.drawText(QRectF(plotRect.right() - 57, 5, 57, 16), Qt::AlignLeft | Qt::AlignVCenter, "Expense");

    double maxVal = 0.0;
    for (const MonthlyStat& ms : items) {
        maxVal = std::max(maxVal, std::max(ms.income, ms.expense));
    }
    if (maxVal <= 0.0) {
        maxVal = 100.0;
    }
    maxVal *= 1.15;

    int gridLines = 4;
    QFont axisFont = painter.font();
    axisFont.setPixelSize(10);
    axisFont.setBold(false);
    painter.setFont(axisFont);

    for (int i = 0; i <= gridLines; ++i) {
        double ratio = static_cast<double>(i) / gridLines;
        double y = plotRect.bottom() - ratio * plotRect.height();
        double val = ratio * maxVal;

        QPen gridPen(QColor("#334155"), 1.0, i == 0 ? Qt::SolidLine : Qt::DashLine);
        painter.setPen(gridPen);
        painter.drawLine(QPointF(plotRect.left(), y), QPointF(plotRect.right(), y));

        painter.setPen(QColor("#64748b"));
        painter.drawText(
            QRectF(2, y - 8, leftPad - 8, 16),
            Qt::AlignRight | Qt::AlignVCenter,
            formatCompact(val)
        );
    }

    double groupWidth = plotRect.width() / static_cast<double>(items.size());
    double usableWidth = std::min(58.0, groupWidth * 0.72);
    double gap = 4.0;
    double barWidth = std::max(6.0, (usableWidth - gap) * 0.5);

    for (std::size_t i = 0; i < items.size(); ++i) {
        const MonthlyStat& ms = items[i];
        double groupLeft = plotRect.left() + i * groupWidth;
        double groupCenter = groupLeft + groupWidth * 0.5;

        if (static_cast<int>(i) == hoveredIndex) {
            painter.setBrush(QColor(255, 255, 255, 16));
            painter.setPen(Qt::NoPen);
            painter.drawRoundedRect(
                QRectF(groupLeft + 2, plotRect.top(), groupWidth - 4, plotRect.height()),
                6,
                6
            );
        }

        double incH = (ms.income / maxVal) * plotRect.height();
        double expH = (ms.expense / maxVal) * plotRect.height();

        if (incH > 0.5) {
            QRectF incRect(groupCenter - barWidth - gap * 0.5, plotRect.bottom() - incH, barWidth, incH);
            QPainterPath path;
            double r = std::min(4.0, std::min(barWidth * 0.5, incH * 0.5));
            path.moveTo(incRect.bottomLeft());
            path.lineTo(incRect.left(), incRect.top() + r);
            path.quadTo(incRect.topLeft(), QPointF(incRect.left() + r, incRect.top()));
            path.lineTo(incRect.right() - r, incRect.top());
            path.quadTo(incRect.topRight(), QPointF(incRect.right(), incRect.top() + r));
            path.lineTo(incRect.bottomRight());
            path.closeSubpath();
            painter.fillPath(path, static_cast<int>(i) == hoveredIndex ? QColor("#34d399") : QColor("#10b981"));
        }

        if (expH > 0.5) {
            QRectF expRect(groupCenter + gap * 0.5, plotRect.bottom() - expH, barWidth, expH);
            QPainterPath path;
            double r = std::min(4.0, std::min(barWidth * 0.5, expH * 0.5));
            path.moveTo(expRect.bottomLeft());
            path.lineTo(expRect.left(), expRect.top() + r);
            path.quadTo(expRect.topLeft(), QPointF(expRect.left() + r, expRect.top()));
            path.lineTo(expRect.right() - r, expRect.top());
            path.quadTo(expRect.topRight(), QPointF(expRect.right(), expRect.top() + r));
            path.lineTo(expRect.bottomRight());
            path.closeSubpath();
            painter.fillPath(path, static_cast<int>(i) == hoveredIndex ? QColor("#fb7185") : QColor("#f43f5e"));
        }

        painter.setPen(static_cast<int>(i) == hoveredIndex ? QColor("#f8fafc") : QColor("#94a3b8"));
        painter.drawText(
            QRectF(groupLeft, plotRect.bottom() + 6, groupWidth, 20),
            Qt::AlignCenter,
            QString::fromStdString(ms.label)
        );
    }
}

void MonthlyBarChartWidget::mouseMoveEvent(QMouseEvent* event) {
    int idx = hitTest(event->pos());
    if (idx != hoveredIndex) {
        hoveredIndex = idx;
        update();
    }
    if (idx >= 0 && idx < static_cast<int>(items.size())) {
        const MonthlyStat& ms = items[static_cast<std::size_t>(idx)];
        QString netSign = ms.net >= 0.0 ? "+" : "";
        QString tip = QString("%1\nIncome: +%2\nExpense: -%3\nNet: %4%5")
            .arg(QString::fromStdString(ms.label))
            .arg(formatMoney(ms.income))
            .arg(formatMoney(ms.expense))
            .arg(netSign)
            .arg(formatMoney(ms.net));
        QToolTip::showText(mapToGlobal(event->pos()), tip, this);
    } else {
        QToolTip::hideText();
    }
}

void MonthlyBarChartWidget::leaveEvent(QEvent*) {
    hoveredIndex = -1;
    QToolTip::hideText();
    update();
}

BalanceLineChartWidget::BalanceLineChartWidget(QWidget* parent) : QWidget(parent) {
    setMinimumSize(420, 175);
    setMouseTracking(true);
}

void BalanceLineChartWidget::setData(const std::vector<BalancePoint>& points) {
    items = points;
    hoveredIndex = -1;
    screenPoints.clear();
    update();
}

int BalanceLineChartWidget::hitTest(const QPoint& pos) const {
    if (screenPoints.empty() || !plotRect.adjusted(-16, -16, 16, 16).contains(pos)) {
        return -1;
    }
    int bestIdx = -1;
    double bestDist = 1e9;
    for (std::size_t i = 0; i < screenPoints.size(); ++i) {
        double dx = std::fabs(pos.x() - screenPoints[i].x());
        if (dx < bestDist) {
            bestDist = dx;
            bestIdx = static_cast<int>(i);
        }
    }
    return (bestDist <= 48.0) ? bestIdx : -1;
}

void BalanceLineChartWidget::paintEvent(QPaintEvent*) {
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing, true);

    if (items.empty()) {
        drawEmptyState(painter, rect(), "No balance history in this period");
        return;
    }

    int leftPad = 60;
    int rightPad = 24;
    int topPad = 20;
    int bottomPad = 32;
    plotRect = QRectF(leftPad, topPad, width() - leftPad - rightPad, height() - topPad - bottomPad);

    double minVal = items.front().cumulativeBalance;
    double maxVal = items.front().cumulativeBalance;
    for (const BalancePoint& pt : items) {
        minVal = std::min(minVal, pt.cumulativeBalance);
        maxVal = std::max(maxVal, pt.cumulativeBalance);
    }

    if (std::fabs(maxVal - minVal) < 1e-6) {
        double pad = std::max(50.0, std::fabs(maxVal) * 0.2);
        minVal -= pad;
        maxVal += pad;
    } else {
        double pad = (maxVal - minVal) * 0.14;
        minVal -= pad;
        maxVal += pad;
    }

    int gridLines = 4;
    QFont axisFont = painter.font();
    axisFont.setPixelSize(10);
    axisFont.setBold(false);
    painter.setFont(axisFont);

    for (int i = 0; i <= gridLines; ++i) {
        double ratio = static_cast<double>(i) / gridLines;
        double y = plotRect.bottom() - ratio * plotRect.height();
        double val = minVal + ratio * (maxVal - minVal);

        painter.setPen(QPen(QColor("#334155"), 1.0, i == 0 ? Qt::SolidLine : Qt::DashLine));
        painter.drawLine(QPointF(plotRect.left(), y), QPointF(plotRect.right(), y));

        painter.setPen(QColor("#64748b"));
        painter.drawText(
            QRectF(2, y - 8, leftPad - 10, 16),
            Qt::AlignRight | Qt::AlignVCenter,
            formatCompact(val)
        );
    }

    if (minVal < 0.0 && maxVal > 0.0) {
        double zeroRatio = (0.0 - minVal) / (maxVal - minVal);
        double zeroY = plotRect.bottom() - zeroRatio * plotRect.height();
        painter.setPen(QPen(QColor("#64748b"), 1.2, Qt::DotLine));
        painter.drawLine(QPointF(plotRect.left(), zeroY), QPointF(plotRect.right(), zeroY));
    }

    screenPoints.clear();
    screenPoints.reserve(items.size());
    for (std::size_t i = 0; i < items.size(); ++i) {
        double x = (items.size() == 1)
            ? plotRect.center().x()
            : plotRect.left() + (static_cast<double>(i) / (items.size() - 1)) * plotRect.width();
        double ratio = (items[i].cumulativeBalance - minVal) / (maxVal - minVal);
        double y = plotRect.bottom() - ratio * plotRect.height();
        screenPoints.emplace_back(x, y);
    }

    QPainterPath linePath;
    linePath.moveTo(screenPoints.front());
    for (std::size_t i = 1; i < screenPoints.size(); ++i) {
        linePath.lineTo(screenPoints[i]);
    }

    if (screenPoints.size() >= 2) {
        QPainterPath areaPath = linePath;
        areaPath.lineTo(screenPoints.back().x(), plotRect.bottom());
        areaPath.lineTo(screenPoints.front().x(), plotRect.bottom());
        areaPath.closeSubpath();

        QLinearGradient gradient(0, plotRect.top(), 0, plotRect.bottom());
        gradient.setColorAt(0.0, QColor(99, 102, 241, 95));
        gradient.setColorAt(1.0, QColor(99, 102, 241, 6));
        painter.fillPath(areaPath, gradient);

        painter.setPen(QPen(QColor("#818cf8"), 2.5, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
        painter.setBrush(Qt::NoBrush);
        painter.drawPath(linePath);
    }

    if (hoveredIndex >= 0 && hoveredIndex < static_cast<int>(screenPoints.size())) {
        QPointF hp = screenPoints[static_cast<std::size_t>(hoveredIndex)];
        painter.setPen(QPen(QColor(148, 163, 184, 130), 1.0, Qt::DashLine));
        painter.drawLine(QPointF(hp.x(), plotRect.top()), QPointF(hp.x(), plotRect.bottom()));
    }

    bool showAllDots = (screenPoints.size() <= 30);
    for (std::size_t i = 0; i < screenPoints.size(); ++i) {
        bool hovered = (static_cast<int>(i) == hoveredIndex);
        if (!showAllDots && !hovered && i != 0 && i != screenPoints.size() - 1) {
            continue;
        }
        double radius = hovered ? 6.0 : 3.5;
        painter.setPen(QPen(QColor("#1e293b"), 2.0));
        painter.setBrush(items[i].cumulativeBalance >= 0.0 ? QColor("#818cf8") : QColor("#fb7185"));
        painter.drawEllipse(screenPoints[i], radius, radius);
    }

    int maxLabels = std::max(2, static_cast<int>(plotRect.width() / 95.0));
    std::size_t step = 1;
    if (static_cast<int>(items.size()) > maxLabels) {
        step = static_cast<std::size_t>(std::ceil(static_cast<double>(items.size()) / maxLabels));
    }
    painter.setPen(QColor("#94a3b8"));
    for (std::size_t i = 0; i < items.size(); i += step) {
        QString label = QString::fromStdString(items[i].dateLabel);
        painter.drawText(
            QRectF(screenPoints[i].x() - 40, plotRect.bottom() + 6, 80, 18),
            Qt::AlignCenter,
            label
        );
    }
    if (items.size() > 1 && (items.size() - 1) % step != 0) {
        std::size_t last = items.size() - 1;
        if (screenPoints[last].x() - screenPoints[last - ((items.size() - 1) % step)].x() > 65.0) {
            painter.drawText(
                QRectF(screenPoints[last].x() - 40, plotRect.bottom() + 6, 80, 18),
                Qt::AlignCenter,
                QString::fromStdString(items[last].dateLabel)
            );
        }
    }
}

void BalanceLineChartWidget::mouseMoveEvent(QMouseEvent* event) {
    int idx = hitTest(event->pos());
    if (idx != hoveredIndex) {
        hoveredIndex = idx;
        update();
    }
    if (idx >= 0 && idx < static_cast<int>(items.size())) {
        const BalancePoint& pt = items[static_cast<std::size_t>(idx)];
        QString tip = QString("%1\nBalance: %2")
            .arg(QString::fromStdString(pt.dateLabel))
            .arg(formatMoney(pt.cumulativeBalance));
        QToolTip::showText(mapToGlobal(event->pos()), tip, this);
    } else {
        QToolTip::hideText();
    }
}

void BalanceLineChartWidget::leaveEvent(QEvent*) {
    hoveredIndex = -1;
    QToolTip::hideText();
    update();
}
