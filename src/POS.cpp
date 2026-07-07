#include "POS.h"
#include <fstream>
#include <iomanip>
#include <iostream>

// ==================== FILE: USERS ====================

void POS::saveUsers() {
    ofstream f("users.txt");
    User* t = uHead;
    while (t) {
        f << t->id       << "|"
          << t->name     << "|"
          << t->username << "|"
          << t->password << "|"
          << t->role     << "\n";
        t = t->next;
    }
    f.close();
}

void POS::loadUsers() {
    ifstream f("users.txt");
    if (!f.is_open()) {
        addUserNode(1, "Admin", "admin", "admin123", "admin");
        nextUID = 2;
        saveUsers();
        return;
    }
    string ln;
    nextUID = 1;
    while (getline(f, ln)) {
        if (ln.empty()) continue;
        size_t p1 = ln.find('|');
        size_t p2 = ln.find('|', p1+1);
        size_t p3 = ln.find('|', p2+1);
        size_t p4 = ln.find('|', p3+1);
        int    id   = stoi(ln.substr(0, p1));
        string name = ln.substr(p1+1, p2-p1-1);
        string un   = ln.substr(p2+1, p3-p2-1);
        string pw   = ln.substr(p3+1, p4-p3-1);
        string role = ln.substr(p4+1);
        addUserNode(id, name, un, pw, role);
        if (id >= nextUID) nextUID = id + 1;
    }
    f.close();
}

// ==================== FILE: PRODUCTS ====================

void POS::saveProducts() {
    ofstream f("products.txt");
    Product* t = pHead;
    while (t) {
        f << t->id       << "|"
          << t->name     << "|"
          << t->cost     << "|"
          << t->price    << "|"
          << t->tax      << "|"
          << t->quantity << "|"
          << t->supplier << "|"
          << t->date     << "\n";
        t = t->next;
    }
    f.close();
}

void POS::loadProducts() {
    ifstream f("products.txt");
    if (!f.is_open()) return;
    string ln;
    nextPID = 1;
    while (getline(f, ln)) {
        if (ln.empty()) continue;
        size_t p1 = ln.find('|');
        size_t p2 = ln.find('|', p1+1);
        size_t p3 = ln.find('|', p2+1);
        size_t p4 = ln.find('|', p3+1);
        size_t p5 = ln.find('|', p4+1);
        size_t p6 = ln.find('|', p5+1);
        size_t p7 = ln.find('|', p6+1);
        int    id   = stoi(ln.substr(0, p1));
        string nm   = ln.substr(p1+1, p2-p1-1);
        float  cost = stof(ln.substr(p2+1, p3-p2-1));
        float  pr   = stof(ln.substr(p3+1, p4-p3-1));
        float  tax  = stof(ln.substr(p4+1, p5-p4-1));
        int    qty  = stoi(ln.substr(p5+1, p6-p5-1));
        string sup  = ln.substr(p6+1, p7-p6-1);
        string dt   = ln.substr(p7+1);
        addProductNode(id, nm, cost, pr, tax, qty, sup, dt);
        if (id >= nextPID) nextPID = id + 1;
    }
    f.close();
}

// ==================== FILE: SALES ====================

void POS::saveSales() {
    ofstream f("sales.txt");
    Sale* t = sHead;
    while (t) {
        f << t->id       << "|"
          << t->customer << "|"
          << t->product  << "|"
          << t->qty      << "|"
          << t->total    << "|"
          << t->date     << "|"
          << t->payment  << "|"
          << t->worker   << "\n";
        t = t->next;
    }
    f.close();
}

void POS::loadSales() {
    ifstream f("sales.txt");
    if (!f.is_open()) return;
    string ln;
    nextSID = 1;
    while (getline(f, ln)) {
        if (ln.empty()) continue;
        size_t p1 = ln.find('|');
        size_t p2 = ln.find('|', p1+1);
        size_t p3 = ln.find('|', p2+1);
        size_t p4 = ln.find('|', p3+1);
        size_t p5 = ln.find('|', p4+1);
        size_t p6 = ln.find('|', p5+1);
        size_t p7 = ln.find('|', p6+1);
        int    id  = stoi(ln.substr(0, p1));
        string cu  = ln.substr(p1+1, p2-p1-1);
        string pr  = ln.substr(p2+1, p3-p2-1);
        int    qty = stoi(ln.substr(p3+1, p4-p3-1));
        float  tot = stof(ln.substr(p4+1, p5-p4-1));
        string dt  = ln.substr(p5+1, p6-p5-1);
        string pay = ln.substr(p6+1, p7-p6-1);
        string wrk = ln.substr(p7+1);
        addSaleNode(id, cu, pr, qty, tot, dt, pay, wrk);
        if (id >= nextSID) nextSID = id + 1;
    }
    f.close();
}

