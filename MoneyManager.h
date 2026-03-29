#ifndef MONEYMANAGER_H
#define MONEYMANAGER_H

#include <vector>
#include <string>
#include <map>
#include "Transaction.h"
#include "Budget.h"

class MoneyManager {
private:
    std::vector<Transaction> transactions;
    std::vector<Budget> budgets;
    std::string transactionFile;
    std::string budgetFile;
    
    // Helper functions
    void displayTransactionHeader();
    void displayBudgetHeader();
    std::vector<Transaction> filterTransactionsByCategory(const std::string& category);
    std::vector<Transaction> filterTransactionsByDateRange(const std::string& startDate, const std::string& endDate);
    double calculateTotalIncome();
    double calculateTotalExpenses();
    double calculateNetIncome();
    std::map<std::string, double> calculateCategoryTotals();
    void updateBudgetSpending();
    
public:
    MoneyManager();
    
    // Transaction management
    void addTransaction();
    void viewAllTransactions();
    void viewTransactionsByCategory();
    void searchTransactions();
    void deleteTransaction();
    
    // Budget management
    void addBudget();
    void viewBudgets();
    void checkBudgetStatus();
    
    // Reporting
    void showFinancialSummary();
    void generateMonthlyReport();
    
    // Data persistence
    void saveData();
    void loadData();
    void saveTransactions();
    void loadTransactions();
    void saveBudgets();
    void loadBudgets();
    
    // Utility functions
    std::string getCurrentDate();
    std::string getCurrentMonth();
    std::string getCurrentYear();
    void clearScreen();
    void pause();
};

#endif
