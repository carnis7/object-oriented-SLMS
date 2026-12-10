#pragma once
#include "Book.h"
#include "Library.h"
#include <string>
using namespace std;

int readInt(string prompt, int min, int max);
string readLine(string prompt);
void printBook(Book* book);
void searchBooks(Library& lib);
