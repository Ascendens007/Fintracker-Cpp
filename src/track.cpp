#include "track.h"
#include <algorithm>
#include <array>
#include <cctype>
#include <fstream>
#include <iomanip>
#include <locale>
#include <map>
#include <sstream>
#include <string>
#include <tuple>
#include <utility>
#include <vector>

namespace {

std::string sanitizeToken(const std::string& input) {
    std::size_t start = 0;
    while (start < input.size() && std::isspace(static_cast<unsigned char>(input[start]))) {
        ++start;
    }
    std::size_t end = input.size();
    while (end > start && std::isspace(static_cast<unsigned char>(input[end - 1]))) {
        --end;
    }

    std::string result;
    bool prevSpace = false;
    for (std::size_t i = start; i < end; ++i) {
        unsigned char ch = static_cast<unsigned char>(input[i]);
        if (std::isspace(ch)) {
            if (!prevSpace) {
                result.push_back('_');
                prevSpace = true;
            }
        } else {
            result.push_back(static_cast<char>(ch));
            prevSpace = false;
        }
    }
    return result;
}

std::string formatAmount(double amount) {
    std::ostringstream stream;
    stream.imbue(std::locale::classic());
    stream << std::fixed << std::setprecision(2) << amount;
    return stream.str();
}

std::string monthShortName(int month) {
    static const std::array<const char*, 12> kMonths = {
        "Jan", "Feb", "Mar", "Apr", "May", "Jun",
        "Jul", "Aug", "Sep", "Oct", "Nov", "Dec"
    };
    if (month >= 1 && month <= 12) {
        return kMonths[static_cast<std::size_t>(month - 1)];
    }
    return "???";
}

bool isLeapYear(int year) {
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}

int daysInMonth(int year, int month) {
    static const std::array<int, 12> kDays = {
        31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31
    };
    if (month == 2 && isLeapYear(year)) {
        return 29;
    }
    if (month >= 1 && month <= 12) {
        return kDays[static_cast<std::size_t>(month - 1)];
    }
    return 0;
}

std::string escapeCsvField(const std::string& value) {
    if (value.find(';') == std::string::npos && value.find('"') == std::string::npos &&
        value.find('\n') == std::string::npos && value.find('\r') == std::string::npos) {
        return value;
    }
    std::string escaped = "\"";
    for (char ch : value) {
        if (ch == '"') {
            escaped += "\"\"";
        } else {
            escaped.push_back(ch);
        }
    }
    escaped.push_back('"');
    return escaped;
}

bool validateEntry(
    const std::string& category,
    const std::string& name,
    double amount,
    const std::string& date,
    std::string& cleanCategory,
    std::string& cleanName,
    std::string& cleanDate,
    std::string& errorMessage
) {
    cleanCategory = sanitizeToken(category);
    cleanName = sanitizeToken(name);
    cleanDate = sanitizeToken(date);

    if (cleanCategory.empty()) {
        errorMessage = "Please select a category.";
        return false;
    }
    if (cleanName.empty()) {
        errorMessage = "Please enter a transaction name.";
        return false;
    }
    if (amount <= 0.0) {
        errorMessage = "Amount must be greater than zero.";
        return false;
    }
    if (cleanDate.empty() || !parseDate(cleanDate).valid) {
        errorMessage = "Please enter a valid date (dd/mm/yyyy).";
        return false;
    }
    return true;
}

bool writeAllTransactions(
    const User& user,
    const std::vector<Transaction>& transactions,
    std::string& errorMessage
) {
    std::ofstream file(user.getTrname(), std::ios::out | std::ios::trunc);
    if (!file.is_open()) {
        errorMessage = "Failed to open transactions file for writing.";
        return false;
    }

    for (const Transaction& item : transactions) {
        file << item.category << ' ' << item.name << ' '
             << formatAmount(item.amount) << ' ' << item.date << '\n';
    }

    if (!file.good()) {
        errorMessage = "Failed to write updated transactions to disk.";
        return false;
    }

    errorMessage.clear();
    return true;
}

bool appendEntry(
    const std::string& category,
    const std::string& name,
    double amount,
    const std::string& date,
    const User& user,
    std::string& errorMessage
) {
    std::string cleanCategory;
    std::string cleanName;
    std::string cleanDate;
    if (!validateEntry(category, name, amount, date, cleanCategory, cleanName, cleanDate, errorMessage)) {
        return false;
    }

    std::ofstream file(user.getTrname(), std::ios::app);
    if (!file.is_open()) {
        errorMessage = "Failed to open transactions file for writing.";
        return false;
    }

    file << cleanCategory << ' ' << cleanName << ' ' << formatAmount(amount) << ' ' << cleanDate << '\n';
    if (!file.good()) {
        errorMessage = "Failed to write transaction to disk.";
        return false;
    }

    errorMessage.clear();
    return true;
}

std::string budgetFilePath(const User& user) {
    return user.getUsername() + "_budget.txt";
}

}

