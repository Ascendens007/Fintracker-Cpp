#include "main_window.h"
#include "charts.h"
#include <QAbstractItemView>
#include <QColor>
#include <QComboBox>
#include <QDate>
#include <QDateEdit>
#include <QDialog>
#include <QDialogButtonBox>
#include <QDoubleSpinBox>
#include <QFileDialog>
#include <QFormLayout>
#include <QFrame>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QInputDialog>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QProgressBar>
#include <QPushButton>
#include <QScrollArea>
#include <QStatusBar>
#include <QTabBar>
#include <QTabWidget>
#include <QTableWidget>
#include <QTableWidgetItem>
#include <QVBoxLayout>
#include <algorithm>
#include <cmath>
#include <string>

namespace {

DateValue toDateValue(const QDate& date) {
    DateValue dv;
    dv.year = date.year();
    dv.month = date.month();
    dv.day = date.day();
    dv.valid = date.isValid();
    return dv;
}

}

MainWindow::MainWindow(const User& user, QWidget* parent)
    : QMainWindow(parent), currentUser(user) {
    setupUi();
    reloadData();
}

QFrame* MainWindow::createStatCard(
    const QString& title,
    QLabel*& valueLabel,
    const QString& accentColor,
    QLabel** subLabelOut
) {
    QFrame* card = new QFrame(this);
    card->setObjectName("statCard");
    card->setStyleSheet(
        "QFrame#statCard { background-color: #1e293b; border: 1px solid #334155; border-radius: 12px; }"
    );

    QVBoxLayout* layout = new QVBoxLayout(card);
    layout->setContentsMargins(14, 10, 14, 10);
    layout->setSpacing(4);

    QFrame* accentBar = new QFrame(card);
    accentBar->setFixedSize(28, 3);
    accentBar->setStyleSheet(
        QString("background-color: %1; border: none; border-radius: 1px;").arg(accentColor)
    );
    layout->addWidget(accentBar);

    QLabel* titleLabel = new QLabel(title, card);
    titleLabel->setObjectName("statTitle");

    valueLabel = new QLabel("0.00", card);
    valueLabel->setObjectName("statValue");

    layout->addWidget(titleLabel);
    layout->addWidget(valueLabel);

    if (subLabelOut != nullptr) {
        QLabel* subLabel = new QLabel("", card);
        subLabel->setObjectName("hintText");
        layout->addWidget(subLabel);
        *subLabelOut = subLabel;
    }

    return card;
}

void MainWindow::setupUi() {
    setWindowTitle(
        QString("Finance Tracker - %1").arg(QString::fromStdString(currentUser.getUsername()))
    );
    setMinimumSize(940, 620);
    resize(1180, 840);

    QWidget* central = new QWidget(this);
    setCentralWidget(central);

    QVBoxLayout* rootLayout = new QVBoxLayout(central);
    rootLayout->setContentsMargins(20, 16, 20, 12);
    rootLayout->setSpacing(14);

    QHBoxLayout* headerLayout = new QHBoxLayout();
    headerLayout->setSpacing(10);

    QLabel* titleLabel = new QLabel("Finance Tracker", central);
    titleLabel->setObjectName("headerTitle");

    QLabel* userBadge = new QLabel(
        QString("User: %1").arg(QString::fromStdString(currentUser.getUsername())),
        central
    );
    userBadge->setObjectName("userBadge");

    QLabel* periodLabel = new QLabel("Period:", central);
    periodLabel->setObjectName("mutedText");

    periodComboBox = new QComboBox(central);
    periodComboBox->addItems({"All Time", "This Month", "Last 30 Days", "Last 3 Months", "This Year"});
    periodComboBox->setMinimumWidth(135);

    QPushButton* exportButton = new QPushButton("Export CSV", central);
    exportButton->setObjectName("secondaryButton");
    exportButton->setCursor(Qt::PointingHandCursor);

    QPushButton* logoutButton = new QPushButton("Log Out", central);
    logoutButton->setObjectName("dangerOutlineButton");
    logoutButton->setCursor(Qt::PointingHandCursor);

    headerLayout->addWidget(titleLabel);
    headerLayout->addWidget(userBadge);
    headerLayout->addStretch();
    headerLayout->addWidget(periodLabel);
    headerLayout->addWidget(periodComboBox);
    headerLayout->addWidget(exportButton);
    headerLayout->addWidget(logoutButton);
    rootLayout->addLayout(headerLayout);

    QTabWidget* mainTabs = new QTabWidget(central);
    mainTabs->setObjectName("mainTabs");
    mainTabs->addTab(createOverviewTab(), "Overview");
    mainTabs->addTab(createAnalyticsTab(), "Analytics && Charts");
    mainTabs->tabBar()->setExpanding(false);
    rootLayout->addWidget(mainTabs, 1);

    statusBar()->showMessage("Ready");

    connect(exportButton, &QPushButton::clicked, this, &MainWindow::handleExportCsv);
    connect(logoutButton, &QPushButton::clicked, this, &MainWindow::handleLogout);
    connect(periodComboBox, &QComboBox::currentTextChanged, this, &MainWindow::handlePeriodChanged);
}

