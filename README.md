# DS Lab 4 - Data Structures Implementation

This repository contains the implementation of three data structure assignments for DS Lab 4.

## Contents

### Question 1: Hash Table with Chaining
- **File**: `Question1_HashTable.cpp`
- **Description**: Implements a hash table using chaining (linked lists) for collision handling
- **Features**:
  - Reads athlete data from `athletes.csv`
  - Hash function using modulo method
  - Collision resolution via linked lists
  - Displays hash bucket IDs and values
  - Provides analysis of bucket distribution, overflow prevention, and maximum chain length

### Question 2: Binary Tree Traversals
- **File**: `BinaryTreeTraversals.cpp`
- **Description**: Implements all major binary tree traversal algorithms
- **Features**:
  - Preorder traversal (Root → Left → Right)
  - Inorder traversal (Left → Root → Right)
  - Postorder traversal (Left → Right → Root)
  - Level-order traversal (Breadth-first)
  - Tree visualization and statistics
  - Examples with both regular binary tree and Binary Search Tree (BST)

### Question 3: Trie Data Structure
- **File**: `Question3_Trie.cpp`
- **Description**: Implements a Trie (prefix tree) data structure
- **Features**:
  - Insert words into the trie
  - Search for complete words
  - Check if a prefix exists
  - Find all words with a given prefix
  - Tests for prefixes "te" and "add" as required
  - Displays trie statistics and advantages

## Data Files

- **athletes.csv**: Contains athlete names and body weights (in kg)

## Building and Running

### Prerequisites
- C++ compiler with C++11 support (g++)
- Make utility

### Compile All Programs
```bash
make all
```

### Compile Individual Programs
```bash
make Question1_HashTable    # Question 1
make BinaryTreeTraversals   # Question 2
make Question3_Trie         # Question 3
```

### Run Individual Programs
```bash
make run-q1    # Run Question 1
make run-q2    # Run Question 2
make run-q3    # Run Question 3
```

### Run All Programs
```bash
make run-all
```

### Test Compilation (with strict warnings)
```bash
make test
```

### Clean Build Files
```bash
make clean
```

## Compilation Notes

- All programs are compiled with strict warning flags: `-Wall -Wextra -Werror`
- C++11 standard is required
- No compilation warnings or errors

## Assignment Requirements Met

✅ Question 1: Hash table with chaining implementation
- Reads data from athletes.csv
- Displays hash bucket IDs and values
- Answers three analysis questions

✅ Question 2: Binary tree traversal implementation
- Implements all required traversal methods
- Clean, well-documented code
- Ready for printing and submission

✅ Question 3: Trie data structure implementation
- Inserts words successfully
- Tests prefixes "te" and "add"
- No compilation warnings
- Proper file naming (no spaces)

## File Structure
```
DS/
├── athletes.csv                 # Athlete data
├── Question1_HashTable.cpp      # Hash table implementation
├── BinaryTreeTraversals.cpp     # Tree traversal implementation
├── Question3_Trie.cpp           # Trie implementation
├── Makefile                     # Build system
├── Makefile_Q1                  # Individual makefile for Q1
├── Makefile_Q2                  # Individual makefile for Q2
├── Makefile_Q3                  # Individual makefile for Q3
└── README.md                    # This file
```

## Author

Implementation for DS Lab Assignment #4
