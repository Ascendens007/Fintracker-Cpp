#pragma once
#include "models.h"
#include "track.h"
#include <QMainWindow>
#include <vector>

class BalanceLineChartWidget;
class DonutChartWidget;
class MonthlyBarChartWidget;
class QComboBox;
class QDateEdit;
class QDoubleSpinBox;
class QFrame;
class QLabel;
class QLineEdit;
class QProgressBar;
class QPushButton;
class QTableWidget;

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(const User& user, QWidget* parent = nullptr);

signals:
    void logoutRequested();

private slots:
    void handleAddExpense();
    void handleAddIncome();
    void handleEditSelected();
    void handleDeleteSelected();
    void handleSetBudget();
    void handleExportCsv();
    void handleFilterChanged();
    void handlePeriodChanged();
    void handleSelectionChanged();
    void handleLogout();

private:
    User currentUser;
    std::vector<Transaction> allTransactions;
    std::vector<Transaction> periodTransactions;
    double monthlyBudget = 0.0;

    QComboBox* periodComboBox = nullptr;

    QLabel* balanceValueLabel = nullptr;
    QLabel* incomeValueLabel = nullptr;
    QLabel* expenseValueLabel = nullptr;
    QLabel* savingsRateValueLabel = nullptr;
    QLabel* budgetSummaryLabel = nullptr;
    QLabel* budgetStatusLabel = nullptr;
    QProgressBar* budgetProgressBar = nullptr;

    QComboBox* expenseCategoryBox = nullptr;
    QLineEdit* expenseNameEdit = nullptr;
    QDoubleSpinBox* expenseAmountSpin = nullptr;
    QDateEdit* expenseDateEdit = nullptr;

    QLineEdit* incomeNameEdit = nullptr;
    QDoubleSpinBox* incomeAmountSpin = nullptr;
    QDateEdit* incomeDateEdit = nullptr;

    QLineEdit* searchEdit = nullptr;
    QComboBox* filterCategoryBox = nullptr;
    QLabel* entriesCountLabel = nullptr;
    QTableWidget* table = nullptr;
    QPushButton* editButton = nullptr;
    QPushButton* deleteButton = nullptr;

    QLabel* topCategoryValueLabel = nullptr;
    QLabel* topCategorySubLabel = nullptr;
    QLabel* maxExpenseValueLabel = nullptr;
    QLabel* maxExpenseSubLabel = nullptr;
    QLabel* avgExpenseValueLabel = nullptr;
    QLabel* avgExpenseSubLabel = nullptr;
    QLabel* medianExpenseValueLabel = nullptr;
    QLabel* medianExpenseSubLabel = nullptr;
    QLabel* minExpenseValueLabel = nullptr;
    QLabel* maxIncomeValueLabel = nullptr;
    QLabel* avgIncomeValueLabel = nullptr;

    DonutChartWidget* donutChart = nullptr;
    MonthlyBarChartWidget* barChart = nullptr;
    BalanceLineChartWidget* balanceChart = nullptr;

    void setupUi();
    QWidget* createOverviewTab();
    QWidget* createAnalyticsTab();
    QFrame* createStatCard(
        const QString& title,
        QLabel*& valueLabel,
        const QString& accentColor,
        QLabel** subLabelOut = nullptr
    );
    void reloadData();
    void applyPeriodAndRefresh();
    void updateOverviewStats(const Stats& stats);
    void updateAnalytics(const Stats& stats);
    void updateBudgetCard();
    void populateTable();
    bool selectedFileIndex(std::size_t& outIndex) const;
};