QWidget* MainWindow::createOverviewTab() {
    QWidget* page = new QWidget(this);
    page->setObjectName("mainTabPage");

    QVBoxLayout* pageLayout = new QVBoxLayout(page);
    pageLayout->setContentsMargins(0, 14, 0, 0);
    pageLayout->setSpacing(14);

    QHBoxLayout* statsLayout = new QHBoxLayout();
    statsLayout->setSpacing(12);
    statsLayout->addWidget(createStatCard("BALANCE", balanceValueLabel, "#6366f1"));
    statsLayout->addWidget(createStatCard("TOTAL INCOME", incomeValueLabel, "#10b981"));
    statsLayout->addWidget(createStatCard("TOTAL EXPENSE", expenseValueLabel, "#f43f5e"));
    statsLayout->addWidget(createStatCard("SAVINGS RATE", savingsRateValueLabel, "#38bdf8"));
    pageLayout->addLayout(statsLayout);

    QHBoxLayout* contentLayout = new QHBoxLayout();
    contentLayout->setSpacing(16);

    QVBoxLayout* leftColumn = new QVBoxLayout();
    leftColumn->setSpacing(14);

    QFrame* formCard = new QFrame(page);
    formCard->setObjectName("card");
    formCard->setFixedWidth(320);
    QVBoxLayout* formCardLayout = new QVBoxLayout(formCard);
    formCardLayout->setContentsMargins(16, 16, 16, 16);
    formCardLayout->setSpacing(10);

    QLabel* newEntryLabel = new QLabel("New Entry", formCard);
    newEntryLabel->setObjectName("sectionTitle");
    formCardLayout->addWidget(newEntryLabel);

    QTabWidget* entryTabs = new QTabWidget(formCard);

    QWidget* expenseTab = new QWidget(entryTabs);
    expenseTab->setObjectName("tabPage");
    QVBoxLayout* expenseLayout = new QVBoxLayout(expenseTab);
    expenseLayout->setContentsMargins(6, 12, 6, 6);
    expenseLayout->setSpacing(10);

    QFormLayout* expenseForm = new QFormLayout();
    expenseForm->setSpacing(8);

    expenseCategoryBox = new QComboBox(expenseTab);
    expenseCategoryBox->addItems({"Food", "Transport", "Entertainment", "Other"});

    expenseNameEdit = new QLineEdit(expenseTab);
    expenseNameEdit->setPlaceholderText("e.g. Lunch, Bus ticket");

    expenseAmountSpin = new QDoubleSpinBox(expenseTab);
    expenseAmountSpin->setRange(0.01, 100000000.0);
    expenseAmountSpin->setDecimals(2);
    expenseAmountSpin->setSingleStep(10.0);
    expenseAmountSpin->setValue(10.0);

    expenseDateEdit = new QDateEdit(QDate::currentDate(), expenseTab);
    expenseDateEdit->setDisplayFormat("dd/MM/yyyy");
    expenseDateEdit->setCalendarPopup(true);

    expenseForm->addRow("Category", expenseCategoryBox);
    expenseForm->addRow("Name", expenseNameEdit);
    expenseForm->addRow("Amount", expenseAmountSpin);
    expenseForm->addRow("Date", expenseDateEdit);
    expenseLayout->addLayout(expenseForm);

    QPushButton* addExpenseButton = new QPushButton("Add Expense", expenseTab);
    addExpenseButton->setObjectName("expenseButton");
    addExpenseButton->setCursor(Qt::PointingHandCursor);
    expenseLayout->addWidget(addExpenseButton);

    QWidget* incomeTab = new QWidget(entryTabs);
    incomeTab->setObjectName("tabPage");
    QVBoxLayout* incomeLayout = new QVBoxLayout(incomeTab);
    incomeLayout->setContentsMargins(6, 12, 6, 6);
    incomeLayout->setSpacing(10);

    QFormLayout* incomeForm = new QFormLayout();
    incomeForm->setSpacing(8);

    incomeNameEdit = new QLineEdit(incomeTab);
    incomeNameEdit->setPlaceholderText("e.g. Salary, Freelance");

    incomeAmountSpin = new QDoubleSpinBox(incomeTab);
    incomeAmountSpin->setRange(0.01, 100000000.0);
    incomeAmountSpin->setDecimals(2);
    incomeAmountSpin->setSingleStep(50.0);
    incomeAmountSpin->setValue(100.0);

    incomeDateEdit = new QDateEdit(QDate::currentDate(), incomeTab);
    incomeDateEdit->setDisplayFormat("dd/MM/yyyy");
    incomeDateEdit->setCalendarPopup(true);

    incomeForm->addRow("Name", incomeNameEdit);
    incomeForm->addRow("Amount", incomeAmountSpin);
    incomeForm->addRow("Date", incomeDateEdit);
    incomeLayout->addLayout(incomeForm);

    QPushButton* addIncomeButton = new QPushButton("Add Income", incomeTab);
    addIncomeButton->setObjectName("incomeButton");
    addIncomeButton->setCursor(Qt::PointingHandCursor);
    incomeLayout->addWidget(addIncomeButton);
    incomeLayout->addStretch();

    entryTabs->addTab(expenseTab, "Expense");
    entryTabs->addTab(incomeTab, "Income");
    formCardLayout->addWidget(entryTabs);

    QLabel* spaceNote = new QLabel("Spaces in names are saved as underscores for .txt compatibility.", formCard);
    spaceNote->setObjectName("hintText");
    spaceNote->setWordWrap(true);
    formCardLayout->addWidget(spaceNote);
    leftColumn->addWidget(formCard);

    QFrame* budgetCard = new QFrame(page);
    budgetCard->setObjectName("card");
    budgetCard->setFixedWidth(320);
    QVBoxLayout* budgetLayout = new QVBoxLayout(budgetCard);
    budgetLayout->setContentsMargins(16, 14, 16, 14);
    budgetLayout->setSpacing(8);

    QHBoxLayout* budgetHeader = new QHBoxLayout();
    QLabel* budgetTitle = new QLabel("Monthly Budget", budgetCard);
    budgetTitle->setObjectName("sectionTitle");
    QPushButton* setBudgetButton = new QPushButton("Set", budgetCard);
    setBudgetButton->setObjectName("secondaryButton");
    setBudgetButton->setCursor(Qt::PointingHandCursor);
    setBudgetButton->setFixedWidth(64);
    budgetHeader->addWidget(budgetTitle);
    budgetHeader->addStretch();
    budgetHeader->addWidget(setBudgetButton);
    budgetLayout->addLayout(budgetHeader);

    budgetSummaryLabel = new QLabel("No limit set", budgetCard);
    budgetSummaryLabel->setObjectName("mutedText");
    budgetLayout->addWidget(budgetSummaryLabel);

    budgetProgressBar = new QProgressBar(budgetCard);
    budgetProgressBar->setRange(0, 100);
    budgetProgressBar->setValue(0);
    budgetProgressBar->setTextVisible(false);
    budgetProgressBar->setFixedHeight(10);
    budgetLayout->addWidget(budgetProgressBar);

    budgetStatusLabel = new QLabel("Set a spending limit for the current month.", budgetCard);
    budgetStatusLabel->setObjectName("hintText");
    budgetStatusLabel->setWordWrap(true);
    budgetLayout->addWidget(budgetStatusLabel);

    leftColumn->addWidget(budgetCard);
    leftColumn->addStretch();
    contentLayout->addLayout(leftColumn);

    QFrame* tableCard = new QFrame(page);
    tableCard->setObjectName("card");
    QVBoxLayout* tableCardLayout = new QVBoxLayout(tableCard);
    tableCardLayout->setContentsMargins(16, 16, 16, 14);
    tableCardLayout->setSpacing(10);

    QHBoxLayout* tableHeaderLayout = new QHBoxLayout();
    tableHeaderLayout->setSpacing(8);

    QLabel* historyTitle = new QLabel("Transactions", tableCard);
    historyTitle->setObjectName("sectionTitle");

    entriesCountLabel = new QLabel("0 entries", tableCard);
    entriesCountLabel->setObjectName("mutedText");

    searchEdit = new QLineEdit(tableCard);
    searchEdit->setPlaceholderText("Search name or date...");
    searchEdit->setClearButtonEnabled(true);
    searchEdit->setMinimumWidth(160);
    searchEdit->setMaximumWidth(230);

    filterCategoryBox = new QComboBox(tableCard);
    filterCategoryBox->addItems({"All", "Income", "Food", "Transport", "Entertainment", "Other"});
    filterCategoryBox->setMinimumWidth(125);

    tableHeaderLayout->addWidget(historyTitle);
    tableHeaderLayout->addWidget(entriesCountLabel);
    tableHeaderLayout->addStretch();
    tableHeaderLayout->addWidget(searchEdit);
    tableHeaderLayout->addWidget(filterCategoryBox);
    tableCardLayout->addLayout(tableHeaderLayout);

    table = new QTableWidget(0, 4, tableCard);
    table->setHorizontalHeaderLabels({"Category", "Name", "Amount", "Date"});
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    table->setSelectionBehavior(QAbstractItemView::SelectRows);
    table->setSelectionMode(QAbstractItemView::SingleSelection);
    table->setAlternatingRowColors(true);
    table->verticalHeader()->setVisible(false);
    table->setShowGrid(false);
    table->horizontalHeader()->setSectionResizeMode(0, QHeaderView::ResizeToContents);
    table->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Stretch);
    table->horizontalHeader()->setSectionResizeMode(2, QHeaderView::ResizeToContents);
    table->horizontalHeader()->setSectionResizeMode(3, QHeaderView::ResizeToContents);
    table->horizontalHeader()->setMinimumSectionSize(96);
    table->verticalHeader()->setDefaultSectionSize(34);
    tableCardLayout->addWidget(table, 1);

    QHBoxLayout* actionRow = new QHBoxLayout();
    actionRow->setSpacing(8);

    QLabel* tipLabel = new QLabel("Double-click a row to edit.", tableCard);
    tipLabel->setObjectName("hintText");

    editButton = new QPushButton("Edit Selected", tableCard);
    editButton->setObjectName("secondaryButton");
    editButton->setCursor(Qt::PointingHandCursor);
    editButton->setEnabled(false);

    deleteButton = new QPushButton("Delete Selected", tableCard);
    deleteButton->setObjectName("dangerOutlineButton");
    deleteButton->setCursor(Qt::PointingHandCursor);
    deleteButton->setEnabled(false);

    actionRow->addWidget(tipLabel);
    actionRow->addStretch();
    actionRow->addWidget(editButton);
    actionRow->addWidget(deleteButton);
    tableCardLayout->addLayout(actionRow);

    contentLayout->addWidget(tableCard, 1);
    pageLayout->addLayout(contentLayout, 1);

    connect(addExpenseButton, &QPushButton::clicked, this, &MainWindow::handleAddExpense);
    connect(expenseNameEdit, &QLineEdit::returnPressed, this, &MainWindow::handleAddExpense);
    connect(addIncomeButton, &QPushButton::clicked, this, &MainWindow::handleAddIncome);
    connect(incomeNameEdit, &QLineEdit::returnPressed, this, &MainWindow::handleAddIncome);
    connect(setBudgetButton, &QPushButton::clicked, this, &MainWindow::handleSetBudget);
    connect(searchEdit, &QLineEdit::textChanged, this, &MainWindow::handleFilterChanged);
    connect(filterCategoryBox, &QComboBox::currentTextChanged, this, &MainWindow::handleFilterChanged);
    connect(table, &QTableWidget::itemSelectionChanged, this, &MainWindow::handleSelectionChanged);
    connect(table, &QTableWidget::cellDoubleClicked, this, [this](int, int) { handleEditSelected(); });
    connect(editButton, &QPushButton::clicked, this, &MainWindow::handleEditSelected);
    connect(deleteButton, &QPushButton::clicked, this, &MainWindow::handleDeleteSelected);

    return page;
}

