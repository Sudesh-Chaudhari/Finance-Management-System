// g++ main.cpp -o main -lsqlite3

#include <iostream>
#include <vector>
#include <string>
#include "DatabaseManager.h"

using namespace std;

class FinanceManagement
{
private:
    double salary;
    vector<Expense> expenses;
    vector<Maintenance> maintenance;
    double investmentAmount;
    double emergencyFund;

public:
    FinanceManagement() : salary(0), investmentAmount(0), emergencyFund(0) {}

    void setSalary(double initialSalary)
    {
        salary = initialSalary;
        emergencyFund = salary * 0.10;    // 10% for emergency fund
        investmentAmount = salary * 0.10; // 10% for investment
    }

    void addExpense(const Expense &expense)
    {
        expenses.push_back(expense);
    }

    void addMaintenance(const Maintenance &maintenanceItem)
    {
        maintenance.push_back(maintenanceItem);
    }

    double getTotalExpenses() const
    {
        double totalExpenses = 0;
        for (const auto &expense : expenses)
        {
            totalExpenses += expense.amount;
        }
        return totalExpenses;
    }

    double getTotalMaintenanceCost() const
    {
        double totalMaintenanceCost = 0;
        for (const auto &item : maintenance)
        {
            totalMaintenanceCost += item.cost;
        }
        return totalMaintenanceCost;
    }

    double getRemainingAmount() const
    {
        return salary - getTotalExpenses() - getTotalMaintenanceCost() - investmentAmount - emergencyFund;
    }

    void calculateFinancialProjection(DatabaseManager &dbManager, int currentYear)
    {

        double remainingAmount = salary * 12;
        double totalInvestment = 0;
        double totalEmergencyFund = 0;

        for (int year = 1; year <= 5; ++year)
        {
            cout << "Year " << currentYear + year - 1 << " Financial Projection:" << endl;

            // Deduct expenses
            for (const auto &expense : expenses)
            {
                remainingAmount -= expense.amount * 12;
            }

            // Deduct maintenance costs
            for (const auto &item : maintenance)
            {
                remainingAmount -= item.cost * 12;
            }

            // Deduct 10% for investment
            double investment = 0.1 * salary * 12;
            totalInvestment += investment;
            remainingAmount -= investment;

            // Deduct 10% for emergency fund
            double emergency = 0.1 * salary * 12;
            totalEmergencyFund += emergency;
            remainingAmount -= emergency;

            char increase;
            cout << "Has your salary increased for the next year? (y/n): ";
            cin >> increase;
            
            if (increase == 'y' || increase == 'Y')
            {
                cout << "Enter your new monthly salary: ";
                cin >> salary;
            }

            // Add projection to the database
            dbManager.addProjection(currentYear + year - 1, remainingAmount, totalInvestment, totalEmergencyFund, (increase == 'y' || increase == 'Y') ? 1 : 0);

            // Display remaining amount after deductions
            cout << "Remaining amount after deductions: " << remainingAmount << endl;

            // Display total investment and emergency fund for the year
            cout << "Total Investment for Year " << year << ": " << totalInvestment << endl;
            cout << "Total Emergency Fund for Year " << year << ": " << totalEmergencyFund << endl;

            // Display projected remaining amount for next year
            cout << "Projected remaining amount for next year: " << remainingAmount << endl;

            cout << "-------------------------------------" << endl;


            // Update remaining amount for the next year
            remainingAmount += salary * 12; // Add the salary for the next year
        }
    }
};

int main()
{
    // Initialize database
    DatabaseManager dbManager("Database.db");
    dbManager.createTables();

    // Initialize finance management
    FinanceManagement personalFinance;

    // Get user input for salary
    double initialSalary;
    cout << "Enter your monthly salary: ";
    cin >> initialSalary;
    personalFinance.setSalary(initialSalary);

    // Get user input for expenses
    int numExpenses;
    cout << "How many expense categories do you have? ";
    cin >> numExpenses;
    for (int i = 0; i < numExpenses; ++i)
    {
        Expense expense;
        cout << "Enter expense category: ";
        cin >> expense.category;
        cout << "Enter amount for " << expense.category << ": ";
        cin >> expense.amount;
        personalFinance.addExpense(expense);
        dbManager.addExpense(expense);
    }

    // Get user input for maintenance
    int numMaintenanceItems;
    cout << "How many maintenance items do you have? ";
    cin >> numMaintenanceItems;
    for (int i = 0; i < numMaintenanceItems; ++i)
    {
        Maintenance maintenance;
        cout << "Enter maintenance item: ";
        cin >> maintenance.item;
        cout << "Enter cost for " << maintenance.item << ": ";
        cin >> maintenance.cost;
        personalFinance.addMaintenance(maintenance);
        dbManager.addMaintenance(maintenance);
    }

    // Display remaining amount
    double remainingAmount = personalFinance.getRemainingAmount();
    cout << "Remaining amount after deductions: " << remainingAmount << endl;

    // Display expenses and maintenance from database
    dbManager.displayExpenses();
    dbManager.displayMaintenance();

    // Calculate and display financial projections
    int currentYear = dbManager.getCurrentYear(); // Get the current year
    personalFinance.calculateFinancialProjection(dbManager, currentYear);

    return 0;
}