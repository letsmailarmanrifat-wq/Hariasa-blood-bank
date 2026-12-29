# Hariasa Blood Bank

A C++ console application for managing blood donor records and quickly finding suitable donors.

## Features
| Feature | Description |
|---|---|
| Donor management | Add, edit and delete donors |
| Search | By blood group, with an optional area filter |
| Compatibility | Lists donors compatible for red cell transfusion |
| Statistics | Donor count for each blood group |
| Validation | Checks blood group, phone digits and duplicates |
| Storage | Records are saved to `donors.txt` |

## Getting Started
Requires a compiler with C++11 support.

```bash
g++ -std=c++11 main.cpp -o bloodbank
./bloodbank        # Windows: bloodbank.exe
```

## Concepts Used
Structs, vectors, functions, string handling and file I/O.

## Disclaimer
This is a student project, not a medical system. Always confirm blood compatibility through hospital testing. Do not upload real personal data.
