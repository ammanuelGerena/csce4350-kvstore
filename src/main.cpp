// main.cpp

// Coded by Ammanuel Gerena
//  A command line interface.  Reading from STDIN, Writing from STDOUT

#include <algorithm>
#include <cctype>
#include <iostream>
#include <sstream>
#include <string>

#include "index.h"
#include "storage.h"

using namespace std;

// converts the string to all upperCase
string upperCase(string text) {
  for (int i = 0; i < text.size(); i++) {
    text[i] = static_cast<char>(toupper(static_cast<unsigned char>(text[i])));
  }
  return text;
}

// splits a line at its first space
void readCommand(string line, string& command, string& rest) {
  command = line;
  rest = "";

  int space = line.find(' ');

  if (space != -1) {
    command = line.substr(0, space);
    rest = line.substr(space + 1);
  }
  command = upperCase(command);
}

// SET command (stores a value and prints OK)
void setCommand(Index& index, string rest) {
  int split = rest.find(' ');
  if (split == -1) {
    cout << "ERR usage: SET <key> <value>" << endl;
    return;
  }
  string key = rest.substr(0, split);
  string value = rest.substr(split + 1);
  index.Set(key, value);
  appendToLog("SET " + key + " " + value);
  cout << "OK" << endl;
}

// GET command (prints the value, or an empty line)
void getCommand(Index& index, string rest) {
  string value;
  if (index.Get(rest, value)) {
    cout << value << endl;
  } else {
    cout << endl;
  }
}

void delCommand(Index& index, string rest) {
  if (index.Remove(rest)) {
    appendToLog("DEL " + rest);
    cout << "1" << endl;
  } else {
    cout << "0" << endl;
  }
}

void existsCommand(Index& index, string rest) {
  if (index.Find(rest) != -1) {
    cout << "1" << endl;
  } else {
    cout << "0" << endl;
  }
}

// read data.db
void replayLog(Index& index) {
  vector<string> lines = readLog();
  for (int i = 0; i < lines.size(); i++) {
    string command;
    string rest;
    readCommand(lines[i], command, rest);

    if (command == "SET") {
      int split = rest.find(' ');
      if (split != -1) {
        index.Set(rest.substr(0, split), rest.substr(split + 1));
      }
    } else if (command == "DEL") {
      index.Remove(rest);
    }
  }
}

int main() {
  Index index;
  string line;

  replayLog(index);

  // reads a line at a time until we exit
  while (getline(cin, line)) {
    string command;
    string rest;
    readCommand(line, command, rest);

    if (command == "") {
      continue;
    }

    if (command == "SET") {
      setCommand(index, rest);
    } else if (command == "GET") {
      getCommand(index, rest);
    } else if (command == "EXIT") {
      break;
    } else if (command == "DEL") {
      delCommand(index, rest);
    } else if (command == "EXISTS") {
      existsCommand(index, rest);
    } else {
      cout << "ERR unknown command" << endl;
    }
  }
  return 0;
}