QWidget* MainWindow::createAnalyticsTab() {
    QScrollArea* scrollArea = new QScrollArea(this);
    scrollArea->setWidgetResizable(true);
    scrollArea->setFrameShape(QFrame::NoFrame);
    scrollArea->setObjectName("analyticsScroll");

    QWidget* page = new QWidget(scrollArea);
    page->setObjectName("mainTabPage");

    QVBoxLayout* layout = new QVBoxLayout(page);
    layout->setContentsMargins(0, 10, 6, 4);
    layout->setSpacing(10);

    QGridLayout* kpiGrid = new QGridLayout();
    kpiGrid->setSpacing(10);
    kpiGrid->addWidget(createStatCard("TOP CATEGORY", topCategoryValueLabel, "#a855f7", &topCategorySubLabel), 0, 0);
    kpiGrid->addWidget(createStatCard("MAX EXPENSE", maxExpenseValueLabel, "#f43f5e", &maxExpenseSubLabel), 0, 1);
    kpiGrid->addWidget(createStatCard("AVG EXPENSE", avgExpenseValueLabel, "#f59e0b", &avgExpenseSubLabel), 0, 2);
    kpiGrid->addWidget(createStatCard("MEDIAN EXPENSE", medianExpenseValueLabel, "#38bdf8", &medianExpenseSubLabel), 0, 3);
    kpiGrid->addWidget(createStatCard("MIN EXPENSE", minExpenseValueLabel, "#14b8a6"), 1, 0);
    kpiGrid->addWidget(createStatCard("MAX INCOME", maxIncomeValueLabel, "#10b981"), 1, 1);
    kpiGrid->addWidget(createStatCard("AVG INCOME", avgIncomeValueLabel, "#34d399"), 1, 2);

    QFrame* hintCard = new QFrame(page);
    hintCard->setObjectName("statCard");
    hintCard->setStyleSheet(
        "QFrame#statCard { background-color: #1e293b; border: 1px solid #334155; border-radius: 12px; }"
    );
    QVBoxLayout* hintLayout = new QVBoxLayout(hintCard);
    hintLayout->setContentsMargins(14, 10, 14, 10);
    hintLayout->setSpacing(4);
    QFrame* hintBar = new QFrame(hintCard);
    hintBar->setFixedSize(28, 3);
    hintBar->setStyleSheet("background-color: #6366f1; border: none; border-radius: 1px;");
    hintLayout->addWidget(hintBar);
    QLabel* hintTitle = new QLabel("INTERACTIVE CHARTS", hintCard);
    hintTitle->setObjectName("statTitle");
    QLabel* hintBody = new QLabel("Hover any slice, bar, or point for details. Change Period at top right.", hintCard);
    hintBody->setObjectName("mutedText");
    hintBody->setWordWrap(true);
    hintLayout->addWidget(hintTitle);
    hintLayout->addWidget(hintBody);
    kpiGrid->addWidget(hintCard, 1, 3);

    layout->addLayout(kpiGrid);

    QHBoxLayout* chartsRow = new QHBoxLayout();
    chartsRow->setSpacing(10);

    QFrame* donutCard = new QFrame(page);
    donutCard->setObjectName("card");
    QVBoxLayout* donutLayout = new QVBoxLayout(donutCard);
    donutLayout->setContentsMargins(14, 10, 14, 10);
    donutLayout->setSpacing(6);
    QLabel* donutTitle = new QLabel("Expenses by Category", donutCard);
    donutTitle->setObjectName("sectionTitle");
    donutChart = new DonutChartWidget(donutCard);
    donutLayout->addWidget(donutTitle);
    donutLayout->addWidget(donutChart, 1);

    QFrame* barCard = new QFrame(page);
    barCard->setObjectName("card");
    QVBoxLayout* barLayout = new QVBoxLayout(barCard);
    barLayout->setContentsMargins(14, 10, 14, 10);
    barLayout->setSpacing(6);
    QLabel* barTitle = new QLabel("Income vs. Expenses by Month", barCard);
    barTitle->setObjectName("sectionTitle");
    barChart = new MonthlyBarChartWidget(barCard);
    barLayout->addWidget(barTitle);
    barLayout->addWidget(barChart, 1);

    chartsRow->addWidget(donutCard, 10);
    chartsRow->addWidget(barCard, 11);
    layout->addLayout(chartsRow);

    QFrame* lineCard = new QFrame(page);
    lineCard->setObjectName("card");
    QVBoxLayout* lineLayout = new QVBoxLayout(lineCard);
    lineLayout->setContentsMargins(14, 10, 14, 10);
    lineLayout->setSpacing(6);
    QLabel* lineTitle = new QLabel("Cumulative Balance Trend", lineCard);
    lineTitle->setObjectName("sectionTitle");
    balanceChart = new BalanceLineChartWidget(lineCard);
    lineLayout->addWidget(lineTitle);
    lineLayout->addWidget(balanceChart, 1);

    layout->addWidget(lineCard, 1);

    scrollArea->setWidget(page);
    return scrollArea;
}

