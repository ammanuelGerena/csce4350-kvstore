// main.cpp

// Coded by Ammanuel Gerena
//  A command line interface.  Reading from STDIN, Writing from STDOUT

#include <algorithm>
#include <cctype>
#include <chrono>
#include <iostream>
#include <sstream>
#include <string>

#include "index.h"
#include "storage.h"

using namespace std;

// transaction state
bool inTransaction = false;
vector<string> pending;

// save a change to data.db
void logChange(string line) {
  if (inTransaction) {
    pending.push_back(line);
  } else {
    appendToLog(line);
  }
}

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
  logChange("SET " + key + " " + value);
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
    logChange("DEL " + rest);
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

// break a string into words
vector<string> splitWords(string text) {
  vector<string> words;
  string word = "";

  for (int i = 0; i < text.size(); i++) {
    if (text[i] == ' ') {
      if (word != "") {
        words.push_back(word);
        word = "";
      }
    } else {
      word = word + text[i];
    }
  }
  if (word != "") {
    words.push_back(word);
  }
  return words;
}

// checks if the text is a number
bool isNumber(string text) {
  int start = 0;
  if (text.size() > 0 && text[0] == '-') {
    start = 1;
  }
  if (start == text.size()) {
    return false;
  }
  for (int i = start; i < text.size(); i++) {
    if (text[i] < '0' || text[i] > '9') {
      return false;
    }
  }
  return true;
}

// MSET Command
void msetCommand(Index& index, string rest) {
  vector<string> words = splitWords(rest);
  if (words.size() == 0 || words.size() % 2 != 0) {
    cout << "ERR usage: MSET <key> <value> [<key <value>...]" << endl;
    return;
  }
  for (int i = 0; i < words.size(); i = i + 2) {
    index.Set(words[i], words[i + 1]);
    logChange("SET " + words[i] + " " + words[i + 1]);
  }
  cout << "OK" << endl;
}

// MGET command
void mgetCommand(Index& index, string rest) {
  vector<string> words = splitWords(rest);
  if (words.size() == 0) {
    cout << "ERR usage: MGET <key> [<key. ...]" << endl;
    return;
  }

  for (int i = 0; i < words.size(); i++) {
    string value;
    if (index.Get(words[i], value)) {
      cout << value << endl;
    } else {
      cout << endl;
    }
  }
}

// INCR and DECR
void changeCommand(Index& index, string key, int amount) {
  if (key == "") {
    cout << "ERR usage: INCR/DECR <key>" << endl;
    return;
  }
  long long number = 0;
  string value;
  if (index.Get(key, value)) {
    if (!isNumber(value)) {
      cout << "Err value is not an integer" << endl;
      return;
    }
    number = stoll(value);
  }
  number = number + amount;
  string newValue = to_string(number);
  index.Set(key, newValue);
  logChange("SET " + key + " " + newValue);
  cout << newValue << endl;
}

// FLUSHDB
void flushCommand(Index& index) {
  index.Clear();
  logChange("FLUSHDB");
  cout << "OK" << endl;
}

long long now() {
  return chrono::duration_cast<chrono::milliseconds>(
             chrono::system_clock::now().time_since_epoch())
      .count();
}

// EXPIRE Command
void expireCommand(Index& index, string rest) {
  vector<string> words = splitWords(rest);
  if (words.size() != 2 || !isNumber(words[1])) {
    cout << "ERR usage: EXPIRE <key> <seconds>" << endl;
    return;
  }
  if (index.Find(words[0]) == -1) {
    cout << "0" << endl;
    return;
  }

  // save the exact time
  long long when = now() + stoll(words[1]) * 1000;
  index.SetExpireTime(words[0], when);
  logChange("EXPIREAT " + words[0] + " " + to_string(when));
  cout << "1" << endl;
}

// TTL Command
void ttlCommand(Index& index, string rest) {
  if (index.Find(rest) == -1) {
    cout << "-2" << endl;
    return;
  }
  long long expiresAt = index.GetExpireTime(rest);
  if (expiresAt == 0) {
    cout << "-1" << endl;
    return;
  }
  long long left = expiresAt - now();
  cout << (left + 999) / 1000 << endl;
}

// RANGE command
void rangeCommand(Index& index, string rest) {
  vector<string> words = splitWords(rest);
  if (words.size() != 2) {
    cout << "ERR usage: RANGE <start> <end>" << endl;
    return;
  }
  string start = words[0];
  string end = words[1];
  if (start == "\"\"") {
    start = "";
  }
  if (end == "\"\"") {
    end = "";
  }

  vector<string> keys = index.Keys();
  sort(keys.begin(), keys.end());
  for (int i = 0; i < keys.size(); i++) {
    bool afterStart = (start == "" || keys[i] >= start);
    bool beforeEnd = (end == "" || keys[i] <= end);
    if (afterStart && beforeEnd) {
      cout << keys[i] << endl;
    }
  }
  cout << "END" << endl;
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
    } else if (command == "FLUSHDB") {
      index.Clear();
    } else if (command == "EXPIREAT") {
      vector<string> words = splitWords(rest);
      if (words.size() == 2 && isNumber(words[1])) {
        index.SetExpireTime(words[0], stoll(words[1]));
      }
    }
  }
  index.RemoveExpired(now());
}

// BEGIN command
void beginCommand() {
  if (inTransaction) {
    cout << "ERR already in a transaction" << endl;
    return;
  }
  inTransaction = true;
  pending.clear();
  cout << "OK" << endl;
}

