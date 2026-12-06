// index.h

// Coded by Ammanuel Gerena
//  index that holds every key along with its value

#ifndef INDEX_H
#define INDEX_H

#include <string>
#include <vector>

using namespace std;

// key-value pair stored in the databse
struct Entry {
  string key;
  string value;

  // time the key expires
  long long expiresAt = 0;
};

class Index {
 public:
  // return position of key or -1
  int Find(const string& key) const;

  // stores a value
  void Set(const string& key, const string& value);

  // looks up the key
  bool Get(const string& key, string& value) const;

  // removes a key
  bool Remove(const string& key);

  // removes every key
  void Clear();

  // sets the time a key expires
  bool SetExpireTime(const string& key, long long timeChosen);

  // returns the time a key expires
  long long GetExpireTime(const string& key) const;

  void RemoveExpired(long long now);

  // list every key
  vector<string> Keys() const;

 private:
  vector<Entry> entries_;
};
#endif