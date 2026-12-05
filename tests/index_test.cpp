// index_test.cpp

// Coded by Ammanuel Gerena
//  tests for INDEX class.  (Pass or Fail)

#include "../src/index.h"

#include <iostream>
#include <string>

using namespace std;

int failures = 0;

// prints Pass or Fail
void check(bool condition, string name) {
  if (condition) {
    cout << "PASS: " << name << endl;
  } else {
    cout << "FAIL: " << name << endl;
    failures++;
  }
}

// set a key, then use get on key
void testSetThenGet() {
  Index index;
  string value;
  index.Set("name", "ammanuel");
  check(index.Get("name", value) && value == "ammanuel", "set then get");
}

// get on a key that wasn't set
void testMissingKey() {
  Index index;
  string value;
  check(!index.Get("nope", value), "missing key returns false");
}

// setting the same key twice (should overwrite)
void testLastWriteWins() {
  Index index;
  string value;
  index.Set("color", "red");
  index.Set("color", "blue");
  check(index.Get("color", value) && value == "blue", "last write wins");
}

// values with spaces in them are stored whole
void testValueWithSpaces() {
  Index index;
  string value;
  index.Set("greeting", "hello world");
  check(index.Get("greeting", value) && value == "hello world",
        "value with spaces");
}

int main() {
  testSetThenGet();
  testMissingKey();
  testLastWriteWins();
  testValueWithSpaces();

  if (failures > 0) {
    cout << failures << " test(s) failed" << endl;
    return 1;
  }
  cout << "All tests passed" << endl;
  return 0;
}