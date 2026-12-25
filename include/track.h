#pragma once
#include "models.h"
#include <cstddef>
#include <string>
#include <vector>

struct DateValue {
    int year = 0;
    int month = 0;
    int day = 0;
    bool valid = false;
};

struct IndexedTransaction {
    std::size_t fileIndex = 0;
    Transaction data;
    DateValue parsedDate;
};

struct CategoryStat {
    std::string category;
    double amount = 0.0;
    int count = 0;
    double percentage = 0.0;
};

struct MonthlyStat {
    int year = 0;
    int month = 0;
    std::string label;
    double income = 0.0;
    double expense = 0.0;
    double net = 0.0;
};

struct BalancePoint {
    std::string dateLabel;
    double cumulativeBalance = 0.0;
};

struct Stats {
    double totalIncome = 0.0;
    double totalExpense = 0.0;
    double balance = 0.0;
    double maxExpense = 0.0;
    double minExpense = 0.0;
    double averageExpense = 0.0;
    double medianExpense = 0.0;
    double maxIncome = 0.0;
    double averageIncome = 0.0;
    double savingsRate = 0.0;
    int expenseCount = 0;
    int incomeCount = 0;
    std::string topCategory;
    double topCategoryAmount = 0.0;
    double topCategoryPercent = 0.0;
    std::string maxExpenseName;
    std::string maxExpenseDate;
    std::vector<CategoryStat> categoryBreakdown;
    std::vector<MonthlyStat> monthlyStats;
    std::vector<BalancePoint> balanceTimeline;
};

DateValue parseDate(const std::string& dateStr);
int compareDates(const DateValue& a, const DateValue& b);

bool addTransaction(
    const std::string& category,
    const std::string& name,
    double amount,
    const std::string& date,
    const User& user,
    std::string& errorMessage
);

bool addIncome(
    const std::string& name,
    double amount,
    const std::string& date,
    const User& user,
    std::string& errorMessage
);

bool updateTransaction(
    std::size_t index,
    const std::string& category,
    const std::string& name,
    double amount,
    const std::string& date,
    const User& user,
    std::string& errorMessage
);

bool deleteTransaction(
    std::size_t index,
    const User& user,
    std::string& errorMessage
);

std::vector<Transaction> loadTransactions(const User& user);
std::vector<Transaction> filterByDateRange(
    const std::vector<Transaction>& transactions,
    const DateValue& fromDate,
    const DateValue& toDate
);

Stats calculateStatistics(const std::vector<Transaction>& transactions);

double calculateMonthExpense(
    const std::vector<Transaction>& transactions,
    int year,
    int month
);

double loadMonthlyBudget(const User& user);
bool saveMonthlyBudget(const User& user, double budget, std::string& errorMessage);

bool exportToCsv(
    const User& user,
    const std::string& outputPath,
    std::string& errorMessage
);