DateValue parseDate(const std::string& dateStr) {
    DateValue result;
    char sep1 = '\0';
    char sep2 = '\0';
    int day = 0;
    int month = 0;
    int year = 0;

    std::istringstream stream(dateStr);
    stream.imbue(std::locale::classic());
    if (!(stream >> day >> sep1 >> month >> sep2 >> year)) {
        return result;
    }
    if ((sep1 != '/' && sep1 != '.' && sep1 != '-') || sep2 != sep1) {
        return result;
    }
    std::string trailing;
    if (stream >> trailing) {
        return result;
    }
    if (year < 1900 || year > 2200 || month < 1 || month > 12) {
        return result;
    }
    if (day < 1 || day > daysInMonth(year, month)) {
        return result;
    }

    result.day = day;
    result.month = month;
    result.year = year;
    result.valid = true;
    return result;
}

int compareDates(const DateValue& a, const DateValue& b) {
    if (a.valid != b.valid) {
        return a.valid ? 1 : -1;
    }
    if (a.year != b.year) {
        return (a.year < b.year) ? -1 : 1;
    }
    if (a.month != b.month) {
        return (a.month < b.month) ? -1 : 1;
    }
    if (a.day != b.day) {
        return (a.day < b.day) ? -1 : 1;
    }
    return 0;
}

bool addTransaction(
    const std::string& category,
    const std::string& name,
    double amount,
    const std::string& date,
    const User& user,
    std::string& errorMessage
) {
    return appendEntry(category, name, amount, date, user, errorMessage);
}

bool addIncome(
    const std::string& name,
    double amount,
    const std::string& date,
    const User& user,
    std::string& errorMessage
) {
    return appendEntry("Income", name, amount, date, user, errorMessage);
}

bool updateTransaction(
    std::size_t index,
    const std::string& category,
    const std::string& name,
    double amount,
    const std::string& date,
    const User& user,
    std::string& errorMessage
) {
    std::string cleanCategory;
    std::string cleanName;
    std::string cleanDate;
    if (!validateEntry(category, name, amount, date, cleanCategory, cleanName, cleanDate, errorMessage)) {
        return false;
    }

    std::vector<Transaction> transactions = loadTransactions(user);
    if (index >= transactions.size()) {
        errorMessage = "Selected transaction no longer exists.";
        return false;
    }

    transactions[index].category = cleanCategory;
    transactions[index].name = cleanName;
    transactions[index].amount = amount;
    transactions[index].date = cleanDate;

    return writeAllTransactions(user, transactions, errorMessage);
}

bool deleteTransaction(
    std::size_t index,
    const User& user,
    std::string& errorMessage
) {
    std::vector<Transaction> transactions = loadTransactions(user);
    if (index >= transactions.size()) {
        errorMessage = "Selected transaction no longer exists.";
        return false;
    }

    transactions.erase(transactions.begin() + static_cast<std::ptrdiff_t>(index));
    return writeAllTransactions(user, transactions, errorMessage);
}

std::vector<Transaction> loadTransactions(const User& user) {
    std::vector<Transaction> transactions;
    std::ifstream file(user.getTrname());
    if (!file.is_open()) {
        return transactions;
    }

    std::string line;
    while (std::getline(file, line)) {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        if (line.empty()) {
            continue;
        }

        std::istringstream stream(line);
        stream.imbue(std::locale::classic());
        Transaction item;
        if (stream >> item.category >> item.name >> item.amount >> item.date) {
            transactions.push_back(item);
        }
    }

    return transactions;
}