// ==================== FILE: EXPENSES ====================

void POS::saveExpenses() {
    ofstream f("expenses.txt");
    Expense* t = eHead;
    while (t) {
        f << t->id          << "|"
          << t->category    << "|"
          << t->description << "|"
          << t->amount      << "|"
          << t->date        << "|"
          << t->addedBy     << "\n";
        t = t->next;
    }
    f.close();
}

void POS::loadExpenses() {
    ifstream f("expenses.txt");
    if (!f.is_open()) return;
    string ln;
    nextEID = 1;
    while (getline(f, ln)) {
        if (ln.empty()) continue;
        size_t p1 = ln.find('|');
        size_t p2 = ln.find('|', p1+1);
        size_t p3 = ln.find('|', p2+1);
        size_t p4 = ln.find('|', p3+1);
        size_t p5 = ln.find('|', p4+1);
        int    id   = stoi(ln.substr(0, p1));
        string cat  = ln.substr(p1+1, p2-p1-1);
        string desc = ln.substr(p2+1, p3-p2-1);
        float  amt  = stof(ln.substr(p3+1, p4-p3-1));
        string dt   = ln.substr(p4+1, p5-p4-1);
        string by   = ln.substr(p5+1);
        addExpenseNode(id, cat, desc, amt, dt, by);
        if (id >= nextEID) nextEID = id + 1;
    }
    f.close();
}

// ==================== NODE HELPERS ====================

void POS::addUserNode(int id, string n, string u, string p, string r) {
    User* node = new User(id, n, u, p, r);
    node->next = uHead;
    uHead = node;
}

void POS::addProductNode(int id, string n, float c, float p, float t, int q, string s, string d) {
    Product* node = new Product(id, n, c, p, t, q, s, d);
    node->next = pHead;
    pHead = node;
}

void POS::addSaleNode(int id, string c, string p, int q, float t, string d, string pay, string w) {
    Sale* node = new Sale(id, c, p, q, t, d, pay, w);
    node->next = sHead;
    sHead = node;
}

void POS::addExpenseNode(int id, string cat, string desc, float amt, string dt, string by) {
    Expense* node = new Expense(id, cat, desc, amt, dt, by);
    node->next = eHead;
    eHead = node;
}

// Stock Alert Stack - push
void POS::pushAlert(string pname, int qty) {
    StockAlert* node = new StockAlert(pname, qty, getTodayDate());
    node->next = alertTop;
    alertTop = node;
}

// Stock Alert Stack - pop (returns false if empty)
bool POS::popAlert(StockAlert& out) {
    if (!alertTop) return false;
    out = *alertTop;
    StockAlert* tmp = alertTop;
    alertTop = alertTop->next;
    delete tmp;
    return true;
}

// ==================== FIND HELPERS ====================

User* POS::findUser(string uname) {
    User* t = uHead;
    while (t) { if (t->username == uname) return t; t = t->next; }
    return nullptr;
}

Product* POS::findProduct(string name) {
    Product* t = pHead;
    while (t) { if (t->name == name) return t; t = t->next; }
    return nullptr;
}

// ==================== AUTH ====================

bool POS::login() {
    header("SHOPPOINT POS - LOGIN");
    string u, p;
    cout << "  Username : "; cin >> u;
    cout << "  Password : "; cin >> p;
    User* found = uHead;
    while (found) {
        if (found->username == u && found->password == p) {
            currentUser = found;
            cout << "\n  Welcome, " << found->name << "! (" << found->role << ")\n";
            pressEnter();
            return true;
        }
        found = found->next;
    }
    cout << "\n  Username ya password galat hai!\n";
    pressEnter();
    return false;
}

