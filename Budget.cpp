#include "Budget.h"
#include <iostream>
#include <sstream>
#include <iomanip>
#include <chrono>
#include <ctime>
#include <algorithm>

Budget::Budget() : limit(0.0), spent(0.0) {
    id = generateId();
    startDate = getCurrentDate();
    period = "monthly";
    calculateEndDate();
}

Budget::Budget(const std::string& cat, double lim, const std::string& per, 
               const std::string& notes) 
    : category(cat), limit(lim), spent(0.0), period(per), notes(notes) {
    id = generateId();
    startDate = getCurrentDate();
    calculateEndDate();
}

double Budget::getRemaining() const {
    return limit - spent;
}

double Budget::getPercentageUsed() const {
    if (limit == 0) return 0.0;
    return (spent / limit) * 100.0;
}

bool Budget::isOverBudget() const {
    return spent > limit;
}

std::string Budget::getStatus() const {
    double percentage = getPercentageUsed();
    if (percentage >= 100) {
        return "OVER BUDGET";
    } else if (percentage >= 80) {
        return "WARNING";
    } else if (percentage >= 50) {
        return "MODERATE";
    } else {
        return "GOOD";
    }
}

std::string Budget::toString() const {
    std::ostringstream oss;
    oss << "Budget ID: " << id << "\n"
        << "Category: " << category << "\n"
        << "Limit: $" << std::fixed << std::setprecision(2) << limit << "\n"
        << "Spent: $" << std::fixed << std::setprecision(2) << spent << "\n"
        << "Remaining: $" << std::fixed << std::setprecision(2) << getRemaining() << "\n"
        << "Percentage Used: " << std::fixed << std::setprecision(1) << getPercentageUsed() << "%\n"
        << "Period: " << period << "\n"
        << "Start Date: " << startDate << "\n"
        << "End Date: " << endDate << "\n"
        << "Status: " << getStatus() << "\n";
    if (!notes.empty()) {
        oss << "Notes: " << notes << "\n";
    }
    return oss.str();
}

std::string Budget::toFileString() const {
    std::ostringstream oss;
    oss << id << "|" << category << "|" << limit << "|" << spent << "|"
        << period << "|" << startDate << "|" << endDate << "|" << notes;
    return oss.str();
}

Budget Budget::fromFileString(const std::string& line) {
    std::istringstream iss(line);
    std::string token;
    std::vector<std::string> tokens;
    
    while (std::getline(iss, token, '|')) {
        tokens.push_back(token);
    }
    
    if (tokens.size() >= 8) {
        Budget b;
        b.id = tokens[0];
        b.category = tokens[1];
        b.limit = std::stod(tokens[2]);
        b.spent = std::stod(tokens[3]);
        b.period = tokens[4];
        b.startDate = tokens[5];
        b.endDate = tokens[6];
        b.notes = tokens[7];
        return b;
    }
    
    return Budget();
}

std::string Budget::generateId() {
    auto now = std::chrono::system_clock::now();
    auto time_t = std::chrono::system_clock::to_time_t(now);
    auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(
        now.time_since_epoch()) % 1000;
    
    std::ostringstream oss;
    oss << "BUD_" << time_t << "_" << ms.count();
    return oss.str();
}

std::string Budget::getCurrentDate() {
    auto now = std::chrono::system_clock::now();
    auto time_t = std::chrono::system_clock::to_time_t(now);
    auto tm = *std::localtime(&time_t);
    
    std::ostringstream oss;
    oss << std::put_time(&tm, "%Y-%m-%d");
    return oss.str();
}

void Budget::calculateEndDate() {
    if (this->period == "monthly") {
        // Add 30 days to start date
        std::tm tm = {};
        std::istringstream ss(this->startDate);
        ss >> std::get_time(&tm, "%Y-%m-%d");
        
        tm.tm_mday += 30;
        std::mktime(&tm);
        
        std::ostringstream oss;
        oss << std::put_time(&tm, "%Y-%m-%d");
        this->endDate = oss.str();
    } else if (this->period == "weekly") {
        // Add 7 days to start date
        std::tm tm = {};
        std::istringstream ss(this->startDate);
        ss >> std::get_time(&tm, "%Y-%m-%d");
        
        tm.tm_mday += 7;
        std::mktime(&tm);
        
        std::ostringstream oss;
        oss << std::put_time(&tm, "%Y-%m-%d");
        this->endDate = oss.str();
    } else if (this->period == "yearly") {
        // Add 365 days to start date
        std::tm tm = {};
        std::istringstream ss(this->startDate);
        ss >> std::get_time(&tm, "%Y-%m-%d");
        
        tm.tm_mday += 365;
        std::mktime(&tm);
        
        std::ostringstream oss;
        oss << std::put_time(&tm, "%Y-%m-%d");
        this->endDate = oss.str();
    }
}

void Budget::calculateSpent(const std::vector<Transaction>& transactions) {
    spent = 0.0;
    for (const auto& transaction : transactions) {
        if (transaction.getCategory() == category && 
            transaction.getType() == "expense" &&
            transaction.getDate() >= startDate && 
            transaction.getDate() <= endDate) {
            spent += transaction.getAmount();
        }
    }
}

void Budget::display() const {
    std::cout << "----------------------------------------\n";
    std::cout << "Budget ID: " << id << "\n";
    std::cout << "Category: " << category << "\n";
    std::cout << "Limit: $" << std::fixed << std::setprecision(2) << limit << "\n";
    std::cout << "Spent: $" << std::fixed << std::setprecision(2) << spent << "\n";
    std::cout << "Remaining: $" << std::fixed << std::setprecision(2) << getRemaining() << "\n";
    std::cout << "Percentage Used: " << std::fixed << std::setprecision(1) << getPercentageUsed() << "%\n";
    std::cout << "Period: " << period << "\n";
    std::cout << "Start Date: " << startDate << "\n";
    std::cout << "End Date: " << endDate << "\n";
    std::cout << "Status: " << getStatus() << "\n";
    if (!notes.empty()) {
        std::cout << "Notes: " << notes << "\n";
    }
    std::cout << "----------------------------------------\n";
}

void Budget::displaySummary() const {
    std::cout << std::left << std::setw(15) << id.substr(0, 14)
              << std::setw(20) << category.substr(0, 19)
              << std::setw(12) << ("$" + std::to_string(limit).substr(0, 10))
              << std::setw(12) << ("$" + std::to_string(spent).substr(0, 10))
              << std::setw(12) << ("$" + std::to_string(getRemaining()).substr(0, 10))
              << std::setw(10) << (std::to_string(getPercentageUsed()).substr(0, 8) + "%")
              << std::setw(12) << getStatus() << "\n";
}
