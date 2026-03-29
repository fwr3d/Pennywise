#include "MoneyManager.h"
#include <iostream>
#include <fstream>
#include <iomanip>
#include <algorithm>
#include <sstream>
#include <ctime>
#include <cstdlib>
#include <chrono>

MoneyManager::MoneyManager() : transactionFile("transactions.txt"), budgetFile("budgets.txt") {
    // Constructor - data will be loaded when needed
}

void MoneyManager::addTransaction() {
    std::string description, category, type, notes;
    double amount;
    
    std::cout << "\n--- ADD NEW TRANSACTION ---\n";
    
    std::cout << "Enter description: ";
    std::cin.ignore();
    std::getline(std::cin, description);
    
    std::cout << "Enter amount: $";
    std::cin >> amount;
    
    std::cout << "Enter category: ";
    std::cin.ignore();
    std::getline(std::cin, category);
    
    std::cout << "Enter type (income/expense): ";
    std::getline(std::cin, type);
    
    std::cout << "Enter notes (optional): ";
    std::getline(std::cin, notes);
    
    if (type == "income" || type == "expense") {
        Transaction transaction(description, amount, category, type, notes);
        transactions.push_back(transaction);
        
        // Update budget spending
        updateBudgetSpending();
        
        std::cout << "\nTransaction added successfully!\n";
        transaction.display();
    } else {
        std::cout << "Invalid type. Please enter 'income' or 'expense'.\n";
    }
    
    pause();
}

void MoneyManager::viewAllTransactions() {
    if (transactions.empty()) {
        std::cout << "\nNo transactions found.\n";
        pause();
        return;
    }
    
    std::cout << "\n--- ALL TRANSACTIONS ---\n";
    displayTransactionHeader();
    
    for (const auto& transaction : transactions) {
        transaction.displaySummary();
    }
    
    std::cout << "\nTotal transactions: " << transactions.size() << "\n";
    pause();
}

void MoneyManager::viewTransactionsByCategory() {
    if (transactions.empty()) {
        std::cout << "\nNo transactions found.\n";
        pause();
        return;
    }
    
    std::string category;
    std::cout << "\n--- TRANSACTIONS BY CATEGORY ---\n";
    std::cout << "Enter category to filter: ";
    std::cin.ignore();
    std::getline(std::cin, category);
    
    auto filtered = filterTransactionsByCategory(category);
    
    if (filtered.empty()) {
        std::cout << "No transactions found for category: " << category << "\n";
    } else {
        std::cout << "\nTransactions for category: " << category << "\n";
        displayTransactionHeader();
        
        double total = 0.0;
        for (const auto& transaction : filtered) {
            transaction.displaySummary();
            total += transaction.getAmount();
        }
        
        std::cout << "\nTotal for " << category << ": $" << std::fixed << std::setprecision(2) << total << "\n";
    }
    
    pause();
}

void MoneyManager::searchTransactions() {
    if (transactions.empty()) {
        std::cout << "\nNo transactions found.\n";
        pause();
        return;
    }
    
    std::string searchTerm;
    std::cout << "\n--- SEARCH TRANSACTIONS ---\n";
    std::cout << "Enter search term (description, category, or notes): ";
    std::cin.ignore();
    std::getline(std::cin, searchTerm);
    
    std::vector<Transaction> results;
    for (const auto& transaction : transactions) {
        if (transaction.getDescription().find(searchTerm) != std::string::npos ||
            transaction.getCategory().find(searchTerm) != std::string::npos ||
            transaction.getNotes().find(searchTerm) != std::string::npos) {
            results.push_back(transaction);
        }
    }
    
    if (results.empty()) {
        std::cout << "No transactions found matching: " << searchTerm << "\n";
    } else {
        std::cout << "\nSearch results for: " << searchTerm << "\n";
        displayTransactionHeader();
        
        for (const auto& transaction : results) {
            transaction.displaySummary();
        }
        
        std::cout << "\nFound " << results.size() << " transaction(s)\n";
    }
    
    pause();
}