void MainWindow::reloadData() {
    allTransactions = loadTransactions(currentUser);
    monthlyBudget = loadMonthlyBudget(currentUser);
    applyPeriodAndRefresh();
}

void MainWindow::applyPeriodAndRefresh() {
    QString period = periodComboBox->currentText();
    QDate today = QDate::currentDate();
    DateValue fromDate;
    DateValue toDate;

    if (period == "This Month") {
        fromDate = toDateValue(QDate(today.year(), today.month(), 1));
        toDate = toDateValue(QDate(today.year(), today.month(), today.daysInMonth()));
    } else if (period == "Last 30 Days") {
        fromDate = toDateValue(today.addDays(-29));
        toDate = toDateValue(today);
    } else if (period == "Last 3 Months") {
        fromDate = toDateValue(today.addMonths(-3).addDays(1));
        toDate = toDateValue(today);
    } else if (period == "This Year") {
        fromDate = toDateValue(QDate(today.year(), 1, 1));
        toDate = toDateValue(QDate(today.year(), 12, 31));
    }

    if (period == "All Time") {
        periodTransactions = allTransactions;
    } else {
        periodTransactions = filterByDateRange(allTransactions, fromDate, toDate);
    }

    Stats stats = calculateStatistics(periodTransactions);
    updateOverviewStats(stats);
    updateAnalytics(stats);
    updateBudgetCard();
    populateTable();
}