// ==================== ADMIN: WORKER MANAGEMENT ====================

void POS::addWorker() {
    header("NAYA WORKER ADD KARO");
    string n, u, p;
    cin.ignore();
    cout << "  Naam     : "; getline(cin, n);
    cout << "  Username : "; cin >> u;
    if (findUser(u)) {
        cout << "\n  Yeh username pehle se exist karta hai!\n";
        pressEnter(); return;
    }
    cout << "  Password : "; cin >> p;
    addUserNode(nextUID++, n, u, p, "worker");
    saveUsers();
    cout << "\n  Worker '" << n << "' add ho gaya!\n";
    pressEnter();
}

void POS::viewWorkers() {
    header("TAMAM WORKERS");
    cout << left
         << setw(5)  << "ID"
         << setw(18) << "Naam"
         << setw(16) << "Username"
         << setw(10) << "Role"
         << "\n";
    line('-');
    User* t = uHead;
    bool found = false;
    while (t) {
        cout << left
             << setw(5)  << t->id
             << setw(18) << t->name
             << setw(16) << t->username
             << setw(10) << t->role
             << "\n";
        found = true;
        t = t->next;
    }
    if (!found) cout << "  Koi user nahi mila.\n";
    pressEnter();
}

void POS::deleteWorker() {
    header("WORKER DELETE KARO");
    viewWorkers();
    cout << "Delete karne wale ka username : ";
    string u; cin >> u;
    if (u == "admin") {
        cout << "\n  Admin ko delete nahi kar sakte!\n";
        pressEnter(); return;
    }
    User* t = uHead;
    User* prev = nullptr;
    while (t) {
        if (t->username == u) {
            if (prev) prev->next = t->next;
            else       uHead = t->next;
            string name = t->name;
            delete t;
            saveUsers();
            cout << "\n  Worker '" << name << "' delete ho gaya!\n";
            pressEnter(); return;
        }
        prev = t; t = t->next;
    }
    cout << "\n  Username nahi mila!\n";
    pressEnter();
}

void POS::changeWorkerPassword() {
    header("PASSWORD BADLO");
    cout << "Username : "; string u; cin >> u;
    User* usr = findUser(u);
    if (!usr) { cout << "\n  User nahi mila!\n"; pressEnter(); return; }
    cout << "Naya Password : "; string p; cin >> p;
    usr->password = p;
    saveUsers();
    cout << "\n  Password badal gaya!\n";
    pressEnter();
}

// ==================== PRODUCT MANAGEMENT ====================

void POS::addProduct() {
    header("NAYA PRODUCT ADD KARO");
    cin.ignore();
    string n, s, d;
    float c, p, t;
    int q;
    cout << "  Naam       : "; getline(cin, n);
    cout << "  Cost Price : "; cin >> c;
    cout << "  Sale Price : "; cin >> p;
    cout << "  Tax (%)    : "; cin >> t;
    cout << "  Quantity   : "; cin >> q;
    cin.ignore();
    cout << "  Supplier   : "; getline(cin, s);
    cout << "  Date (YYYY-MM-DD) [Enter=aaj] : "; getline(cin, d);
    if (d.empty()) d = getTodayDate();
    addProductNode(nextPID++, n, c, p, t, q, s, d);
    saveProducts();
    cout << "\n  Product '" << n << "' add ho gaya!\n";
    pressEnter();
}

void POS::updateProduct() {
    header("PRODUCT UPDATE KARO");
    viewProducts(false);
    cin.ignore();
    cout << "Product naam likho : "; string name; getline(cin, name);
    Product* pr = findProduct(name);
    if (!pr) { cout << "\n  Product nahi mila!\n"; pressEnter(); return; }
    cout << "\n  1. Price badlo\n  2. Quantity add karo\n  3. Dono\n  Choice : ";
    int ch; cin >> ch;
    if (ch == 1 || ch == 3) { cout << "  Naya Price : "; cin >> pr->price; }
    if (ch == 2 || ch == 3) { cout << "  Kitni Qty add karein : "; int q; cin >> q; pr->quantity += q; }
    saveProducts();
    cout << "\n  Product update ho gaya!\n";
    pressEnter();
}

