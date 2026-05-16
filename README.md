# Sparse Matrix in C

Sparse matrix implementation in C using linked lists and dynamic memory allocation.

This project was developed for the DS122 - Web Application Development course and implements a sparse matrix system capable of storing only non-zero elements using dynamically allocated linked lists.

---

## Features

- Sparse matrix representation using linked lists
- Dynamic memory allocation with `malloc`
- Matrix addition
- Matrix subtraction
- Matrix multiplication
- Matrix transposition
- Main diagonal visualization
- Matrix catalog system
- Full matrix printing
- Memory management and cleanup

---

## Technologies

- C
- Dynamic Memory Allocation
- Linked Lists
- Structs and Pointers

---

## Data Structure

Each non-zero matrix element is stored as a node:

```c
typedef struct nodo {
    float dado;
    int lin, col;
    struct nodo *prox;
} Matriz_Esparsa;
```

The system stores:
- value
- row
- column
- pointer to the next element

Only non-zero values are allocated in memory.

---

## How It Works

The application allows the user to:

1. Create matrices
2. Store sparse values dynamically
3. Perform matrix operations
4. Save generated matrices in a catalog
5. Print matrices and diagonals

The program uses:
- an internal linked list for sparse elements
- an external linked list for matrix management

---

## Example Operations

- Matrix Sum
- Matrix Subtraction
- Matrix Multiplication
- Matrix Transpose
- Main Diagonal Extraction

---

## Concepts Practiced

- Pointers
- Dynamic memory allocation
- Linked lists
- Matrix manipulation
- Memory management
- Procedural programming in C

---

## Author

Calebe Carozzi