void MoneyManager::deleteTransaction() {
    if (transactions.empty()) {
        std::cout << "\nNo transactions found.\n";
        pause();
        return;
    }
    
    std::string id;
    std::cout << "\n--- DELETE TRANSACTION ---\n";
    std::cout << "Enter transaction ID to delete: ";
    std::cin.ignore();
    std::getline(std::cin, id);
    
    auto it = std::find_if(transactions.begin(), transactions.end(),
                          [&id](const Transaction& t) { return t.getId() == id; });
    
    if (it != transactions.end()) {
        std::cout << "Transaction found:\n";
        it->display();
        
        char confirm;
        std::cout << "Are you sure you want to delete this transaction? (y/n): ";
        std::cin >> confirm;
        
        if (confirm == 'y' || confirm == 'Y') {
            transactions.erase(it);
            updateBudgetSpending();
            std::cout << "Transaction deleted successfully!\n";
        } else {
            std::cout << "Deletion cancelled.\n";
        }
    } else {
        std::cout << "Transaction not found with ID: " << id << "\n";
    }
    
    pause();
}

void MoneyManager::addBudget() {
    std::string category, period, notes;
    double limit;
    
    std::cout << "\n--- ADD NEW BUDGET ---\n";
    
    std::cout << "Enter category: ";
    std::cin.ignore();
    std::getline(std::cin, category);
    
    std::cout << "Enter budget limit: $";
    std::cin >> limit;
    
    std::cout << "Enter period (monthly/weekly/yearly): ";
    std::cin.ignore();
    std::getline(std::cin, period);
    
    std::cout << "Enter notes (optional): ";
    std::getline(std::cin, notes);
    
    if (period == "monthly" || period == "weekly" || period == "yearly") {
        Budget budget(category, limit, period, notes);
        budget.calculateSpent(transactions);
        budgets.push_back(budget);
        
        std::cout << "\nBudget added successfully!\n";
        budget.display();
    } else {
        std::cout << "Invalid period. Please enter 'monthly', 'weekly', or 'yearly'.\n";
    }
    
    pause();
}

void MoneyManager::viewBudgets() {
    if (budgets.empty()) {
        std::cout << "\nNo budgets found.\n";
        pause();
        return;
    }
    
    std::cout << "\n--- ALL BUDGETS ---\n";
    displayBudgetHeader();
    
    for (const auto& budget : budgets) {
        budget.displaySummary();
    }
    
    std::cout << "\nTotal budgets: " << budgets.size() << "\n";
    pause();
}

void MoneyManager::checkBudgetStatus() {
    if (budgets.empty()) {
        std::cout << "\nNo budgets found.\n";
        pause();
        return;
    }
    
    updateBudgetSpending();
    
    std::cout << "\n--- BUDGET STATUS ---\n";
    displayBudgetHeader();
    
    for (const auto& budget : budgets) {
        budget.displaySummary();
    }
    
    // Show over-budget warnings
    std::cout << "\n--- BUDGET WARNINGS ---\n";
    bool hasWarnings = false;
    for (const auto& budget : budgets) {
        if (budget.isOverBudget()) {
            std::cout << "⚠️  OVER BUDGET: " << budget.getCategory() 
                      << " - Spent $" << std::fixed << std::setprecision(2) << budget.getSpent()
                      << " of $" << budget.getLimit() << "\n";
            hasWarnings = true;
        } else if (budget.getPercentageUsed() >= 80) {
            std::cout << "⚠️  WARNING: " << budget.getCategory() 
                      << " - " << std::fixed << std::setprecision(1) << budget.getPercentageUsed() 
                      << "% used\n";
            hasWarnings = true;
        }
    }
    
    if (!hasWarnings) {
        std::cout << "All budgets are within limits! 🎉\n";
    }
    
    pause();
}

