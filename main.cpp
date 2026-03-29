#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <iomanip>
#include <algorithm>
#include <ctime>
#include <sstream>
#include "Transaction.h"
#include "Budget.h"
#include "MoneyManager.h"

int main() {
    MoneyManager manager;
    int choice;
    
    std::cout << "========================================\n";
    std::cout << "        PENNY-WISE MONEY MANAGER        \n";
    std::cout << "========================================\n\n";
    
    // Load existing data
    manager.loadData();
    
    do {
        std::cout << "\n--- MAIN MENU ---\n";
        std::cout << "1. Add Transaction\n";
        std::cout << "2. View All Transactions\n";
        std::cout << "3. View Transactions by Category\n";
        std::cout << "4. Add Budget\n";
        std::cout << "5. View Budgets\n";
        std::cout << "6. Check Budget Status\n";
        std::cout << "7. Financial Summary\n";
        std::cout << "8. Monthly Report\n";
        std::cout << "9. Search Transactions\n";
        std::cout << "10. Delete Transaction\n";
        std::cout << "0. Exit\n";
        std::cout << "Enter your choice: ";
        
        std::cin >> choice;
        
        switch(choice) {
            case 1:
                manager.addTransaction();
                break;
            case 2:
                manager.viewAllTransactions();
                break;
            case 3:
                manager.viewTransactionsByCategory();
                break;
            case 4:
                manager.addBudget();
                break;
            case 5:
                manager.viewBudgets();
                break;
            case 6:
                manager.checkBudgetStatus();
                break;
            case 7:
                manager.showFinancialSummary();
                break;
            case 8:
                manager.generateMonthlyReport();
                break;
            case 9:
                manager.searchTransactions();
                break;
            case 10:
                manager.deleteTransaction();
                break;
            case 0:
                std::cout << "Saving data and exiting...\n";
                manager.saveData();
                std::cout << "Thank you for using Penny-Wise Money Manager!\n";
                break;
            default:
                std::cout << "Invalid choice. Please try again.\n";
        }
        
    } while(choice != 0);
    
    return 0;
}
