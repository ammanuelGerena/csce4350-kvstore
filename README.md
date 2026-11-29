# Simple Key-Value Store

A small persistent key-value database written in C++ for CSCE 4350
(Fundamentals of Database Systems).

## Build

```
g++ -std=c++17 -o kvstore src/*.cpp
```

## Run

```
./kvstore
```

## Commands supported

| Command             | What it does                                  |
| ------------------- | --------------------------------------------- |
| `SET <key> <value>` | Stores a value (prints `OK`)                  |
| `GET <key>`         | Prints the value, or an empty line if missing |
| `EXIT`              | Quits                                         |

## Tests

```
g++ -std=c++17 -o index_test tests/index_test.cpp src/index.cpp
./index_test
```