#include <iostream>
#include <sqlite3.h>
#include <vector>
#include <string>
#include <ctime>

using namespace std;

struct Expense
{
    string category;
    double amount;
};

struct Maintenance
{
    string item;
    double cost;
};

class DatabaseManager
{
private:
    sqlite3 *db;
    char *errMsg;

public:
    DatabaseManager(const char *filename)
    {
        int rc = sqlite3_open(filename, &db);
        if (rc)
        {
            cerr << "Error opening database: " << sqlite3_errmsg(db) << endl;
            sqlite3_close(db);
            exit(1);
        }
    }

    ~DatabaseManager()
    {
        sqlite3_close(db);
    }

    void createTables()
    {
        executeQuery("CREATE TABLE IF NOT EXISTS Expenses (id INTEGER PRIMARY KEY, category TEXT, amount REAL)");
        executeQuery("CREATE TABLE IF NOT EXISTS Maintenance (id INTEGER PRIMARY KEY, item TEXT, cost REAL)");
        executeQuery("CREATE TABLE IF NOT EXISTS Projections (id INTEGER PRIMARY KEY AUTOINCREMENT, year INTEGER, remainingAmount REAL, totalInvestment REAL, totalEmergencyFund REAL, salaryIncreaseYear INTEGER)");
    }

    void addExpense(const Expense &expense)
    {
        string query = "INSERT INTO Expenses (category, amount) VALUES ('" + expense.category + "', " + to_string(expense.amount) + ")";
        executeQuery(query.c_str());
    }

    void addMaintenance(const Maintenance &maintenance)
    {
        string query = "INSERT INTO Maintenance (item, cost) VALUES ('" + maintenance.item + "', " + to_string(maintenance.cost) + ")";
        executeQuery(query.c_str());
    }

    void displayExpenses()
    {
        cout << "Expenses:" << endl;
        executeQuery("SELECT * FROM Expenses");
    }

    void displayMaintenance()
    {
        cout << "Maintenance:" << endl;
        executeQuery("SELECT * FROM Maintenance");
    }

    void addProjection(int year, double remainingAmount, double totalInvestment, double totalEmergencyFund, int salaryIncreaseYear)
    {
        // int currentYear = getCurrentYear();
        string query = "INSERT INTO Projections (year, remainingAmount, totalInvestment, totalEmergencyFund, salaryIncreaseYear) VALUES (?, ?, ?, ?, ?)";
        sqlite3_stmt *stmt;
        int rc = sqlite3_prepare_v2(db, query.c_str(), -1, &stmt, NULL);
        if (rc == SQLITE_OK)
        {
            sqlite3_bind_int(stmt, 1, year);
            sqlite3_bind_double(stmt, 2, remainingAmount);
            sqlite3_bind_double(stmt, 3, totalInvestment);
            sqlite3_bind_double(stmt, 4, totalEmergencyFund);
            sqlite3_bind_int(stmt, 5, salaryIncreaseYear ? 1 : 0);
            rc = sqlite3_step(stmt);
            if (rc != SQLITE_DONE)
            {
                cerr << "Error inserting projection: " << sqlite3_errmsg(db) << endl;
            }
        }
        else
        {
            cerr << "SQL error: " << sqlite3_errmsg(db) << endl;
        }
        sqlite3_finalize(stmt);
    }

    void displayProjections()
    {
        cout << "Projections:" << endl;
        executeQuery("SELECT * FROM Projections");
    }
    
    int getCurrentYear()
    {
        time_t now = time(0);
        tm *ltm = localtime(&now);
        return 1900 + ltm->tm_year;
    }

private:
    void executeQuery(const char *query)
    {
        int rc = sqlite3_exec(db, query, callback, 0, &errMsg);
        if (rc != SQLITE_OK)
        {
            cerr << "SQL error: " << errMsg << endl;
            sqlite3_free(errMsg);
        }
    }

    static int callback(void *NotUsed, int argc, char **argv, char **azColName)
    {
        for (int i = 0; i < argc; i++)
        {
            cout << azColName[i] << " = " << (argv[i] ? argv[i] : "NULL") << endl;
        }
        cout << endl;
        return 0;
    }

};
