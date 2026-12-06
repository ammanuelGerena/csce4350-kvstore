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
    entries_[position].expiresAt = 0;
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

bool Index::SetExpireTime(const string& key, long long timeChosen) {
  int position = Find(key);
  if (position == -1) {
    return false;
  }
  entries_[position].expiresAt = timeChosen;
  return true;
}

void Index::RemoveExpired(long long now) {
  for (int i = entries_.size() - 1; i >= 0; i--) {
    if (entries_[i].expiresAt != 0 && entries_[i].expiresAt <= now) {
      entries_.erase(entries_.begin() + i);
    }
  }
}

long long Index::GetExpireTime(const string& key) const {
  int position = Find(key);
  if (position == -1) {
    return 0;
  }
  return entries_[position].expiresAt;
}

vector<string> Index::Keys() const {
  vector<string> keys;
  for (int i = 0; i < entries_.size(); i++) {
    keys.push_back(entries_[i].key);
  }
  return keys;
}

void Index::Clear() { entries_.clear(); }