std::vector<Transaction> filterByDateRange(
    const std::vector<Transaction>& transactions,
    const DateValue& fromDate,
    const DateValue& toDate
) {
    std::vector<Transaction> filtered;
    for (const Transaction& item : transactions) {
        DateValue parsed = parseDate(item.date);
        if (!parsed.valid) {
            continue;
        }
        if (fromDate.valid && compareDates(parsed, fromDate) < 0) {
            continue;
        }
        if (toDate.valid && compareDates(parsed, toDate) > 0) {
            continue;
        }
        filtered.push_back(item);
    }
    return filtered;
}

Stats calculateStatistics(const std::vector<Transaction>& transactions) {
    Stats stats;
    std::vector<double> expenseValues;
    std::map<std::string, std::pair<double, int>> categoryMap;
    std::map<std::pair<int, int>, std::pair<double, double>> monthMap;
    std::vector<std::tuple<DateValue, std::size_t, double, std::string>> timelineEntries;

    for (std::size_t i = 0; i < transactions.size(); ++i) {
        const Transaction& item = transactions[i];
        DateValue parsed = parseDate(item.date);
        double signedAmount = (item.category == "Income") ? item.amount : -item.amount;

        if (item.category == "Income") {
            stats.totalIncome += item.amount;
            ++stats.incomeCount;
            if (item.amount > stats.maxIncome) {
                stats.maxIncome = item.amount;
            }
            if (parsed.valid) {
                monthMap[{parsed.year, parsed.month}].first += item.amount;
            }
        } else {
            stats.totalExpense += item.amount;
            expenseValues.push_back(item.amount);
            if (stats.expenseCount == 0 || item.amount > stats.maxExpense) {
                stats.maxExpense = item.amount;
                stats.maxExpenseName = item.name;
                stats.maxExpenseDate = item.date;
            }
            if (stats.expenseCount == 0 || item.amount < stats.minExpense) {
                stats.minExpense = item.amount;
            }
            ++stats.expenseCount;

            categoryMap[item.category].first += item.amount;
            categoryMap[item.category].second += 1;

            if (parsed.valid) {
                monthMap[{parsed.year, parsed.month}].second += item.amount;
            }
        }

        timelineEntries.emplace_back(parsed, i, signedAmount, item.date);
    }

    stats.balance = stats.totalIncome - stats.totalExpense;
    if (stats.expenseCount > 0) {
        stats.averageExpense = stats.totalExpense / stats.expenseCount;
        std::sort(expenseValues.begin(), expenseValues.end());
        std::size_t mid = expenseValues.size() / 2;
        if (expenseValues.size() % 2 == 0) {
            stats.medianExpense = (expenseValues[mid - 1] + expenseValues[mid]) / 2.0;
        } else {
            stats.medianExpense = expenseValues[mid];
        }
    }
    if (stats.incomeCount > 0) {
        stats.averageIncome = stats.totalIncome / stats.incomeCount;
    }
    if (stats.totalIncome > 0.0) {
        stats.savingsRate = (stats.balance / stats.totalIncome) * 100.0;
    }

    for (const auto& entry : categoryMap) {
        CategoryStat cs;
        cs.category = entry.first;
        cs.amount = entry.second.first;
        cs.count = entry.second.second;
        cs.percentage = (stats.totalExpense > 0.0) ? (cs.amount / stats.totalExpense) * 100.0 : 0.0;
        stats.categoryBreakdown.push_back(cs);
    }
    std::sort(
        stats.categoryBreakdown.begin(),
        stats.categoryBreakdown.end(),
        [](const CategoryStat& a, const CategoryStat& b) {
            if (a.amount != b.amount) {
                return a.amount > b.amount;
            }
            return a.category < b.category;
        }
    );

    if (!stats.categoryBreakdown.empty()) {
        stats.topCategory = stats.categoryBreakdown.front().category;
        stats.topCategoryAmount = stats.categoryBreakdown.front().amount;
        stats.topCategoryPercent = stats.categoryBreakdown.front().percentage;
    }

    for (const auto& entry : monthMap) {
        MonthlyStat ms;
        ms.year = entry.first.first;
        ms.month = entry.first.second;
        std::string shortYear = std::to_string(ms.year % 100);
        if (shortYear.size() == 1) {
            shortYear = "0" + shortYear;
        }
        ms.label = monthShortName(ms.month) + " '" + shortYear;
        ms.income = entry.second.first;
        ms.expense = entry.second.second;
        ms.net = ms.income - ms.expense;
        stats.monthlyStats.push_back(ms);
    }
    if (stats.monthlyStats.size() > 12) {
        stats.monthlyStats.erase(
            stats.monthlyStats.begin(),
            stats.monthlyStats.end() - 12
        );
    }

    std::sort(
        timelineEntries.begin(),
        timelineEntries.end(),
        [](const auto& a, const auto& b) {
            int cmp = compareDates(std::get<0>(a), std::get<0>(b));
            if (cmp != 0) {
                return cmp < 0;
            }
            return std::get<1>(a) < std::get<1>(b);
        }
    );

    double runningBalance = 0.0;
    for (const auto& entry : timelineEntries) {
        runningBalance += std::get<2>(entry);
        std::string dateLabel = std::get<3>(entry);
        if (!stats.balanceTimeline.empty() && stats.balanceTimeline.back().dateLabel == dateLabel) {
            stats.balanceTimeline.back().cumulativeBalance = runningBalance;
        } else {
            BalancePoint pt;
            pt.dateLabel = dateLabel;
            pt.cumulativeBalance = runningBalance;
            stats.balanceTimeline.push_back(pt);
        }
    }

    return stats;
}

