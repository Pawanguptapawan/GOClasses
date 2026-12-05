# C Pointers Deep-Dive — Theory & Practice

A consolidated set of notes + runnable code covering pointer arithmetic, multi-dimensional arrays, pointer-to-array vs array-of-pointers, type punning, and void pointers — based on hands-on experiments in `pointers.c`.

---

## Table of Contents

1. [Pointer Arithmetic Basics](#1-pointer-arithmetic-basics)
2. [Array Decay & Pointer Difference](#2-array-decay--pointer-difference)
3. [Type Punning via Casts (char*, int*, long*, short*)](#3-type-punning-via-casts)
4. [Endianness](#4-endianness)
5. [String Indexing Tricks](#5-string-indexing-tricks)
6. [2D & 3D Arrays — What `a`, `*a`, `**a`, `&a` Mean](#6-2d--3d-arrays--what-a-a-a-a-mean)
7. [Pointer to Array vs Array of Pointers](#7-pointer-to-array-vs-array-of-pointers)
8. [Passing Multi-Dimensional Arrays to Functions](#8-passing-multi-dimensional-arrays-to-functions)
9. [Array of Pointers to Strings](#9-array-of-pointers-to-strings)
10. [Declaration Syntax Cheatsheet](#10-declaration-syntax-cheatsheet)
11. [Operator Precedence: `*p++`, `(*p)++`, `++*p++`](#11-operator-precedence-p-p-p)
12. [`void*` Pointers](#12-void-pointers)
13. [Common Pitfalls / UB Demonstrated](#13-common-pitfalls--ub-demonstrated)
14. [Full Source](#14-full-source)

---

## 1. Pointer Arithmetic Basics

When you add `1` to a pointer, the compiler doesn't add `1` byte — it adds `sizeof(type)` bytes. This is why pointer arithmetic is type-aware.

```c
int a[10] = {1, 2, 3, 4};
int *p = a;
int *q = a + 3;

printf("%p\n", p);
printf("%p\n", q);
printf("%d\n", q - p);   // prints 3 (number of ELEMENTS between pointers, not bytes)
```

**Key idea:** `q - p` for two `int*` gives the number of `int` elements between them, not the byte offset. To get bytes, cast to `char*` first:

```c
int a[4] = {1, 2, 4, 5};
printf("%d\n", (int)(&a[2] - &a[0]));               // 2  (elements)
printf("%d\n", (int)((char*)&a[2] - (char*)&a[0]));  // 8  (bytes, since sizeof(int)==4)
```

Subtracting pointers into **two unrelated arrays** is undefined behavior:

```c
int a[4] = {6, 4, 1, 2};
int b[8] = {9, 8, 11, 10, 5, 7, 0, 4};
printf("%d\n", b - a); // UB — garbage/implementation-defined value, avoid in practice
```

---

## 2. Array Decay & Pointer Difference

An array name decays into a pointer to its first element in most expressions. `&a` (address of the *whole array*) is different from `a` (address of the *first element*) even though they hold the same numeric address — their **types** and **arithmetic step size** differ.

```c
int a[5] = {1, 2, 3, 4, 5};
int *ptr = &a + 1;      // &a is "pointer to int[5]"; +1 skips the ENTIRE array (5 ints)
printf("%d\n", *(ptr - 1)); // steps back one int[5] block, then dereferences -> 5 (last element)
```

Contrast with a plain pointer:
```c
int a[4] = {1, 2, 3, 4};
int *p = a;
p + 1;   // moves by sizeof(int) = 4 bytes -> points to a[1]
```

---

## 3. Type Punning via Casts

Casting a pointer to a different type changes how many bytes a `+1` or dereference skips — useful (and dangerous) for byte-level manipulation.

```c
char str[] = "Standford University";
char a = str[1];
// Reinterpret as int*, advance by 3 ints (12 bytes), reinterpret back as char*
char b = *(char*)((int*)str + 3);
printf("%c-%c\n", a, b); // t-i
```

Stepping through `short*` and back to `int*`:

```c
int a[] = {1, 2, 3, 4, 5, 6};
int *ip = a + 2;                                  // points at a[2] == 3
int *p  = (int*)((short*)ip + 4);                 // advance 4 shorts = 8 bytes = 2 ints -> a[4]
int *q  = (int*)((short*)(ip - 2) + 2);            // ip-2 -> a[0]; +2 shorts = 4 bytes = 1 int -> a[1]
printf("%d\n", *p); // 5
printf("%d\n", *q); // 2
```

Reconstructing an `int*` from a `long*` with a byte-precision offset:

```c
int x[10] = {12, -1, 3, 8, -4};
long *y = (long*)x;
int *z = (int*)((char*)(y + 2) - sizeof(int));
printf("%d", z[-1]);
```

Building addresses purely via casts (no dereference — just pointer value math):

```c
char *str = (char*)1000;
long *u = (long*)str;      // u = 1000
int  *v = (int*)(u + 1);   // v = 1000 + sizeof(long)
char *w = (char*)(v + 2);  // w = v + 2*sizeof(int)
```

---

## 4. Endianness

On a **little-endian** machine, the least-significant byte is stored at the lowest address.

```c
int i = 6;
char *c = (char*)&i;
printf("%d\n", *(c + 3)); // 0 -> the most-significant byte of 6 is 0 on little-endian systems
```

---

## 5. String Indexing Tricks

```c
char string[] = "ABCDEFG";
char *ptr = string;
*ptr = *ptr + 2;   // 'A' -> 'C', modifies string[0] in place
ptr = ptr + 2;     // now points at string[2] == 'C' (original 'C', unaffected by the mutation above)
printf("%c\n", *ptr); // C
ptr--;                // back to string[1] == 'B'
printf("%c\n", *ptr); // B
ptr = string;
printf("%c\n", *ptr); // C (string[0] was mutated to 'C' earlier)
```

Pointer offset computed *from character values themselves*:

```c
char s[] = "GATE2026";
char *p = s;
// p[3] = 'E', p[1] = 'A' -> difference = 4 -> effectively p = p + 4 -> prints from s[4]
printf("%s", p + p[3] - p[1]); // "2026"
```

---

## 6. 2D & 3D Arrays — What `a`, `*a`, `**a`, `&a` Mean

For `unsigned int x[4][3]`:

| Expression | Meaning | Type |
|---|---|---|
| `x` | address of row 0 (decays to pointer-to-row) | `unsigned int (*)[3]` |
| `x + n` | address of row `n` | `unsigned int (*)[3]` |
| `*x` / `*(x+n)` | address of column 0 of row `n` | `unsigned int*` |
| `**x` | value at row 0, col 0 | `unsigned int` |
| `&x` | address of the *entire* array | `unsigned int (*)[4][3]` |
| `&x + 1` | jumps past the whole 4x3 block | same type |

```c
unsigned int x[4][3] = {{1,2,3},{4,5,6},{7,8,9},{10,11,12}};
printf("%d,%d,%d", x+3, *(x+3), *(x+2)+3);
// x+3      -> address of row 3
// *(x+3)   -> address of row 3, col 0  (same numeric value as x+3, different step size)
// *(x+2)+3 -> address of row 2, col 0, advanced by 3 elements -> spills into row 3, col 0
```

### 3-D array indexing

```c
int c[2][3][4] = {
    {{1,2,3,4},{5,6,7},{8,9}},
    {{1,2,3,4},{5,6,7},{8,9}}
};
// c        -> unsigned int (*)[3][4]   (pointer to a "plane")
// *c       -> unsigned int (*)[4]      (pointer to a "row")
// **c      -> unsigned int*           (pointer to an "element")
// ***c     -> the value itself
```

---

## 7. Pointer to Array vs Array of Pointers

This is the single most confused declaration pattern in C.

```c
int (*p)[4];   // p is a POINTER TO AN ARRAY of 4 ints.
               // Assigning a row to p moves the "cursor" by 4 ints (16 bytes) per ++.

int *q[4];     // q is an ARRAY OF 4 pointers to int.
               // Each q[i] independently points anywhere.
```

Usage — pointer to a whole row:

```c
int a[4] = {1, 2, 3, 4};
int (*p)[4];
p = &a;
for (int i = 0; i < 4; i++) {
    printf("%d\n", *(*p + i)); // *p decays row to int*, then index
}
```

Stepping a `(*)[N]` pointer over a 2D array — the step size is `N` ints, **not** the array's actual row width, so mismatches walk diagonally through memory:

```c
int (*a)[5];
int arr[5][5] = {
    {1,2,3,4,5},
    {6,7,8,9,10},
};
a = arr;
++a;              // jump by 5 ints -> now points at row 1
printf("%d", **a); // 6
```

```c
int (*a)[2];
int arr[4][4] = {{1,2,3,4},{5,6,7,8}};
a = arr;          // treating a 4-wide array as if rows were 2-wide
++a;              // jumps by only 2 ints, landing mid-row-0
printf("%d", **a); // 3 (arr[0][2]) — NOT a full-row jump, because a's stride is 2 ints
```

`sizeof` differences:

```c
int arr[] = {3,5,4,2,4,5,6};
int *p = arr;
int (*ptr)[5] = &arr; // note: array is only size 7, this cast is illustrative

sizeof(p);    // 8  (size of a pointer)
sizeof(*p);   // 4  (size of int)
sizeof(ptr);  // 8  (size of a pointer)
sizeof(*ptr); // 20 (size of int[5] = 5 * 4 bytes)
```

Array of pointers to independent ints:

```c
int *arr[3];
int a = 10, b = 30, c = 30;
arr[0] = &a;
arr[1] = &b;
arr[2] = &c;
for (int i = 0; i < 3; i++) {
    printf("%d-%d\n", arr[i], *arr[i]); // address, then value
}
```

---

## 8. Passing Multi-Dimensional Arrays to Functions

When a multi-dimensional array is passed to a function, **only the first dimension may be omitted** — the compiler needs the inner dimensions to compute stride.

```c
// 3-D array parameter: first dim omitted, rest required
void Func(int (*a)[3][4]) {
    printf("%d\n", a[1][2][3]);
}

// 2-D array parameter
void Func2(int (*a)[2]) {
    printf("%d\n", a[1][0]);
}

// 1-D array parameter (plain pointer)
void Func3(int *a) {
    printf("%d\n", a[0]);
}
```

Calling convention: pass the array name directly (it decays to the correct pointer-to-row type):

```c
int arr3d[2][3][4] = { /* ... */ };
Func(arr3d);

int arr2d[3][2] = {{10,20},{30,40},{50,60}};
Func2(arr2d);
```

---

## 9. Array of Pointers to Strings

```c
char *strings[5] = { "golf", "Pawan" };

for (int i = 0; i < 2; i++) printf("%c\n", *strings[i]);   // g  P   (first char of each)
for (int i = 0; i < 2; i++) printf("%s\n", strings[i]);    // golf   Pawan
for (int i = 0; i < 2; i++) printf("%c\n", strings[i][1]); // o  a   (second char)
```

Pointer-to-pointer walking an array of string pointers, with post-increment tricks:

```c
char u[] = "GATE";
char v[] = "2000";
char w[] = "IIT";
char *arr[] = {u, v, w};
char **pp = arr;

printf("%c\n", (**pp)++);   // dereference twice -> 'G' (prints old value), then u[0] becomes 'H'
printf("%c\n", **(pp++));   // dereference pp BEFORE incrementing pp -> prints u[0] which is now 'H'
                             // then pp itself moves to point at &arr[1]
printf("%s\n", *pp);        // "2000" (arr[1], i.e., v)
```

---

## 10. Declaration Syntax Cheatsheet

Read C declarations **from the identifier outward**, applying:

| Symbol | Meaning |
|---|---|
| `*` | "pointer to" |
| `[]` | "array of" |
| `()` | "function returning" |

```c
int *a[10];     // a: array of 10 (pointer to int)
int (*b)[10];   // b: pointer to (array of 10 int)
int *f();       // f: function returning (pointer to int)
int (*f)();     // f: pointer to (function returning int)
```

Examples from the source:
- `int a[10]` → decays to `int*`
- `int b[2][3]` → decays to `int (*)[3]`
- `int c[2][3][4]` → decays to `int (*)[3][4]`

---

## 11. Operator Precedence: `*p++`, `(*p)++`, `++*p++`

Postfix `++` binds tighter than unary `*`, but the *increment* is applied to `p` (the pointer), not to `*p`:

```c
*p++;     // equivalent to *(p++)
          // -> dereferences p at its CURRENT address, THEN advances p to the next element

(*p)++;   // -> dereferences p, then increments the VALUE pointed to (*p = *p + 1)

++*p++;   // equivalent to ++(*(p++))
          // -> get *p at current p, advance p, THEN pre-increment that dereferenced value
```

---

## 12. `void*` Pointers

A `void*` can hold the address of any type, but **cannot be dereferenced directly** — it must be cast to a concrete type first.

```c
int a = 7;
void *p = &a;

// printf("%d", *p);       // COMPILE ERROR: cannot dereference void*
printf("%d", (int*)p);     // prints the ADDRESS (as int), not the value
printf("%d", *(int*)p);    // correct way to get the value -> 7
```

`void*` is the standard type for generic APIs, e.g.:
```c
void free(void *ptr); // works regardless of the pointer's original type
```

---

## 13. Common Pitfalls / UB Demonstrated

- **Uninitialized pointer dereference:**
  ```c
  int *p;
  *p = 5;           // UB: p points nowhere valid — will likely crash or corrupt memory
  ```
- **Subtracting pointers from unrelated arrays** (`b - a` above) — result is not portable/meaningful.
- **`free()` on stack addresses or non-`malloc`'d pointers** — several commented-out snippets call `free()` on pointers that were never returned by `malloc`/`calloc`; this is undefined behavior and will crash or corrupt the heap in real code. Only call `free()` on pointers obtained from dynamic allocation.
- **Reinterpreting pointer types via cast** (`(short*)`, `(long*)`, `(char*)`) changes stride and is only safe when the underlying memory layout and alignment are actually compatible — otherwise it's UB (strict aliasing violations).
- **`(*)[N]` stride mismatch:** using a pointer-to-array type whose `N` doesn't match the actual row width silently walks through memory incorrectly (see the `int (*a)[2]` over a `int[4][4]` example in section 7).

---

## 14. Full Source

<details>
<summary>Click to expand <code>pointers.c</code></summary>

```c
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// passing the 3-D array in function
void Func(int (*a)[3][4]) {
    printf("%d\n", a[1][2][3]);
    return;
}

// passing 2-D array in function
void Func2(int (*a)[2]) {
    printf("%d\n", a[1][0]);
    return;
}

void Func3(int *a) {
    printf("%d\n", a[0]);
    return;
}

int main() {
    int k;
    int v[2][4] = {7, 3, 8, 6, 9, 4, 5, 1};

    int a = 7;
    void *p = &a;
    printf("%d", (int*)p);

    return 0;
}
```

> **Note:** The original working file contains many additional experiments preserved as comments (pointer arithmetic, endianness, string tricks, 2D/3D indexing, `(*)[N]` stride demos, arrays of string pointers, etc.) — each of those is broken out with explanation in sections 1–12 above. Uncomment individual blocks one at a time to run them, since several reuse variable names like `a`, `p`, `q`.

</details>

---

## Quick Reference: Key Takeaways

- Pointer arithmetic scales by `sizeof(pointee_type)`.
- `array_name` decays to pointer-to-first-element; `&array_name` is pointer-to-whole-array — different stride.
- For an `N`-D array, each level of `*` peels off one dimension until you reach a scalar.
- When passing multi-dim arrays to functions, only the outermost dimension can be omitted.
- `int (*p)[N]` (pointer to array) ≠ `int *p[N]` (array of pointers) — read declarations inside-out.
- `void*` stores any address but must be cast before dereferencing.
- Never `free()` a non-heap pointer; never dereference an uninitialized pointer.