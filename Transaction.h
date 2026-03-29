#ifndef TRANSACTION_H
#define TRANSACTION_H

#include <string>
#include <ctime>

class Transaction {
private:
    std::string id;
    std::string description;
    double amount;
    std::string category;
    std::string type; // "income" or "expense"
    std::string date;
    std::string notes;

public:
    // Constructors
    Transaction();
    Transaction(const std::string& desc, double amt, const std::string& cat, 
                const std::string& t, const std::string& notes = "");
    
    // Getters
    std::string getId() const { return id; }
    std::string getDescription() const { return description; }
    double getAmount() const { return amount; }
    std::string getCategory() const { return category; }
    std::string getType() const { return type; }
    std::string getDate() const { return date; }
    std::string getNotes() const { return notes; }
    
    // Setters
    void setDescription(const std::string& desc) { description = desc; }
    void setAmount(double amt) { amount = amt; }
    void setCategory(const std::string& cat) { category = cat; }
    void setType(const std::string& t) { type = t; }
    void setDate(const std::string& d) { date = d; }
    void setNotes(const std::string& n) { notes = n; }
    
    // Utility functions
    std::string toString() const;
    std::string toFileString() const;
    static Transaction fromFileString(const std::string& line);
    static std::string generateId();
    static std::string getCurrentDate();
    
    // Display functions
    void display() const;
    void displaySummary() const;
};

#endif
