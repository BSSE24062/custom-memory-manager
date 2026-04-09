# Custom Memory Manager

A simple custom memory allocator implemented in C using `mmap`, designed as part of an Operating Systems lab. This project simulates dynamic memory allocation similar to `malloc` and `free`, while managing a fixed 4KB memory page.

---

## 📌 Overview

This project implements a **custom memory manager** that:

* Allocates a single 4KB memory page using `mmap`
* Manages memory using a **free list (linked list)**
* Supports dynamic allocation and deallocation
* Ensures allocations are in **multiples of 8 bytes**
* Handles **splitting and merging** of memory blocks

---

## ⚙️ Features

* ✅ First-fit allocation strategy
* ✅ Memory block splitting
* ✅ Adjacent block merging
* ✅ No metadata stored inside the allocated memory page
* ✅ Fully tested with provided test cases

---

## 📁 Project Structure

```
custom-memory-manager/
│
├── alloc.h          # Function declarations
├── alloc.c          # Memory manager implementation
├── test_alloc.c     # Test cases
└── README.md        # Project documentation
```

---

## 🚀 How to Compile and Run

### Step 1: Compile

```bash
gcc alloc.c test_alloc.c -o test
```

(Optional with warnings)

```bash
gcc -Wall alloc.c test_alloc.c -o test
```

---

### Step 2: Run

```bash
./test
```

---

## 🧪 Test Cases

The provided `test_alloc.c` validates:

1. Basic allocation and deallocation
2. Writing and reading data from allocated memory
3. Splitting of larger blocks
4. Reallocation after deallocation
5. Merging of adjacent free blocks

---

## 🧠 Design Details

### 🔹 Memory Allocation

* Uses `mmap()` to request a 4KB page from the OS
* Allocation requests must be:

  * Non-zero
  * Multiples of 8 bytes

### 🔹 Free List

* Implemented as a linked list
* Each node stores:

  * Address
  * Size
  * Free/allocated status

### 🔹 Allocation Strategy

* **First-Fit**

  * Traverses the list and selects the first suitable free block

### 🔹 Splitting

* Larger blocks are split into:

  * Allocated portion
  * Remaining free portion

### 🔹 Deallocation

* Marks block as free
* Merges adjacent free blocks to reduce fragmentation

---

## ⚠️ Constraints

* ❌ No use of `malloc` for user memory allocation
* ❌ No metadata stored inside the 4KB memory page
* ✅ All bookkeeping is handled externally

---

## 📚 Learning Outcomes

* Understanding of low-level memory management
* Practical use of `mmap` and `munmap`
* Implementation of allocation strategies
* Handling fragmentation via splitting and merging

---

## 👨‍💻 Author

**Zakki Ullah**

---

## 📄 License

This project is for educational purposes.