// COMMIT Command
void commitCommand() {
  if (!inTransaction) {
    cout << "ERR no transaction in progress" << endl;
    return;
  }
  for (int i = 0; i < pending.size(); i++) {
    appendToLog(pending[i]);
  }
  pending.clear();
  inTransaction = false;
  cout << "OK" << endl;
}

// ABORT command
void abortCommand(Index& index) {
  if (!inTransaction) {
    cout << "ERR no transaction in progress" << endl;
    return;
  }
  pending.clear();
  inTransaction = false;

  // rebuild the index
  index.Clear();
  replayLog(index);
  cout << "OK" << endl;
}

// HSET command
void hsetCommand(Index& index, string rest) {
  vector<string> words = splitWords(rest);
  if (words.size() < 3) {
    cout << "ERR usage: HSET <key> <field> <value>" << endl;
    return;
  }

  int start = rest.find(words[1]) + words[1].size() + 1;
  string value = rest.substr(start);
  string name = "H|" + words[0] + "|" + words[1];
  index.Set(name, value);
  logChange("SET " + name + " " + value);
  cout << "OK" << endl;
}

// HGET command
void hgetCommand(Index& index, string rest) {
  vector<string> words = splitWords(rest);
  if (words.size() != 2) {
    cout << "ERR usage: HGET <key> <field>" << endl;
    return;
  }

  string value;
  if (index.Get("H|" + words[0] + "|" + words[1], value)) {
    cout << value << endl;
  } else {
    cout << endl;
  }
}

// HGETALL Command
void hgetallCommand(Index& index, string rest) {
  string prefix = "H|" + rest + "|";
  vector<string> keys = index.Keys();
  for (int i = 0; i < keys.size(); i++) {
    if (keys[i].substr(0, prefix.size()) == prefix) {
      string value;
      index.Get(keys[i], value);
      cout << keys[i].substr(prefix.size()) << " " << value << endl;
    }
  }
}

// list sotred as one key named L|key
vector<string> loadList(Index& index, string key) {
  vector<string> items;
  string text;
  if (!index.Get("L|" + key, text)) {
    return items;
  }
  string item = "";
  for (int i = 0; i < text.size(); i++) {
    if (text[i] == '\t') {
      items.push_back(item);
      item = "";
    } else {
      item = item + text[i];
    }
  }
  items.push_back(item);
  return items;
}

// saves the list back
void saveList(Index& index, string key, vector<string> items) {
  string name = "L|" + key;
  if (items.size() == 0) {
    index.Remove(name);
    logChange("DEL " + name);
    return;
  }
  string text = items[0];
  for (int i = 1; i < items.size(); i++) {
    text = text + "\t" + items[i];
  }
  index.Set(name, text);
  logChange("SET " + name + " " + text);
}

// LPUSH and RPUSH
void pushCommand(Index& index, string rest, bool atFront) {
  int split = rest.find(' ');
  if (split == -1) {
    cout << "ERR usage: LPUSH/RPUSH <key> <item>" << endl;
    return;
  }
  string key = rest.substr(0, split);
  string item = rest.substr(split + 1);
  vector<string> items = loadList(index, key);
  if (atFront) {
    items.insert(items.begin(), item);
  } else {
    items.push_back(item);
  }
  saveList(index, key, items);
  cout << items.size() << endl;
}

// LRANGE command
void lrangeCommand(Index& index, string rest) {
  vector<string> words = splitWords(rest);
  if (words.size() != 3 || !isNumber(words[1]) || !isNumber(words[2])) {
    cout << "ERR usage: LRANGE <key> <start> <stop>" << endl;
    return;
  }
  vector<string> items = loadList(index, words[0]);
  int size = items.size();
  int start = stoi(words[1]);
  int stop = stoi(words[2]);
  if (start < 0) {
    start = start + size;
  }
  if (stop < 0) {
    stop = stop + size;
  }
  if (start < 0) {
    start = 0;
  }
  if (stop >= size) {
    stop = size - 1;
  }
  for (int i = start; i <= stop; i++) {
    cout << items[i] << endl;
  }
}

// LPOP command
void lpopCommand(Index& index, string rest) {
  vector<string> items = loadList(index, rest);
  if (items.size() == 0) {
    cout << endl;
    return;
  }
  string first = items[0];
  items.erase(items.begin());
  saveList(index, rest, items);
  cout << first << endl;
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
    index.RemoveExpired(now());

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
    } else if (command == "MSET") {
      msetCommand(index, rest);
    } else if (command == "MGET") {
      mgetCommand(index, rest);
    } else if (command == "INCR") {
      changeCommand(index, rest, 1);
    } else if (command == "DECR") {
      changeCommand(index, rest, -1);
    } else if (command == "FLUSHDB") {
      flushCommand(index);
    } else if (command == "EXPIRE") {
      expireCommand(index, rest);
    } else if (command == "TTL") {
      ttlCommand(index, rest);
    } else if (command == "RANGE") {
      rangeCommand(index, rest);
    } else if (command == "BEGIN") {
      beginCommand();
    } else if (command == "COMMIT") {
      commitCommand();
    } else if (command == "ABORT") {
      abortCommand(index);
    } else if (command == "HSET") {
      hsetCommand(index, rest);
    } else if (command == "HGET") {
      hgetCommand(index, rest);
    } else if (command == "HGETALL") {
      hgetallCommand(index, rest);
    } else if (command == "LPUSH") {
      pushCommand(index, rest, true);
    } else if (command == "RPUSH") {
      pushCommand(index, rest, false);
    } else if (command == "LRANGE") {
      lrangeCommand(index, rest);
    } else if (command == "LPOP") {
      lpopCommand(index, rest);
    } else {
      cout << "ERR unknown command" << endl;
    }
  }
  return 0;
}