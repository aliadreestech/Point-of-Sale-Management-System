#ifndef PRODUCT_H
#define PRODUCT_H

#include <string>
using namespace std;

// ==================== PRODUCT NODE ====================

struct Product {
    int    id;
    string name;
    float  cost;
    float  price;
    float  tax;
    int    quantity;
    string supplier;
    string date;
    Product* next;

    Product(int i, string n, float c, float p, float t, int q, string s, string d)
        : id(i), name(n), cost(c), price(p), tax(t), quantity(q), supplier(s), date(d), next(nullptr) {}
};

// ==================== STOCK ALERT STACK ====================
// Jab bhi stock 5 ya kam ho, alert stack pe push hota hai
// Admin "Check Alerts" se pop karke sab dekhe (LIFO order)

struct StockAlert {
    string productName;
    int remainingQty;
    string date;
    StockAlert* next;

    StockAlert()
        : productName(""),
          remainingQty(0),
          date(""),
          next(nullptr) {}

    StockAlert(string pn, int rq, string dt)
        : productName(pn),
          remainingQty(rq),
          date(dt),
          next(nullptr) {}
};

#endif // PRODUCT_H
