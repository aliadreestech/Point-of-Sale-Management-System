#ifndef EXPENSE_H
#define EXPENSE_H

#include <string>
using namespace std;

// ==================== EXPENSE NODE (Linked List) ====================
// Dukaan ke kharche track karne ke liye: rent, bijli, staff salary, etc.

struct Expense {
    int    id;
    string category;   // e.g. "Rent", "Bijli", "Salary"
    string description;
    float  amount;
    string date;
    string addedBy;    // worker/admin name
    Expense* next;

    Expense(int i, string cat, string desc, float amt, string dt, string by)
        : id(i), category(cat), description(desc), amount(amt), date(dt), addedBy(by), next(nullptr) {}
};

#endif // EXPENSE_H