void MainWindow::updateOverviewStats(const Stats& stats) {
    QString balancePrefix = stats.balance >= 0.0 ? "" : "-";
    balanceValueLabel->setText(balancePrefix + QString::number(std::fabs(stats.balance), 'f', 2));
    balanceValueLabel->setStyleSheet(
        stats.balance >= 0.0 ? "color: #e2e8f0;" : "color: #fb7185;"
    );

    incomeValueLabel->setText(QString::number(stats.totalIncome, 'f', 2));
    incomeValueLabel->setStyleSheet("color: #34d399;");

    expenseValueLabel->setText(QString::number(stats.totalExpense, 'f', 2));
    expenseValueLabel->setStyleSheet("color: #fb7185;");

    if (stats.totalIncome > 0.0) {
        savingsRateValueLabel->setText(QString::number(stats.savingsRate, 'f', 1) + "%");
        savingsRateValueLabel->setStyleSheet(
            stats.savingsRate >= 0.0 ? "color: #38bdf8;" : "color: #fb7185;"
        );
    } else {
        savingsRateValueLabel->setText("—");
        savingsRateValueLabel->setStyleSheet("color: #94a3b8;");
    }
}

void MainWindow::updateAnalytics(const Stats& stats) {
    if (!stats.topCategory.empty()) {
        topCategoryValueLabel->setText(QString::fromStdString(stats.topCategory));
        topCategorySubLabel->setText(
            QString("%1 (%2%)")
                .arg(QString::number(stats.topCategoryAmount, 'f', 2))
                .arg(QString::number(stats.topCategoryPercent, 'f', 1))
        );
    } else {
        topCategoryValueLabel->setText("—");
        topCategorySubLabel->setText("No expenses");
    }

    maxExpenseValueLabel->setText(QString::number(stats.maxExpense, 'f', 2));
    if (stats.expenseCount > 0) {
        maxExpenseSubLabel->setText(
            QString("%1 (%2)")
                .arg(QString::fromStdString(stats.maxExpenseName))
                .arg(QString::fromStdString(stats.maxExpenseDate))
        );
    } else {
        maxExpenseSubLabel->setText("No expenses");
    }

    avgExpenseValueLabel->setText(QString::number(stats.averageExpense, 'f', 2));
    avgExpenseSubLabel->setText(
        stats.expenseCount == 1 ? "1 expense" : QString("%1 expenses").arg(stats.expenseCount)
    );

    medianExpenseValueLabel->setText(QString::number(stats.medianExpense, 'f', 2));
    medianExpenseSubLabel->setText("Typical expense size");

    minExpenseValueLabel->setText(QString::number(stats.minExpense, 'f', 2));
    maxIncomeValueLabel->setText(QString::number(stats.maxIncome, 'f', 2));
    avgIncomeValueLabel->setText(QString::number(stats.averageIncome, 'f', 2));

    donutChart->setData(stats.categoryBreakdown, stats.totalExpense);
    barChart->setData(stats.monthlyStats);
    balanceChart->setData(stats.balanceTimeline);
}

