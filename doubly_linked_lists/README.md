# Doubly Linked Lists

## Description

This project focuses on understanding and implementing doubly linked lists in C.

A doubly linked list is a data structure in which each node contains:
- An integer value (`n`).
- A pointer to the previous node (`prev`).
- A pointer to the next node (`next`).

This structure allows traversal in both forward and backward directions.

## Data Structure

```c
typedef struct dlistint_s
{
    int n;
    struct dlistint_s *prev;
    struct dlistint_s *next;
} dlistint_t;
```

## Requirements

- Ubuntu 20.04 LTS
- GCC
- Betty coding style
- Compilation with `-Wall -Werror -Wextra -pedantic -std=gnu89`

## Tasks

| Task | Description |
|---|---|
| 0 | Print all elements of a doubly linked list |

## Compilation

Example:

```bash
gcc -Wall -Werror -Wextra -pedantic -std=gnu89 0-main.c 0-print_dlistint.c -o a
```

## Author

Mampheteng Koote
