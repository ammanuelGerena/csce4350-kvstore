# Simple Key-Value Store

A small key-value database I wrote in C++ for CSCE 4350 (Fundamentals of
Database Systems). It reads commands from the keyboard, prints the answers,
and saves everything to a file so it's still there next time you run it.

## Build

```
g++ -std=c++17 -o kvstore src/*.cpp
```

## Run

```
./kvstore
```

Type one command per line. Type EXIT to quit.

## Commands

| Command                      | What it does                                         |
| ---------------------------- | ---------------------------------------------------- |
| `SET <key> <value>`          | Saves a value (prints OK)                            |
| `GET <key>`                  | Prints the value, or an empty line if it's missing   |
| `DEL <key>`                  | Deletes a key (prints 1, or 0 if it wasn't there)    |
| `EXISTS <key>`               | Prints 1 if the key is there, otherwise 0            |
| `MSET <k> <v> <k> <v> ...`   | Sets a bunch of keys at once                         |
| `MGET <k> <k> ...`           | Prints one value per line (empty line if missing)    |
| `INCR <key>`                 | Adds 1 to a number (a missing key starts at 0)       |
| `DECR <key>`                 | Subtracts 1 from a number                            |
| `EXPIRE <key> <seconds>`     | Makes the key go away after that many seconds        |
| `TTL <key>`                  | Seconds left. -1 means no expiry, -2 means no key    |
| `RANGE <start> <end>`        | Lists keys in order. "" means no limit. Ends in END  |
| `BEGIN`                      | Starts a transaction                                 |
| `COMMIT`                     | Saves everything from the transaction                |
| `ABORT`                      | Throws away everything from the transaction          |
| `HSET <key> <field> <value>` | Saves a field in a hash                              |
| `HGET <key> <field>`         | Prints the value of a field                          |
| `HGETALL <key>`              | Prints every field and value in a hash               |
| `LPUSH <key> <item>`         | Adds an item to the front of a list                  |
| `RPUSH <key> <item>`         | Adds an item to the back of a list                   |
| `LRANGE <key> <start> <stop>`| Prints list items (0 -1 is the whole list)           |
| `LPOP <key>`                 | Removes and prints the first item of a list          |
| `FLUSHDB`                    | Deletes everything                                   |
| `EXIT`                       | Quits                                                |

## How it works

- **Saving:**
  Every change gets added to the end of `data.db`.
  When the program starts it reads the file top to bottom to rebuild everything, so the newest write for a key wins.
- **Index:**
  A list of entries (key, value, expire time) that is searched one at a time.
- **Expiring keys:**
  EXPIRE saves the exact time the key should die, and expired keys get removed before each command.
- **Transactions:**
  After BEGIN the changes show up right away but aren't saved to `data.db` yet.
  COMMIT saves them. ABORT throws them away and rebuilds everything from the file.
- **Hashes & lists:** 
  A hash field is saved as a normal key named `H|hash|field`.
  A list is saved as one key named `L|key` with the items split up by tabs.

## Tests

```
g++ -std=c++17 -o index_test tests/index_test.cpp src/index.cpp
./index_test
```