void POS::deleteProduct() {
    header("PRODUCT DELETE KARO");
    viewProducts(false);
    cin.ignore();
    cout << "Product naam : "; string name; getline(cin, name);
    Product* t = pHead;
    Product* prev = nullptr;
    while (t) {
        if (t->name == name) {
            if (prev) prev->next = t->next;
            else       pHead = t->next;
            delete t;
            saveProducts();
            cout << "\n  Product delete ho gaya!\n";
            pressEnter(); return;
        }
        prev = t; t = t->next;
    }
    cout << "\n  Product nahi mila!\n";
    pressEnter();
}

void POS::viewProducts(bool pause) {
    header("PRODUCTS LIST");
    cout << left
         << setw(5)  << "ID"
         << setw(22) << "Naam"
         << setw(10) << "Cost"
         << setw(10) << "Price"
         << setw(8)  << "Tax%"
         << setw(8)  << "Stock"
         << setw(16) << "Supplier"
         << "\n";
    line('-');
    Product* t = pHead;
    if (!t) cout << "  Koi product nahi.\n";
    while (t) {
        cout << left
             << setw(5)  << t->id
             << setw(22) << t->name
             << setw(10) << fixed << setprecision(0) << t->cost
             << setw(10) << t->price
             << setw(8)  << t->tax
             << setw(8)  << t->quantity
             << setw(16) << t->supplier
             << "\n";
        t = t->next;
    }
    if (pause) pressEnter();
}

// ==================== EXPENSE MANAGEMENT ====================

void POS::addExpense() {
    header("KHARCHA ADD KARO");
    cin.ignore();
    string cat, desc, dt;
    float amt;
    cout << "  Category (Rent/Bijli/Salary/Other) : "; getline(cin, cat);
    cout << "  Description                        : "; getline(cin, desc);
    cout << "  Amount (Rs)                        : "; cin >> amt;
    cin.ignore();
    cout << "  Date [Enter=aaj]                   : "; getline(cin, dt);
    if (dt.empty()) dt = getTodayDate();

    addExpenseNode(nextEID++, cat, desc, amt, dt, currentUser->name);
    saveExpenses();
    cout << "\n  Kharcha Rs " << fixed << setprecision(2) << amt << " add ho gaya!\n";
    pressEnter();
}

void POS::viewExpenses() {
    header("TAMAM KHARCHE");
    cout << left
         << setw(5)  << "ID"
         << setw(12) << "Category"
         << setw(22) << "Description"
         << setw(10) << "Amount"
         << setw(12) << "Date"
         << setw(14) << "Added By"
         << "\n";
    line('-');
    Expense* t = eHead;
    float total = 0;
    int count = 0;
    while (t) {
        cout << left
             << setw(5)  << t->id
             << setw(12) << t->category
             << setw(22) << t->description
             << setw(10) << fixed << setprecision(0) << t->amount
             << setw(12) << t->date
             << setw(14) << t->addedBy
             << "\n";
        total += t->amount;
        count++;
        t = t->next;
    }
    if (count == 0) cout << "  Koi kharcha nahi.\n";
    else {
        line('-');
        cout << "  Total " << count << " kharche | Total: Rs "
             << fixed << setprecision(2) << total << "\n";
    }
    pressEnter();
}

// ==================== MULTI-ITEM CART SALE ====================
// Cart linked list build karo, phir ek saath confirm karo