double calculateMonthExpense(
    const std::vector<Transaction>& transactions,
    int year,
    int month
) {
    double total = 0.0;
    for (const Transaction& item : transactions) {
        if (item.category == "Income") {
            continue;
        }
        DateValue parsed = parseDate(item.date);
        if (parsed.valid && parsed.year == year && parsed.month == month) {
            total += item.amount;
        }
    }
    return total;
}

double loadMonthlyBudget(const User& user) {
    std::ifstream file(budgetFilePath(user));
    if (!file.is_open()) {
        return 0.0;
    }
    file.imbue(std::locale::classic());
    double budget = 0.0;
    if (!(file >> budget) || budget < 0.0) {
        return 0.0;
    }
    return budget;
}

bool saveMonthlyBudget(const User& user, double budget, std::string& errorMessage) {
    if (budget < 0.0) {
        errorMessage = "Budget cannot be negative.";
        return false;
    }
    std::ofstream file(budgetFilePath(user), std::ios::out | std::ios::trunc);
    if (!file.is_open()) {
        errorMessage = "Failed to save budget file.";
        return false;
    }
    file.imbue(std::locale::classic());
    file << std::fixed << std::setprecision(2) << budget << '\n';
    if (!file.good()) {
        errorMessage = "Failed to write budget value.";
        return false;
    }
    errorMessage.clear();
    return true;
}

bool exportToCsv(
    const User& user,
    const std::string& outputPath,
    std::string& errorMessage
) {
    std::vector<Transaction> transactions = loadTransactions(user);
    if (transactions.empty()) {
        errorMessage = "No transactions found to export.";
        return false;
    }

    std::ofstream csvFile(outputPath, std::ios::out | std::ios::binary | std::ios::trunc);
    if (!csvFile.is_open()) {
        errorMessage = "Failed to create CSV file at the selected location.";
        return false;
    }

    csvFile << "\xEF\xBB\xBF";
    csvFile << "sep=;\r\n";
    csvFile << "Category;Name;Amount;Date\r\n";

    for (const Transaction& item : transactions) {
        csvFile << escapeCsvField(item.category) << ';'
                << escapeCsvField(item.name) << ';'
                << formatAmount(item.amount) << ';'
                << escapeCsvField(item.date) << "\r\n";
    }

    if (!csvFile.good()) {
        errorMessage = "An error occurred while writing the CSV file.";
        return false;
    }

    errorMessage.clear();
    return true;
}
