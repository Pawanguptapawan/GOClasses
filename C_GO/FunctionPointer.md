# C Pointers Deep-Dive II — Function Pointers, Double Pointers & Complex Declarations

Theory + runnable code based on hands-on experiments in `pointers2.c`, covering multi-level dereferencing, function pointers, string-literal mutability, and reading gnarly C declarations.

---

## Table of Contents

1. [Multi-Level Pointer Parameters (`*b`, `**c`)](#1-multi-level-pointer-parameters-b-c)
2. [Function Pointers](#2-function-pointers)
3. [Swapping via Array of Pointers](#3-swapping-via-array-of-pointers)
4. [Classic Swap by Reference (single level)](#4-classic-swap-by-reference-single-level)
5. [String Literals vs Char Arrays — Mutability](#5-string-literals-vs-char-arrays--mutability)
6. [`strcmp` and Lexicographic Comparison](#6-strcmp-and-lexicographic-comparison)
7. [Double Pointers Basics](#7-double-pointers-basics)
8. [Reading Complex Declarations (the inside-out rule)](#8-reading-complex-declarations-the-inside-out-rule)
9. [`main()` Walkthrough — Pointer-to-Array + Array-of-Pointers Combined](#9-main-walkthrough--pointer-to-array--array-of-pointers-combined)
10. [Full Source](#10-full-source)

---

## 1. Multi-Level Pointer Parameters (`*b`, `**c`)

A function can take a value by value (`a`), by single-indirection reference (`*b`), or by double-indirection reference (`**c`). Each additional `*` lets the function reach one more level "through" to the original variable.

```c
int Add(int a, int *b, int **c) {
    **c += 1;     // dereference c twice to reach the original int, then modify it: *c=5
    int x = **c;  // x = 5
    *b  += 2;     // dereference b once to modify the original int: *b=7
    int y = *b;   // y = 7
    a   += 3;     // a is a LOCAL COPY — this change never escapes the function: a=7 locally
    return a + x + y; // 7 + 5 + 7 = 19
}
```

Calling it:
```c
int a = 4;
int *b = &a;
int **c = &b;
printf("%d", Add(a, b, c)); // passes a BY VALUE, b and c BY POINTER
```

**Key idea:** `a` is passed by value, so mutations to it inside `Add` are invisible outside. `b` and `c` are pointers, so dereferencing them (`*b`, `**c`) mutates the caller's actual memory.

---

## 2. Function Pointers

A function pointer stores the *address of a function*, letting you call functions indirectly (callbacks, dispatch tables, strategy patterns).

```c
int (*p)(int, int);  // p: pointer to a function taking (int, int) and returning int
p = &Add;             // note: Add here actually has signature (int, int*, int**);
                      // this line is illustrative of syntax, not type-matching in this file

int c = (*p)(2, 3);   // dereference p and call it, equivalent to p(2, 3)
printf("%d", c);
```

**Declaration anatomy:**
```c
int (*p)(int, int);
//   ^--- the parentheses around *p are ESSENTIAL.
// Without them: int *p(int,int); means "p is a function returning int*" — a totally different thing.
```

---

## 3. Swapping via Array of Pointers

Instead of swapping values, this swaps *which pointer occupies which slot* in an array of `int*`.

```c
void swap(int **x, int i, int j) {
    int *temp;
    temp = x[i];
    x[i] = x[j];
    x[j] = temp;
}
```

`x` is `int**` — an array (decayed to pointer) of `int*` elements. Swapping `x[i]` and `x[j]` swaps which memory address each slot points to, **not** the values at those addresses.

```c
int a[6] = {1, 2, 3, 0, 0, 0};
int *arr[3] = {a, a + 2, a + 4}; // arr[0]->a[0], arr[1]->a[2], arr[2]->a[4]

swap(arr, 1, 2); // now arr[1]->a[4], arr[2]->a[2]

printf("%d\n", *arr[2]); // dereferences whatever arr[2] now points to (a[2]) -> prints a[2]'s value
```

---

## 4. Classic Swap by Reference (single level)

The more common single-level swap, shown commented-out in the source for comparison with section 3:

```c
void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}
```

```c
int a = 2, b = 3;
swap(&a, &b);
printf("%d-%d", a, b); // 3-2
```

> Note: the file defines **two different functions both named `swap`** with different signatures (`int*, int*` vs `int**, int, int`) — only one can be active at a time in valid C, hence one version is commented out.

---

## 5. String Literals vs Char Arrays — Mutability

```c
char s[] = "Pawan";   // s is a mutable ARRAY on the stack, initialized with a copy of the literal
char *t = "Pawan";    // t is a pointer into a READ-ONLY string literal (typically stored in .rodata)

s[0] = 'R';  // OK — modifies the array's own storage
// t[0] = 'R'; // UB / crash — attempting to modify a string literal is undefined behavior
```

**Rule of thumb:** `char arr[] = "..."` → owns mutable storage. `char *p = "..."` → points at immutable, possibly-shared storage. Always prefer the array form when you intend to modify the string.

---

## 6. `strcmp` and Lexicographic Comparison

```c
char *s = "Pawan";
char *p = "pawan";
bool res = strcmp(s, p);
printf("%d", res); // strcmp returns non-zero (sign depends on which byte differs first)
```

`strcmp` compares byte-by-byte using the characters' ASCII values, not pointer addresses:

```c
char *s = "Pawan";
char *p = "pawan";
if (s > p) printf("-1");
else if (s < p) printf("1");
else printf("0");
// NOTE: this compares POINTER VALUES (memory addresses), not the strings' content!
// It happens to be commented in the source as "p>P" (ASCII 'p'=112 > 'P'=80),
// but that's a coincidental/undefined comparison of unrelated pointers — comparing
// pointers to two different string literals this way is NOT guaranteed by the standard
// and should not be used to compare string content. Use strcmp() for that.
```

---

## 7. Double Pointers Basics

```c
int a = 100;
int *p = &a;    // p holds the address of a
int **q = &p;   // q holds the address of p

printf("%d-%d-%d", a, *p, **q); // 100-100-100
```

Visual model:
```
a:  100          <- value
p:  &a           <- *p == a
q:  &p           <- *q == p, **q == a
```

Each additional `*` when dereferencing "unwraps" one more level of indirection.

---

## 8. Reading Complex Declarations (the inside-out rule)

C declaration syntax mirrors *usage*: read from the identifier outward, alternating between what's to its left and right, following precedence (`()` and `[]` bind tighter than `*`).

| Symbol | Meaning |
|---|---|
| `*` | pointer to |
| `[]` | array of |
| `()` | function returning |

Worked examples from the source, translated line by line:

```c
int *(*(*fp1)(int))[10];
// fp1: pointer to
//      function(int) returning
//      pointer to
//      array[10] of
//      int pointers  --> "pointer to array of 10 int-pointers"
```

```c
int (*apa[5])[10];
// apa: array[5] of
//      pointer to
//      array[10] of int
```

Progressive shorthand notes from the source (each building in complexity):

```c
int *a[];              // array of pointer to int
int (*a)[];            // pointer to array of int
int *(*a)();           // pointer to a function which returns pointer to int
int *((a())[])();       // function that returns array of functions returning pointer to int
int (*(*a())[])();      // function returning pointer to array of pointers to functions returning pointer to int
int *(*(*a[])())[];     // array of pointers to functions, each returning pointer to array of pointer to int
```

**Practical tip:** When declarations get this nested, it's usually better style to introduce a `typedef` at each layer rather than write it inline. Tools like `cdecl` ("`cdecl> explain int (*p)[10]`") are the standard way to sanity-check these by hand.

---

## 9. `main()` Walkthrough — Pointer-to-Array + Array-of-Pointers Combined

```c
int a[6] = {1, 2, 3};              // {1,2,3,0,0,0} - rest zero-initialized
int (*p)[6] = &a;                  // p: pointer to the WHOLE array a (type int(*)[6])
int *arr[3] = {a, a + 2, a + 4};   // arr: array of 3 int* pointers into a

p[0][2] = 5;
// p[0] dereferences p back to the array itself (equivalent to *p, i.e. `a`)
// p[0][2] is then a[2] -> a becomes {1,2,5,0,0,0}

swap(arr, 1, 2);
// swaps arr[1] and arr[2]:
// before: arr[1] -> &a[2], arr[2] -> &a[4]
// after:  arr[1] -> &a[4], arr[2] -> &a[2]

printf("%d\n", *arr[2]); // arr[2] now points at a[2], whose value is 5 -> prints 5
```

**Why `p[0][2]` and not `(*p)[2]`?** They're equivalent — `p[0]` is defined as `*(p + 0)`, which is exactly `*p`. Both give you the underlying `int[6]`, then `[2]` indexes into it.

---

## 10. Full Source

<details>
<summary>Click to expand <code>pointers2.c</code></summary>

```c
#include<stdio.h>
#include<string.h>
#include<stdbool.h>
#include<stdlib.h>

int Add(int a, int *b, int **c) {
    int x, y;
    **c += 1; // *c=5
    x = **c;  // x=5
    *b += 2;  // *b=7
    y = *b;   // y=7
    a += 3;   // 7
    return a + x + y;
}

void swap(int **x, int i, int j) {
    int *temp;
    temp = x[i];
    x[i] = x[j];
    x[j] = temp;
}

int main() {
    int *(*(*fp1)(int))[10]; // pointer to function(int) returning pointer to array of 10 int pointers
    int (*apa[5])[10];       // array of 5 pointers to array of 10 integers

    int a[6] = {1, 2, 3};
    int (*p)[6] = &a;
    int *arr[3] = {a, a + 2, a + 4};
    p[0][2] = 5;
    swap(arr, 1, 2);
    printf("%d\n", *arr[2]);

    return 0;
}
```

> **Note:** The original file preserves multiple experiments as comments — an alternate single-level `swap`, function-pointer usage, string-literal mutability, `strcmp`/pointer comparison, and a progression of complex declaration syntax. Each is broken out with explanation in sections 1–8 above.

</details>

---

## Quick Reference: Key Takeaways

- Value parameters copy; pointer parameters let a function mutate the caller's memory — the more `*`s you dereference, the deeper you reach.
- Function pointers need parentheses around the name: `int (*p)(int,int)`, not `int *p(int,int)`.
- An array of pointers (`int**`) lets you swap *references* cheaply without moving the underlying data.
- `char arr[] = "..."` is mutable; `char *p = "..."` points to a read-only literal — writing through `p` is undefined behavior.
- Never compare string *content* with `>`/`<` on `char*` — that compares addresses, not characters; use `strcmp`.
- Read complex declarations from the identifier outward, respecting that `()`/`[]` bind tighter than `*`.
- `p[0]` and `*p` are always equivalent by definition (`p[0] ≡ *(p+0)`).