void POS::cartSale() {
    header("CART SALE (MULTIPLE PRODUCTS)");

    // Cart ki linked list
    CartItem* cartHead = nullptr;
    float     grandTotal = 0;
    string    customer, payment, date;

    cin.ignore();
    cout << "  Customer Naam : "; getline(cin, customer);
    cout << "  Tarikh [Enter=aaj] : "; getline(cin, date);
    if (date.empty()) date = getTodayDate();

    // Items add karo loop mein
    int addMore = 1;
    while (addMore == 1) {
        // Available products dikhao
        cout << "\n";
        line('-');
        cout << left
             << setw(22) << "Naam"
             << setw(10) << "Price"
             << setw(8)  << "Stock"
             << "\n";
        line('-');
        Product* t = pHead;
        while (t) {
            if (t->quantity > 0)
                cout << left
                     << setw(22) << t->name
                     << setw(10) << fixed << setprecision(0) << t->price
                     << setw(8)  << t->quantity
                     << "\n";
            t = t->next;
        }
        line('-');

        string pname;
        int qty;
        cout << "  Product Naam : "; getline(cin, pname);
        Product* pr = findProduct(pname);
        if (!pr) { cout << "  Product nahi mila, dobara try karo.\n"; continue; }
        if (pr->quantity <= 0) { cout << "  Stock nahi hai!\n"; continue; }

        cout << "  Quantity     : "; cin >> qty;
        cin.ignore();
        if (qty <= 0 || qty > pr->quantity) {
            cout << "  Galat quantity! (Available: " << pr->quantity << ")\n";
            continue;
        }

        float sub  = pr->price * qty;
        float tax  = sub * pr->tax / 100.0f;
        float ltot = sub + tax;

        // Cart mein add karo (prepend)
        CartItem* ci = new CartItem(pr->name, qty, pr->price, pr->tax, ltot);
        ci->next = cartHead;
        cartHead = ci;
        grandTotal += ltot;

        cout << "  '" << pr->name << "' x" << qty
             << " = Rs " << fixed << setprecision(2) << ltot << " added.\n";
        cout << "  Aur product add karein? (1=Haan / 0=Nahi) : "; cin >> addMore;
        cin.ignore();
    }

    if (!cartHead) {
        cout << "\n  Cart khaali hai. Sale cancel.\n";
        pressEnter(); return;
    }

    // Payment method
    cout << "\n  Payment Method\n";
    cout << "    1. Cash\n    2. Card\n    3. Online\n    4. Udhaar\n";
    cout << "  Choice : "; int pc; cin >> pc;
    cin.ignore();
    if (pc==1) payment="Cash";
    else if (pc==2) payment="Card";
    else if (pc==3) payment="Online";
    else payment="Udhaar";

    // Receipt dikhao
    cout << "\n";
    line('-');
    cout << "  CART RECEIPT\n";
    line('-');
    cout << "  Customer : " << customer << "\n\n";
    cout << left
         << setw(22) << "Product"
         << setw(6)  << "Qty"
         << setw(10) << "Rate"
         << setw(8)  << "Tax%"
         << setw(10) << "Total"
         << "\n";
    line('-', 56);
    CartItem* ci = cartHead;
    while (ci) {
        cout << left
             << setw(22) << ci->productName
             << setw(6)  << ci->qty
             << setw(10) << fixed << setprecision(0) << ci->unitPrice
             << setw(8)  << ci->taxPct
             << setw(10) << fixed << setprecision(2) << ci->lineTotal
             << "\n";
        ci = ci->next;
    }
    line('-', 56);
    cout << "  GRAND TOTAL : Rs " << fixed << setprecision(2) << grandTotal << "\n";
    cout << "  Payment     : " << payment << "\n";
    line('-', 56);
    cout << "  Confirm? (1=Haan / 0=Nahi) : ";
    int confirm; cin >> confirm;
    cin.ignore();

    if (confirm != 1) {
        // Free cart memory
        while (cartHead) {
            CartItem* tmp = cartHead;
            cartHead = cartHead->next;
            delete tmp;
        }
        cout << "\n  Sale cancel.\n";
        pressEnter(); return;
    }

    // Confirm hua: stock ghatao, sale records banao, alerts push karo
    ci = cartHead;
    while (ci) {
        Product* pr = findProduct(ci->productName);
        if (pr) {
            pr->quantity -= ci->qty;
            // Agar stock 5 ya kam raha to alert push karo
            if (pr->quantity <= 5)
                pushAlert(pr->name, pr->quantity);

            addSaleNode(nextSID++, customer, pr->name, ci->qty,
                        ci->lineTotal, date, payment, currentUser->name);
        }
        ci = ci->next;
    }

    saveProducts();
    saveSales();

    // Cart memory free
    while (cartHead) {
        CartItem* tmp = cartHead;
        cartHead = cartHead->next;
        delete tmp;
    }

    cout << "\n  Cart sale complete! Grand Total: Rs "
         << fixed << setprecision(2) << grandTotal << "\n";
    pressEnter();
}

// ==================== STOCK ALERT STACK VIEWER ====================

