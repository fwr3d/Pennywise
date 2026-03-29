#include "Transaction.h"
#include <iostream>
#include <sstream>
#include <iomanip>
#include <random>
#include <chrono>

Transaction::Transaction() : amount(0.0) {
    id = generateId();
    date = getCurrentDate();
}

Transaction::Transaction(const std::string& desc, double amt, const std::string& cat, 
                       const std::string& t, const std::string& notes) 
    : description(desc), amount(amt), category(cat), type(t), notes(notes) {
    id = generateId();
    date = getCurrentDate();
}

std::string Transaction::toString() const {
    std::ostringstream oss;
    oss << "ID: " << id << "\n"
        << "Description: " << description << "\n"
        << "Amount: $" << std::fixed << std::setprecision(2) << amount << "\n"
        << "Category: " << category << "\n"
        << "Type: " << type << "\n"
        << "Date: " << date << "\n"
        << "Notes: " << notes << "\n";
    return oss.str();
}

std::string Transaction::toFileString() const {
    std::ostringstream oss;
    oss << id << "|" << description << "|" << amount << "|" 
        << category << "|" << type << "|" << date << "|" << notes;
    return oss.str();
}

Transaction Transaction::fromFileString(const std::string& line) {
    std::istringstream iss(line);
    std::string token;
    std::vector<std::string> tokens;
    
    while (std::getline(iss, token, '|')) {
        tokens.push_back(token);
    }
    
    if (tokens.size() >= 7) {
        Transaction t;
        t.id = tokens[0];
        t.description = tokens[1];
        t.amount = std::stod(tokens[2]);
        t.category = tokens[3];
        t.type = tokens[4];
        t.date = tokens[5];
        t.notes = tokens[6];
        return t;
    }
    
    return Transaction();
}

std::string Transaction::generateId() {
    auto now = std::chrono::system_clock::now();
    auto time_t = std::chrono::system_clock::to_time_t(now);
    auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(
        now.time_since_epoch()) % 1000;
    
    std::ostringstream oss;
    oss << "TXN_" << time_t << "_" << ms.count();
    return oss.str();
}

std::string Transaction::getCurrentDate() {
    auto now = std::chrono::system_clock::now();
    auto time_t = std::chrono::system_clock::to_time_t(now);
    auto tm = *std::localtime(&time_t);
    
    std::ostringstream oss;
    oss << std::put_time(&tm, "%Y-%m-%d");
    return oss.str();
}

void Transaction::display() const {
    std::cout << "----------------------------------------\n";
    std::cout << "Transaction ID: " << id << "\n";
    std::cout << "Description: " << description << "\n";
    std::cout << "Amount: $" << std::fixed << std::setprecision(2) << amount << "\n";
    std::cout << "Category: " << category << "\n";
    std::cout << "Type: " << type << "\n";
    std::cout << "Date: " << date << "\n";
    if (!notes.empty()) {
        std::cout << "Notes: " << notes << "\n";
    }
    std::cout << "----------------------------------------\n";
}

void Transaction::displaySummary() const {
    std::cout << std::left << std::setw(15) << id.substr(0, 14)
              << std::setw(25) << description.substr(0, 24)
              << std::setw(12) << ("$" + std::to_string(amount).substr(0, 10))
              << std::setw(15) << category.substr(0, 14)
              << std::setw(10) << type.substr(0, 9)
              << std::setw(12) << date << "\n";
}
