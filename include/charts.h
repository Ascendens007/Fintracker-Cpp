#pragma once
#include "track.h"
#include <QColor>
#include <QPointF>
#include <QRectF>
#include <QWidget>
#include <vector>

class DonutChartWidget : public QWidget {
    Q_OBJECT

public:
    explicit DonutChartWidget(QWidget* parent = nullptr);
    void setData(const std::vector<CategoryStat>& categories, double totalExpense);

protected:
    void paintEvent(QPaintEvent* event) override;
    void mouseMoveEvent(QMouseEvent* event) override;
    void leaveEvent(QEvent* event) override;

private:
    struct SliceAngles {
        double startDeg = 0.0;
        double spanDeg = 0.0;
        QColor color;
    };

    std::vector<CategoryStat> items;
    std::vector<SliceAngles> slices;
    double total = 0.0;
    int hoveredIndex = -1;
    QRectF donutRect;

    static QColor colorForCategory(const std::string& category, int fallbackIndex);
    int hitTest(const QPoint& pos) const;
};

class MonthlyBarChartWidget : public QWidget {
    Q_OBJECT

public:
    explicit MonthlyBarChartWidget(QWidget* parent = nullptr);
    void setData(const std::vector<MonthlyStat>& stats);

protected:
    void paintEvent(QPaintEvent* event) override;
    void mouseMoveEvent(QMouseEvent* event) override;
    void leaveEvent(QEvent* event) override;

private:
    std::vector<MonthlyStat> items;
    int hoveredIndex = -1;
    QRectF plotRect;

    int hitTest(const QPoint& pos) const;
};

class BalanceLineChartWidget : public QWidget {
    Q_OBJECT

public:
    explicit BalanceLineChartWidget(QWidget* parent = nullptr);
    void setData(const std::vector<BalancePoint>& points);

protected:
    void paintEvent(QPaintEvent* event) override;
    void mouseMoveEvent(QMouseEvent* event) override;
    void leaveEvent(QEvent* event) override;

private:
    std::vector<BalancePoint> items;
    std::vector<QPointF> screenPoints;
    int hoveredIndex = -1;
    QRectF plotRect;

    int hitTest(const QPoint& pos) const;
};