void POS::checkStockAlerts() {
    header("STOCK ALERTS (LIFO STACK)");

    if (!alertTop) {
        cout << "  Koi pending alert nahi. Sab theek hai!\n";
        pressEnter(); return;
    }

    cout << "  In products ka stock kam hua (recent pehle):\n\n";
    cout << left
         << setw(22) << "Product"
         << setw(10) << "Bacha Qty"
         << setw(12) << "Alert Date"
         << "\n";
    line('-');

    int count = 0;
    StockAlert out;
    // Saare alerts pop karke dikhao
    while (popAlert(out)) {
        cout << left
             << setw(22) << out.productName
             << setw(10) << out.remainingQty
             << setw(12) << out.date
             << "\n";
        count++;
    }
    line('-');
    cout << "  Total " << count << " alerts clear ho gaye.\n";
    pressEnter();
}

// ==================== SALES ====================

void POS::sellProduct() {
    header("SINGLE PRODUCT SALE");
    cout << left
         << setw(5)  << "ID"
         << setw(22) << "Naam"
         << setw(10) << "Price"
         << setw(8)  << "Stock"
         << "\n";
    line('-');
    Product* t = pHead;
    bool any = false;
    while (t) {
        if (t->quantity > 0) {
            cout << left
                 << setw(5)  << t->id
                 << setw(22) << t->name
                 << setw(10) << fixed << setprecision(0) << t->price
                 << setw(8)  << t->quantity
                 << "\n";
            any = true;
        }
        t = t->next;
    }
    if (!any) { cout << "\n  Stock khatam hai!\n"; pressEnter(); return; }

    line('-');
    cin.ignore();
    string customer, pname, date, payment;
    cout << "\n  Customer Naam   : "; getline(cin, customer);
    cout << "  Product Naam    : "; getline(cin, pname);

    Product* pr = findProduct(pname);
    if (!pr) { cout << "\n  Product nahi mila!\n"; pressEnter(); return; }
    if (pr->quantity <= 0) { cout << "\n  Stock nahi hai!\n"; pressEnter(); return; }

    int qty;
    cout << "  Quantity        : "; cin >> qty;
    if (qty <= 0 || qty > pr->quantity) {
        cout << "\n  Galat quantity! (Available: " << pr->quantity << ")\n";
        pressEnter(); return;
    }
    cin.ignore();
    cout << "  Tarikh [Enter=aaj]: "; getline(cin, date);
    if (date.empty()) date = getTodayDate();

    cout << "  Payment Method\n";
    cout << "    1. Cash\n    2. Card\n    3. Online\n    4. Udhaar\n";
    cout << "  Choice : "; int pc; cin >> pc;
    if (pc==1) payment="Cash";
    else if (pc==2) payment="Card";
    else if (pc==3) payment="Online";
    else payment="Udhaar";

    float subtotal = pr->price * qty;
    float taxAmt   = subtotal * pr->tax / 100.0f;
    float total    = subtotal + taxAmt;

    cout << "\n";
    line('-');
    cout << "  RECEIPT PREVIEW\n";
    line('-');
    cout << "  Customer  : " << customer << "\n";
    cout << "  Product   : " << pr->name  << "\n";
    cout << "  Qty       : " << qty        << "\n";
    cout << "  Rate      : Rs " << fixed << setprecision(2) << pr->price << "\n";
    if (pr->tax > 0)
        cout << "  Tax (" << pr->tax << "%) : Rs " << taxAmt << "\n";
    cout << "  Total     : Rs " << total   << "\n";
    cout << "  Payment   : " << payment    << "\n";
    line('-');
    cout << "  Confirm? (1=Haan / 0=Nahi) : ";
    int c; cin >> c;
    if (c != 1) { cout << "\n  Sale cancel.\n"; pressEnter(); return; }

    pr->quantity -= qty;

    // Stock alert push
    if (pr->quantity <= 5)
        pushAlert(pr->name, pr->quantity);

    addSaleNode(nextSID++, customer, pr->name, qty, total, date, payment, currentUser->name);
    saveProducts();
    saveSales();
    cout << "\n  Sale ho gayi! Total: Rs " << fixed << setprecision(2) << total << "\n";
    pressEnter();
}