void MainWindow::updateBudgetCard() {
    QDate today = QDate::currentDate();
    double spentThisMonth = calculateMonthExpense(allTransactions, today.year(), today.month());

    if (monthlyBudget <= 0.0) {
        budgetSummaryLabel->setText(
            QString("Spent in %1: %2 (no limit)").arg(today.toString("MMMM"), QString::number(spentThisMonth, 'f', 2))
        );
        budgetProgressBar->setValue(0);
        budgetProgressBar->setStyleSheet(
            "QProgressBar { background-color: #0f172a; border-radius: 5px; } QProgressBar::chunk { background-color: #475569; border-radius: 5px; }"
        );
        budgetStatusLabel->setText("Click Set to configure a monthly spending limit.");
        budgetStatusLabel->setStyleSheet("color: #64748b;");
        return;
    }

    double pct = (spentThisMonth / monthlyBudget) * 100.0;
    int barVal = std::min(100, static_cast<int>(std::round(pct)));
    budgetProgressBar->setValue(barVal);
    budgetSummaryLabel->setText(
        QString("%1 / %2 (%3%)")
            .arg(QString::number(spentThisMonth, 'f', 2))
            .arg(QString::number(monthlyBudget, 'f', 2))
            .arg(QString::number(pct, 'f', 0))
    );

    if (pct >= 100.0) {
        budgetProgressBar->setStyleSheet(
            "QProgressBar { background-color: #0f172a; border-radius: 5px; } QProgressBar::chunk { background-color: #f43f5e; border-radius: 5px; }"
        );
        budgetStatusLabel->setText(
            QString("Over budget by %1 in %2.").arg(QString::number(spentThisMonth - monthlyBudget, 'f', 2), today.toString("MMMM"))
        );
        budgetStatusLabel->setStyleSheet("color: #fb7185;");
    } else if (pct >= 75.0) {
        budgetProgressBar->setStyleSheet(
            "QProgressBar { background-color: #0f172a; border-radius: 5px; } QProgressBar::chunk { background-color: #f59e0b; border-radius: 5px; }"
        );
        budgetStatusLabel->setText(
            QString("%1 left for %2.").arg(QString::number(monthlyBudget - spentThisMonth, 'f', 2), today.toString("MMMM"))
        );
        budgetStatusLabel->setStyleSheet("color: #fbbf24;");
    } else {
        budgetProgressBar->setStyleSheet(
            "QProgressBar { background-color: #0f172a; border-radius: 5px; } QProgressBar::chunk { background-color: #10b981; border-radius: 5px; }"
        );
        budgetStatusLabel->setText(
            QString("%1 remaining for %2.").arg(QString::number(monthlyBudget - spentThisMonth, 'f', 2), today.toString("MMMM"))
        );
        budgetStatusLabel->setStyleSheet("color: #34d399;");
    }
}

