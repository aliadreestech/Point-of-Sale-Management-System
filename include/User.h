#ifndef USER_H
#define USER_H

#include <string>
using namespace std;

// ==================== USER NODE ====================

struct User {
    int    id;
    string name;
    string username;
    string password;
    string role;
    User*  next;

    User(int i, string n, string u, string p, string r)
        : id(i), name(n), username(u), password(p), role(r), next(nullptr) {}
};

#endif // USER_H
