#ifndef UTILITY_H
#define UTILITY_H

/*
=================================================
   ShopPoint - Utility Functions
   Small helpers: date, screen clearing, formatting
=================================================
*/

#include <string>
using namespace std;

string getTodayDate();
void   clearScreen();
void   pressEnter();
void   line(char c = '=', int w = 50);
void   header(string title);

#endif // UTILITY_H
