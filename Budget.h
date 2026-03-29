#ifndef BUDGET_H
#define BUDGET_H

#include <string>
#include <vector>
#include "Transaction.h"

class Budget {
private:
    std::string id;
    std::string category;
    double limit;
    double spent;
    std::string period; // "monthly", "weekly", "yearly"
    std::string startDate;
    std::string endDate;
    std::string notes;

public:
    // Constructors
    Budget();
    Budget(const std::string& cat, double lim, const std::string& per, 
           const std::string& notes = "");
    
    // Getters
    std::string getId() const { return id; }
    std::string getCategory() const { return category; }
    double getLimit() const { return limit; }
    double getSpent() const { return spent; }
    std::string getPeriod() const { return period; }
    std::string getStartDate() const { return startDate; }
    std::string getEndDate() const { return endDate; }
    std::string getNotes() const { return notes; }
    
    // Setters
    void setCategory(const std::string& cat) { category = cat; }
    void setLimit(double lim) { limit = lim; }
    void setSpent(double sp) { spent = sp; }
    void setPeriod(const std::string& per) { period = per; }
    void setStartDate(const std::string& start) { startDate = start; }
    void setEndDate(const std::string& end) { endDate = end; }
    void setNotes(const std::string& n) { notes = n; }
    
    // Utility functions
    double getRemaining() const;
    double getPercentageUsed() const;
    bool isOverBudget() const;
    std::string getStatus() const;
    std::string toString() const;
    std::string toFileString() const;
    static Budget fromFileString(const std::string& line);
    static std::string generateId();
    static std::string getCurrentDate();
    void calculateSpent(const std::vector<Transaction>& transactions);
    void calculateEndDate();
    
    // Display functions
    void display() const;
    void displaySummary() const;
};

#endif