void POS::viewSales(bool onlyMine) {
    if (onlyMine) header("MERI SALES");
    else          header("TAMAM SALES");

    cout << left
         << setw(5)  << "ID"
         << setw(18) << "Customer"
         << setw(20) << "Product"
         << setw(6)  << "Qty"
         << setw(10) << "Total"
         << setw(10) << "Payment"
         << setw(14) << "Worker"
         << setw(12) << "Tarikh"
         << "\n";
    line('-');

    Sale* t = sHead;
    float grandTotal = 0;
    int count = 0;
    while (t) {
        if (!onlyMine || t->worker == currentUser->name) {
            cout << left
                 << setw(5)  << t->id
                 << setw(18) << t->customer
                 << setw(20) << t->product
                 << setw(6)  << t->qty
                 << setw(10) << fixed << setprecision(0) << t->total
                 << setw(10) << t->payment
                 << setw(14) << t->worker
                 << setw(12) << t->date
                 << "\n";
            grandTotal += t->total;
            count++;
        }
        t = t->next;
    }
    if (count == 0) cout << "  Koi sale nahi.\n";
    else {
        line('-');
        cout << "  Total " << count << " sales | Grand Total: Rs "
             << fixed << setprecision(2) << grandTotal << "\n";
    }
    pressEnter();
}

// ==================== REPORT ====================

void POS::profitReport() {
    header("MUNAFA / NUKSAN REPORT");

    // Revenue & cost from sales
    float totalRevenue = 0, totalCost = 0;
    int   totalItems = 0;
    Sale* s = sHead;
    while (s) {
        Product* pr = findProduct(s->product);
        if (pr) {
            totalRevenue += s->total;
            totalCost    += pr->cost * s->qty;
            totalItems   += s->qty;
        }
        s = s->next;
    }

    // Total expenses bhi minus karo
    float totalExpenses = 0;
    Expense* e = eHead;
    while (e) { totalExpenses += e->amount; e = e->next; }

    float grossProfit = totalRevenue - totalCost;
    float netProfit   = grossProfit  - totalExpenses;

    cout << "  Total Items Beche    : " << totalItems << "\n";
    cout << "  Total Revenue        : Rs " << fixed << setprecision(2) << totalRevenue   << "\n";
    cout << "  Total Cost (COGS)    : Rs " << totalCost      << "\n";
    cout << "  Gross Profit         : Rs " << grossProfit     << "\n";
    cout << "  Total Kharche        : Rs " << totalExpenses   << "\n";
    line('-');
    if (netProfit >= 0)
        cout << "  NET MUNAFA           : Rs " << netProfit << "\n";
    else
        cout << "  NET NUKSAN           : Rs " << netProfit << "\n";
    line('-');

    // Low stock
    cout << "\n  [!] KAM STOCK PRODUCTS:\n";
    Product* t = pHead;
    bool any = false;
    while (t) {
        if (t->quantity <= 5) {
            cout << "      - " << t->name << " (sirf " << t->quantity << " bacha)\n";
            any = true;
        }
        t = t->next;
    }
    if (!any) cout << "      Sab theek hai!\n";

    pressEnter();
}

// ==================== MENUS ====================

void POS::workerManagementMenu() {
    int ch;
    do {
        header("WORKER MANAGEMENT");
        cout << "  1. Tamam Workers Dekho\n";
        cout << "  2. Naya Worker Add Karo\n";
        cout << "  3. Worker Delete Karo\n";
        cout << "  4. Worker Password Badlo\n";
        cout << "  0. Wapas\n";
        line('-');
        cout << "  Choice : "; cin >> ch;
        if      (ch == 1) viewWorkers();
        else if (ch == 2) addWorker();
        else if (ch == 3) deleteWorker();
        else if (ch == 4) changeWorkerPassword();
    } while (ch != 0);
}

void POS::productManagementMenu() {
    int ch;
    do {
        header("PRODUCT MANAGEMENT");
        cout << "  1. Products Dekho\n";
        cout << "  2. Naya Product Add Karo\n";
        cout << "  3. Product Update Karo\n";
        cout << "  4. Product Delete Karo\n";
        cout << "  0. Wapas\n";
        line('-');
        cout << "  Choice : "; cin >> ch;
        if      (ch == 1) viewProducts();
        else if (ch == 2) addProduct();
        else if (ch == 3) updateProduct();
        else if (ch == 4) deleteProduct();
    } while (ch != 0);
}