void MoneyManager::showFinancialSummary() {
    if (transactions.empty()) {
        std::cout << "\nNo transactions found.\n";
        pause();
        return;
    }
    
    double totalIncome = calculateTotalIncome();
    double totalExpenses = calculateTotalExpenses();
    double netIncome = calculateNetIncome();
    
    std::cout << "\n--- FINANCIAL SUMMARY ---\n";
    std::cout << "Total Income: $" << std::fixed << std::setprecision(2) << totalIncome << "\n";
    std::cout << "Total Expenses: $" << std::fixed << std::setprecision(2) << totalExpenses << "\n";
    std::cout << "Net Income: $" << std::fixed << std::setprecision(2) << netIncome << "\n";
    
    if (netIncome > 0) {
        std::cout << "Status: Positive cash flow 💰\n";
    } else if (netIncome < 0) {
        std::cout << "Status: Negative cash flow ⚠️\n";
    } else {
        std::cout << "Status: Break-even 📊\n";
    }
    
    // Category breakdown
    std::cout << "\n--- EXPENSE BREAKDOWN BY CATEGORY ---\n";
    auto categoryTotals = calculateCategoryTotals();
    for (const auto& pair : categoryTotals) {
        std::cout << std::left << std::setw(20) << pair.first 
                  << ": $" << std::fixed << std::setprecision(2) << pair.second << "\n";
    }
    
    pause();
}

void MoneyManager::generateMonthlyReport() {
    if (transactions.empty()) {
        std::cout << "\nNo transactions found.\n";
        pause();
        return;
    }
    
    std::string month = getCurrentMonth();
    std::string year = getCurrentYear();
    
    std::cout << "\n--- MONTHLY REPORT FOR " << month << " " << year << " ---\n";
    
    // Filter transactions for current month
    std::vector<Transaction> monthlyTransactions;
    for (const auto& transaction : transactions) {
        std::string transactionMonth = transaction.getDate().substr(0, 7); // YYYY-MM
        if (transactionMonth == year + "-" + month) {
            monthlyTransactions.push_back(transaction);
        }
    }
    
    if (monthlyTransactions.empty()) {
        std::cout << "No transactions found for " << month << " " << year << "\n";
        pause();
        return;
    }
    
    double monthlyIncome = 0.0;
    double monthlyExpenses = 0.0;
    
    for (const auto& transaction : monthlyTransactions) {
        if (transaction.getType() == "income") {
            monthlyIncome += transaction.getAmount();
        } else {
            monthlyExpenses += transaction.getAmount();
        }
    }
    
    std::cout << "Monthly Income: $" << std::fixed << std::setprecision(2) << monthlyIncome << "\n";
    std::cout << "Monthly Expenses: $" << std::fixed << std::setprecision(2) << monthlyExpenses << "\n";
    std::cout << "Monthly Net: $" << std::fixed << std::setprecision(2) << (monthlyIncome - monthlyExpenses) << "\n";
    
    std::cout << "\n--- TOP EXPENSE CATEGORIES ---\n";
    std::map<std::string, double> monthlyCategoryTotals;
    for (const auto& transaction : monthlyTransactions) {
        if (transaction.getType() == "expense") {
            monthlyCategoryTotals[transaction.getCategory()] += transaction.getAmount();
        }
    }
    
    // Sort by amount (descending)
    std::vector<std::pair<std::string, double>> sortedCategories(monthlyCategoryTotals.begin(), monthlyCategoryTotals.end());
    std::sort(sortedCategories.begin(), sortedCategories.end(),
              [](const auto& a, const auto& b) { return a.second > b.second; });
    
    for (const auto& pair : sortedCategories) {
        std::cout << std::left << std::setw(20) << pair.first 
                  << ": $" << std::fixed << std::setprecision(2) << pair.second << "\n";
    }
    
    pause();
}

void MoneyManager::saveData() {
    saveTransactions();
    saveBudgets();
}

void MoneyManager::loadData() {
    loadTransactions();
    loadBudgets();
    updateBudgetSpending();
}

void MoneyManager::saveTransactions() {
    std::ofstream file(transactionFile);
    if (file.is_open()) {
        for (const auto& transaction : transactions) {
            file << transaction.toFileString() << "\n";
        }
        file.close();
    }
}

