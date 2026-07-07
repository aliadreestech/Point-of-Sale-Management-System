#ifndef POS_H
#define POS_H

/*
=================================================
   ShopPoint - Point of Sale System
   Complete POS with Admin & Worker Roles
   + Expense Ledger (Linked List)
   + Multi-Item Cart  (Linked List)
   + Stock Alert Stack (Stack)
=================================================
  ADMIN  : username=admin  password=admin123
=================================================
*/

#include "Utility.h"
#include "User.h"
#include "Product.h"
#include "Sale.h"
#include "Expense.h"

class POS {
private:
    // --- Core Linked Lists ---
    User*    uHead;
    Product* pHead;
    Sale*    sHead;

    // --- Extra Data Structures ---
    Expense*    eHead;       // Expense linked list head
    StockAlert* alertTop;    // Stock alert stack top
    int nextEID;             // Expense ID counter

    // Next available IDs
    int nextUID, nextPID, nextSID;

    // Currently logged-in user
    User* currentUser;

    // ==================== FILE I/O ====================
    void saveUsers();
    void loadUsers();

    void saveProducts();
    void loadProducts();

    void saveSales();
    void loadSales();

    void saveExpenses();
    void loadExpenses();

    // ==================== NODE HELPERS ====================
    void addUserNode(int id, string n, string u, string p, string r);
    void addProductNode(int id, string n, float c, float p, float t, int q, string s, string d);
    void addSaleNode(int id, string c, string p, int q, float t, string d, string pay, string w);
    void addExpenseNode(int id, string cat, string desc, float amt, string dt, string by);

    void pushAlert(string pname, int qty);
    bool popAlert(StockAlert& out);

    // ==================== FIND HELPERS ====================
    User*    findUser(string uname);
    Product* findProduct(string name);

    // ==================== AUTH ====================
    bool login();

    // ==================== WORKER MANAGEMENT ====================
    void addWorker();
    void viewWorkers();
    void deleteWorker();
    void changeWorkerPassword();

    // ==================== PRODUCT MANAGEMENT ====================
    void addProduct();
    void updateProduct();
    void deleteProduct();
    void viewProducts(bool pause = true);

    // ==================== EXPENSE MANAGEMENT ====================
    void addExpense();
    void viewExpenses();

    // ==================== MULTI-ITEM CART SALE ====================
    void cartSale();

    // ==================== STOCK ALERT STACK VIEWER ====================
    void checkStockAlerts();

    // ==================== SALES ====================
    void sellProduct();
    void viewSales(bool onlyMine = false);

    // ==================== REPORT ====================
    void profitReport();

    // ==================== MENUS ====================
    void workerManagementMenu();
    void productManagementMenu();
    void expenseMenu();
    void adminMenu();
    void workerMenu();

public:
    POS();
    ~POS();
    void run();
};

#endif // POS_H