// Expense sub-menu
void POS::expenseMenu() {
    int ch;
    do {
        header("KHARCHE MANAGE KARO");
        cout << "  1. Tamam Kharche Dekho\n";
        cout << "  2. Naya Kharcha Add Karo\n";
        cout << "  0. Wapas\n";
        line('-');
        cout << "  Choice : "; cin >> ch;
        if      (ch == 1) viewExpenses();
        else if (ch == 2) addExpense();
    } while (ch != 0);
}

void POS::adminMenu() {
    int ch;
    do {
        header("ADMIN PANEL - " + currentUser->name);
        cout << "  1. Products Manage Karo\n";
        cout << "  2. Workers Manage Karo\n";
        cout << "  3. Single Product Sale\n";
        cout << "  4. Cart Sale (Multiple Products)\n";
        cout << "  5. Tamam Sales Dekho\n";
        cout << "  6. Kharche Manage Karo\n";
        cout << "  7. Munafa / Nuksan Report\n";
        cout << "  8. Stock Alerts Check Karo\n";
        cout << "  0. Logout\n";
        line('-');
        cout << "  Choice : "; cin >> ch;
        if      (ch == 1) productManagementMenu();
        else if (ch == 2) workerManagementMenu();
        else if (ch == 3) sellProduct();
        else if (ch == 4) cartSale();
        else if (ch == 5) viewSales(false);
        else if (ch == 6) expenseMenu();
        else if (ch == 7) profitReport();
        else if (ch == 8) checkStockAlerts();
    } while (ch != 0);
}

void POS::workerMenu() {
    int ch;
    do {
        header("WORKER PANEL - " + currentUser->name);
        cout << "  1. Products Dekho\n";
        cout << "  2. Single Product Sale\n";
        cout << "  3. Cart Sale (Multiple Products)\n";
        cout << "  4. Meri Sales Dekho\n";
        cout << "  0. Logout\n";
        line('-');
        cout << "  Choice : "; cin >> ch;
        if      (ch == 1) viewProducts();
        else if (ch == 2) sellProduct();
        else if (ch == 3) cartSale();
        else if (ch == 4) viewSales(true);
    } while (ch != 0);
}

// ==================== CONSTRUCTOR / DESTRUCTOR ====================

POS::POS() : uHead(nullptr), pHead(nullptr), sHead(nullptr),
             eHead(nullptr), alertTop(nullptr),
             nextUID(1), nextPID(1), nextSID(1), nextEID(1),
             currentUser(nullptr) {
    loadUsers();
    loadProducts();
    loadSales();
    loadExpenses();
}

POS::~POS() {
    User*    u = uHead; while (u) { User*    n=u->next; delete u; u=n; }
    Product* p = pHead; while (p) { Product* n=p->next; delete p; p=n; }
    Sale*    s = sHead; while (s) { Sale*    n=s->next; delete s; s=n; }
    Expense* e = eHead; while (e) { Expense* n=e->next; delete e; e=n; }
    while (alertTop) { StockAlert* n=alertTop->next; delete alertTop; alertTop=n; }
}

// ==================== MAIN RUN LOOP ====================

void POS::run() {
    int attempts;
    do {
        clearScreen();
        header("SHOPPOINT - POINT OF SALE");
        cout << "  Dukaan ka poora hisaab kitaab\n\n";
        attempts = 0;
        while (attempts < 3) {
            if (login()) break;
            attempts++;
            if (attempts < 3)
                cout << "  Dubara try karo (" << 3-attempts << " chances baaki)\n\n";
        }
        if (!currentUser) {
            cout << "\n  3 baar galat try kiya. Program band ho raha hai.\n";
            return;
        }
        if (currentUser->role == "admin") adminMenu();
        else                              workerMenu();

        currentUser = nullptr;
        cout << "\n  Logout ho gaye. Dubara login karein? (1=Haan / 0=Nahi) : ";
        int again; cin >> again;
        if (again != 1) break;
    } while (true);

    cout << "\n  ShopPoint band ho gaya. Allah Hafiz!\n\n";
}
