# Hash Tables

This project is part of the Holberton School low-level programming curriculum.

It introduces hash tables, hash functions, and collision handling in the C programming language.

## Learning Objectives

- Understand what a hash function is.
- Understand how hash tables work.
- Learn how to create and use hash tables.
- Understand collisions and how to handle them using linked lists.

## Data Structures

### Hash Node

Each node stores a key, its corresponding value, and a pointer to the next node.

### Hash Table

The hash table contains:
- `size`: The size of the array.
- `array`: An array of pointers to linked lists.

## Files

| File | Description |
|---|---|
| `hash_tables.h` | Header file containing structures and function prototypes |
| `0-hash_table_create.c` | Creates a hash table |

## Compilation

Compile using:

```bash
gcc -Wall -Werror -Wextra -pedantic -std=gnu89
```

## Requirements

- Ubuntu 20.04 LTS
- GCC
- Betty coding style
- C programming language
