
#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
#include <algorithm>
#include <map>

using namespace std;

// Class representing a single expense
class Expense {
private:
    double amount;
    string description;
    string category;
    static int nextId;
    int id;

public:
    // Constructor
    Expense(double amt, const string& desc, const string& cat) 
        : amount(amt), description(desc), category(cat), id(++nextId) {
        if (amt < 0) {
            throw invalid_argument("Amount cannot be negative");
        }
    }

    // Getters (const methods - don't modify the object)
    double getAmount() const { return amount; }
    string getDescription() const { return description; }
    string getCategory() const { return category; }
    int getId() const { return id; }

    // Setters
    void setAmount(double amt) {
        if (amt < 0) {
            throw invalid_argument("Amount cannot be negative");
        }
        amount = amt;
    }

    void setDescription(const string& desc) {
        description = desc;
    }

    void setCategory(const string& cat) {
        category = cat;
    }

    // Display expense information
    void display() const {
        cout << left << setw(4) << id 
             << setw(12) << fixed << setprecision(2) << "$" << amount
             << setw(20) << description 
             << setw(15) << category << endl;
    }
};

// Initialize static member
int Expense::nextId = 0;

// Class to manage all expenses
class ExpenseTracker {
private:
    vector<Expense> expenses;

public:
    // Add a new expense
    void addExpense(double amount, const string& description, const string& category) {
        try {
            Expense newExpense(amount, description, category);
            expenses.push_back(newExpense);
            cout << "✓ Expense added successfully!" << endl;
        } catch (const exception& e) {
            cout << "✗ Error: " << e.what() << endl;
        }
    }

    // Display all expenses
    void viewAllExpenses() const {
        if (expenses.empty()) {
            cout << "No expenses recorded yet." << endl;
            return;
        }

        cout << "\n=== All Expenses ===" << endl;
        cout << left << setw(4) << "ID" 
             << setw(12) << "Amount" 
             << setw(20) << "Description" 
             << setw(15) << "Category" << endl;
        cout << string(50, '-') << endl;

        for (const auto& expense : expenses) {
            expense.display();
        }
        cout << endl;
    }

    // Calculate total expenses
    double getTotalExpenses() const {
        double total = 0.0;
        for (const auto& expense : expenses) {
            total += expense.getAmount();
        }
        return total;
    }

    // View expenses by specific category
    void viewExpensesByCategory(const string& category) const {
        cout << "\n=== Expenses in '" << category << "' Category ===" << endl;
        
        bool found = false;
        cout << left << setw(4) << "ID" 
             << setw(12) << "Amount" 
             << setw(20) << "Description" << endl;
        cout << string(40, '-') << endl;

        for (const auto& expense : expenses) {
            if (expense.getCategory() == category) {
                expense.display();
                found = true;
            }
        }

        if (!found) {
            cout << "No expenses found in this category." << endl;
        }
        cout << endl;
    }

    // Get spending summary by category
    void getCategorySummary() const {
        if (expenses.empty()) {
            cout << "No expenses to summarize." << endl;
            return;
        }

        map<string, double> categoryTotals;
        
        // Calculate totals for each category
        for (const auto& expense : expenses) {
            categoryTotals[expense.getCategory()] += expense.getAmount();
        }

        cout << "\n=== Spending Summary by Category ===" << endl;
        cout << left << setw(20) << "Category" << setw(12) << "Amount" << "Percentage" << endl;
        cout << string(45, '-') << endl;

        double grandTotal = getTotalExpenses();
        
        for (const auto& pair : categoryTotals) {
            double percentage = (pair.second / grandTotal) * 100;
            cout << left << setw(20) << pair.first 
                 << setw(12) << fixed << setprecision(2) << "$" << pair.second
                 << fixed << setprecision(1) << percentage << "%" << endl;
        }
        cout << endl;
    }

    // Get number of expenses
    int getExpenseCount() const {
        return expenses.size();
    }

    // Delete expense by ID
    bool deleteExpense(int id) {
        auto it = find_if(expenses.begin(), expenses.end(),
                         [id](const Expense& exp) { return exp.getId() == id; });
        
        if (it != expenses.end()) {
            expenses.erase(it);
            cout << "✓ Expense deleted successfully!" << endl;
            return true;
        } else {
            cout << "✗ Expense with ID " << id << " not found." << endl;
            return false;
        }
    }
};

// User Interface Class
class ExpenseTrackerUI {
private:
    ExpenseTracker tracker;

    void displayMenu() const {
        cout << "\n=== Personal Expense Tracker ===" << endl;
        cout << "1. Add Expense" << endl;
        cout << "2. View All Expenses" << endl;
        cout << "3. View Total Expenses" << endl;
        cout << "4. View Expenses by Category" << endl;
        cout << "5. Category Summary" << endl;
        cout << "6. Delete Expense" << endl;
        cout << "7. Exit" << endl;
        cout << "Choose an option (1-7): ";
    }

    void addExpenseMenu() {
        double amount;
        string description, category;

        cout << "\n--- Add New Expense ---" << endl;
        cout << "Enter amount: $";
        cin >> amount;
        cin.ignore(); // Clear newline from buffer

        cout << "Enter description: ";
        getline(cin, description);

        cout << "Enter category (e.g., Food, Transport, Entertainment): ";
        getline(cin, category);

        tracker.addExpense(amount, description, category);
    }

    void viewByCategoryMenu() {
        string category;
        cout << "\nEnter category to filter: ";
        cin.ignore();
        getline(cin, category);
        tracker.viewExpensesByCategory(category);
    }

    void deleteExpenseMenu() {
        int id;
        cout << "\nEnter expense ID to delete: ";
        cin >> id;
        tracker.deleteExpense(id);
    }

public:
    void run() {
        int choice;
        
        cout << "Welcome to your Personal Expense Tracker!" << endl;
        
        do {
            displayMenu();
            cin >> choice;

            switch (choice) {
                case 1:
                    addExpenseMenu();
                    break;
                case 2:
                    tracker.viewAllExpenses();
                    break;
                case 3:
                    cout << "\nTotal Expenses: $" << fixed << setprecision(2) 
                         << tracker.getTotalExpenses() << endl;
                    cout << "Number of Expenses: " << tracker.getExpenseCount() << endl;
                    break;
                case 4:
                    viewByCategoryMenu();
                    break;
                case 5:
                    tracker.getCategorySummary();
                    break;
                case 6:
                    deleteExpenseMenu();
                    break;
                case 7:
                    cout << "\nThank you for using Expense Tracker!" << endl;
                    cout << "Final Total: $" << fixed << setprecision(2) 
                         << tracker.getTotalExpenses() << endl;
                    break;
                default:
                    cout << "Invalid option! Please choose 1-7." << endl;
            }
        } while (choice != 7);
    }
};

// Main function
int main() {
    try {
        ExpenseTrackerUI app;
        app.run();
    } catch (const exception& e) {
        cout << "An error occurred: " << e.what() << endl;
        return 1;
    }

    return 0;
}