void MainWindow::populateTable() {
    QString period = periodComboBox->currentText();
    QDate today = QDate::currentDate();
    DateValue fromDate;
    DateValue toDate;

    if (period == "This Month") {
        fromDate = toDateValue(QDate(today.year(), today.month(), 1));
        toDate = toDateValue(QDate(today.year(), today.month(), today.daysInMonth()));
    } else if (period == "Last 30 Days") {
        fromDate = toDateValue(today.addDays(-29));
        toDate = toDateValue(today);
    } else if (period == "Last 3 Months") {
        fromDate = toDateValue(today.addMonths(-3).addDays(1));
        toDate = toDateValue(today);
    } else if (period == "This Year") {
        fromDate = toDateValue(QDate(today.year(), 1, 1));
        toDate = toDateValue(QDate(today.year(), 12, 31));
    }

    QString filter = filterCategoryBox->currentText();
    QString search = searchEdit->text().trimmed();

    std::vector<IndexedTransaction> rows;
    for (std::size_t i = 0; i < allTransactions.size(); ++i) {
        const Transaction& item = allTransactions[i];
        DateValue parsed = parseDate(item.date);

        if (period != "All Time") {
            if (!parsed.valid || compareDates(parsed, fromDate) < 0 || compareDates(parsed, toDate) > 0) {
                continue;
            }
        }

        QString catText = QString::fromStdString(item.category);
        if (filter != "All" && catText != filter) {
            continue;
        }

        if (!search.isEmpty()) {
            QString nameText = QString::fromStdString(item.name);
            QString dateText = QString::fromStdString(item.date);
            if (!nameText.contains(search, Qt::CaseInsensitive) &&
                !catText.contains(search, Qt::CaseInsensitive) &&
                !dateText.contains(search, Qt::CaseInsensitive)) {
                continue;
            }
        }

        rows.push_back({i, item, parsed});
    }

    std::sort(
        rows.begin(),
        rows.end(),
        [](const IndexedTransaction& a, const IndexedTransaction& b) {
            int cmp = compareDates(a.parsedDate, b.parsedDate);
            if (cmp != 0) {
                return cmp > 0;
            }
            return a.fileIndex > b.fileIndex;
        }
    );

    table->setRowCount(0);
    for (const IndexedTransaction& entry : rows) {
        const Transaction& item = entry.data;
        int row = table->rowCount();
        table->insertRow(row);

        bool isIncome = (item.category == "Income");
        QTableWidgetItem* categoryItem = new QTableWidgetItem(QString::fromStdString(item.category));
        categoryItem->setData(Qt::UserRole, static_cast<qulonglong>(entry.fileIndex));
        QTableWidgetItem* nameItem = new QTableWidgetItem(QString::fromStdString(item.name));
        QString amountText = (isIncome ? "+" : "-") + QString::number(item.amount, 'f', 2);
        QTableWidgetItem* amountItem = new QTableWidgetItem(amountText);
        QTableWidgetItem* dateItem = new QTableWidgetItem(QString::fromStdString(item.date));

        amountItem->setTextAlignment(Qt::AlignRight | Qt::AlignVCenter);
        dateItem->setTextAlignment(Qt::AlignCenter);

        if (isIncome) {
            categoryItem->setForeground(QColor("#34d399"));
            amountItem->setForeground(QColor("#34d399"));
        } else {
            categoryItem->setForeground(QColor("#cbd5e1"));
            amountItem->setForeground(QColor("#fb7185"));
        }

        table->setItem(row, 0, categoryItem);
        table->setItem(row, 1, nameItem);
        table->setItem(row, 2, amountItem);
        table->setItem(row, 3, dateItem);
    }

    int count = static_cast<int>(rows.size());
    entriesCountLabel->setText(count == 1 ? "1 entry" : QString("%1 entries").arg(count));
    handleSelectionChanged();
}

bool MainWindow::selectedFileIndex(std::size_t& outIndex) const {
    int row = table->currentRow();
    if (row < 0) {
        return false;
    }
    QTableWidgetItem* item = table->item(row, 0);
    if (!item) {
        return false;
    }
    outIndex = static_cast<std::size_t>(item->data(Qt::UserRole).toULongLong());
    return outIndex < allTransactions.size();
}

void MainWindow::handleSelectionChanged() {
    std::size_t idx = 0;
    bool hasSelection = selectedFileIndex(idx);
    editButton->setEnabled(hasSelection);
    deleteButton->setEnabled(hasSelection);
}

void MainWindow::handleAddExpense() {
    std::string errorMessage;
    bool ok = addTransaction(
        expenseCategoryBox->currentText().toStdString(),
        expenseNameEdit->text().toStdString(),
        expenseAmountSpin->value(),
        expenseDateEdit->date().toString("dd/MM/yyyy").toStdString(),
        currentUser,
        errorMessage
    );

    if (!ok) {
        QMessageBox::warning(this, "Cannot Add Expense", QString::fromStdString(errorMessage));
        return;
    }

    expenseNameEdit->clear();
    expenseNameEdit->setFocus();
    reloadData();
    statusBar()->showMessage("Expense saved.", 3000);
}

void MainWindow::handleAddIncome() {
    std::string errorMessage;
    bool ok = addIncome(
        incomeNameEdit->text().toStdString(),
        incomeAmountSpin->value(),
        incomeDateEdit->date().toString("dd/MM/yyyy").toStdString(),
        currentUser,
        errorMessage
    );

    if (!ok) {
        QMessageBox::warning(this, "Cannot Add Income", QString::fromStdString(errorMessage));
        return;
    }

    incomeNameEdit->clear();
    incomeNameEdit->setFocus();
    reloadData();
    statusBar()->showMessage("Income saved.", 3000);
}

