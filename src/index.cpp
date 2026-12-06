// index.cpp

// Coded by Ammanuel Gerena
//  implementation of linear-scan

#include "index.h"

using namespace std;

int Index::Find(const string& key) const {
  for (int i = 0; i < entries_.size(); i++) {
    if (entries_[i].key == key) {
      return static_cast<int>(i);
    }
  }
  return -1;
}

void Index::Set(const string& key, const string& value) {
  int position = Find(key);
  if (position == -1) {
    // new key
    entries_.push_back({key, value});
  } else {
    // overwrite the existing key
    entries_[position].value = value;
  }
}

bool Index::Get(const string& key, string& value) const {
  int position = Find(key);
  if (position == -1) {
    return false;
  }
  value = entries_[position].value;
  return true;
}

bool Index::Remove(const string& key) {
  int position = Find(key);
  if (position == -1) {
    return false;
  }
  entries_.erase(entries_.begin() + position);
  return true;
}

void Index::Clear() { entries_.clear(); }