#include "Utility.h"
#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <ctime>
using namespace std;

string getTodayDate() {
    time_t t = time(0);
    tm* now = localtime(&t);
    char buf[20];
    sprintf(buf, "%04d-%02d-%02d", now->tm_year+1900, now->tm_mon+1, now->tm_mday);
    return string(buf);
}

void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void pressEnter() {
    cout << "\nEnter dabao jari rakhne ke liye...";
    cin.ignore();
    cin.get();
}

void line(char c, int w) {
    cout << string(w, c) << "\n";
}

void header(string title) {
    cout << "\n";
    line('=');
    int pad = (50 - (int)title.length()) / 2;
    cout << string(pad, ' ') << title << "\n";
    line('=');
    cout << "\n";
}