void MainWindow::handleEditSelected() {
    std::size_t index = 0;
    if (!selectedFileIndex(index)) {
        return;
    }

    const Transaction& original = allTransactions[index];

    QDialog dialog(this);
    dialog.setWindowTitle("Edit Transaction");
    dialog.setMinimumWidth(340);

    QVBoxLayout* dlgLayout = new QVBoxLayout(&dialog);
    dlgLayout->setContentsMargins(18, 18, 18, 16);
    dlgLayout->setSpacing(12);

    QFormLayout* form = new QFormLayout();
    form->setSpacing(10);

    QComboBox* categoryBox = new QComboBox(&dialog);
    categoryBox->addItems({"Income", "Food", "Transport", "Entertainment", "Other"});
    QString origCat = QString::fromStdString(original.category);
    int catIdx = categoryBox->findText(origCat);
    if (catIdx >= 0) {
        categoryBox->setCurrentIndex(catIdx);
    } else {
        categoryBox->addItem(origCat);
        categoryBox->setCurrentIndex(categoryBox->count() - 1);
    }

    QLineEdit* nameEdit = new QLineEdit(QString::fromStdString(original.name), &dialog);

    QDoubleSpinBox* amountSpin = new QDoubleSpinBox(&dialog);
    amountSpin->setRange(0.01, 100000000.0);
    amountSpin->setDecimals(2);
    amountSpin->setValue(original.amount);

    QDate parsed = QDate::fromString(QString::fromStdString(original.date), "dd/MM/yyyy");
    if (!parsed.isValid()) {
        parsed = QDate::currentDate();
    }
    QDateEdit* dateEdit = new QDateEdit(parsed, &dialog);
    dateEdit->setDisplayFormat("dd/MM/yyyy");
    dateEdit->setCalendarPopup(true);

    form->addRow("Category", categoryBox);
    form->addRow("Name", nameEdit);
    form->addRow("Amount", amountSpin);
    form->addRow("Date", dateEdit);
    dlgLayout->addLayout(form);

    QDialogButtonBox* buttons = new QDialogButtonBox(
        QDialogButtonBox::Save | QDialogButtonBox::Cancel,
        &dialog
    );
    dlgLayout->addWidget(buttons);

    connect(buttons, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
    connect(buttons, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);

    if (dialog.exec() != QDialog::Accepted) {
        return;
    }

    std::string errorMessage;
    bool ok = updateTransaction(
        index,
        categoryBox->currentText().toStdString(),
        nameEdit->text().toStdString(),
        amountSpin->value(),
        dateEdit->date().toString("dd/MM/yyyy").toStdString(),
        currentUser,
        errorMessage
    );

    if (!ok) {
        QMessageBox::warning(this, "Edit Failed", QString::fromStdString(errorMessage));
        return;
    }

    reloadData();
    statusBar()->showMessage("Transaction updated.", 3000);
}

void MainWindow::handleDeleteSelected() {
    std::size_t index = 0;
    if (!selectedFileIndex(index)) {
        return;
    }

    const Transaction& item = allTransactions[index];
    QString msg = QString("Delete \"%1\" (%2, %3)?")
        .arg(QString::fromStdString(item.name))
        .arg(QString::fromStdString(item.category))
        .arg(QString::number(item.amount, 'f', 2));

    QMessageBox::StandardButton reply = QMessageBox::question(
        this,
        "Confirm Delete",
        msg,
        QMessageBox::Yes | QMessageBox::No,
        QMessageBox::No
    );

    if (reply != QMessageBox::Yes) {
        return;
    }

    std::string errorMessage;
    bool ok = deleteTransaction(index, currentUser, errorMessage);
    if (!ok) {
        QMessageBox::warning(this, "Delete Failed", QString::fromStdString(errorMessage));
        return;
    }

    reloadData();
    statusBar()->showMessage("Transaction deleted.", 3000);
}

void MainWindow::handleSetBudget() {
    bool ok = false;
    double value = QInputDialog::getDouble(
        this,
        "Monthly Spending Budget",
        "Enter monthly budget limit (0 to remove limit):",
        monthlyBudget,
        0.0,
        100000000.0,
        2,
        &ok
    );

    if (!ok) {
        return;
    }

    std::string errorMessage;
    if (!saveMonthlyBudget(currentUser, value, errorMessage)) {
        QMessageBox::warning(this, "Budget Error", QString::fromStdString(errorMessage));
        return;
    }

    monthlyBudget = value;
    updateBudgetCard();
    statusBar()->showMessage(value > 0.0 ? "Monthly budget updated." : "Monthly budget removed.", 3000);
}

void MainWindow::handleExportCsv() {
    QString defaultName = QString::fromStdString(currentUser.getUsername() + "_transactions.csv");
    QString savePath = QFileDialog::getSaveFileName(
        this,
        "Export Transactions to Excel (CSV)",
        defaultName,
        "CSV Files (*.csv);;All Files (*)"
    );

    if (savePath.isEmpty()) {
        return;
    }

    std::string errorMessage;
    bool ok = exportToCsv(currentUser, savePath.toStdString(), errorMessage);
    if (!ok) {
        QMessageBox::warning(this, "Export Failed", QString::fromStdString(errorMessage));
        return;
    }

    statusBar()->showMessage(QString("Exported to %1").arg(savePath), 5000);
    QMessageBox::information(
        this,
        "Export Successful",
        QString("Transactions exported to:\n%1").arg(savePath)
    );
}

void MainWindow::handleFilterChanged() {
    populateTable();
}

void MainWindow::handlePeriodChanged() {
    applyPeriodAndRefresh();
}

void MainWindow::handleLogout() {
    emit logoutRequested();
}
