// storage.h

// Coded by Ammanuel Gerena
// reads and writes the data.db log file

#ifndef STORAGE_H
#define STORAGE_H

#include <string>
#include <vector>

using namespace std;

// adds line to the end of data.db
void appendToLog(const string& line);

// returns every line currently saved
vector<string> readLog();

#endif