#ifndef SALE_H
#define SALE_H

#include <string>
using namespace std;

// ==================== SALE NODE ====================

struct Sale {
    int    id;
    string customer;
    string product;
    int    qty;
    float  total;
    string date;
    string payment;
    string worker;
    Sale*  next;

    Sale(int i, string c, string p, int q, float t, string d, string pay, string w)
        : id(i), customer(c), product(p), qty(q), total(t), date(d), payment(pay), worker(w), next(nullptr) {}
};

// ==================== CART ITEM NODE (Linked List) ====================
// Ek sale mein multiple products add karne ke liye temporary cart

struct CartItem {
    string productName;
    int    qty;
    float  unitPrice;
    float  taxPct;
    float  lineTotal;  // price*qty + tax
    CartItem* next;

    CartItem(string pn, int q, float up, float tp, float lt)
        : productName(pn), qty(q), unitPrice(up), taxPct(tp), lineTotal(lt), next(nullptr) {}
};

#endif // SALE_H
