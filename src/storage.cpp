// storage.cpp

// Coded by Ammanuel Gerena
// reads and writes the data.db log file

#include "storage.h"

#include <cstdio>
#include <fstream>

using namespace std;

// addsline to the end of data.db
void appendToLog(const string& line) {
  FILE* file = fopen("data.db", "a");

  // couldn't open the file
  if (file == nullptr) {
    return;
  }
  fprintf(file, "%s\n", line.c_str());

  fclose(file);
}

// returns every line currently saved in data.db
vector<string> readLog() {
  vector<string> lines;

  // if the file doesn't exist yet, nothing is read
  ifstream file("data.db");
  string line;

  while (getline(file, line)) {
    if (line != "") {
      lines.push_back(line);
    }
  }
  return lines;
}