void MoneyManager::loadTransactions() {
    std::ifstream file(transactionFile);
    if (file.is_open()) {
        std::string line;
        while (std::getline(file, line)) {
            if (!line.empty()) {
                transactions.push_back(Transaction::fromFileString(line));
            }
        }
        file.close();
    }
}

void MoneyManager::saveBudgets() {
    std::ofstream file(budgetFile);
    if (file.is_open()) {
        for (const auto& budget : budgets) {
            file << budget.toFileString() << "\n";
        }
        file.close();
    }
}

void MoneyManager::loadBudgets() {
    std::ifstream file(budgetFile);
    if (file.is_open()) {
        std::string line;
        while (std::getline(file, line)) {
            if (!line.empty()) {
                budgets.push_back(Budget::fromFileString(line));
            }
        }
        file.close();
    }
}

// Helper function implementations
void MoneyManager::displayTransactionHeader() {
    std::cout << std::left << std::setw(15) << "ID"
              << std::setw(25) << "Description"
              << std::setw(12) << "Amount"
              << std::setw(15) << "Category"
              << std::setw(10) << "Type"
              << std::setw(12) << "Date" << "\n";
    std::cout << std::string(90, '-') << "\n";
}

void MoneyManager::displayBudgetHeader() {
    std::cout << std::left << std::setw(15) << "ID"
              << std::setw(20) << "Category"
              << std::setw(12) << "Limit"
              << std::setw(12) << "Spent"
              << std::setw(12) << "Remaining"
              << std::setw(10) << "Used %"
              << std::setw(12) << "Status" << "\n";
    std::cout << std::string(95, '-') << "\n";
}

std::vector<Transaction> MoneyManager::filterTransactionsByCategory(const std::string& category) {
    std::vector<Transaction> filtered;
    for (const auto& transaction : transactions) {
        if (transaction.getCategory() == category) {
            filtered.push_back(transaction);
        }
    }
    return filtered;
}

double MoneyManager::calculateTotalIncome() {
    double total = 0.0;
    for (const auto& transaction : transactions) {
        if (transaction.getType() == "income") {
            total += transaction.getAmount();
        }
    }
    return total;
}

double MoneyManager::calculateTotalExpenses() {
    double total = 0.0;
    for (const auto& transaction : transactions) {
        if (transaction.getType() == "expense") {
            total += transaction.getAmount();
        }
    }
    return total;
}

double MoneyManager::calculateNetIncome() {
    return calculateTotalIncome() - calculateTotalExpenses();
}

std::map<std::string, double> MoneyManager::calculateCategoryTotals() {
    std::map<std::string, double> totals;
    for (const auto& transaction : transactions) {
        if (transaction.getType() == "expense") {
            totals[transaction.getCategory()] += transaction.getAmount();
        }
    }
    return totals;
}

void MoneyManager::updateBudgetSpending() {
    for (auto& budget : budgets) {
        budget.calculateSpent(transactions);
    }
}

std::string MoneyManager::getCurrentDate() {
    auto now = std::chrono::system_clock::now();
    auto time_t = std::chrono::system_clock::to_time_t(now);
    auto tm = *std::localtime(&time_t);
    
    std::ostringstream oss;
    oss << std::put_time(&tm, "%Y-%m-%d");
    return oss.str();
}

std::string MoneyManager::getCurrentMonth() {
    auto now = std::chrono::system_clock::now();
    auto time_t = std::chrono::system_clock::to_time_t(now);
    auto tm = *std::localtime(&time_t);
    
    std::ostringstream oss;
    oss << std::put_time(&tm, "%B");
    return oss.str();
}

std::string MoneyManager::getCurrentYear() {
    auto now = std::chrono::system_clock::now();
    auto time_t = std::chrono::system_clock::to_time_t(now);
    auto tm = *std::localtime(&time_t);
    
    std::ostringstream oss;
    oss << std::put_time(&tm, "%Y");
    return oss.str();
}

void MoneyManager::clearScreen() {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

void MoneyManager::pause() {
    std::cout << "\nPress Enter to continue...";
    std::cin.ignore();
    std::cin.get();
}
