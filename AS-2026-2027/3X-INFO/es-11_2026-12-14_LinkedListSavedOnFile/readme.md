[![MIT License](https://img.shields.io/badge/License-MIT-green.svg)](https://choosealicense.com/licenses/mit/)
[![GPLv3 License](https://img.shields.io/badge/License-GPL%20v3-yellow.svg)](https://opensource.org/licenses/)
[![AGPL License](https://img.shields.io/badge/license-AGPL-blue.svg)](http://www.gnu.org/licenses/agpl-3.0)

<a name="TOP"></a>

<a href="#IT"><img style="height:25px" src="https://em-content.zobj.net/thumbs/60/whatsapp/352/flag-italy_1f1ee-1f1f9.png" /></a>
🤍
<a href="#EN"><img style="height:25px" src="https://em-content.zobj.net/thumbs/60/whatsapp/352/flag-united-kingdom_1f1ec-1f1e7.png" /></a>

---

![🇬🇧](https://em-content.zobj.net/thumbs/60/whatsapp/352/flag-united-kingdom_1f1ec-1f1e7.png) <a name="EN"></a>

<!-- English -->

<a id="top-EN"></a>
# 🚀 Beyond the Array: Structs, Heap and Linked Lists in C

> 💬 *“An array is a movie theater with numbered seats. A list is a pizza night with friends: you add a chair only when somebody shows up.”*

| 🎯 Item | 📋 Detail |
|---|---|
| 🧰 Requirements | Linux terminal, `gcc`, `make`, a text editor |
| 📌 Version | 1.0 (English), C99 standard |
| ⏱️ Reading time | About 75 minutes, exercises excluded |

## 🗂️ Table of Contents

Think of it as the chapters of a long video: every entry comes with its own reading time.

- [🎬 Introduction](#intro-EN) (6 min)
- [🧱 Chapter 1: Stack and Heap, the Two Floors of Memory](#cap01-EN) (7 min)
- [📦 Chapter 2: Structs, Data That Travels in Groups](#cap02-EN) (8 min)
- [🏗️ Chapter 3: Dynamic Allocation with malloc and free](#cap03-EN) (7 min)
- [📈 Chapter 4: realloc and Arrays That Grow](#cap04-EN) (7 min)
- [🔗 Chapter 5: Linked Lists](#cap05-EN) (10 min)
- [📂 Chapter 6: Text Files, r, w and a](#cap06-EN) (8 min)
- [🧩 Chapter 7: Multi-File Projects](#cap07-EN) (6 min)
- [🛠️ Chapter 8: Make and Makefiles](#cap08-EN) (8 min)
- [🔍 Chapter 9: es-0 vs es-1, a Guided Reading](#cap09-EN) (7 min)
- [🐛 Chapter 10: Classic Bugs and How to Hunt Them Down](#cap10-EN) (6 min)
- [🏁 Final Thoughts](#finali-EN) (2 min)
- [🗺️ Concept Map](#mappa-EN) (1 min)

<a id="intro-EN"></a>

## 🎬 Introduction

### 🔥 Preface

Picture yourself coding a video game. Your hero picks up items: swords, potions, keys, a weird map. How many items? You have no clue. Maybe three, maybe three hundred, it depends on how much the player explores.

With what you know so far, you only have one road: declare `Item inventory[10];` and cross your fingers. If the player finds eleven, the game crashes. If they find two, you wasted eight slots. It's like booking a table for ten when three friends show up, or fifteen.

In this guide we build the fix: **data that grows when you need it**, one piece at a time, with no need to decide anything upfront. We'll do it with five tools that click together like the pieces of a well-made puzzle:

1. **structs**, to bundle different data into a single object;
2. **dynamic memory**, to ask for space while the program is running;
3. **linked lists**, to chain the pieces together like a treasure hunt;
4. **text files**, because data has to survive the program shutting down;
5. **make**, because compiling five files by hand every single time is a fancy way to lose your patience.

### 🗺️ The Road Map

```mermaid
flowchart LR
	A["🧱 Stack and Heap"] --> B["📦 Structs"]
	B --> C["🏗️ malloc and free"]
	C --> D["📈 realloc"]
	D --> E["🔗 Lists"]
	E --> F["📂 Files"]
	F --> G["🧩 Multi-file"]
	G --> H["🛠️ Make"]
	H --> I["🔍 es-0 vs es-1"]
	I --> J["🐛 Classic bugs"]
```

The order is no accident. First we figure out **where** data lives (ch. 1), then **how** we package it (ch. 2), then how we ask for more (ch. 3 and 4) and how we link it together (ch. 5). Only after that do we save it to disk (ch. 6) and organize the project (ch. 7 and 8). At the end we put it all to the test by reading two real programs (ch. 9) and learning how to keep them from blowing up (ch. 10).

### 📂 The Playground: the es-0 and es-1 Folders

We'll work on **two versions of the same program**. Both read 2D points (`x`, `y` pairs) from a text file, keep them in memory and print them. What changes is how they keep them.

```
readme-IT.md
es-0/
	main.c
	PointsLib.c
	PointsLib.h
	pointsList.txt
	Makefile
es-1/
	main.c
	PointsLib.c
	PointsLib.h
	pointsList.txt
	Makefile
```

| 🏷️ | 📁 es-0 | 📁 es-1 |
|---|---|---|
| 🧠 Point container | Array of structs, fixed size | Linked list, variable size |
| 📍 Where the data lives | Stack | Heap |
| 💾 Persistence | Reading and writing (append) on a file | Reading from a file, writing (append) to a second file |
| 🔗 Code | [`main.c`](./es-0/main.c), [`PointsLib.c`](./es-0/PointsLib.c), [`PointsLib.h`](./es-0/PointsLib.h) | [`main.c`](./es-1/main.c), [`PointsLib.c`](./es-1/PointsLib.c), [`PointsLib.h`](./es-1/PointsLib.h) |

> 🎯 Throughout the guide you'll only see **snippets** of code. The complete code lives in the linked files: open them next to the guide, because reading them in full is part of the training.

### 🎯 Why 2D Points, of All Things

A point on the plane is the perfect starter example: it has **two fields** (enough to justify a struct), it's easy to read and write as a line of text, and it needs zero math. Behind those two numbers, though, hide all the questions we're going to tackle: where to keep many points, how to make them grow, how to save them and how to get them back. If tomorrow `x` and `y` were replaced by a player's name, score and level, the **structure of the program** would stay exactly the same.

### 🧭 How to Read This Guide

A few icons keep coming back, and they tell you right away what kind of block you're looking at.

| 🔖 Icon | 📖 Meaning |
|---|---|
| 🎮 | Real-life example: video games, cars, food, hanging out with friends |
| 🐛 | Bug hunt: a **deliberate** flaw in the es-0 or es-1 code |
| 🧪 | Your turn: a mini exercise, no solution provided |
| 📌 | Remember: the rule in one line |

In the code, variable and function names are in English and so are the comments. Indentation is always done with tabs, so if you copy the examples into your editor, keep the same habit. In Makefiles the tab isn't optional, it's mandatory (we'll get there in chapter 8).

### 🚫 What We Won't Cover

> 🧱 **Out of scope, on purpose.** You don't need these topics to write code on your own about what we cover here, so we're saving them for the next season: binary files (`fread`, `fwrite`), reading whole lines with `fgets` or `getline`, doubly or circularly linked lists, recursion, function pointers, generic `void*`, `union` and `enum`, CMake and debuggers like `gdb`. We'll only brush against Valgrind and the sanitizers in a few lines in chapter 10, strictly as emergency tools.

### 🔧 What You Need

A Linux terminal and two programs. To check that you have them:

```
gcc --version
make --version
```

If one of them is missing, on Debian and Ubuntu you can install both with:

```
sudo apt install build-essential
```

The standard we use is **C99**. If you have a recent compiler you can also try C23 (`-std=c2x`, or `-std=c23` on the newest gcc versions), but everything you'll read works exactly the same.

Ready? We start from the ground floor: memory.

<a id="cap01-EN"></a>
## 🧱 Chapter 1: Stack and Heap, the Two Floors of Memory

### 🏢 A Building with Two Floors

When you launch a program, the operating system hands it a chunk of memory. That chunk isn't one big closet: it's organized into **zones** with different rules. For now we need two of them, plus a third that we'll mention for completeness.

```mermaid
flowchart TB
	subgraph MEM["🧠 Process memory"]
		direction TB
		S["📚 STACK: local variables, parameters, return addresses"]
		F["🕳️ Free space: stack and heap grow toward each other"]
		H["🏭 HEAP: memory requested at runtime with malloc"]
		D["📦 Global data and constants"]
		C["⚙️ Program code"]
		S --> F --> H --> D --> C
	end
```

#### 📚 The stack: the cafeteria tray

The stack works like the pile of trays in a cafeteria: the last one you put down is the first one you take off (**LIFO**, *Last In First Out*). Every time you call a function, the system pushes a **frame** holding its parameters and local variables. When the function ends, the frame vanishes on its own.

Everything you've written so far lives here: `int i`, `double x`, an array like `int v[10]`. You don't have to ask for anything and you don't have to give anything back. It's handy and blazing fast.

The price is rigidity: **the size of every variable is decided when you write the code**, and the whole stack is small (on Linux typically 8 MB, you can check it with `ulimit -s`).

#### 🏭 The heap: the warehouse with the keys

The heap is a huge warehouse. When you need space you go to the counter, say how many bytes you want and get back an **address**, like the key to a shelf. The shelf stays yours until you explicitly return it. Nobody frees it for you, not even when the function that requested it ends.

It's slower than the stack and it demands discipline, but it has two superpowers: it can be **huge** and its size is decided **while the program runs**.

#### 📦 The third zone, in one line

Global variables and constants (like the strings between double quotes) live in a separate zone that lasts for the whole execution. That's all we need to know about it.

### ⚖️ Stack vs Heap

| 🏷️ Feature | 📚 Stack | 🏭 Heap |
|---|---|---|
| 🎮 Metaphor | Pile of trays | Warehouse with keys |
| 📏 Size | Small and limited | Big, limited by RAM |
| ⏱️ Speed | Very high | Slower |
| 🧹 Cleanup | Automatic when the function ends | **Manual** with `free` |
| 📐 When the size is decided | At compile time | At runtime |
| 🔑 How you reach it | By name (`points`) | Through a pointer |

### 📐 Static and Dynamic Allocation

Two terms you'll run into a lot:

- **Static allocation**: the size is known *before* the program starts. An array like `Point2D points[MAX_POINTS]` is the perfect example: 10 slots, not one more, not one less.
- **Dynamic allocation**: the size is decided *while* the program runs, by asking the heap for memory.

A nerdy footnote: strictly speaking, local variables are "automatic" (they're born and die with the function) and "static" has a different technical meaning in C. In this guide we use "static" in the teaching sense of **fixed size decided at compile time**, which is the one we care about.

### 🔬 Seeing It with Your Own Eyes

Printing the addresses helps you see that the two zones really are far apart:

```c
#include <stdio.h>
#include <stdlib.h>

int main(void) {
	int onStack = 42;		// lives on the stack
	int* onHeap = malloc(sizeof(int));	// lives on the heap, more on that in chapter 3
	printf("stack: %p\n", (void*)&onStack);
	printf("heap : %p\n", (void*)onHeap);
	free(onHeap);
	return 0;
}
```

The output looks like this (the numbers change on every run, but the distance stays):

```
stack: 0x7ffd3a2c91ac
heap : 0x5581e4a8d2a0
```

### 🔗 A Pointer Lives in One Place and Points to Another

A common mix-up is thinking that a "pointer to the heap" lives on the heap. It doesn't: **the pointer is a variable like any other**, and it lives wherever you declared it. It's what it *points to* that can be somewhere else.

| 💻 Declaration | 📍 Where the variable lives | 🎯 Where its target lives |
|---|---|---|
| `int* p = &x;` (with a local `x`) | Stack | Stack |
| `Point2D* p = malloc(sizeof *p);` | Stack | Heap |
| `LinkedList* points = NULL;` in `main` | Stack | Nowhere, for now |

The es-1 case is the last one: `points` is a tiny 8-byte variable on the stack of `main`. As the points get read, the variable will start pointing to a node on the heap, which in turn points to another node, and so on.

```mermaid
flowchart LR
	subgraph ST["📚 Stack"]
		V["points (8 bytes)"]
	end
	subgraph HP["🏭 Heap"]
		N1["node 1"] --> N2["node 2"]
	end
	V --> N1
```

Keep this picture in mind: we'll come back to it every time a pointer starts to feel "magical".

### 🎬 Who Calls Whom: Frames in Action

In es-0 the `main` function declares the array and calls `readPoints`. Here's what happens to the stack:

```mermaid
sequenceDiagram
	participant M as main
	participant R as readPoints
	participant S as 📚 Stack
	M->>S: push the frame of main (with points[10])
	M->>R: call readPoints(points, 10, file)
	R->>S: push the frame of readPoints (count, f, i)
	R-->>M: returns count
	R->>S: pop the frame of readPoints
	M->>S: when the program ends, pop the frame of main
```

Notice one important thing: `readPoints` receives the **address** of the array, not a copy. That's why it can fill an array that belongs to the frame of `main`.

### 🎮 The Life Cycle of a Heap Block

A heap block always goes through the same stages. Memorize them, because almost every bug in chapter 10 is a wrong jump in this diagram:

```mermaid
stateDiagram-v2
	[*] --> NotRequested
	NotRequested --> Allocated: malloc
	Allocated --> InUse: read and write
	InUse --> InUse: read and write
	InUse --> Freed: free
	Freed --> [*]
	Freed --> Danger: use after free
	Danger --> [*]
```

> 📌 **Remember:** stack = automatic, small, by name. Heap = manual, big, by pointer. Whatever you grab with `malloc` you must give back with `free`.

#### 🧪 Your turn

Declare an array `int big[10000000];` in `main` and run the program. What happens? Then try allocating it with `malloc` instead. What difference do you see?

#### Reflection 🦄

*The heap is where your data can grow as big as it needs to, but only if you remember whose key it is.*

<a id="cap02-EN"></a>
## 📦 Chapter 2: Structs, Data That Travels in Groups

### 🎯 The Problem of Scattered Data

A point on the plane has two coordinates. With what you know, there are two roads:

```c
double xs[10];	// all the x values
double ys[10];	// all the y values
```

It works, but xs[3] and ys[3] are tied together only by *your memory*. If you sort one of the two arrays and forget the other, the point (0.12, 0.34) becomes (0.56, 0.34) and nobody warns you. It's like keeping player names on one sheet and their scores on another: swap a single row and the champion becomes last in line.

A **structure** (`struct`) fixes the problem: it bundles data, even of different types, into a single object with a single name.

### 🧱 Declaring a Struct

In the file [`PointsLib.h`](./es-0/PointsLib.h) of es-0 you'll find:

```c
typedef struct {
	double x;
	double y;
} Point2D;
```

Read it in two pieces:

1. `struct { double x; double y; }` describes the **shape**: two `double`s, called *fields* or *members*.
2. `typedef ... Point2D;` gives the type a **short name**, so you'll write `Point2D p;` instead of `struct Point p;`.

Without the `typedef` the type would always be called `struct something` and you'd have to repeat the word `struct` every time.

### 🆚 Parallel Arrays vs the Struct

```c
// With two parallel arrays
double xs[3] = {0.12, 0.56, 1.00};
double ys[3] = {0.34, 0.78, 2.00};
printf("%.2f %.2f\n", xs[1], ys[1]);

// With an array of structs
Point2D points[3] = {{0.12, 0.34}, {0.56, 0.78}, {1.00, 2.00}};
printf("%.2f %.2f\n", points[1].x, points[1].y);
```

The idea is the same as your good old array, except every slot now holds a **complete object**.

### 🔍 Accessing Fields: Dot and Arrow

There are two operators, and knowing when to use which is the first real hurdle.

| ✏️ Situation | 🔧 Operator | 💡 Example |
|---|---|---|
| You have the struct **variable** | `.` (dot) | `p.x = 1.5;` |
| You have a **pointer** to the struct | `->` (arrow) | `ptr->x = 1.5;` |

The arrow is just a shortcut: `ptr->x` and `(*ptr).x` are exactly the same thing. The parentheses are there because the dot binds tighter than the asterisk. In the [`main.c`](./es-0/main.c) of es-0 you'll find both forms side by side, on purpose:

```c
Point2D* p = &points[2];
(*p).x = 0.01;	// first form: dereference, then use the dot
p->y = 0.01;		// second form: the arrow, more readable
```

> 🐛 **Bug hunt.** In `main.c` the style switches from one line to the next for no technical reason: it's there to show you they're equivalent. In real code pick **one** form, the arrow, and stick to it.

### 📋 Primitives, Structs and Arrays Compared

| 🏷️ | 🔢 Primitive variable | 📦 Struct | 📏 Array |
|---|---|---|---|
| 🎮 Metaphor | A single object | A card with several fields | A row of identical slots |
| 🧩 Content | One value | Fields, even of different types | Elements of the same type |
| 🔑 Access | By name | By field name (`.x`) | By index (`[i]`) |
| 📋 Copy with `=` | Yes | **Yes**, copies everything | **No** |
| 📬 Passing to a function | By value | By value (or pointer) | Always as a pointer |

The fourth row is a surprise: if you write `Point2D b = a;` C copies **all the fields** in one go. With arrays that's not possible. It'll come in handy in chapter 5, when we copy a whole point into a node with a single line.

### 🎮 A Video Game Example

```c
typedef struct {
	char name[20];
	int hp;
	double x;
	double y;
} Player;

Player hero = {"Aria", 100, 3.5, 7.0};
Player* target = &hero;
target->hp -= 25;	// the enemy hits: 75 hit points left
```

A single `Player` object holds name, health and position. Passing `&hero` to a `takeDamage` function is like handing over the character sheet, not four separate variables.

### 📐 How Much Space a Struct Takes

The `sizeof` operator returns the size in bytes. For `Point2D` it's 16: two 8-byte `double`s. But careful, because the compiler may insert **filler bytes** (*padding*) to align the fields:

```c
typedef struct {
	char c;	// 1 byte
	double d;	// 8 bytes
} Mixed;

printf("%zu\n", sizeof(Mixed));	// prints 16, not 9
```

It's like seats in a car: even if three skinny friends ride together, the back seat has a shape and takes up its space. That's why you always write `sizeof(Type)` and **never** a number by hand. We'll meet padding again in [chapter 3](#cap03-EN).

### 📬 Structs and Functions: Value or Pointer

When you pass a struct to a function you have two options, with very different consequences:

```c
void shiftByValue(Point2D p) {
	p.x += 1.0;	// changes a COPY: the original stays the same
}

void shiftByPointer(Point2D* p) {
	p->x += 1.0;	// changes the original, through its address
}

void showPoint(const Point2D* p) {
	printf("%.2f\t%.2f\n", p->x, p->y);	// const: I promise not to modify it
}
```

| ✏️ Mode | 🎮 Metaphor | ✅ Upside | ⚠️ Watch out |
|---|---|---|---|
| By value | Photocopy of the card | The original is safe | Every byte gets copied, even if the struct is huge |
| By pointer | Handing over the card | Fast, and you can modify | You can modify the original |
| By pointer with `const` | Showing the card without letting anyone touch it | Fast **and** safe | You have to remember to write `const` |

That's the logic behind the prototypes in `PointsLib.h`: `printPoints` receives `const Point2D*` (it modifies nothing), while `readPoints` receives `Point2D*` (it has to fill in the points). The `const` is a **promise** checked by the compiler: break it and it yells at you.

### 🧬 Structs and Pointers: Reading an Array of Structs

In [es-0](./es-0/) the [reading function](./es-0/PointsLib.c) receives a pointer to the first element of the array and works by index:

```c
int readPoints(Point2D* pList, const int size, const char* fname);
// ...
fscanf(f, "%lf\t%lf", &pList[count].x, &pList[count].y);
```

The expression `&pList[count].x` reads from the inside out: take the element `count`, take its field `x`, get its address. You already know pointers: here you use them to fill, from the outside, a structure that lives in another frame.

### 🔖 Structs with an Inner Name, the Variant for the Future

There's a second [*declaration form*](./es-1/PointsLib.h), which you'll use in [chapter 5](#cap05-EN):

```c
typedef struct Node {
	double value;
	struct Node* next;	// here we need the inner name "Node"
} Node;
```

The name after `struct` (the *tag*) lets the structure **refer to itself**, which is impossible in the anonymous form, because the final `typedef` only exists *after* the closing brace.

> 📌 **Remember:** a struct is a card with several fields. With the variable you use the dot, with the pointer the arrow. You copy it with `=`, you measure it with `sizeof`.

#### 🧪 Your turn

Define a `Car` `struct` with brand (array of char), engine size and year. Declare an array of three `Car`s and print one of them with the arrow, using a pointer.

#### Reflection 🥑

*Putting together what belongs together is already half of a programmer's job.*

<a id="cap03-EN"></a>
## 🏗️ Chapter 3: Dynamic Allocation with malloc and free

### 🎯 Why You Need It

In the [`main.c`](./es-0/main.c) of es-0 the array has 10 slots, fixed by the `MAX_POINTS` macro. If the file contains 11 points, the eleventh gets ignored. If it contains 2, eight slots sit unused. To change the limit you have to **edit the code and recompile**.

With `malloc` the question becomes: *how much memory do I need right now?* The answer can come from a file, from the keyboard, from a calculation.

### 🛒 malloc: Placing an Order with the Warehouse

The function is declared in `<stdlib.h>`:

```c
void* malloc(size_t size);
```

It takes a number of **bytes** and returns an address, or `NULL` if memory has run out. The `void*` type is a "typeless" pointer: in C you can assign it to any pointer without a cast.

```c
Point2D* p = malloc(sizeof(Point2D));	// room for ONE point
if(p == NULL) {
	// out of memory: we can't go on
	return 1;
}
p->x = 0.12;
p->y = 0.34;
```

Here's the parallel with the array you already know:

| 🏷️ | 📏 Static allocation | 🏗️ Dynamic allocation |
|---|---|---|
| 💻 Code | `Point2D p;` | `Point2D* p = malloc(sizeof(Point2D));` |
| 📍 Where it lives | Stack | Heap |
| 🔑 Access | `p.x` | `p->x` |
| 🧹 Cleanup | Automatic | `free(p);` |
| 🆘 If space runs out | The program crashes | You get `NULL` and can react |
| 📏 Size | Decided by the programmer | Decided by the program |

The last row is the most valuable one: with `malloc` a failure becomes a **piece of news** you can handle, not a crash.

### 📏 The sizeof Trick

Never write the number of bytes by hand. Always use `sizeof`:

```c
Point2D* one = malloc(sizeof(Point2D));		// one point
Point2D* many = malloc(n * sizeof(Point2D));	// n points, like an array
```

With `many` you get a dynamic array: `many[0]`, `many[1]` work as usual, because the memory is contiguous. There's also a variant that doesn't repeat the type and therefore survives if you change it someday:

```c
Point2D* many = malloc(n * sizeof *many);	// sizeof of the pointed-to object
```

If one day `Point2D` becomes `Point3D`, this line stays correct without touching it. It's the difference between saying "one pizza per person" and saying "eight pizzas": the first sentence still holds when your friends become nine.

### 🔨 The Real-World Case in es-1

Open [`PointsLib.c`](./es-1/PointsLib.c) in es-1. The `appendNode` function starts like this:

```c
LinkedList* newNode = malloc(sizeof(LinkedList));
if(newNode == NULL)
	return 0;
```

Three things to notice:

1. `LinkedList` contains a 16-byte `Node` and an 8-byte pointer, so `sizeof(LinkedList)` is 24 on 64-bit machines (the compiler could have added padding, as we saw in chapter 2).
2. The `== NULL` check comes **right after** the request, before the pointer is used.
3. On failure the function returns 0 and the reading stops, keeping the nodes already allocated. That's the design choice: *a partial list beats no list at all*.

### 🧹 free: Giving the Keys Back

```c
free(p);
p = NULL;	// good habit: the pointer no longer points to anything valid
```

There are four rules, and you can remember them like the rules of a car rental:

1. every `malloc` must have **exactly one** `free`;
2. you return **only** what was obtained with `malloc`, never stack variables;
3. after `free` you **don't touch** that memory anymore;
4. you don't return the same key **twice**.

The `freeList` function in es-1 shows the first rule in action on lots of blocks:

```c
void freeList(LinkedList* pList) {
	while(pList != NULL) {
		LinkedList* next = pList->next;	// I save the next one BEFORE freeing
		free(pList);
		pList = next;
	}
}
```

> 🐛 **Bug hunt.** What would happen if you swapped the two middle lines of the loop, that is, if you did `free(pList)` and **then** read `pList->next`? We'll find out in chapter 10, but try to picture it already.

### 📋 malloc for Multiple Elements: A Hand-Made Array

Let's look at a concrete case where `malloc` replaces the array from es-0, to see the difference in approach. The number of points is decided by the user while the program is running:

```c
int n = 0;
scanf("%d", &n);
Point2D* pts = malloc(n * sizeof *pts);	// n slots, decided right now
if(pts == NULL)
	return 1;
for(int i = 0; i < n; i++)
	scanf("%lf %lf", &pts[i].x, &pts[i].y);	// used just like a normal array
free(pts);
```

Notice that after the `malloc`, **`pts[i]` works like in an array**: the memory is contiguous and pointer arithmetic does the rest. It's proof that arrays and pointers are close cousins. What changes is the place (heap instead of stack), the moment the size is decided (now instead of at compile time) and who's responsible for cleanup (you).

There's a variant, `calloc(n, sizeof *pts)`, which not only reserves the memory but also **zeroes it**. It's handy when you want to avoid reading random values (remember chapter 10).

> 🧭 An edge case to keep an eye on: if `n` is 0, `malloc(0)` may return `NULL` or a valid pointer, depending on the implementation. Check `n > 0` **before** allocating.

### 🔄 The Flow of a Request

```mermaid
sequenceDiagram
	participant P as 🎮 Your program
	participant A as 🏭 Allocator
	P->>A: malloc(24)
	alt memory available
		A-->>P: address of the block
		P->>P: I use the block
		P->>A: free(address)
	else memory exhausted
		A-->>P: NULL
		P->>P: I handle the failure
	end
```

### 🚦 What Happens When You Don't Handle NULL

```mermaid
flowchart TD
	A["malloc(...)"] --> B{"Result equal to NULL?"}
	B -->|Yes| C["✅ I handle it: exit, warn, return the partial result"]
	B -->|No| D["✅ I use the pointer"]
	D --> E["free when I'm done"]
	B -.->|"Check forgotten"| F["❌ Write through NULL, the program crashes"]
```

> 📌 **Remember:** `malloc` takes bytes and returns an address (or `NULL`), `sizeof` tells you how many bytes you need, `free` gives the memory back. One `malloc`, one `free`.

#### 🧪 Your turn

Write a program that asks how many `double` numbers you want to store, allocates them with `malloc(n * sizeof *v)`, reads them from the keyboard, prints their average and frees the memory.

#### Reflection 🛸

*Asking for memory is easy; giving it back is what separates a well-mannered program from one that leaves the dishes on the table.*

<a id="cap04-EN"></a>
## 📈 Chapter 4: realloc and Arrays That Grow

### 🎒 The Backpack That Stretches

`malloc` solves the problem of choosing the size *once*. But what if the data trickles in one piece at a time and you don't know how many there'll be? Picture collecting items in a game: every time your backpack fills up, you buy a bigger one and **move everything into it**.

That's exactly what `realloc` does.

```c
void* realloc(void* ptr, size_t newSize);
```

It takes the existing block and a new number of bytes, and returns the address of the resized block.

> 🧭 `realloc` isn't used in the es-0 and es-1 files. We study it because it's **the natural alternative** to the list: comparing the two will show you why the list exists.

### ⚙️ What It Really Does

```mermaid
flowchart TD
	A["realloc(ptr, newSize)"] --> B{"Is there free space after the block?"}
	B -->|Yes| C["🟢 The block grows in place, same address"]
	B -->|No| D["🟡 Allocates a new block"]
	D --> E["Copies the old data"]
	E --> F["Frees the old block"]
	F --> G["Returns the NEW address"]
	A -.->|"Out of memory"| H["🔴 Returns NULL, the old block stays intact"]
```

Three consequences, all important:

1. **The address may change.** After the call you must use the returned value, not the old pointer.
2. **The old block may disappear.** Every other pointer that pointed inside the old block becomes invalid.
3. **If it fails it returns `NULL`**, but the original block is still yours and has to be freed.

### 🚫 The Wrong Way

```c
data = realloc(data, newCap * sizeof(Node));	// ❌ don't do this
```

If `realloc` fails it returns `NULL`, that `NULL` overwrites `data` and the original block becomes unreachable: **a memory leak**, plus you lose your data. It's like throwing away the key to the cellar while you're trying to open it with the new one.

### ✅ The Right Way: A Temporary Pointer

```c
Node* tmp = realloc(data, newCap * sizeof(Node));
if(tmp == NULL) {
	// failed: data is still valid, I can keep it, save it or free it
	break;
}
data = tmp;	// only now do I update the main pointer
cap = newCap;
```

It's the same safety pattern you'll see in `appendNode`: first you try on a scratch variable, then you commit.

### 📊 How to Grow the Array: The Doubling Rule

Growing by **one** slot at a time means copying the whole array on every insertion. With a thousand points that's hundreds of thousands of copies. The classic strategy is to **double** the capacity when it fills up:

```c
Node* data = NULL;	// realloc(NULL, n) is equivalent to malloc(n)
int len = 0;			// how many elements it really holds
int cap = 0;			// how many it can hold
Node tmp;

while(fscanf(f, "%lf\t%lf", &tmp.x, &tmp.y) == 2) {
	if(len == cap) {
		int newCap = (cap == 0) ? 4 : cap * 2;
		Node* grown = realloc(data, newCap * sizeof(Node));
		if(grown == NULL)
			break;
		data = grown;
		cap = newCap;
	}
	data[len++] = tmp;	// copies the whole struct with a single assignment
}
```

Every time the capacity runs out, it doubles: 4, 8, 16, 32... With 1000 points the resizes number about ten, not a thousand. It's like splitting the bill at the pizzeria: better to grab a big table right away than to move every time another friend arrives.

```mermaid
stateDiagram-v2
	[*] --> Empty
	Empty --> Cap4: first insertion
	Cap4 --> Cap4: len less than 4
	Cap4 --> Cap8: len equals 4, doubles
	Cap8 --> Cap16: len equals 8, doubles
	Cap16 --> Cap32: len equals 16, doubles
```

### 🧠 The Weak Spot: The Block Moves

Remember consequence number 2? If you hold a pointer to an element of the array and then call `realloc`, that pointer may point to a freed block:

```c
Node* first = &data[0];
data = realloc(data, bigger);	// the block may move
first->x = 9.9;								// ❌ first still points to the old address
```

It's the classic inventory mess: you wrote "the sword is on shelf 3", then the store moves and shelf 3 no longer exists.

The **linked list** is the answer to this problem: every node is an **independent** block that never moves. Adding an element doesn't force you to copy anything.

### 🆚 A First Taste of the Comparison

| 🏷️ | 📈 Dynamic array (`realloc`) | 🔗 Linked list |
|---|---|---|
| 🧱 Memory | A single contiguous block | Lots of little scattered blocks |
| ➕ Adding | May cost a full copy | A single `malloc` |
| 🔢 Access to element *i* | Immediate: `data[i]` | You have to walk from the head |
| 📍 Element addresses | May change | Stay stable |

Chapter 5 will complete the comparison with what's missing.

> 📌 **Remember:** `realloc` resizes and may move. Always use it with a temporary pointer and double the capacity instead of growing by one slot.

#### 🧪 Your turn

Start from the program in chapter 3 and make it read numbers **until the user types 0**, without asking beforehand how many there will be, using doubling with `realloc`.

#### Reflection 🪁

*Sometimes the best fix for a block that keeps moving is to stop having just one.*

<a id="cap05-EN"></a>
## 🔗 Chapter 5: Linked Lists

### 🗺️ The Treasure Hunt

Ever been on a treasure hunt? You talk to the first organizer, who hands you a slip of paper: *"the next clue is behind the fountain"*. Behind the fountain you find a second slip that sends you somewhere else, and so on, until one slip says *"the end"*.

Nobody knows the whole route: each stop knows **only** where the next one is. A linked list works exactly like that.

### 🧱 The Node

Each stop is a **node**: a piece of data plus a pointer to the next node. Here's the declaration in [`PointsLib.h`](./es-1/PointsLib.h) of es-1:

```c
typedef Point2D Node;		// the "generic type": only this line changes

typedef struct LinkedList {
	Node node;							// the data
	struct LinkedList* next;	// the slip pointing to the next stop
} LinkedList;
```

#### 🎭 The Generics Trick

Other languages have *generics* (`List<T>`). C doesn't, but with a `typedef` you get a similar result: the list only talks about `Node`, and `Node` is an alias of `Point2D`. To store integers instead of points you'd just change that line and adapt reading and printing. The tradeoff is that the `readPoints` and `printPoints` functions still know about the `.x` and `.y` fields: we have an *almost* generic list, and that's a deliberate teaching choice.

#### 🏷️ Why the `struct LinkedList` Tag

Inside the struct, the `next` field has type `struct LinkedList*`, not `LinkedList*`. We hinted at the reason in chapter 2: the name `LinkedList` created by the `typedef` only exists **after** the closing brace. If the struct were anonymous, `struct LinkedList*` would denote an incomplete, *different* type and the compiler would complain about incompatible types.

### 🧭 What It Looks Like in Memory

```mermaid
flowchart LR
	H(["head"]) --> N1["0.12 | 0.34<br/>next"]
	N1 --> N2["0.56 | 0.78<br/>next"]
	N2 --> N3["1.00 | 2.00<br/>next"]
	N3 --> X(["NULL"])
	T(["tail"]) -.-> N3
```

Three pieces you need to know:

- **`head`**: the pointer to the first node. If you lose it, you lose the whole list (and you're left with unreachable heap blocks).
- **`tail`**: a pointer to the last node, handy for appending at the end without starting over from the beginning.
- **`NULL`** in the `next` of the last node: it's the *end* signal. An empty list is simply `head == NULL`.

### 🆚 Array vs List, the Full Comparison

| 🏷️ | 📏 Array (es-0) | 🔗 List (es-1) |
|---|---|---|
| 🧱 Memory layout | Contiguous block | Scattered, linked nodes |
| 📏 Size | Fixed (`MAX_POINTS`) | Grows node by node |
| 🔢 Access to the k-th | Immediate (`points[k]`) | Walk from `head` |
| ➕ Append at the tail | Only if there's room | One `malloc` and two pointers |
| 💾 Memory used | Just the data | Data **plus** one pointer per node |
| 🧹 Cleanup | Automatic (stack) | Manual (`freeList`) |
| 📍 Addresses | Fixed | Fixed, even after adding |
| 🎮 Metaphor | Movie theater with numbered seats | Pizza night where chairs get added |

Neither one always wins. The array is unbeatable when you know how many elements you need and want access by index. The list shines when data arrives in waves and you have no idea how many.

### 🔁 Walking the List

To visit every node you start at `head` and follow `next` until you hit `NULL`. This is the heart of the `printPoints` function in es-1:

```c
for(const LinkedList* cur = pList; cur != NULL; cur = cur->next)
	fprintf(outstream, "%.2f\t%.2f\n", cur->node.x, cur->node.y);
```

Put it next to the es-0 loop:

```c
// es-0: array
for(int i = 0; i < size && pList != NULL; i++)
	fprintf(outstream, "%.2f\t%.2f\n", pList[i].x, pList[i].y);

// es-1: list
for(const LinkedList* cur = pList; cur != NULL; cur = cur->next)
	fprintf(outstream, "%.2f\t%.2f\n", cur->node.x, cur->node.y);
```

The index `i` became the pointer `cur`, and `i++` became `cur = cur->next`. The stop condition is no longer a number, it's a `NULL`. Notice too that **the list doesn't need the `size` parameter**: it knows on its own when it ends.

> 🐛 **Bug hunt.** In es-0 the `pList != NULL` condition sits inside the `for`, and gets checked on *every* iteration even though `pList` never changes. It's a deliberate redundancy: a single check before the loop would do.

### ➕ Appending at the Tail: `appendNode`

The heart of es-1 is this [function](./es-1/PointsLib.c):

```c
static int appendNode(LinkedList** head, LinkedList** tail, const Node* n) {
	LinkedList* newNode = malloc(sizeof(LinkedList));
	if(newNode == NULL)
		return 0;
	newNode->node = *n;	// copies the whole point with a single assignment
	newNode->next = NULL;	// the new node is the last one
	if(*head == NULL)
		*head = newNode;			// empty list: it's also the first
	else
		(*tail)->next = newNode;	// otherwise I hook it onto the last one
	*tail = newNode;					// now I'm the last one
	return 1;
}
```

```mermaid
flowchart TD
	A["New point read"] --> B["malloc of a node"]
	B --> C{"malloc succeeded?"}
	C -->|No| Z["I return 0: the reading stops"]
	C -->|Yes| D["I copy the point into the node and set next to NULL"]
	D --> E{"Is the list empty?"}
	E -->|Yes| F["head points to the new node"]
	E -->|No| G["The next of the last node points to the new node"]
	F --> H["tail points to the new node"]
	G --> H
	H --> I["I return 1"]
```

Notice that the node is allocated **only after** a point has been successfully read: in the `while` condition of `readPoints`, the order `fscanf(...) == 2 && appendNode(...)` guarantees an empty node is never created. While in es-0 you write straight into `pList[count]`, in es-1 you first read into a scratch variable (`Node tmp`) and only if everything goes well do you create the node.

> 🐛 **Bug hunt.** `appendNode` sits inside the `while` condition: a function with **side effects** in a condition is hard to read and even harder to debug. It would be clearer to move it into the loop body.

### 🔬 Building It Step by Step

Let's follow [`readPoints`](./es-1/PointsLib.c) while it reads a three-point file. I suggest drawing the nodes on a sheet of paper as you read.

| 🔢 Step | 📖 What happens | 📍 `head` | 🏁 `tail` | 🔗 List |
|---|---|---|---|---|
| 0 | Start, `*head = NULL` | `NULL` | `NULL` | empty |
| 1 | Read (0.12, 0.34): list is empty, so the node is also the first | node A | node A | A |
| 2 | Read (0.56, 0.78): `A.next = B`, then `tail = B` | node A | node B | A, B |
| 3 | Read (1.00, 2.00): `B.next = C`, then `tail = C` | node A | node C | A, B, C |
| 4 | `fscanf` finds no more data and returns `EOF` (not 2): the loop stops | node A | node C | A, B, C |

Two important observations:

1. **`head` changes only once**, at the first node. After that it stays put, and `tail` does all the work.
2. **In steps 2 and 3 the list is never walked**: thanks to `tail`, the hook-up always costs the same, whether there are three nodes or three thousand. Without `tail` you'd have to restart from `head` and hop node by node to reach the end.

It's the same idea as a bookmark: keeping your finger on the last page you read saves you from flipping through the book from the start.

### 🎯 The Double Asterisk: Why `LinkedList**`

The question that trips everyone up: why are `head` and `tail` passed as `LinkedList**` and not as `LinkedList*`?

Because C passes **everything by value**, pointers included. When you pass `head` to a function, the function receives a **copy** of the pointer. If it modifies it, it modifies the copy, and the original stays as it was:

```c
// ❌ Doesn't work: it only changes the local copy
void addWrong(LinkedList* head, LinkedList* n) {
	head = n;
}

// ✅ Works: I receive the ADDRESS of the head variable
void addRight(LinkedList** head, LinkedList* n) {
	*head = n;	// I write into the caller's original variable
}
```

The rule holds for every type: *if a function has to change a variable of the caller, it must receive its address*. An `int` variable requires `int*`, and a variable that is **already a pointer** requires a pointer to pointer.

```mermaid
sequenceDiagram
	participant M as main
	participant R as readPoints
	participant A as appendNode
	M->>R: readPoints(&points, ...)
	Note over M: points is NULL
	R->>R: *head = NULL
	R->>A: appendNode(head, &tail, &tmp)
	A->>A: *head = newNode
	A-->>R: 1
	R-->>M: count
	Note over M: points now points to the first node
```

In es-1's `main.c` the first line shows it nicely: you declare `LinkedList* points = NULL;` and pass `&points`.

### 🔄 Alternative: Inserting at the Head

Inserting at the beginning is simpler, because you don't need `tail`:

```c
LinkedList* newNode = malloc(sizeof(LinkedList));
if(newNode == NULL)
	return 0;
newNode->node = *n;
newNode->next = *head;	// the new node points to the old first one
*head = newNode;				// the new node becomes the first
```

The downside is that the order gets **reversed**: the file `A, B, C` would produce the list `C, B, A`. That's why es-1 inserts at the tail.

### 🗑️ Freeing Everything

Every node is a `malloc`, so every node wants its own `free`. We saw the `freeList` code in chapter 3: it saves `next` before freeing, otherwise the way to the next node would be lost.

```mermaid
stateDiagram-v2
	[*] --> Empty: head = NULL
	Empty --> WithNodes: appendNode
	WithNodes --> WithNodes: appendNode
	WithNodes --> Freed: freeList
	Freed --> [*]
```

> 📌 **Remember:** a node is a piece of data plus a pointer to the next one. `head` is the start, `NULL` is the end. To change `head` from inside a function you need `LinkedList**`.

#### 🧪 Your turn

Write a function `int listLength(const LinkedList* list)` that walks the list and counts the nodes. Then rewrite `appendNode` so that it inserts **at the head**, and watch how the print order changes.

#### Reflection 🧲

*A chain is only as strong as its weakest link, but you lose everything if you forget where it starts.*

<a id="cap06-EN"></a>
## 📂 Chapter 6: Text Files, r, w and a

### 💾 Why Save

So far everything the program knows vanishes when it ends. **Persistence** means making data outlive the execution by writing it to disk. Like a video game save: turn off the console, and the next day your hero is right where you left him.

**Text** files are the simplest kind: they contain readable characters, and any editor can open them. Your [`pointsList.txt`](./es-1/pointsList.txt) is made like this:

```
0.12	0.34
0.56	0.78
1.00	2.00
```

One line per point, the two numbers separated by a tab.

### 🔑 FILE*, fopen and fclose

Working with a file takes three steps, like borrowing a book from the library: **take it, use it, return it**.

```c
FILE* f = fopen("pointsList.txt", "r");	// 1. I open: I get a "bookmark"
if(f != NULL) {
	// 2. I use f with fscanf, fprintf...
	fclose(f);	// 3. I ALWAYS close
}
```

`FILE*` is a pointer to a structure managed by the standard library. You don't see its fields: you just use it as a handle. If the file can't be opened, `fopen` returns `NULL`, which is why you **always** check before using it.

### 🔀 The Three Modes

| 🏷️ | 📖 `"r"` read | ✍️ `"w"` write | ➕ `"a"` append |
|---|---|---|---|
| 🎯 Purpose | Read | Write from scratch | Add at the end |
| 📄 If the file doesn't exist | Error (`NULL`) | **Creates** it | **Creates** it |
| 🔥 If the file exists | Leaves it as is | **Wipes everything** | Keeps the contents |
| 📍 Starting position | Beginning | Beginning (empty file) | **End** |
| 👁️ Can you read? | Yes | No | No |
| 🎮 Metaphor | Reading a notebook | Burning the notebook and starting over | Writing on the first free page |

> ⚠️ `"w"` is the most dangerous mode: it opens the file and **empties it right away**, before you've even written anything. By mistake, a `"w"` instead of `"a"` wipes your history.

```mermaid
flowchart TD
	Q["What do I need to do with the file?"] --> R{"Read existing data?"}
	R -->|Yes| M1["fopen with r"]
	R -->|No| S{"Do I need to keep what's already there?"}
	S -->|Yes| M2["fopen with a"]
	S -->|No| M3["fopen with w"]
```

### 📖 Reading with fscanf

`fscanf` is the sister of `scanf`, but it reads from a file. It returns **how many values it managed to read**, and that's the number to check:

```c
Node tmp;
while(fscanf(f, "%lf\t%lf", &tmp.x, &tmp.y) == 2) {
	// here I definitely have two valid numbers
}
```

When the file ends, or there's text that isn't a number, `fscanf` returns less than 2 and the loop stops.

Two details that always cause confusion:

1. **`%lf` for reading, `%f` for writing.** A `double` is read with `%lf` but printed with `%f` (the library promotes floats to double in the print functions, not in the read ones).
2. **In a read format, a whitespace character means "any amount of whitespace".** So the `\t` in `"%lf\t%lf"` also accepts spaces or newlines.

#### 🕳️ The feof Trap

In the [`PointsLib.c`](./es-0/PointsLib.c) of es-0 the loop contains `!feof(f)`. It sounds reasonable ("while the file isn't finished"), but `feof` becomes true **only after** a failed read attempt. The correct check is already the `fscanf(...) == 2`: the other one is redundant.

> 🐛 **Bug hunt.** `!feof(f)` is useless in both versions, and in other contexts it's a straight-up bug (the last line gets processed twice). Golden rule: **check the value returned by the read, not `feof`**.

### ✍️ Writing with fprintf

```c
fprintf(outstream, "%.2f\t%.2f\n", cur->node.x, cur->node.y);
```

It's identical to `printf`, with one extra first argument: **where to write**. `%.2f` prints two decimal digits, `\t` and `\n` add the tab and the newline.

#### 🖥️ A Neat Trick: The Screen Is a File

`stdout` (the screen) is a `FILE*` too. That's why `printPoints` can serve **two destinations** with the same code:

```c
FILE* outstream = stdout;	// I start from the screen
if(fname != NULL)
	outstream = fopen(fname, "a");	// if I'm given a name, I open the file
if(outstream == NULL)
	outstream = stdout;							// if opening fails, I fall back to the screen
```

Calling `printPoints(list, NULL)` prints to the screen, `printPoints(list, "out.txt")` writes to the file. One function, two behaviors, and an automatic plan B.

> 🐛 **Bug hunt.** In es-0 the closing is `if(fname != NULL || outstream != stdout) fclose(outstream);`. If `fopen` fails, `outstream` goes back to `stdout` but `fname != NULL` is still true: the program **closes the screen**! In es-1 the condition is simplified to `outstream != stdout`. Can you explain why that's enough?

### 🎮 An Example: Saving the Game

Let's use the `Player` from chapter 2 for a classic: saving a game. Here the right mode is `"w"`, because we care about **the latest state only**:

```c
FILE* f = fopen("save.txt", "w");	// wipes the previous save
if(f != NULL) {
	fprintf(f, "%s\t%d\t%.1f\t%.1f\n", hero.name, hero.hp, hero.x, hero.y);
	fclose(f);
}
```

And to load it back:

```c
f = fopen("save.txt", "r");
if(f != NULL) {
	if(fscanf(f, "%19s\t%d\t%lf\t%lf", hero.name, &hero.hp, &hero.x, &hero.y) == 4)
		printf("Welcome back, %s!\n", hero.name);
	fclose(f);
}
```

Three details:

1. `hero.name` is an array of `char`, so you **pass it without `&`**: the name of an array already works as an address.
2. `%19s` limits the read to 19 characters, leaving room for the `\0` terminator in a 20-slot array. Without the limit, a long name would write **outside the array**.
3. `%s` stops at the first space, so it can't hold names like "Aria Stark". For those you need other functions, which we don't cover.

With `"a"` instead you'd get a **log** of all the games, one under the other: same code, different philosophy.

### 🔄 The Full Loop of a Read

```mermaid
sequenceDiagram
	participant P as 🎮 Program
	participant L as 📚 Library
	participant D as 💾 Disk
	P->>L: fopen("pointsList.txt", "r")
	L->>D: open the file
	D-->>L: ok
	L-->>P: FILE*
	loop while fscanf returns 2
		P->>L: fscanf(f, ...)
		L->>D: read the next characters
		D-->>L: characters
		L-->>P: 2 values read
	end
	P->>L: fclose(f)
```

```mermaid
stateDiagram-v2
	[*] --> Closed
	Closed --> Open: fopen succeeded
	Closed --> Error: fopen returns NULL
	Open --> Open: fscanf or fprintf
	Open --> Closed: fclose
	Error --> [*]
	Closed --> [*]
```

### ⌨️ Plan B: The Keyboard

If the file doesn't exist (`fopen` returns `NULL`), `readPoints` doesn't give up: it asks the user how many points to enter and reads them from the keyboard. It's an example of a **program that adapts**: same function, two data sources, and the caller never notices.

> 🐛 **Bug hunt.** The `scanf("%d", &count)` doesn't check the returned value. If you type a letter, `scanf` doesn't consume the character and the `do...while` loop **spins forever**. Try it!

### 🔬 Inside fscanf: What It Really Reads

The file is a sequence of characters, with an **internal cursor** that moves forward on every read. Take this content, where `\t` is the tab and `\n` is the newline:

```
0.12\t0.34\n0.56\t0.78\n
```

Every call to `fscanf(f, "%lf\t%lf", ...)` does three things: it skips leading whitespace, converts the first number, converts the second. The cursor stops **right after** the last character used, so the next call still finds the `\n`. No problem: `%lf` skips whitespace on its own, newline included.

| 📥 Situation | 🔢 Returned value | 🎯 Effect on the loop |
|---|---|---|
| Two valid numbers | 2 | The loop continues |
| A number and then text (`0.56 abc`) | 1 | The loop stops |
| Text instead of the first number | 0 | The loop stops |
| End of file | `EOF` (usually -1) | The loop stops |

That's why the `== 2` check is the only truly reliable one: it covers end of file, incomplete lines and corrupted lines **in a single test**.

### 📈 What Happens on Every Run of es-0

Here's a surprise, and it's deliberate. In es-0 the program **reads** from `pointsList.txt` and then **appends** the same points to the same file. Starting from 3 lines:

| 🔢 Run | 📖 Points read | ➕ Points added | 📄 Lines at the end |
|---|---|---|---|
| Start | | | 3 |
| 1st | 3 | 3 | 6 |
| 2nd | 6 | 6 | 12 |
| 3rd | 10 (cap) | 10 | 22 |
| 4th | 10 | 10 | 32 |

The file doubles until it hits the `MAX_POINTS` cap, then grows by 10 at a time. It's like putting the photocopier in a loop on the very sheet you're copying.

In es-1 the choice is different: it reads from `pointsList.txt` and appends to a **second file**, `pointsListOut.txt`. The input never changes and the output is a log that grows on every run, like a diary.

> 📌 **Remember:** `"r"` reads (and the file must exist), `"w"` wipes and starts over, `"a"` adds at the end. You check `fopen`, you check `fscanf == 2`, you close with `fclose`.

#### 🧪 Your turn

In es-1, change the open mode from `"a"` to `"w"` and run the program three times: what does `pointsListOut.txt` contain? Then restore `"a"` and repeat.

#### Reflection 🍩

*A file is the memory that survives the computer's sleep, as long as you choose wisely between rewriting and adding.*

<a id="cap07-EN"></a>
## 🧩 Chapter 7: Multi-File Projects

### 🍽️ The Menu and the Kitchen

A restaurant has a **menu** (what you can order) and a **kitchen** (how it gets made). The customer doesn't need to know the recipe: reading the menu is enough. A well-organized C program does the same thing, splitting itself into:

| 🏷️ | 📜 `.h` file (header) | 🍳 `.c` file (source) |
|---|---|---|
| 🎮 Metaphor | The menu | The kitchen |
| 📋 Content | Declarations: types, macros, prototypes | Definitions: the code of the functions |
| 👥 Who reads it | Anyone using the library | Whoever writes it, and the linker |
| 🔨 Compiled? | No, it gets **included** | Yes, it produces an `.o` file |

In our project: [`PointsLib.h`](./es-1/PointsLib.h) is the menu, [`PointsLib.c`](./es-1/PointsLib.c) is the kitchen and [`main.c`](./es-1/main.c) is the customer placing the order.

### 📜 Anatomy of a Header

```c
#ifndef POINTS_LIB_H
#define POINTS_LIB_H

#define MAX_POINTS 10
#define FILE_NAME "pointsList.txt"

typedef struct { double x; double y; } Point2D;

int readPoints(LinkedList**, const int, const char*);	// prototype
void printPoints(const LinkedList*, const char*);

#endif
```

Four ingredients:

1. **Include guard** (`#ifndef ... #define ... #endif`): more on it in a second.
2. **Macros** (`#define`): text substitutions done *before* compilation. No `=` and no `;`. Wherever the compiler reads `MAX_POINTS`, it will see `10`.
3. **Types** (`typedef`): needed by both `main.c` and `PointsLib.c`.
4. **Prototypes**: they tell the compiler *what a function looks like* (name, parameters, return type) without showing the body. In prototypes the parameter names can be left out, as in our case.

### 🛡️ The Include Guard

If `main.c` includes `PointsLib.h` and also another header that includes it in turn, the compiler sees the same definitions **twice** and throws a fit ("redefinition of Point2D"). The include guard prevents the double read:

```mermaid
flowchart TD
	A["#include PointsLib.h"] --> B{"POINTS_LIB_H already defined?"}
	B -->|No, first time| C["Defines POINTS_LIB_H and reads the content"]
	B -->|Yes, already included| D["Skips everything up to #endif"]
```

It's like the stamp on your wrist at a club: if you already have the stamp, you don't pay the entrance again.

### 📎 Quotes or Angle Brackets?

| ✏️ Writing | 📍 Where it looks | 🎯 Used for |
|---|---|---|
| `#include <stdio.h>` | System folders | Standard libraries |
| `#include "PointsLib.h"` | The project folder first | **Your own** headers |

### 🔒 `static`: Private Functions

In [`PointsLib.c`](./es-1/PointsLib.c) of es-1 the `appendNode` function is declared `static`. That means it's visible **only inside that file**: `main.c` can't call it, and it doesn't appear in the header. It's the kitchen having a tool that isn't on the menu. As far as the main program is concerned, only `readPoints` matters, while `appendNode` is an internal detail.

### 🏭 From Source to Executable: The Stages

`gcc` doesn't do just one thing: it chains four phases.

```mermaid
flowchart LR
	A["main.c"] --> P1["1. Preprocessor<br/>expands includes and macros"]
	P1 --> C1["2. Compiler<br/>translates to assembly"]
	C1 --> S1["3. Assembler"]
	S1 --> O1["main.o"]
	B["PointsLib.c"] --> P2["Preprocessor"]
	P2 --> C2["Compiler"]
	C2 --> S2["Assembler"]
	S2 --> O2["PointsLib.o"]
	O1 --> L["4. Linker<br/>stitches the pieces together"]
	O2 --> L
	L --> E["main (executable)"]
```

The `.o` files (**object files**) are incomplete machine code: `main.o` knows a function called `readPoints` *exists*, but doesn't know where it lives yet. It's the **linker** that connects the call to the definition.

### ⌨️ Compiling by Hand, Step by Step

```
gcc -std=c99 -Wall -pedantic -c main.c							# produces main.o
gcc -std=c99 -Wall -pedantic -c PointsLib.c					# produces PointsLib.o
gcc -std=c99 -Wall -pedantic -o main main.o PointsLib.o	# links and produces main
```

Or everything in one go:

```
gcc -std=c99 -Wall -pedantic -o main main.c PointsLib.c
```

| 🚩 Option | 📖 Meaning |
|---|---|
| `-std=c99` | Use the C99 standard |
| `-Wall` | Turn on the main warnings: read them, don't ignore them |
| `-pedantic` | Flag everything that goes outside the chosen standard |
| `-c` | Compile and **don't** link: stops at the `.o` file |
| `-o name` | Give a name to the output file |

### 🚨 Three Typical Errors and What They Say

| 💬 Message | 🔍 Probable cause | 🛠️ Fix |
|---|---|---|
| `implicit declaration of function 'readPoints'` | `#include "PointsLib.h"` is missing | Add the include |
| `undefined reference to 'readPoints'` | The linker didn't find the definition | Add `PointsLib.c` (or `.o`) to the link command |
| `redefinition of 'Point2D'` | Header included twice, include guard missing | Add `#ifndef ... #endif` |

### 🧭 Golden Rules for Organizing a Project

Before moving on to make, six habits that will spare you arguments with the compiler:

1. **One `.h` and `.c` pair per topic.** Points live in `PointsLib`, any menu handling would live in another module.
2. **In the header, only what the users of the module need.** Internal tools (like `appendNode`) stay in the `.c` and are `static`.
3. **No function bodies in the header.** Only prototypes, types and macros. Otherwise, by including it in two files, the linker would find two copies of the same function.
4. **Every header has its own include guard**, always, even if it seems pointless.
5. **Every `.c` includes the header that concerns it**, so the compiler checks that prototype and definition match.
6. **File and function names speak for themselves.** `readPoints` tells you what it does, `rp` doesn't.

> 📌 **Remember:** headers declare, sources define. You compile each `.c` into an `.o` and then the linker stitches them together. With the include guard you can include a header anywhere without fear.

#### 🧪 Your turn

Deliberately remove the `#include "PointsLib.h"` line from `main.c` and compile. Then put it back and remove `PointsLib.c` from the link command. What message shows up in the two cases?

#### Reflection 🦖

*Splitting the work into files is like splitting a recipe into steps: clearer for everyone, including you three months from now.*

<a id="cap08-EN"></a>
## 🛠️ Chapter 8: Make and Makefiles

### 😩 The Problem: Too Many Commands

In the previous chapter you saw that compiling takes three commands (or one monstrously long one). With two files it's bearable. With twenty it becomes torture. And it gets worse: if you change **only** `main.c` and recompile everything, you waste time on files that haven't changed.

It's like rereading the entire history textbook just to fix a single date.

### 🤖 What make Is

**`make`** is a program that reads an instruction file, called a `Makefile`, and figures out on its own **what to recompile**. It's based on a simple idea: *if a file is older than the files it depends on, it needs to be rebuilt*.

```mermaid
flowchart TD
	T["main"] --> O1["main.o"]
	T --> O2["PointsLib.o"]
	O1 --> C1["main.c"]
	O1 --> H1["PointsLib.h"]
	O2 --> C2["PointsLib.c"]
	O2 --> H2["PointsLib.h"]
```

If you touch `PointsLib.c`, only `PointsLib.o` and `main` need rebuilding. `main.o` stays as it is.

### 📜 Our Makefile

It's identical in [`es-0`](./es-0/Makefile) and in [`es-1`](./es-1/Makefile): it works in both because the **file names** are the same.

```makefile
CC = gcc
CFLAGS = -std=c99 -Wall -pedantic
TARGET = main
OBJS = main.o PointsLib.o

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $(OBJS)

%.o: %.c PointsLib.h
	$(CC) $(CFLAGS) -c $<

clean:
	rm -f $(OBJS) $(TARGET)

.PHONY: clean
```

#### 🧱 A Rule Has Three Parts

```
target: dependencies
	command
```

| 🧩 Part | 📖 Meaning | 🎮 Metaphor |
|---|---|---|
| Target | The file you want to get | The finished dish |
| Dependencies | The files it depends on | The ingredients |
| Command (*recipe*) | How to produce it | The recipe |

> ⚠️ Command lines must start with a **tab**, not with spaces. If you use spaces, make answers with the cryptic `*** missing separator. Stop.`

#### 🔤 Variables

The first four lines are variables: you define them with `NAME = value` and use them with `$(NAME)`. If tomorrow you change compiler or options, you touch a single line.

#### ✨ Automatic Variables

| 🔣 Symbol | 📖 Value | 💡 In our case |
|---|---|---|
| `$@` | The name of the target | `main` |
| `$<` | The **first** dependency | `main.c` |
| `$^` | **All** the dependencies | `main.o PointsLib.o` |

#### 🧬 The Generic Rule

`%.o: %.c PointsLib.h` means: *"to build any file `X.o`, start from `X.c` and the header"*. The `%` is a wildcard. With a single line you cover every `.c` in the project. If you add `utils.c`, you just put `utils.o` in the `OBJS` list.

> 🐛 **Bug hunt.** Since `PointsLib.h` is among the dependencies of the generic rule, changing it recompiles **every** `.o`, even the ones that don't use it. That's fine for a small project, but big ones use more refined techniques that we don't cover here.

### 🔬 Make at Work

```
$ make
gcc -std=c99 -Wall -pedantic -c main.c
gcc -std=c99 -Wall -pedantic -c PointsLib.c
gcc -std=c99 -Wall -pedantic -o main main.o PointsLib.o

$ make
make: 'main' is up to date.

$ touch main.c
$ make
gcc -std=c99 -Wall -pedantic -c main.c
gcc -std=c99 -Wall -pedantic -o main main.o PointsLib.o
```

On the second round make does **nothing**: nothing has changed. After `touch main.c` (which updates the file's timestamp) it recompiles only `main.o` and relinks.

```mermaid
sequenceDiagram
	participant U as 👤 You
	participant M as 🤖 make
	participant F as 📁 Files
	U->>M: make
	M->>F: does main exist? is it newer than main.o and PointsLib.o?
	F-->>M: main.c is newer than main.o
	M->>F: gcc -c main.c
	M->>F: gcc -o main main.o PointsLib.o
	M-->>U: executable up to date
```

### 🧹 `clean` and `.PHONY`

`clean` doesn't produce any file: it's a housekeeping command that deletes the `.o` files and the executable. With `rm -f` there's no error if they don't exist. The `.PHONY: clean` line tells make that `clean` is an **action name** and not a file. Without it, if a file called `clean` happened to exist, make would think it's already "done".

### ➕ Adding a File to the Project

Suppose we want to create a new module `utils.c` with its `utils.h`. With by-hand compilation you'd have to remember to add it to every command. With make you touch **two places**:

```makefile
OBJS = main.o PointsLib.o utils.o		// 1. I add the object to the list

%.o: %.c PointsLib.h utils.h				// 2. I declare the dependency on the new header
	$(CC) $(CFLAGS) -c $<
```

The generic rule takes care of the rest: `utils.o` gets built starting from `utils.c`, and the link command, which uses `$(OBJS)`, includes it by itself. On the first run of `make` you'll see one extra line appear, the one that compiles `utils.c`.

To remove it, you do the reverse. That's the point of **centralizing information**: if something is written once, you change it once.

### ⚖️ Make vs Compiling by Hand

| 🏷️ | ⌨️ By hand | 🤖 With make |
|---|---|---|
| 🔢 Commands to remember | One per file, plus the link | Just one: `make` |
| ⏱️ Recompiles everything every time | Yes, if you're not careful | No, only what changed |
| 🙈 Risk of forgetting a file | High | Low |
| 📖 Documents how to build | No | Yes: the Makefile **is** the documentation |
| 🔁 Reproducible by others | Depends on you | Yes, just run `make` |

### ⌨️ The Prompt: Compile, Run, Clean

Here's everything you need to type, for **both** versions. The steps are the same because the Makefiles are identical.

#### 🅰️ With make

```
cd es-0					# I enter the folder (for es-1: cd es-1)
make						# compile
./main					# run
make clean			# delete .o files and executable
```

#### 🅱️ By Hand

```
cd es-0																										@# for es-1: cd es-1
gcc -std=c99 -Wall -pedantic -o main main.c PointsLib.c	# compile and link
./main																										# run
rm -f main																								# clean up
```

#### 📋 The Summary

| 🎬 Action | 🤖 With make | ⌨️ By hand |
|---|---|---|
| Compile | `make` | `gcc -std=c99 -Wall -pedantic -o main main.c PointsLib.c` |
| Run | `./main` | `./main` |
| Clean | `make clean` | `rm -f main` (plus `rm -f *.o` if you compiled in two phases) |
| Rebuild from scratch | `make clean && make` | Repeat the command |
| Simulate without running | `make -n` | Doesn't exist |

#### 🧭 Five Details That Save the Day

1. **The `./` in front of `main`**. The current folder isn't in the command search path: without `./` the terminal looks for `main` elsewhere and doesn't find it.
2. **Run the program from the `es-0` (or `es-1`) folder.** The names `pointsList.txt` and `pointsListOut.txt` are relative to the folder **you launch from**. With `./es-1/main` from the parent folder the file isn't found, and the program switches to the keyboard!
3. **`make clean` doesn't touch the data files.** It doesn't delete `pointsListOut.txt` and it doesn't restore `pointsList.txt` (which in es-0 grows on every run). To bring it back to the original three lines:
	```
	printf '0.12\t0.34\n0.56\t0.78\n1.00\t2.00\n' > pointsList.txt
	rm -f pointsListOut.txt
	```
	The `>` symbol is the terminal version of the `"w"` mode: it wipes and rewrites.
4. **From outside the folder** you can compile with `make -C es-0`, but then step back into the folder to run (point 2).
5. **C23.** To try it, replace `-std=c99` with `-std=c2x` in the `CFLAGS` line of the Makefile (or `-std=c23` with a recent gcc).

> 📌 **Remember:** make compares file dates and recompiles only what's needed. Command lines start with a tab. `make` compiles, `./main` runs, `make clean` cleans up.

#### 🧪 Your turn

After `make`, open `PointsLib.h`, add a blank space, save and run `make` again. Which commands get re-run? Why?

#### Reflection 🎻

*A good Makefile is a shopping list written by someone who already knows the recipe.*

<a id="cap09-EN"></a>
## 🔍 Chapter 9: es-0 vs es-1, a Guided Reading

### 🎬 The Replay

Now that you have all the tools, let's look at the two programs again with fresh eyes. Open the files in two side-by-side windows:

- [`es-0/main.c`](./es-0/main.c) and [`es-1/main.c`](./es-1/main.c)
- [`es-0/PointsLib.c`](./es-0/PointsLib.c) and [`es-1/PointsLib.c`](./es-1/PointsLib.c)
- [`es-0/PointsLib.h`](./es-0/PointsLib.h) and [`es-1/PointsLib.h`](./es-1/PointsLib.h)

From the user's point of view they do the same thing: they read points from `pointsList.txt` and print them. But under the hood they're two different machines.

### 📊 The Big Picture

| 🏷️ | 📁 es-0 | 📁 es-1 |
|---|---|---|
| 📦 Container | `Point2D points[MAX_POINTS]` | `LinkedList* points` |
| 📍 Where it lives | Stack of `main` | Heap, one node per point |
| 📏 Capacity | Fixed: 10 points | Dynamic, capped at 10 |
| 🧠 Data type | `Point2D` | `Node` (alias of `Point2D`) |
| 🔌 How it's passed to `readPoints` | As a pointer to the array | As `&points`, i.e. `LinkedList**` |
| 🔢 What `readPoints` returns | The number of points read | The number of points read |
| 🖨️ Signature of `printPoints` | `(array, size, fname)` | `(list, fname)` |
| 🧹 Final cleanup | None: the stack empties itself | `freeList(points)` |
| 💾 File written | The same one it reads | A second file, `pointsListOut.txt` |
| 🔬 Interesting point | Pointer to an array element | Double pointer and chained nodes |

### 🧱 Declarations Compared

```c
// es-0: 10 slots ready to go, even if there are only 3 points
Point2D points[MAX_POINTS];
const int POINTS_LEN = readPoints(points, MAX_POINTS, FILE_NAME);

// es-1: I start from an empty list, the nodes are born during the reading
LinkedList* points = NULL;
readPoints(&points, MAX_POINTS, FILE_NAME);
```

Notice two details. In es-0 the returned value is kept, because you need it to know how many array elements are **valid**. In es-1 it's ignored, because the list already knows where it ends: the `NULL` of its last node is enough.

### 🎯 The Heart of es-0: The Pointer to an Element

```c
Point2D* p = &points[POINTS_LEN > 3 ? POINTS_LEN - 2 : 0];
(*p).x = 0.01;
p->y = 0.01;
printPoints(p, 1, NULL);
```

Let's take it apart like an engine:

1. `POINTS_LEN > 3 ? POINTS_LEN - 2 : 0` is the ternary operator: if there are more than 3 points it picks the **second to last** (index `POINTS_LEN - 2`), otherwise the **first** (index 0).
2. `&points[...]` gets its address, which is stored in `p`.
3. With `(*p).x` and `p->y` you modify the point **directly inside the array**, because `p` points in there.
4. `printPoints(p, 1, NULL)` passes `p` as if it were "an array with a single element": that's legal, because a pointer to an element is a pointer to the start of a sequence of length 1.

It's the most compact teaching example of a **pointer to an element of a sequence**. With the list the same concept exists, but in another shape: a pointer to a node.

### 🧬 The Heart of es-1: The Path Through the Nodes

```c
LinkedList* points = NULL;
readPoints(&points, MAX_POINTS, FILE_NAME);	// creates the nodes
printPoints(points, NULL);										// prints them to the screen
printPoints(points, OUT_FILE_NAME);						// appends them to the file
freeList(points);															// frees them
```

Five lines, five chapters: pointers to pointers ([ch. 5](#cap05-EN)), `malloc` ([ch. 3](#cap03-EN)), files ([ch. 6](#cap06-EN)), `free` ([ch. 3](#cap03-EN)), and the whole thing organized across multiple files ([ch. 7](#cap07-EN)).

```mermaid
flowchart LR
	subgraph E0["📁 es-0"]
		direction TB
		A0["Array on the stack"] --> B0["readPoints fills the array"]
		B0 --> C0["Modify the point p"]
		C0 --> D0["Print to the screen"]
		D0 --> E0b["Append to the same file"]
	end
	subgraph E1["📁 es-1"]
		direction TB
		A1["Empty list"] --> B1["readPoints creates the nodes"]
		B1 --> C1["Print to the screen"]
		C1 --> D1["Append to the output file"]
		D1 --> F1["freeList"]
	end
```

### 🧠 Memory Compared

```mermaid
flowchart TB
	subgraph S0["📁 es-0: everything on the stack"]
		Z0["points: 10 slots of 16 bytes = 160 bytes, fixed"]
	end
	subgraph S1["📁 es-1: pointer on the stack, nodes on the heap"]
		Z1["points: 8 bytes"] --> N1["24-byte node"]
		N1 --> N2["24-byte node"]
		N2 --> N3["24-byte node"]
	end
```

With 3 points, [es-0](./es-0/) takes up 160 bytes regardless, while [es-1](./es-1/) uses about 72 for the data (plus the allocator overhead, which adds a few bookkeeping bytes to every block). With 10 points the numbers get closer: the list's advantage isn't saving space, it's **not having to decide upfront**.

### 🎞️ A Run of [es-1](./es-1/), Frame by Frame

Let's run [`./main`](./es-1/main.c) in `es-1` with a three-point file. Here's the whole show, from curtain up to final bow:

```mermaid
sequenceDiagram
	participant M as main
	participant R as readPoints
	participant P as printPoints
	participant F as freeList
	M->>R: readPoints(&points, 10, file)
	R->>R: fopen "r", then 3 times fscanf and appendNode
	R-->>M: 3 (and points points to node A)
	M->>P: printPoints(points, NULL)
	P->>P: walks A, B, C and writes to stdout
	M->>P: printPoints(points, OUT_FILE_NAME)
	P->>P: fopen "a", walks A, B, C, fclose
	M->>F: freeList(points)
	F->>F: frees A, B, C
```

Three lines show up on the screen, one per point:

```
0.12	0.34
0.56	0.78
1.00	2.00
```

And on every launch `pointsListOut.txt` grows by three identical lines. Repeat the run ten times and you've got thirty.

### 🐛 The Great Bug Hunt

The two programs contain flaws left in on purpose, to serve as your training ground. Here they are, with the chapter where we talked about each one and an idea for a fix.

#### 🅰️ In es-0

| 🔢 | 🔍 What's wrong | 📖 Where | 🛠️ Fix |
|---|---|---|---|
| 1 | `!feof(f)` in the `for` is redundant | [Ch. 6](#cap06-EN) | Remove it: `fscanf(...) == 2` is enough |
| 2 | `if(fname != NULL \|\| outstream != stdout) fclose(...)` can close `stdout` | [Ch. 6](#cap06-EN) | Use only `outstream != stdout` |
| 3 | With an **empty** file, `readPoints` returns 0 but `main` still prints `points[0]`, uninitialized | [Ch. 2](#cap02-EN) | Check `POINTS_LEN > 0` before using `p` |
| 4 | The program reads **and** appends to the same file: it doubles on every run | [Ch. 6](#cap06-EN) | Write to a different file (like es-1) |
| 5 | `scanf` with no check on the result: typed letters = infinite loop | [Ch. 6](#cap06-EN) | Check that it returns 1 |
| 6 | `argc` and `argv` declared and never used | [Ch. 7](#cap07-EN) | Write `int main(void)` |
| 7 | `(*p).x` and `p->y` mixed together | [Ch. 2](#cap02-EN) | Always pick the arrow |
| 8 | `POINTS_LEN` in uppercase as if it were a macro, but it's a variable | [Ch. 7](#cap07-EN) | Call it `pointsLen` |
| 9 | A comment block with an initialized array abandoned in `main` | [Ch. 2](#cap02-EN) | Delete the dead code |

#### 🅱️ In es-1

| 🔢 | 🔍 What's wrong | 📖 Where | 🛠️ Fix |
|---|---|---|---|
| 1 | `appendNode` called inside the `while` condition | [Ch. 5](#cap05-EN) | Move it into the loop body |
| 2 | The `MAX_POINTS` cap **silently truncates**: the file may have 50 lines, only 10 get read | [Ch. 9](#cap09-EN) | Warn the user or remove the limit |
| 3 | Same unchecked `scanf` as es-0 | [Ch. 6](#cap06-EN) | Check that it returns 1 |
| 4 | `pointsListOut.txt` grows on every run | [Ch. 6](#cap06-EN) | Open it with `"w"` if you only want the latest state |
| 5 | The value returned by `readPoints` is ignored in `main` | [Ch. 9](#cap09-EN) | Use it, for example to print "N points read" |
| 6 | `printPoints` opens in append mode but doesn't warn if it falls back to `stdout` | [Ch. 6](#cap06-EN) | Report the error on `stderr` |
| 7 | The Makefile lists the files by hand (`OBJS`) and depends on the header for everything | [Ch. 8](#cap08-EN) | Automatic dependency techniques (out of scope) |

> 🎮 Think of this hunt as a bonus level: every flaw you fix is a star collected.

### 🔀 From es-0 to es-1: The Transformation Route

If you wanted to turn es-0 into es-1 with your own hands, these would be the steps:

```mermaid
flowchart TD
	A["1. Add typedef Node and struct LinkedList to the header"] --> B["2. Change the signatures: readPoints with LinkedList**, printPoints without size"]
	B --> C["3. Write appendNode with malloc and a NULL check"]
	C --> D["4. Rewrite the reading loop with a tmp variable"]
	D --> E["5. Rewrite the printing loop with cur = cur->next"]
	E --> F["6. Write freeList"]
	F --> G["7. Adapt main: pointer set to NULL, &points, freeList"]
```

Each step matches a chapter of this guide. If you can follow them on your own, you've absorbed the whole path.

### 🔭 When to Use Which

| 🎯 Situation | 🏆 Best choice |
|---|---|
| I already know how many elements, and there are few | Array |
| I need access by index, often | Array (or dynamic array) |
| Elements arrive in waves, I don't know how many | List (or dynamic array with doubling) |
| I need to insert or remove in the middle, often | List |
| I want maximum simplicity | Array |

> 📌 **Remember:** es-0 and es-1 solve the same problem with different tools. The array is simple and rigid, the list flexible and more demanding. Choosing well is part of the craft.

#### 🧪 Your turn

In es-0, fix flaws 2 and 3 from the table. Then in es-1 add a "N points read" print using the value returned by `readPoints`.

#### Reflection 🐙

*The same problem can have two good solutions: understanding both sets you free to choose.*

<a id="cap10-EN"></a>
## 🐛 Chapter 10: Classic Bugs and How to Hunt Them Down

### 🎢 Why Getting It Wrong Is Easy Here

With arrays and local variables, the compiler protects you a lot. With dynamic memory and pointers, it **lets you do almost anything**. It's like driving a manual instead of an automatic: more control, more ways to stall the engine. Dynamic memory is a bug factory if you're not careful.

The good news is that the bugs are few, always the same, and recognizable. Knowing them is like reading the map before a tough level.

### 🦠 The Bestiary

| 🔢 | 🐲 Beast | 🩺 Symptom | 💻 Example | 🛠️ Remedy |
|---|---|---|---|---|
| 1 | **Memory leak** | Memory keeps growing, no crash | `malloc` without `free` | One `free` for every `malloc` |
| 2 | **Use after free** | Weird data or random crash | `free(p); p->x = 1;` | Don't use after `free`, set `p = NULL` |
| 3 | **Double free** | Crash with a corruption message | `free(p); free(p);` | Only one `free`, `p = NULL` afterwards |
| 4 | **Dereferencing NULL** | Segmentation fault | Using the result of a failed `malloc` | Always check `== NULL` |
| 5 | **Out of bounds** | Corrupted data, crash far from the cause | `v[10]` in a 10-element array | Check indices (`count < size`) |
| 6 | **Uninitialized variable** | Random values | `Point2D points[10]` read without filling it | Initialize, or count the valid elements |
| 7 | **Wrong `sizeof`** | Block too small | `malloc(sizeof(p))` with `p` a pointer | `malloc(sizeof *p)` |
| 8 | **Lost head** | Unreachable list | `head = head->next` without saving | Use a helper pointer |
| 9 | **End of list not closed** | Crash while walking the list | Forgetting `newNode->next = NULL` | Always initialize `next` |
| 10 | **File not closed** | Data not written, open-file limit | `fopen` without `fclose` | Always `fclose` |

### 🧟 Two Beasts in Detail

#### 🕳️ The memory leak: the lost key

```c
LinkedList* head = NULL;
// ... I build the list ...
head = NULL;	// ❌ I lost the only pointer: the nodes are still on the heap but unreachable
```

Like parking the car and throwing away the keys: nobody will ever be able to use it or bring it back. In a short program nobody notices, because at exit the system reclaims everything. In a server that runs for months, memory runs out.

#### 💥 Use after free: the answer to chapter 3

Remember the question about swapping the lines in `freeList`? Here's the wrong version:

```c
while(pList != NULL) {
	free(pList);	// ❌ the memory is given back
	pList = pList->next;	// ❌ but I'm still reading it: undefined behavior
}
```

After `free(pList)` the block belongs to the allocator again. Reading `pList->next` is like going back to an apartment you returned to the agency to grab, from the bookshelf, the note with the next address: *sometimes it works*, and that's exactly what makes the bug sneaky. That's why the correct version saves `next` **before** freeing. A classic gotcha.

### 🔄 The Life Cycle of a Pointer

```mermaid
stateDiagram-v2
	[*] --> Uninitialized: declaration without a value
	Uninitialized --> Null: p = NULL
	Null --> Valid: p = malloc(...)
	Valid --> Valid: using the block
	Valid --> Dangling: free(p) without zeroing
	Valid --> Null: free(p) then p = NULL
	Dangling --> Danger: using the pointer
	Danger --> [*]
```

A **dangling** pointer points to memory that is no longer yours. The fix is simple: always initialize to `NULL` and go back to `NULL` after `free`. A null pointer can be checked, a dangling one can't.

### 🧰 The Emergency Toolkit

When something goes wrong and you can't tell why, four levels of help, from the simplest to the most powerful:

1. **Read the warnings from `-Wall` and `-pedantic`.** They're already on in es-0 and es-1: never ignore them.
2. **Add `-g` and a sanitizer**, which checks memory accesses while the program runs:

```
gcc -std=c99 -Wall -pedantic -g -fsanitize=address -o main main.c PointsLib.c
./main
```

3. **Valgrind**, if installed, to look for leaks and bad accesses:

```
valgrind --leak-check=full ./main
```

4. **Strategic `printf`s** to follow the pointers: `printf("%p\n", (void*)cur);` shows you where you are in the list.

If you try removing the `freeList(points);` line from `es-1/main.c` and use Valgrind, the report should flag about **72 bytes lost in 3 blocks** with a 3-point file: 3 nodes of 24 bytes, exactly the ones you didn't give back.

### 🔎 Reading a Sanitizer Report

When AddressSanitizer finds an error, it prints a long report that looks scary. With a bit of practice it's a great friend, because it's always built the same way. This is an **indicative** example (details and numbers vary with the version and the system):

```
ERROR: AddressSanitizer: heap-use-after-free on address 0x602000000018
READ of size 8 at 0x602000000018
	#0 0x... in freeList PointsLib.c:NN
	#1 0x... in main main.c:NN
freed by thread T0 here:
	#0 0x... in free
	#1 0x... in freeList PointsLib.c:NN
previously allocated by thread T0 here:
	#0 0x... in malloc
	#1 0x... in appendNode PointsLib.c:NN
```

You read it top to bottom, like a medical report:

| 🔖 Part | 📖 What it tells you |
|---|---|
| First line | **What kind** of error (here: use after `free`) |
| `READ` and the `#0`, `#1` frames | **Where** the mistake happened, and who had called whom |
| `freed by ... here` | Where the block was given back |
| `previously allocated by ... here` | Where the block was taken |

With these three clues (where the block was born, where it died, where you used it) you can almost always reconstruct the scene in a few minutes. The number after the colon is the **line** in your code: that's where you need to look.

### 🚦 The Bug Hunter's Checklist

```mermaid
flowchart TD
	A["The program crashes or prints weird stuff"] --> B{"Any compiler warnings?"}
	B -->|Yes| C["Read them and fix them: often that's all it takes"]
	B -->|No| D{"Segmentation fault?"}
	D -->|Yes| E["Check NULL and indices, then use -fsanitize=address"]
	D -->|No| F{"Wrong or random data?"}
	F -->|Yes| G["Look for uninitialized variables and use after free"]
	F -->|No| H["Memory growing? Hunt for leaks with Valgrind"]
```

### 🧱 Five Habits That Save You

1. **Initialize** every pointer: either to a valid address or to `NULL`.
2. **Always check** the result of `malloc`, `realloc` and `fopen`.
3. **Pair every `malloc` with its `free`** *while you write it*, not afterwards.
4. **After `free`, zero out** the pointer.
5. **Compile with warnings on**, and treat them like a teammate yelling "watch out!"

> 📌 **Remember:** almost all memory bugs are variations on five themes: not giving back, giving back twice, using after giving back, going out of bounds, using NULL.

#### 🧪 Your turn

Deliberately plant a leak in es-1 (remove `freeList`), then a use after free (swap the lines in `freeList`) and compile with `-fsanitize=address`. Read the messages: can you connect them to the chapters?

#### Reflection 🪐

*Bugs don't disappear with experience: they just change how long it takes you to recognize them.*

<a id="finali-EN"></a>

## 🏁 Final Thoughts

### 🎬 The Journey in Review

You started from an array with ten fixed slots and ended up with a chain of nodes that grows with the data, gets saved to a file and builds with a single command. To recap the journey, here's where to find each concept, both in the guide and in the code:

| 🧠 Concept | 📖 Chapter | 🔗 Where you see it in the code |
|---|---|---|
| Stack and heap | 1 | `points[MAX_POINTS]` in [`es-0/main.c`](./es-0/main.c), the nodes in [`es-1/PointsLib.c`](./es-1/PointsLib.c) |
| Structs and `typedef` | 2 | [`es-0/PointsLib.h`](./es-0/PointsLib.h) |
| `malloc`, `sizeof`, `free` | 3 | `appendNode` and `freeList` in [`es-1/PointsLib.c`](./es-1/PointsLib.c) |
| `realloc` | 4 | Not present: an alternative to compare |
| Linked lists | 5 | `struct LinkedList` in [`es-1/PointsLib.h`](./es-1/PointsLib.h) |
| Files `r`, `w`, `a` | 6 | `readPoints` and `printPoints` in both folders |
| Headers, sources, linker | 7 | The three files `.h`, `.c`, `main.c` |
| Make | 8 | [`es-0/Makefile`](./es-0/Makefile) and [`es-1/Makefile`](./es-1/Makefile) |

### 💡 Five Ideas to Take Home

1. **A struct puts together what belongs together**, and you copy it with a single `=`.
2. **The stack is automatic and rigid, the heap is manual and flexible.** What you take, you give back.
3. **A list is a chain of nodes:** every node only knows the next one, and `NULL` closes the chain.
4. **Files are long-term memory**, and the `r`, `w`, `a` modes decide whether you read, overwrite or add.
5. **A Makefile is the recipe of the project**, and make recompiles only what changed.

### 📚 Lightning Glossary

| 🔤 Term | 📖 In one sentence |
|---|---|
| Stack | Small, automatic memory zone for local variables |
| Heap | Big memory zone, managed by hand with `malloc` and `free` |
| Struct | Type that groups several fields under a single name |
| Tag | The name after `struct`, essential for self-reference |
| Pointer | Variable that holds an address |
| `NULL` | Pointer that points to nothing: a signal of end or error |
| Node | Element of a list: data plus a pointer to the next one |
| Memory leak | Memory taken and never given back |
| Dangling pointer | Pointer to memory that has already been freed |
| `FILE*` | Handle to an open file |
| Header | `.h` file with the declarations, the "menu" |
| Linker | Tool that stitches `.o` files into an executable |
| Target | In a Makefile, the file you want to get |
| Include guard | Three-line trick that stops a header from being included twice |

### 🧠 Self-Check: Eight Quick Questions

Without peeking at the guide, try to answer. The answers are in the chapters indicated.

1. What's the difference between `p.x` and `p->x`, and when do you use each? (ch. 2)
2. Why may the old pointer no longer be valid after a `realloc`? (ch. 4)
3. Why does the `newNode == NULL` check in `appendNode` come **right after** the `malloc`? (ch. 3 and 5)
4. What is `tail` for, and what would happen without it? (ch. 5)
5. Why does `readPoints` receive `LinkedList**` and not `LinkedList*`? (ch. 5)
6. What changes between opening a file with `"w"` and with `"a"`? (ch. 6)
7. What does make do when you run it twice in a row without changing anything? (ch. 8)
8. How do you tell a linker error from a compile error? (ch. 7)

### 🚀 What's Next?

Everything we left out of the scope is material for the next season: binary files, reading whole lines, doubly and circularly linked lists, recursion over nodes, function pointers to make the list truly generic, and real debuggers. You don't need them to write on your own what we've covered: you need them to write **bigger things**.

The final advice is practical. Take es-1 and make one change at a time: a function that counts the nodes, one that searches for a point, one that deletes it, one that saves everything with `"w"`. Compile with `make` every time, look at the warnings, keep an eye on your `free`s. Do it with a video game, an address book of friends, a shopping list: lists are everywhere, you just have to learn to spot them.

If you have to remember a single sentence, make it this one: **whoever asks for memory is responsible for giving it back.**

Happy coding, and see you in the next episode. 🎬

<a id="mappa-EN"></a>
## 🗺️ Concept Map

```mermaid
mindmap
	root((Structs, Heap and Lists))
		🧱 Memory
			Stack
				automatic
				fixed size
			Heap
				malloc
				realloc
				free
		📦 Structs
			typedef
			fields
			dot and arrow
			sizeof
		🔗 Lists
			node
			head and tail
			NULL as the end
			double pointer
			freeList
		📂 Files
			r reads
			w overwrites
			a appends
			fscanf and fprintf
		🛠️ Project
			headers and sources
			include guard
			linker
			Makefile
		🐛 Bugs
			leak
			dangling
			NULL
			out of bounds
```

---

<a href="#IT"><img style="height:25px" src="https://em-content.zobj.net/thumbs/60/whatsapp/352/flag-italy_1f1ee-1f1f9.png" /></a>
🤍
<a href="#EN"><img style="height:25px" src="https://em-content.zobj.net/thumbs/60/whatsapp/352/flag-united-kingdom_1f1ec-1f1e7.png" /></a>

---

![🇮🇹](https://em-content.zobj.net/thumbs/60/whatsapp/352/flag-italy_1f1ee-1f1f9.png) <a name="IT"></A>

<!-- Italiano -->

<a id="top-IT"></a>
# 🚀 Oltre l'Array: Struct, Heap e Liste Concatenate in C

> 💬 *«Un array è un cinema con i posti numerati. Una lista è una pizzata tra amici: si aggiunge una sedia solo quando arriva qualcuno.»*

| 🎯 Voce | 📋 Dettaglio |
|---|---|
| 🧰 Requisiti | Terminale Linux, `gcc`, `make`, un editor di testo |
| 📌 Versione | 1.0 (italiano), standard C99 |
| ⏱️ Tempo di lettura | Circa 75 minuti, esercizi esclusi |

## 🗂️ Indice

Pensatela come i capitoli di un video lungo: ogni voce ha la sua durata di lettura.

- [🎬 Introduzione](#intro-IT) (6 min)
- [🧱 Capitolo 1: Stack e Heap, i due piani della memoria](#cap01-IT) (7 min)
- [📦 Capitolo 2: Le strutture, dati che viaggiano in gruppo](#cap02-IT) (8 min)
- [🏗️ Capitolo 3: Allocazione dinamica con malloc e free](#cap03-IT) (7 min)
- [📈 Capitolo 4: realloc e gli array che crescono](#cap04-IT) (7 min)
- [🔗 Capitolo 5: Liste concatenate](#cap05-IT) (10 min)
- [📂 Capitolo 6: File di testo, r, w e a](#cap06-IT) (8 min)
- [🧩 Capitolo 7: Progetti su più file](#cap07-IT) (6 min)
- [🛠️ Capitolo 8: Make e Makefile](#cap08-IT) (8 min)
- [🔍 Capitolo 9: es-0 contro es-1, lettura guidata](#cap09-IT) (7 min)
- [🐛 Capitolo 10: Gli errori classici e come stanarli](#cap10-IT) (6 min)
- [🏁 Considerazioni finali](#finali-IT) (2 min)
- [🗺️ Mappa dei concetti](#mappa-IT) (1 min)

<a id="intro-IT"></a>

## 🎬 Introduzione

### 🔥 Prefazione

Immaginate di programmare un videogioco. Il vostro eroe raccoglie oggetti: spade, pozioni, chiavi, una mappa strana. Quanti oggetti? Non lo sapete. Magari tre, magari trecento, dipende da quanto esplora il giocatore.

Con quello che sapete finora, avete una sola strada: dichiarare `Item inventory[10];` e sperare. Se il giocatore ne trova undici, il gioco crolla. Se ne trova due, avete sprecato otto posti. È come prenotare un tavolo per dieci quando poi vengono in tre, oppure in quindici.

In questa guida costruiamo la soluzione: **dati che crescono quando servono**, uno alla volta, senza decidere nulla in anticipo. Lo faremo con cinque strumenti che si incastrano come i pezzi di un puzzle ben fatto:

1. le **strutture**, per raggruppare dati diversi in un solo oggetto;
2. la **memoria dinamica**, per chiedere spazio mentre il programma gira;
3. le **liste concatenate**, per collegare i pezzi come una caccia al tesoro;
4. i **file di testo**, perché i dati devono sopravvivere allo spegnimento del programma;
5. **make**, perché compilare a mano cinque file ogni volta è un modo elegante per perdere la pazienza.

### 🗺️ La rotta del viaggio

```mermaid
flowchart LR
	A["🧱 Stack e Heap"] --> B["📦 Strutture"]
	B --> C["🏗️ malloc e free"]
	C --> D["📈 realloc"]
	D --> E["🔗 Liste"]
	E --> F["📂 File"]
	F --> G["🧩 Multi-file"]
	G --> H["🛠️ Make"]
	H --> I["🔍 es-0 vs es-1"]
	I --> J["🐛 Errori classici"]
```

L'ordine non è casuale. Prima capiamo **dove** vivono i dati (cap. 1), poi **come** li impacchettiamo (cap. 2), poi come ne chiediamo di nuovi (cap. 3 e 4) e come li colleghiamo (cap. 5). Solo dopo li salviamo su disco (cap. 6) e organizziamo il progetto (cap. 7 e 8). Alla fine mettiamo tutto alla prova leggendo due programmi veri (cap. 9) e imparando a non farli esplodere (cap. 10).

### 📂 Il campo di gioco: le cartelle es-0 ed es-1

Lavoreremo su **due versioni dello stesso programma**. Entrambe leggono punti 2D (coppie `x`, `y`) da un file di testo, li tengono in memoria e li stampano. Cambia il modo in cui li tengono.

```
readme-IT.md
es-0/
	main.c
	PointsLib.c
	PointsLib.h
	pointsList.txt
	Makefile
es-1/
	main.c
	PointsLib.c
	PointsLib.h
	pointsList.txt
	Makefile
```

| 🏷️ | 📁 es-0 | 📁 es-1 |
|---|---|---|
| 🧠 Contenitore dei punti | Array di struct, dimensione fissa | Lista concatenata, dimensione variabile |
| 📍 Dove vivono i dati | Stack | Heap |
| 💾 Persistenza | Lettura e scrittura (append) su file | Lettura da file, scrittura (append) su un secondo file |
| 🔗 Codice | [`main.c`](./es-0/main.c), [`PointsLib.c`](./es-0/PointsLib.c), [`PointsLib.h`](./es-0/PointsLib.h) | [`main.c`](./es-1/main.c), [`PointsLib.c`](./es-1/PointsLib.c), [`PointsLib.h`](./es-1/PointsLib.h) |

> 🎯 In tutta la guida vedrete solo **spezzoni** di codice. Il codice completo è nei file linkati: apriteli accanto alla guida, leggerli per intero fa parte dell'allenamento.

### 🎯 Perché proprio i punti 2D

Un punto sul piano è l'esempio ideale per cominciare: ha **due campi** (abbastanza per giustificare una struttura), si legge e si scrive facilmente in una riga di testo, e non richiede matematica. Dietro quei due numeri, però, si nascondono tutte le questioni di cui parleremo: dove tenere molti punti, come farli crescere, come salvarli e come ritrovarli. Se domani al posto di `x` e `y` ci fossero nome, punteggio e livello di un giocatore, la **struttura del programma** resterebbe identica.

### 🧭 Come leggere questa guida

Alcune icone ricorrono e vi dicono subito che tipo di blocco avete davanti.

| 🔖 Icona | 📖 Significato |
|---|---|
| 🎮 | Esempio dalla vita reale: videogiochi, macchine, cibo, uscite con gli amici |
| 🐛 | Caccia all'errore: un'imperfezione **voluta** nel codice di es-0 o es-1 |
| 🧪 | Provate voi: un mini esercizio, senza soluzione |
| 📌 | Da ricordare: la regola in una riga |

Nel codice, nomi di variabili e funzioni sono in inglese e i commenti in italiano. Il rientro è sempre con tabulazioni, quindi se copiate gli esempi nel vostro editor mantenete la stessa abitudine. Nei Makefile la tabulazione non è un'opzione: è obbligatoria (ci arriviamo al capitolo 8).

### 🚫 Cosa non tratteremo

> 🧱 **Fuori dal perimetro, di proposito.** Per scrivere codice in autonomia su questi temi non servono, quindi li lasciamo alla prossima stagione: file binari (`fread`, `fwrite`), lettura di righe intere con `fgets` o `getline`, liste doppie o circolari, ricorsione, puntatori a funzione, `void*` generici, `union` ed `enum`, CMake e debugger come `gdb`. Valgrind e gli sanitizer li sfioreremo in poche righe nel capitolo 10, solo come attrezzi di emergenza.

### 🔧 Cosa vi serve

Un terminale Linux e due programmi. Per controllare che ci siano:

```
gcc --version
make --version
```

Se uno dei due manca, su Debian e Ubuntu si installano entrambi con:

```
sudo apt install build-essential
```

Lo standard usato è il **C99**. Se avete un compilatore recente potete provare anche il C23 (`-std=c2x`, oppure `-std=c23` dalle versioni più nuove di gcc), ma tutto ciò che leggerete funziona identico.

Pronti? Si parte dal piano terra: la memoria.

<a id="cap01-IT"></a>
## 🧱 Capitolo 1: Stack e Heap, i due piani della memoria

### 🏢 Un palazzo con due piani

Quando lanciate un programma, il sistema operativo gli consegna un blocco di memoria. Quel blocco non è un unico sgabuzzino: è organizzato in **zone** con regole diverse. Per ora ce ne servono due, più una terza che nominiamo per completezza.

```mermaid
flowchart TB
	subgraph MEM["🧠 Memoria del processo"]
		direction TB
		S["📚 STACK: variabili locali, parametri, indirizzi di ritorno"]
		F["🕳️ Spazio libero: stack e heap crescono l'uno verso l'altro"]
		H["🏭 HEAP: memoria richiesta a runtime con malloc"]
		D["📦 Dati globali e costanti"]
		C["⚙️ Codice del programma"]
		S --> F --> H --> D --> C
	end
```

#### 📚 Lo stack: il vassoio della mensa

Lo stack funziona come la pila di vassoi in mensa: l'ultimo che appoggiate è il primo che togliete (**LIFO**, *Last In First Out*). Ogni volta che chiamate una funzione, il sistema impila un **frame** con i suoi parametri e le sue variabili locali. Quando la funzione termina, il frame sparisce da solo.

Tutto ciò che avete scritto finora vive qui: `int i`, `double x`, un array come `int v[10]`. Non dovete chiedere nulla e non dovete restituire nulla. È comodo e velocissimo.

Il prezzo è la rigidità: **la dimensione di ogni variabile è decisa quando scrivete il codice**, e lo stack complessivo è piccolo (su Linux tipicamente 8 MB, lo vedete con `ulimit -s`).

#### 🏭 L'heap: il magazzino con le chiavi

L'heap è un grande magazzino. Quando vi serve spazio andate al bancone, dite quanti byte volete e ricevete un **indirizzo**, come la chiave di uno scaffale. Lo scaffale resta vostro finché non lo restituite esplicitamente. Nessuno lo libera al posto vostro, nemmeno quando la funzione che l'ha richiesto termina.

È più lento dello stack e richiede disciplina, ma ha due superpoteri: può essere **enorme** e la sua dimensione si decide **mentre il programma gira**.

#### 📦 La terza zona, in una riga

Variabili globali e costanti (come le stringhe tra virgolette) vivono in una zona a parte che dura per tutta l'esecuzione. Non ci servirà altro.

### ⚖️ Stack contro heap

| 🏷️ Caratteristica | 📚 Stack | 🏭 Heap |
|---|---|---|
| 🎮 Metafora | Pila di vassoi | Magazzino con le chiavi |
| 📏 Dimensione | Piccola e limitata | Grande, limitata dalla RAM |
| ⏱️ Velocità | Altissima | Più lenta |
| 🧹 Pulizia | Automatica a fine funzione | **Manuale** con `free` |
| 📐 Quando si decide la dimensione | Alla compilazione | Durante l'esecuzione |
| 🔑 Come ci si accede | Per nome (`points`) | Tramite puntatore |

### 📐 Allocazione statica e dinamica

Due parole che incontrerete spesso:

- **Allocazione statica**: la dimensione è nota *prima* che il programma parta. Un array come `Point2D points[MAX_POINTS]` è l'esempio perfetto: 10 posti, né uno di più né uno di meno.
- **Allocazione dinamica**: la dimensione si decide *mentre* il programma gira, chiedendo memoria all'heap.

Una precisazione da scienziati: in senso stretto le variabili locali sono "automatiche" (nascono e muoiono con la funzione) e "statica" ha un significato tecnico diverso in C. In questa guida usiamo "statica" nel senso didattico di **dimensione fissa decisa in compilazione**, che è quello che interessa a noi.

### 🔬 Vederlo con i propri occhi

Stampare gli indirizzi aiuta a capire che le due zone sono davvero lontane tra loro:

```c
#include <stdio.h>
#include <stdlib.h>

int main(void) {
	int onStack = 42;		// vive nello stack
	int* onHeap = malloc(sizeof(int));	// vive nell'heap, ne parliamo al capitolo 3
	printf("stack: %p\n", (void*)&onStack);
	printf("heap : %p\n", (void*)onHeap);
	free(onHeap);
	return 0;
}
```

L'output ha questo aspetto (i numeri cambiano a ogni esecuzione, ma la distanza resta):

```
stack: 0x7ffd3a2c91ac
heap : 0x5581e4a8d2a0
```

### 🔗 Un puntatore vive in un posto e punta in un altro

Una confusione frequente è pensare che "un puntatore all'heap" stia nell'heap. Non è così: **il puntatore è una variabile come le altre**, e abita dove l'avete dichiarato. È ciò a cui *punta* che può stare altrove.

| 💻 Dichiarazione | 📍 Dove vive la variabile | 🎯 Dove vive ciò a cui punta |
|---|---|---|
| `int* p = &x;` (con `x` locale) | Stack | Stack |
| `Point2D* p = malloc(sizeof *p);` | Stack | Heap |
| `LinkedList* points = NULL;` in `main` | Stack | Da nessuna parte, per ora |

Il caso di es-1 è l'ultimo: `points` è una piccola variabile da 8 byte nello stack di `main`. Man mano che si leggono i punti, la variabile comincerà a puntare a un nodo nell'heap, che a sua volta punta a un altro nodo, e così via.

```mermaid
flowchart LR
	subgraph ST["📚 Stack"]
		V["points (8 byte)"]
	end
	subgraph HP["🏭 Heap"]
		N1["nodo 1"] --> N2["nodo 2"]
	end
	V --> N1
```

Tenete a mente questo schema: lo riprenderemo ogni volta che un puntatore sembrerà "magico".

### 🎬 Chi chiama chi: i frame in azione

In `es-0` la funzione `main` dichiara l'array e chiama `readPoints`. Ecco cosa succede allo stack:

```mermaid
sequenceDiagram
	participant M as main
	participant R as readPoints
	participant S as 📚 Stack
	M->>S: impila frame di main (con points[10])
	M->>R: chiama readPoints(points, 10, file)
	R->>S: impila frame di readPoints (count, f, i)
	R-->>M: restituisce count
	R->>S: toglie il frame di readPoints
	M->>S: a fine programma toglie il frame di main
```

Notate una cosa importante: `readPoints` riceve l'**indirizzo** dell'array, non una copia. Per questo riesce a riempire un array che appartiene al frame di `main`.

### 🎮 Il ciclo di vita di un blocco di heap

Un blocco di heap attraversa sempre le stesse tappe. Memorizzatele, perché quasi tutti gli errori del capitolo 10 sono un salto sbagliato in questo schema:

```mermaid
stateDiagram-v2
	[*] --> NonRichiesto
	NonRichiesto --> Allocato: malloc
	Allocato --> InUso: scrittura e lettura
	InUso --> InUso: scrittura e lettura
	InUso --> Liberato: free
	Liberato --> [*]
	Liberato --> Pericolo: uso dopo free
	Pericolo --> [*]
```

> 📌 **Da ricordare:** stack = automatico, piccolo, per nome. Heap = manuale, grande, per puntatore. Ciò che prendete con `malloc` dovete restituirlo con `free`.

#### 🧪 Provate voi

Dichiarate in `main` un array `int big[10000000];` e lanciate il programma. Cosa succede? Provate poi a metterlo allocato con `malloc`. Che differenza vedete?

#### Riflessione 🦄

*L'heap è il posto dove i vostri dati possono diventare grandi quanto serve, ma solo se vi ricordate di chi è la chiave.*

<a id="cap02-IT"></a>
## 📦 Capitolo 2: Le strutture, dati che viaggiano in gruppo

### 🎯 Il problema dei dati sparsi

Un punto sul piano ha due coordinate. Con ciò che conoscete, due strade:

```c
double xs[10];	// tutte le ascisse
double ys[10];	// tutte le ordinate
```

Funziona, ma xs[3] e ys[3] sono legati solo dalla *vostra memoria*. Se ordinate uno dei due array e dimenticate l'altro, il punto (0.12, 0.34) diventa (0.56, 0.34) e nessuno vi avverte. È come tenere i nomi dei giocatori su un foglio e i loro punteggi su un altro: basta una riga scambiata e il campione diventa il fanalino di coda.

Una **struttura** (`struct`) risolve il problema: raggruppa dati anche di tipo diverso in un unico oggetto con un unico nome.

### 🧱 Dichiarare una struttura

Nel file [`PointsLib.h`](./es-0/PointsLib.h) di es-0 trovate:

```c
typedef struct {
	double x;
	double y;
} Point2D;
```

Leggetelo in due pezzi:

1. `struct { double x; double y; }` descrive la **forma**: due `double`, chiamati *campi* o *membri*.
2. `typedef ... Point2D;` dà un **nome corto** al tipo, così scriverete `Point2D p;` invece di `struct Punto p;`.

Senza il `typedef` il tipo si chiamerebbe sempre `struct qualcosa` e dovreste ripetere la parola `struct` ogni volta.

### 🆚 Gli array paralleli contro la struttura

```c
// Con due array paralleli
double xs[3] = {0.12, 0.56, 1.00};
double ys[3] = {0.34, 0.78, 2.00};
printf("%.2f %.2f\n", xs[1], ys[1]);

// Con un array di struct
Point2D points[3] = {{0.12, 0.34}, {0.56, 0.78}, {1.00, 2.00}};
printf("%.2f %.2f\n", points[1].x, points[1].y);
```

L'idea è la stessa del vostro vecchio array, solo che ogni casella contiene **un oggetto completo**.

### 🔍 Accedere ai campi: punto e freccia

Esistono due operatori, e capire quando usare l'uno o l'altro è il primo vero scoglio.

| ✏️ Situazione | 🔧 Operatore | 💡 Esempio |
|---|---|---|
| Avete la **variabile** struct | `.` (punto) | `p.x = 1.5;` |
| Avete un **puntatore** alla struct | `->` (freccia) | `ptr->x = 1.5;` |

La freccia è solo una scorciatoia: `ptr->x` e `(*ptr).x` sono la stessa identica cosa. Le parentesi servono perché il punto lega più forte dell'asterisco. Nel [`main.c`](./es-0/main.c) di es-0 trovate entrambe le forme una accanto all'altra, apposta:

```c
Point2D* p = &points[2];
(*p).x = 0.01;	// prima forma: deriferisco e poi uso il punto
p->y = 0.01;		// seconda forma: la freccia, più leggibile
```

> 🐛 **Caccia all'errore.** In `main.c` lo stile cambia da una riga all'altra senza motivo tecnico: serve a mostrarvi che sono equivalenti. Nel codice vero scegliete **una** forma, cioè la freccia, e tenetela.

### 📋 Primitive, struct e array a confronto

| 🏷️ | 🔢 Variabile primitiva | 📦 Struct | 📏 Array |
|---|---|---|---|
| 🎮 Metafora | Un oggetto singolo | Una scheda con più campi | Una fila di caselle uguali |
| 🧩 Contenuto | Un valore | Campi anche di tipi diversi | Elementi dello stesso tipo |
| 🔑 Accesso | Per nome | Per nome del campo (`.x`) | Per indice (`[i]`) |
| 📋 Copia con `=` | Sì | **Sì**, copia tutto | **No** |
| 📬 Passaggio a funzione | Per valore | Per valore (o puntatore) | Sempre come puntatore |

Il quarto punto sorprende: se scrivete `Point2D b = a;` il C copia **tutti i campi** in un colpo. Con gli array questo non è possibile. Ci tornerà utile al capitolo 5, quando copieremo un intero punto dentro un nodo con una sola riga.

### 🎮 Un esempio da videogioco

```c
typedef struct {
	char name[20];
	int hp;
	double x;
	double y;
} Player;

Player hero = {"Aria", 100, 3.5, 7.0};
Player* target = &hero;
target->hp -= 25;	// il nemico colpisce: 75 punti vita rimasti
```

Un solo oggetto `Player` contiene nome, salute e posizione. Passare `&hero` a una funzione `takeDamage` equivale a consegnare la scheda del personaggio, non quattro variabili separate.

### 📐 Quanto occupa una struct

L'operatore `sizeof` restituisce la dimensione in byte. Per `Point2D` fa 16: due `double` da 8. Ma attenzione, perché il compilatore può inserire **byte di riempimento** (*padding*) per allineare i campi:

```c
typedef struct {
	char c;	// 1 byte
	double d;	// 8 byte
} Mixed;

printf("%zu\n", sizeof(Mixed));	// stampa 16, non 9
```

È come i posti in auto: anche se siete in tre magri, il sedile posteriore ha una forma e occupa il suo spazio. Per questo si scrive sempre `sizeof(Tipo)` e **mai** un numero a mano. Il padding lo ritroviamo al [capitolo 3](#cap03-IT).

### 📬 Struct e funzioni: valore o puntatore

Quando passate una struct a una funzione avete due scelte, con conseguenze molto diverse:

```c
void shiftByValue(Point2D p) {
	p.x += 1.0;	// modifica una COPIA: l'originale non cambia
}

void shiftByPointer(Point2D* p) {
	p->x += 1.0;	// modifica l'originale, tramite il suo indirizzo
}

void showPoint(const Point2D* p) {
	printf("%.2f\t%.2f\n", p->x, p->y);	// const: prometto di non modificare
}
```

| ✏️ Modo | 🎮 Metafora | ✅ Vantaggio | ⚠️ Attenzione |
|---|---|---|---|
| Per valore | Fotocopia della scheda | L'originale è al sicuro | Si copiano tutti i byte, anche se la struct è enorme |
| Per puntatore | Consegnare la scheda | Veloce, e si può modificare | Si può modificare l'originale |
| Per puntatore con `const` | Mostrare la scheda senza lasciarla toccare | Veloce **e** sicuro | Occorre ricordarsi di scrivere `const` |

È la logica dei prototipi di `PointsLib.h`: `printPoints` riceve `const Point2D*` (non modifica nulla), mentre `readPoints` riceve `Point2D*` (deve riempire i punti). Il `const` è una **promessa** letta dal compilatore: se la violate, protesta.

### 🧬 Struct e puntatori: leggere un array di struct

In [es-0](./es-0/) la [funzione di lettura](./es-0/PointsLib.c) riceve un puntatore al primo elemento dell'array e lavora per indice:

```c
int readPoints(Point2D* pList, const int size, const char* fname);
// ...
fscanf(f, "%lf\t%lf", &pList[count].x, &pList[count].y);
```

L'espressione `&pList[count].x` si legge dall'interno: prendo l'elemento `count`, prendo il suo campo `x`, ne ricavo l'indirizzo. I puntatori li conoscete già: qui li usate per riempire dall'esterno una struttura che vive in un altro frame.

### 🔖 Struct con nome interno, la variante per il futuro

Esiste una seconda [*forma di dichiarazione*](./es-1/PointsLib.h), che userete al [capitolo 5](#cap05-IT):

```c
typedef struct Node {
	double value;
	struct Node* next;	// qui serve il nome interno "Node"
} Node;
```

Il nome dopo `struct` (il *tag*) permette alla struttura di **riferirsi a se stessa**, cosa impossibile nella forma anonima, perché il `typedef` finale esiste solo *dopo* la chiusura della graffa.

> 📌 **Da ricordare:** una struct è una scheda con più campi. Con la variabile si usa il punto, con il puntatore la freccia. Si copia con `=`, si misura con `sizeof`.

#### 🧪 Provate voi

Definite una `struct` `Car` con marca (array di char), cilindrata e anno. Dichiarate un array di tre `Car` e stampatene una con la freccia, usando un puntatore.

#### Riflessione 🥑

*Mettere insieme ciò che appartiene insieme è già metà del lavoro di un programmatore.*

<a id="cap03-IT"></a>

## 🏗️ Capitolo 3: Allocazione dinamica con malloc e free

### 🎯 Perché serve

In [`main.c`](./es-0/main.c) di es-0 l'array ha 10 posti, fissati dalla macro `MAX_POINTS`. Se il file ne contiene 11, l'undicesimo viene ignorato. Se ne contiene 2, otto posti restano inutilizzati. Per cambiare il limite dovete **modificare il codice e ricompilare**.

Con `malloc` la domanda diventa: *quanta memoria mi serve adesso?* La risposta può arrivare dal file, dalla tastiera, da un calcolo.

### 🛒 malloc: ordinare al magazzino

La funzione è dichiarata in `<stdlib.h>`:

```c
void* malloc(size_t size);
```

Prende un numero di **byte** e restituisce un indirizzo, oppure `NULL` se la memoria è finita. Il tipo `void*` è un puntatore "senza tipo": in C si assegna a qualunque puntatore senza bisogno di cast.

```c
Point2D* p = malloc(sizeof(Point2D));	// spazio per UN punto
if(p == NULL) {
	// memoria esaurita: non si può proseguire
	return 1;
}
p->x = 0.12;
p->y = 0.34;
```

Il parallelo con l'array che conoscete è questo:

| 🏷️ | 📏 Allocazione statica | 🏗️ Allocazione dinamica |
|---|---|---|
| 💻 Codice | `Point2D p;` | `Point2D* p = malloc(sizeof(Point2D));` |
| 📍 Dove vive | Stack | Heap |
| 🔑 Accesso | `p.x` | `p->x` |
| 🧹 Pulizia | Automatica | `free(p);` |
| 🆘 Se manca spazio | Il programma crolla | Ricevete `NULL` e potete reagire |
| 📏 Dimensione | Decisa dal programmatore | Decisa dal programma |

L'ultima riga è la più preziosa: con `malloc` il fallimento diventa una **notizia** che potete gestire, non un crash.

### 📏 Il trucco di sizeof

Non scrivete mai il numero di byte a mano. Usate sempre `sizeof`:

```c
Point2D* one = malloc(sizeof(Point2D));		// un punto
Point2D* many = malloc(n * sizeof(Point2D));	// n punti, come un array
```

Con `many` ottenete un array dinamico: `many[0]`, `many[1]` funzionano come sempre, perché la memoria è contigua. Esiste anche una variante che non ripete il tipo e quindi sopravvive se un domani lo cambiate:

```c
Point2D* many = malloc(n * sizeof *many);	// sizeof dell'oggetto puntato
```

Se un giorno `Point2D` diventa `Point3D`, questa riga resta corretta senza toccarla. È la differenza tra scrivere "una pizza per ciascuno" e scrivere "otto pizze": la prima frase regge anche se gli amici diventano nove.

### 🔨 Il caso reale in es-1

Aprite [`PointsLib.c`](./es-1/PointsLib.c) in es-1. La funzione `appendNode` comincia così:

```c
LinkedList* newNode = malloc(sizeof(LinkedList));
if(newNode == NULL)
	return 0;
```

Tre cose da notare:

1. `LinkedList` contiene un `Node` da 16 byte e un puntatore da 8, quindi `sizeof(LinkedList)` vale 24 sulle macchine a 64 bit (il compilatore avrebbe potuto aggiungere padding, come visto nel capitolo 2).
2. Il controllo `== NULL` è **subito dopo** la richiesta, prima di usare il puntatore.
3. In caso di fallimento la funzione restituisce 0 e la lettura si ferma, conservando i nodi già allocati. È la scelta di progetto: *meglio una lista parziale che nessuna lista*.

### 🧹 free: restituire le chiavi

```c
free(p);
p = NULL;	// buona abitudine: il puntatore non punta più a nulla di valido
```

Le regole sono quattro, e si ricordano come le regole di una macchina a noleggio:

1. ogni `malloc` deve avere **un solo** `free`;
2. si restituisce **solo** ciò che è stato preso con `malloc`, mai variabili dello stack;
3. dopo `free` non si **tocca** più quella memoria;
4. non si restituisce **due volte** la stessa chiave.

La funzione `freeList` di es-1 mostra la prima regola in azione su molti blocchi:

```c
void freeList(LinkedList* pList) {
	while(pList != NULL) {
		LinkedList* next = pList->next;	// salvo il successivo PRIMA di liberare
		free(pList);
		pList = next;
	}
}
```

> 🐛 **Caccia all'errore.** Cosa succederebbe se scambiaste le due righe centrali del ciclo, cioè se faceste `free(pList)` e **poi** leggeste `pList->next`? Lo capiremo al capitolo 10, ma provate già a immaginarlo.

### 📋 malloc per più elementi: un array fatto a mano

Vediamo un caso concreto in cui `malloc` sostituisce l'array di es-0, per capire la differenza di approccio. Il numero di punti lo decide l'utente a esecuzione in corso:

```c
int n = 0;
scanf("%d", &n);
Point2D* pts = malloc(n * sizeof *pts);	// n posti, deciso adesso
if(pts == NULL)
	return 1;
for(int i = 0; i < n; i++)
	scanf("%lf %lf", &pts[i].x, &pts[i].y);	// si usa come un array normale
free(pts);
```

Notate che dopo la `malloc` **`pts[i]` funziona come in un array**: la memoria è contigua e l'aritmetica dei puntatori fa il resto. È la prova che array e puntatori sono cugini stretti. Cambiano il luogo (heap invece di stack), il momento in cui si decide la dimensione (adesso invece che in compilazione) e la responsabilità della pulizia (la vostra).

Esiste una variante, `calloc(n, sizeof *pts)`, che oltre a prenotare la memoria la **azzera**. È comoda quando volete evitare di leggere valori casuali (ricordate il capitolo 10).

> 🧭 Un caso limite da tenere d'occhio: se `n` vale 0, `malloc(0)` può restituire `NULL` oppure un puntatore valido, a seconda dell'implementazione. Controllate `n > 0` **prima** di allocare.

### 🔄 Il flusso di una richiesta

```mermaid
sequenceDiagram
	participant P as 🎮 Il vostro programma
	participant A as 🏭 Allocatore
	P->>A: malloc(24)
	alt memoria disponibile
		A-->>P: indirizzo del blocco
		P->>P: uso il blocco
		P->>A: free(indirizzo)
	else memoria esaurita
		A-->>P: NULL
		P->>P: gestisco il fallimento
	end
```

### 🚦 Cosa succede quando non gestite NULL

```mermaid
flowchart TD
	A["malloc(...)"] --> B{"Risultato uguale a NULL?"}
	B -->|Sì| C["✅ Gestisco: esco, avviso, restituisco il parziale"]
	B -->|No| D["✅ Uso il puntatore"]
	D --> E["free quando ho finito"]
	B -.->|"Controllo dimenticato"| F["❌ Scrittura su NULL, il programma crolla"]
```

> 📌 **Da ricordare:** `malloc` prende byte e restituisce un indirizzo (o `NULL`), `sizeof` dice quanti byte servono, `free` restituisce la memoria. Un `malloc`, un `free`.

#### 🧪 Provate voi

Scrivete un programma che chiede quanti numeri `double` volete memorizzare, li alloca con `malloc(n * sizeof *v)`, li legge da tastiera, ne stampa la media e libera la memoria.

#### Riflessione 🛸

*Chiedere memoria è facile, restituirla è ciò che distingue un programma educato da uno che si dimentica i piatti sul tavolo.*

<a id="cap04-IT"></a>
## 📈 Capitolo 4: realloc e gli array che crescono

### 🎒 Lo zaino che si allarga

`malloc` risolve il problema di scegliere la dimensione *una volta*. Ma se i dati arrivano uno alla volta e non sapete quanti saranno? Immaginate di raccogliere oggetti in un gioco: ogni volta che lo zaino si riempie, ne comprate uno più grande e **ci spostate dentro tutto**.

È esattamente ciò che fa `realloc`.

```c
void* realloc(void* ptr, size_t newSize);
```

Prende il blocco esistente e un nuovo numero di byte, e restituisce l'indirizzo del blocco ridimensionato.

> 🧭 `realloc` non è usato nei file es-0 ed es-1. Lo studiamo perché è **l'alternativa naturale** alla lista: confrontarli vi farà capire perché la lista esiste.

### ⚙️ Cosa fa davvero

```mermaid
flowchart TD
	A["realloc(ptr, newSize)"] --> B{"C'è spazio libero dopo il blocco?"}
	B -->|Sì| C["🟢 Il blocco si allunga sul posto, stesso indirizzo"]
	B -->|No| D["🟡 Alloca un blocco nuovo"]
	D --> E["Copia i dati vecchi"]
	E --> F["Libera il blocco vecchio"]
	F --> G["Restituisce il NUOVO indirizzo"]
	A -.->|"Memoria esaurita"| H["🔴 Restituisce NULL, il vecchio blocco resta intatto"]
```

Tre conseguenze, tutte importanti:

1. **L'indirizzo può cambiare.** Dopo la chiamata dovete usare il valore restituito, non il vecchio puntatore.
2. **Il vecchio blocco può sparire.** Ogni altro puntatore che puntava dentro il vecchio blocco diventa invalido.
3. **Se fallisce restituisce `NULL`**, ma il blocco originale è ancora vostro e va liberato.

### 🚫 Il modo sbagliato

```c
data = realloc(data, newCap * sizeof(Node));	// ❌ da non fare
```

Se `realloc` fallisce restituisce `NULL`, quel `NULL` sovrascrive `data` e il blocco originale diventa irraggiungibile: **un memory leak** con in più la perdita dei dati. È come buttare la chiave della cantina mentre cercate di aprire quella nuova.

### ✅ Il modo giusto: puntatore temporaneo

```c
Node* tmp = realloc(data, newCap * sizeof(Node));
if(tmp == NULL) {
	// fallito: data è ancora valido, posso tenerlo, salvarlo o liberarlo
	break;
}
data = tmp;	// solo ora aggiorno il puntatore principale
cap = newCap;
```

È lo stesso schema di sicurezza che vedrete in `appendNode`: prima si prova su una variabile d'appoggio, poi si consolida.

### 📊 Come far crescere l'array: la regola del raddoppio

Aumentare di **un** posto alla volta significa copiare l'intero array a ogni inserimento. Con mille punti sono centinaia di migliaia di copie. La strategia classica è **raddoppiare** la capacità quando si riempie:

```c
Node* data = NULL;	// realloc(NULL, n) equivale a malloc(n)
int len = 0;			// quanti elementi contiene davvero
int cap = 0;			// quanti ne può contenere
Node tmp;

while(fscanf(f, "%lf\t%lf", &tmp.x, &tmp.y) == 2) {
	if(len == cap) {
		int newCap = (cap == 0) ? 4 : cap * 2;
		Node* grown = realloc(data, newCap * sizeof(Node));
		if(grown == NULL)
			break;
		data = grown;
		cap = newCap;
	}
	data[len++] = tmp;	// copia l'intera struct con una sola assegnazione
}
```

Ogni volta che la capacità finisce, raddoppia: 4, 8, 16, 32... Con 1000 punti i ridimensionamenti sono una decina, non mille. È come quando dividete il conto in pizzeria: meglio un tavolo grande subito che spostarvi ogni volta che arriva un amico.

```mermaid
stateDiagram-v2
	[*] --> Vuoto
	Vuoto --> Cap4: primo inserimento
	Cap4 --> Cap4: len minore di 4
	Cap4 --> Cap8: len uguale a 4, raddoppia
	Cap8 --> Cap16: len uguale a 8, raddoppia
	Cap16 --> Cap32: len uguale a 16, raddoppia
```

### 🧠 Il punto debole: il blocco si muove

Ricordate la conseguenza numero 2? Se avete un puntatore a un elemento dell'array e poi chiamate `realloc`, quel puntatore può puntare a un blocco liberato:

```c
Node* first = &data[0];
data = realloc(data, bigger);	// il blocco può spostarsi
first->x = 9.9;								// ❌ first punta ancora al vecchio indirizzo
```

È il classico guaio da inventario: avete scritto "la spada è nello scaffale 3", poi il negozio trasloca e lo scaffale 3 non esiste più.

La **lista concatenata** è la risposta a questo problema: ogni nodo è un blocco **indipendente** che non si sposta mai. Aggiungere un elemento non obbliga a copiare nulla.

### 🆚 Un primo assaggio del confronto

| 🏷️ | 📈 Array dinamico (`realloc`) | 🔗 Lista concatenata |
|---|---|---|
| 🧱 Memoria | Un solo blocco contiguo | Tanti blocchetti sparsi |
| ➕ Aggiunta | Può costare una copia totale | Un solo `malloc` |
| 🔢 Accesso all'elemento *i* | Immediato: `data[i]` | Bisogna scorrere dalla testa |
| 📍 Indirizzi degli elementi | Possono cambiare | Restano stabili |

Il capitolo 5 completerà il confronto con ciò che manca.

> 📌 **Da ricordare:** `realloc` ridimensiona e può spostare. Si usa sempre con un puntatore temporaneo e si raddoppia la capacità, invece di crescere di un posto.

#### 🧪 Provate voi

Partite dal programma del capitolo 3 e fatelo leggere numeri **finché l'utente non scrive 0**, senza chiedere prima quanti saranno, usando il raddoppio con `realloc`.

#### Riflessione 🪁

*A volte la soluzione migliore a un blocco che si sposta è smettere di averne uno solo.*

<a id="cap05-IT"></a>
## 🔗 Capitolo 5: Liste concatenate

### 🗺️ La caccia al tesoro

Avete mai fatto una caccia al tesoro? Parlate con il primo organizzatore, che vi dà un bigliettino: *"il prossimo indizio è dietro la fontana"*. Dietro la fontana trovate un secondo biglietto che vi manda altrove, e così via, finché un biglietto dice *"fine"*.

Nessuno conosce l'intero percorso: ogni tappa sa **solo** dove si trova la successiva. Una lista concatenata funziona così.

### 🧱 Il nodo

Ogni tappa è un **nodo**: un dato più un puntatore al nodo successivo. Ecco la dichiarazione in [`PointsLib.h`](./es-1/PointsLib.h) di es-1:

```c
typedef Point2D Node;		// il "tipo generico": cambia solo questa riga

typedef struct LinkedList {
	Node node;							// il dato
	struct LinkedList* next;	// il biglietto per la tappa successiva
} LinkedList;
```

#### 🎭 Il trucco dei generics

In altri linguaggi esistono i *generics* (`List<T>`). In C non ci sono, ma con un `typedef` si ottiene un risultato simile: la lista parla solo di `Node`, e `Node` è un alias di `Point2D`. Per salvare numeri interi invece di punti basterebbe cambiare quella riga e adattare lettura e stampa. Il compromesso è che le funzioni `readPoints` e `printPoints` conoscono ancora i campi `.x` e `.y`: abbiamo una lista *quasi* generica, ed è una scelta didattica voluta.

#### 🏷️ Perché il tag `struct LinkedList`

Dentro la struct il campo `next` è di tipo `struct LinkedList*`, non `LinkedList*`. Il motivo l'abbiamo anticipato nel capitolo 2: il nome `LinkedList` creato dal `typedef` esiste solo **dopo** la graffa di chiusura. Se la struct fosse anonima, `struct LinkedList*` indicherebbe un tipo incompleto *diverso* e il compilatore protesterebbe sui tipi incompatibili.

### 🧭 Come appare in memoria

```mermaid
flowchart LR
	H(["head"]) --> N1["0.12 | 0.34<br/>next"]
	N1 --> N2["0.56 | 0.78<br/>next"]
	N2 --> N3["1.00 | 2.00<br/>next"]
	N3 --> X(["NULL"])
	T(["tail"]) -.-> N3
```

Tre pezzi da conoscere:

- **`head`**: il puntatore al primo nodo. Se lo perdete, perdete tutta la lista (e restano blocchi di heap irraggiungibili).
- **`tail`**: un puntatore all'ultimo nodo, comodo per aggiungere in coda senza ripartire dall'inizio.
- **`NULL`** nel `next` dell'ultimo nodo: è il segnale di *fine*. Una lista vuota è semplicemente `head == NULL`.

### 🆚 Array contro lista, il confronto completo

| 🏷️ | 📏 Array (es-0) | 🔗 Lista (es-1) |
|---|---|---|
| 🧱 Struttura in memoria | Blocco contiguo | Nodi sparsi collegati |
| 📏 Dimensione | Fissa (`MAX_POINTS`) | Cresce nodo per nodo |
| 🔢 Accesso al k-esimo | Immediato (`points[k]`) | Si scorre da `head` |
| ➕ Aggiunta in coda | Solo se c'è posto | Un `malloc` e due puntatori |
| 💾 Memoria usata | Solo i dati | Dati **più** un puntatore per nodo |
| 🧹 Pulizia | Automatica (stack) | Manuale (`freeList`) |
| 📍 Indirizzi | Fissi | Fissi, anche dopo l'aggiunta |
| 🎮 Metafora | Cinema con posti numerati | Pizzata a cui si aggiungono sedie |

Nessuna delle due vince sempre. L'array è imbattibile quando sapete quanti elementi servono e volete l'accesso per indice. La lista conquista quando i dati arrivano a ondate e voi non sapete quante.

### 🔁 Scorrere la lista

Per visitare tutti i nodi si parte da `head` e si segue `next` fino a trovare `NULL`. Questo è il cuore della funzione `printPoints` di es-1:

```c
for(const LinkedList* cur = pList; cur != NULL; cur = cur->next)
	fprintf(outstream, "%.2f\t%.2f\n", cur->node.x, cur->node.y);
```

Mettetelo accanto al ciclo di es-0:

```c
// es-0: array
for(int i = 0; i < size && pList != NULL; i++)
	fprintf(outstream, "%.2f\t%.2f\n", pList[i].x, pList[i].y);

// es-1: lista
for(const LinkedList* cur = pList; cur != NULL; cur = cur->next)
	fprintf(outstream, "%.2f\t%.2f\n", cur->node.x, cur->node.y);
```

L'indice `i` è diventato il puntatore `cur`, e `i++` è diventato `cur = cur->next`. La condizione di arresto non è più un numero, è un `NULL`. Notate anche che **la lista non ha bisogno del parametro `size`**: sa da sola quando finisce.

> 🐛 **Caccia all'errore.** In es-0 la condizione `pList != NULL` è dentro il `for`, e viene controllata a *ogni* giro anche se `pList` non cambia mai. È una ridondanza voluta: un controllo prima del ciclo basterebbe.

### ➕ Aggiungere in coda: `appendNode`

Il cuore di es-1 è questa [funzione](./es-1/PointsLib.c):

```c
static int appendNode(LinkedList** head, LinkedList** tail, const Node* n) {
	LinkedList* newNode = malloc(sizeof(LinkedList));
	if(newNode == NULL)
		return 0;
	newNode->node = *n;	// copia l'intero punto con una sola assegnazione
	newNode->next = NULL;	// il nuovo nodo è l'ultimo
	if(*head == NULL)
		*head = newNode;			// lista vuota: è anche il primo
	else
		(*tail)->next = newNode;	// altrimenti lo aggancio all'ultimo
	*tail = newNode;					// ora l'ultimo sono io
	return 1;
}
```

```mermaid
flowchart TD
	A["Nuovo punto letto"] --> B["malloc di un nodo"]
	B --> C{"malloc riuscita?"}
	C -->|No| Z["Restituisco 0: la lettura si ferma"]
	C -->|Sì| D["Copio il punto nel nodo e metto next a NULL"]
	D --> E{"La lista è vuota?"}
	E -->|Sì| F["head punta al nuovo nodo"]
	E -->|No| G["Il next dell'ultimo punta al nuovo nodo"]
	F --> H["tail punta al nuovo nodo"]
	G --> H
	H --> I["Restituisco 1"]
```

Notate che il nodo viene **allocato solo dopo** aver letto con successo un punto: nella condizione del `while` di `readPoints`, l'ordine `fscanf(...) == 2 && appendNode(...)` garantisce che non si crei mai un nodo vuoto. Mentre in es-0 si scrive direttamente in `pList[count]`, in es-1 si legge prima in una variabile d'appoggio (`Node tmp`) e solo se tutto va bene si crea il nodo.

> 🐛 **Caccia all'errore.** `appendNode` è dentro la condizione del `while`: una funzione con **effetti collaterali** nella condizione si legge male e si debugga peggio. Sarebbe più chiaro spostarla nel corpo del ciclo.

### 🔬 La costruzione passo per passo

Seguiamo [`readPoints`](./es-1/PointsLib.c) mentre legge un file di tre punti. Vi consiglio di disegnare i nodi su un foglio mentre leggete.

| 🔢 Passo | 📖 Cosa succede | 📍 `head` | 🏁 `tail` | 🔗 Lista |
|---|---|---|---|---|
| 0 | Inizio, `*head = NULL` | `NULL` | `NULL` | vuota |
| 1 | Letto (0.12, 0.34): lista vuota, quindi il nodo è anche il primo | nodo A | nodo A | A |
| 2 | Letto (0.56, 0.78): `A.next = B`, poi `tail = B` | nodo A | nodo B | A, B |
| 3 | Letto (1.00, 2.00): `B.next = C`, poi `tail = C` | nodo A | nodo C | A, B, C |
| 4 | `fscanf` non trova più dati e restituisce `EOF` (diverso da 2): il ciclo si ferma | nodo A | nodo C | A, B, C |

Due osservazioni importanti:

1. **`head` cambia una volta sola**, al primo nodo. Poi resta fermo, e tutto il resto lo fa `tail`.
2. **Nei passi 2 e 3 non si scorre mai la lista**: grazie a `tail` l'aggancio costa sempre lo stesso, che i nodi siano tre o tremila. Senza `tail` bisognerebbe ripartire da `head` e saltare nodo dopo nodo per arrivare in fondo.

È la stessa idea del segnalibro: tenere il dito sull'ultima pagina letta evita di risfogliare il libro da capo.

### 🎯 Il doppio asterisco: perché `LinkedList**`

La domanda che fa inciampare tutti: perché `head` e `tail` sono passati come `LinkedList**` e non come `LinkedList*`?

Perché il C passa **tutto per valore**, puntatori compresi. Quando passate `head` a una funzione, la funzione riceve una **copia** del puntatore. Se la modifica, modifica la copia, e l'originale resta com'era:

```c
// ❌ Non funziona: modifica solo la copia locale
void addWrong(LinkedList* head, LinkedList* n) {
	head = n;
}

// ✅ Funziona: ricevo l'INDIRIZZO della variabile head
void addRight(LinkedList** head, LinkedList* n) {
	*head = n;	// scrivo nella variabile originale del chiamante
}
```

La regola vale per ogni tipo: *se una funzione deve cambiare una variabile del chiamante, deve ricevere il suo indirizzo*. Una variabile `int` richiede `int*`, e una variabile che è **già un puntatore** richiede un puntatore a puntatore.

```mermaid
sequenceDiagram
	participant M as main
	participant R as readPoints
	participant A as appendNode
	M->>R: readPoints(&points, ...)
	Note over M: points vale NULL
	R->>R: *head = NULL
	R->>A: appendNode(head, &tail, &tmp)
	A->>A: *head = newNode
	A-->>R: 1
	R-->>M: count
	Note over M: points ora punta al primo nodo
```

In `main.c` di es-1 la prima riga lo mostra bene: si dichiara `LinkedList* points = NULL;` e si passa `&points`.

### 🔄 Alternativa: inserire in testa

Inserire all'inizio è più semplice, perché non serve `tail`:

```c
LinkedList* newNode = malloc(sizeof(LinkedList));
if(newNode == NULL)
	return 0;
newNode->node = *n;
newNode->next = *head;	// il nuovo nodo punta al vecchio primo
*head = newNode;				// il nuovo nodo diventa il primo
```

Lo svantaggio è che l'ordine si **inverte**: il file `A, B, C` produrrebbe la lista `C, B, A`. Per questo es-1 inserisce in coda.

### 🗑️ Liberare tutto

Ogni nodo è un `malloc`, quindi ogni nodo vuole il suo `free`. Il codice di `freeList` l'abbiamo visto al capitolo 3: salva `next` prima di liberare, altrimenti si perderebbe la strada per il nodo successivo.

```mermaid
stateDiagram-v2
	[*] --> Vuota: head = NULL
	Vuota --> ConNodi: appendNode
	ConNodi --> ConNodi: appendNode
	ConNodi --> Liberata: freeList
	Liberata --> [*]
```

> 📌 **Da ricordare:** un nodo è un dato più un puntatore al successivo. `head` è l'inizio, `NULL` è la fine. Per cambiare `head` da dentro una funzione serve `LinkedList**`.

#### 🧪 Provate voi

Scrivete una funzione `int listLength(const LinkedList* list)` che scorre la lista e conta i nodi. Poi riscrivete `appendNode` in modo che inserisca **in testa** e osservate come cambia l'ordine di stampa.

#### Riflessione 🧲

*Una catena è forte quanto il suo anello più debole, ma perde tutto se dimenticate dove comincia.*

<a id="cap06-IT"></a>
## 📂 Capitolo 6: File di testo, r, w e a

### 💾 Perché salvare

Finora tutto ciò che il programma sa sparisce quando termina. La **persistenza** significa far sopravvivere i dati all'esecuzione, scrivendoli su disco. Come un salvataggio di un videogioco: spegnete la console, e il giorno dopo ritrovate il vostro eroe.

I file **di testo** sono i più semplici: contengono caratteri leggibili, apribili con qualsiasi editor. Il vostro [`pointsList.txt`](./es-1/pointsList.txt) è fatto così:

```
0.12	0.34
0.56	0.78
1.00	2.00
```

Una riga per punto, i due numeri separati da una tabulazione.

### 🔑 FILE*, fopen e fclose

Per lavorare con un file servono tre passi, come per un libro in biblioteca: **prenderlo, usarlo, restituirlo**.

```c
FILE* f = fopen("pointsList.txt", "r");	// 1. apro: ottengo un "segnalibro"
if(f != NULL) {
	// 2. uso f con fscanf, fprintf...
	fclose(f);	// 3. chiudo SEMPRE
}
```

`FILE*` è un puntatore a una struttura gestita dalla libreria standard. Voi non ne vedete i campi: la usate solo come maniglia. Se il file non si può aprire, `fopen` restituisce `NULL`, ed è per questo che si controlla **sempre** prima di usarlo.

### 🔀 Le tre modalità

| 🏷️ | 📖 `"r"` read | ✍️ `"w"` write | ➕ `"a"` append |
|---|---|---|---|
| 🎯 Scopo | Leggere | Scrivere da capo | Aggiungere in fondo |
| 📄 Se il file non esiste | Errore (`NULL`) | Lo **crea** | Lo **crea** |
| 🔥 Se il file esiste | Lo lascia com'è | **Cancella tutto** | Mantiene il contenuto |
| 📍 Posizione di partenza | Inizio | Inizio (file vuoto) | **Fine** |
| 👁️ Si può leggere? | Sì | No | No |
| 🎮 Metafora | Leggere un quaderno | Bruciare il quaderno e ricominciare | Scrivere sulla prima pagina libera |

> ⚠️ `"w"` è la modalità più pericolosa: apre il file e lo **svuota subito**, prima ancora che scriviate qualcosa. Per sbaglio, un `"w"` al posto di `"a"` vi cancella lo storico.

```mermaid
flowchart TD
	Q["Cosa devo fare con il file?"] --> R{"Leggere dati esistenti?"}
	R -->|Sì| M1["fopen con r"]
	R -->|No| S{"Devo conservare ciò che c'è già?"}
	S -->|Sì| M2["fopen con a"]
	S -->|No| M3["fopen con w"]
```

### 📖 Leggere con fscanf

`fscanf` è la sorella di `scanf`, ma legge da un file. Restituisce **quanti valori è riuscita a leggere**, ed è questo il numero da controllare:

```c
Node tmp;
while(fscanf(f, "%lf\t%lf", &tmp.x, &tmp.y) == 2) {
	// qui ho certamente due numeri validi
}
```

Quando il file finisce, o c'è un testo che non è un numero, `fscanf` restituisce meno di 2 e il ciclo si ferma.

Due dettagli che confondono sempre:

1. **`%lf` in lettura, `%f` in scrittura.** Un `double` si legge con `%lf` ma si stampa con `%f` (la libreria promuove i float a double nelle funzioni di stampa, non in quelle di lettura).
2. **Nel formato di lettura, uno spazio bianco vale "qualsiasi quantità di spazi bianchi".** Perciò il `\t` in `"%lf\t%lf"` accetta anche spazi o ritorni a capo.

#### 🕳️ La trappola di feof

In [`PointsLib.c`](./es-0/PointsLib.c) di es-0 il ciclo contiene `!feof(f)`. Sembra ragionevole ("finché il file non è finito"), ma `feof` diventa vero **solo dopo** un tentativo di lettura fallito. Il controllo corretto è già il `fscanf(...) == 2`: l'altro è ridondante.

> 🐛 **Caccia all'errore.** `!feof(f)` è inutile in entrambe le versioni e in altri contesti è proprio un bug (l'ultima riga viene elaborata due volte). Regola d'oro: **controllate il valore restituito dalla lettura, non `feof`**.

### ✍️ Scrivere con fprintf

```c
fprintf(outstream, "%.2f\t%.2f\n", cur->node.x, cur->node.y);
```

È identica a `printf`, con un primo argomento in più: **dove scrivere**. `%.2f` stampa due cifre decimali, `\t` e `\n` mettono la tabulazione e l'a capo.

#### 🖥️ Un trucco elegante: lo schermo è un file

`stdout` (lo schermo) è anch'esso un `FILE*`. Per questo `printPoints` riesce a servire **due destinazioni** con lo stesso codice:

```c
FILE* outstream = stdout;	// parto dallo schermo
if(fname != NULL)
	outstream = fopen(fname, "a");	// se mi danno un nome, apro il file
if(outstream == NULL)
	outstream = stdout;							// se l'apertura fallisce, ripiego sullo schermo
```

Chiamare `printPoints(list, NULL)` stampa a video, `printPoints(list, "out.txt")` scrive nel file. Una sola funzione, due comportamenti, e un piano B automatico.

> 🐛 **Caccia all'errore.** In es-0 la chiusura è `if(fname != NULL || outstream != stdout) fclose(outstream);`. Se `fopen` fallisce, `outstream` torna a `stdout` ma `fname != NULL` è ancora vero: il programma **chiude lo schermo**! In es-1 la condizione è semplificata in `outstream != stdout`. Sapete spiegare perché basta?

### 🎮 Un esempio: salvare la partita

Usiamo il `Player` del capitolo 2 per un classico: il salvataggio di una partita. Qui la modalità giusta è `"w"`, perché interessa **solo l'ultimo stato**:

```c
FILE* f = fopen("save.txt", "w");	// cancella il salvataggio precedente
if(f != NULL) {
	fprintf(f, "%s\t%d\t%.1f\t%.1f\n", hero.name, hero.hp, hero.x, hero.y);
	fclose(f);
}
```

E per ricaricarlo:

```c
f = fopen("save.txt", "r");
if(f != NULL) {
	if(fscanf(f, "%19s\t%d\t%lf\t%lf", hero.name, &hero.hp, &hero.x, &hero.y) == 4)
		printf("Bentornato, %s!\n", hero.name);
	fclose(f);
}
```

Tre dettagli:

1. `hero.name` è un array di `char`, quindi **si passa senza `&`**: il nome di un array vale già come indirizzo.
2. `%19s` limita la lettura a 19 caratteri, lasciando un posto per il terminatore `\0` in un array da 20. Senza il limite, un nome lungo scriverebbe **fuori dall'array**.
3. `%s` si ferma al primo spazio, quindi non può contenere nomi come "Aria Stark". Per quelli servono altre funzioni, che non trattiamo.

Con `"a"` invece avreste un **registro** di tutte le partite, uno sotto l'altro: stesso codice, filosofia diversa.

### 🔄 Il giro completo di una lettura

```mermaid
sequenceDiagram
	participant P as 🎮 Programma
	participant L as 📚 Libreria
	participant D as 💾 Disco
	P->>L: fopen("pointsList.txt", "r")
	L->>D: apri il file
	D-->>L: ok
	L-->>P: FILE*
	loop finché fscanf restituisce 2
		P->>L: fscanf(f, ...)
		L->>D: leggi i prossimi caratteri
		D-->>L: caratteri
		L-->>P: 2 valori letti
	end
	P->>L: fclose(f)
```

```mermaid
stateDiagram-v2
	[*] --> Chiuso
	Chiuso --> Aperto: fopen riuscita
	Chiuso --> Errore: fopen restituisce NULL
	Aperto --> Aperto: fscanf o fprintf
	Aperto --> Chiuso: fclose
	Errore --> [*]
	Chiuso --> [*]
```

### ⌨️ Il piano B: la tastiera

Se il file non esiste (`fopen` restituisce `NULL`), `readPoints` non si arrende: chiede all'utente quanti punti inserire e li legge da tastiera. È un esempio di **programma che si adatta**: stessa funzione, due sorgenti di dati, e il chiamante non se ne accorge.

> 🐛 **Caccia all'errore.** Il `scanf("%d", &count)` non controlla il valore restituito. Se digitate una lettera, `scanf` non consuma il carattere e il ciclo `do...while` **gira all'infinito**. Provate!

### 🔬 Dentro fscanf: cosa legge davvero

Il file è una sequenza di caratteri, con un **cursore interno** che avanza a ogni lettura. Prendiamo questo contenuto, dove `\t` è la tabulazione e `\n` l'a capo:

```
0.12\t0.34\n0.56\t0.78\n
```

Ogni chiamata a `fscanf(f, "%lf\t%lf", ...)` fa tre cose: salta gli spazi bianchi iniziali, converte il primo numero, converte il secondo. Il cursore si ferma **subito dopo** l'ultimo carattere usato, quindi la chiamata successiva trova ancora l'`\n`. Nessun problema: `%lf` salta da solo gli spazi bianchi, a capo compreso.

| 📥 Situazione | 🔢 Valore restituito | 🎯 Effetto sul ciclo |
|---|---|---|
| Due numeri validi | 2 | Il ciclo continua |
| Un numero e poi del testo (`0.56 abc`) | 1 | Il ciclo si ferma |
| Testo al posto del primo numero | 0 | Il ciclo si ferma |
| Fine del file | `EOF` (di solito -1) | Il ciclo si ferma |

Ecco perché il controllo `== 2` è l'unico davvero affidabile: copre fine file, righe incomplete e righe rovinate **in un solo test**.

### 📈 Cosa succede ad ogni esecuzione di es-0

Qui c'è una sorpresa, voluta. In es-0 il programma **legge** da `pointsList.txt` e poi **aggiunge** in append gli stessi punti allo stesso file. Partendo da 3 righe:

| 🔢 Esecuzione | 📖 Punti letti | ➕ Punti aggiunti | 📄 Righe a fine corsa |
|---|---|---|---|
| Inizio | | | 3 |
| 1ª | 3 | 3 | 6 |
| 2ª | 6 | 6 | 12 |
| 3ª | 10 (tetto) | 10 | 22 |
| 4ª | 10 | 10 | 32 |

Il file raddoppia finché non raggiunge il tetto di `MAX_POINTS`, poi cresce di 10 alla volta. È come mettere in loop la fotocopiatrice sul foglio da copiare.

In es-1 la scelta è diversa: si legge da `pointsList.txt` e si scrive in append su un **secondo file**, `pointsListOut.txt`. L'input non cambia mai e l'output è un registro che cresce a ogni corsa, come un diario.

> 📌 **Da ricordare:** `"r"` legge (e il file deve esistere), `"w"` cancella e riparte, `"a"` aggiunge in fondo. Si controlla `fopen`, si controlla `fscanf == 2`, si chiude con `fclose`.

#### 🧪 Provate voi

Cambiate in es-1 la modalità di apertura da `"a"` a `"w"` e lanciate il programma tre volte: cosa contiene `pointsListOut.txt`? Poi ripristinate `"a"` e ripetete.

#### Riflessione 🍩

*Un file è la memoria che sopravvive al sonno del computer, purché voi scegliate bene tra riscrivere e aggiungere.*

<a id="cap07-IT"></a>
## 🧩 Capitolo 7: Progetti su più file

### 🍽️ Il menù e la cucina

Un ristorante ha un **menù** (cosa si può ordinare) e una **cucina** (come si prepara). Chi ordina non ha bisogno di sapere la ricetta: gli basta leggere il menù. Un programma C ben organizzato fa lo stesso, dividendosi in:

| 🏷️ | 📜 File `.h` (header) | 🍳 File `.c` (sorgente) |
|---|---|---|
| 🎮 Metafora | Il menù | La cucina |
| 📋 Contenuto | Dichiarazioni: tipi, macro, prototipi | Definizioni: il codice delle funzioni |
| 👥 Chi lo legge | Chiunque usi la libreria | Chi la scrive e il linker |
| 🔨 Si compila | No, viene **incluso** | Sì, genera un file `.o` |

Nel nostro progetto: [`PointsLib.h`](./es-1/PointsLib.h) è il menù, [`PointsLib.c`](./es-1/PointsLib.c) la cucina e [`main.c`](./es-1/main.c) il cliente che ordina.

### 📜 Anatomia di un header

```c
#ifndef POINTS_LIB_H
#define POINTS_LIB_H

#define MAX_POINTS 10
#define FILE_NAME "pointsList.txt"

typedef struct { double x; double y; } Point2D;

int readPoints(LinkedList**, const int, const char*);	// prototipo
void printPoints(const LinkedList*, const char*);

#endif
```

Quattro ingredienti:

1. **Include guard** (`#ifndef ... #define ... #endif`): ne parliamo tra un attimo.
2. **Macro** (`#define`): sostituzioni di testo fatte *prima* della compilazione. Niente `=` e niente `;`. Ovunque il compilatore legga `MAX_POINTS`, vedrà `10`.
3. **Tipi** (`typedef`): servono sia a `main.c` sia a `PointsLib.c`.
4. **Prototipi**: dicono al compilatore *com'è fatta* una funzione (nome, parametri, tipo restituito) senza mostrare il corpo. Nei prototipi i nomi dei parametri si possono omettere, come nel nostro caso.

### 🛡️ L'include guard

Se `main.c` include `PointsLib.h` e anche un altro header che a sua volta lo include, il compilatore vede le stesse definizioni **due volte** e si arrabbia ("redefinition of Point2D"). L'include guard impedisce la doppia lettura:

```mermaid
flowchart TD
	A["#include PointsLib.h"] --> B{"POINTS_LIB_H già definito?"}
	B -->|No, prima volta| C["Definisce POINTS_LIB_H e legge il contenuto"]
	B -->|Sì, già incluso| D["Salta tutto fino a #endif"]
```

È come il timbro sul polso in discoteca: chi ha già il timbro non paga di nuovo l'ingresso.

### 📎 Virgolette o parentesi angolari?

| ✏️ Scrittura | 📍 Dove cerca | 🎯 Si usa per |
|---|---|---|
| `#include <stdio.h>` | Cartelle di sistema | Librerie standard |
| `#include "PointsLib.h"` | Prima la cartella del progetto | I **vostri** header |

### 🔒 `static`: funzioni private

In [`PointsLib.c`](./es-1/PointsLib.c) di es-1 la funzione `appendNode` è dichiarata `static`. Significa che è visibile **solo dentro quel file**: `main.c` non può chiamarla, e non compare nell'header. È la cucina che ha un attrezzo che non figura nel menù. Per il programma principale conta solo `readPoints`, mentre `appendNode` è un dettaglio interno.

### 🏭 Dal sorgente all'eseguibile: le tappe

`gcc` non fa una cosa sola: concatena quattro fasi.

```mermaid
flowchart LR
	A["main.c"] --> P1["1. Preprocessore<br/>espande include e macro"]
	P1 --> C1["2. Compilatore<br/>traduce in assembly"]
	C1 --> S1["3. Assemblatore"]
	S1 --> O1["main.o"]
	B["PointsLib.c"] --> P2["Preprocessore"]
	P2 --> C2["Compilatore"]
	C2 --> S2["Assemblatore"]
	S2 --> O2["PointsLib.o"]
	O1 --> L["4. Linker<br/>unisce i pezzi"]
	O2 --> L
	L --> E["main (eseguibile)"]
```

I file `.o` (**object file**) sono codice macchina incompleto: `main.o` sa che *esiste* una funzione `readPoints`, ma non sa ancora dove si trova. È il **linker** a collegare la chiamata alla definizione.

### ⌨️ Compilare a mano, passo per passo

```
gcc -std=c99 -Wall -pedantic -c main.c							# produce main.o
gcc -std=c99 -Wall -pedantic -c PointsLib.c					# produce PointsLib.o
gcc -std=c99 -Wall -pedantic -o main main.o PointsLib.o	# collega e produce main
```

Oppure tutto in un colpo:

```
gcc -std=c99 -Wall -pedantic -o main main.c PointsLib.c
```

| 🚩 Opzione | 📖 Significato |
|---|---|
| `-std=c99` | Usa lo standard C99 |
| `-Wall` | Attiva i principali avvisi: leggeteli, non ignorateli |
| `-pedantic` | Segnala tutto ciò che esce dallo standard scelto |
| `-c` | Compila e **non** collega: si ferma al file `.o` |
| `-o nome` | Dà un nome al file prodotto |

### 🚨 Tre errori tipici e cosa dicono

| 💬 Messaggio | 🔍 Causa probabile | 🛠️ Rimedio |
|---|---|---|
| `implicit declaration of function 'readPoints'` | Manca `#include "PointsLib.h"` | Aggiungere l'include |
| `undefined reference to 'readPoints'` | Il linker non ha trovato la definizione | Aggiungere `PointsLib.c` (o `.o`) al comando di collegamento |
| `redefinition of 'Point2D'` | Header incluso due volte, manca l'include guard | Aggiungere `#ifndef ... #endif` |

### 🧭 Regole d'oro per organizzare un progetto

Prima di passare a make, sei abitudini che vi risparmieranno discussioni con il compilatore:

1. **Una coppia `.h` e `.c` per ogni argomento.** I punti stanno in `PointsLib`, un'eventuale gestione dei menù starebbe in un altro modulo.
2. **Nell'header solo ciò che serve a chi usa il modulo.** Gli attrezzi interni (come `appendNode`) restano nel `.c` e sono `static`.
3. **Nell'header niente corpi di funzione.** Solo prototipi, tipi e macro. Altrimenti, includendolo in due file, il linker troverebbe due copie della stessa funzione.
4. **Ogni header ha il suo include guard**, sempre, anche se sembra inutile.
5. **Ogni `.c` include l'header che lo riguarda**, così il compilatore controlla che prototipo e definizione siano coerenti.
6. **I nomi dei file e delle funzioni parlano da soli.** `readPoints` dice cosa fa, `rp` no.

> 📌 **Da ricordare:** gli header dichiarano, i sorgenti definiscono. Si compila ogni `.c` in un `.o` e poi il linker li unisce. Con l'include guard un header si può includere ovunque senza paura.

#### 🧪 Provate voi

Togliete di proposito la riga `#include "PointsLib.h"` da `main.c` e compilate. Poi ripristinatela e togliete `PointsLib.c` dal comando di collegamento. Che messaggio compare nei due casi?

#### Riflessione 🦖

*Dividere il lavoro in file è come dividere una ricetta in passaggi: più chiaro per tutti, anche per voi tra tre mesi.*

<a id="cap08-IT"></a>
## 🛠️ Capitolo 8: Make e Makefile

### 😩 Il problema: troppi comandi

Nel capitolo precedente avete visto che compilare richiede tre comandi (o uno lunghissimo). Con due file è sopportabile. Con venti diventa una tortura. E c'è di peggio: se modificate **solo** `main.c` e ricompilate tutto, perdete tempo su file che non sono cambiati.

È come ripassare l'intero libro di storia per sistemare una sola data.

### 🤖 Che cos'è make

**`make`** è un programma che legge un file di istruzioni, chiamato `Makefile`, e capisce da solo **cosa ricompilare**. Si basa su un'idea semplice: *se un file è più vecchio dei file da cui dipende, va rifatto*.

```mermaid
flowchart TD
	T["main"] --> O1["main.o"]
	T --> O2["PointsLib.o"]
	O1 --> C1["main.c"]
	O1 --> H1["PointsLib.h"]
	O2 --> C2["PointsLib.c"]
	O2 --> H2["PointsLib.h"]
```

Se toccate `PointsLib.c`, solo `PointsLib.o` e `main` vanno rifatti. `main.o` resta com'è.

### 📜 Il nostro Makefile

È identico in [`es-0`](./es-0/Makefile) e in [`es-1`](./es-1/Makefile): funziona in entrambi perché i **nomi dei file** sono gli stessi.

```makefile
CC = gcc
CFLAGS = -std=c99 -Wall -pedantic
TARGET = main
OBJS = main.o PointsLib.o

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $(OBJS)

%.o: %.c PointsLib.h
	$(CC) $(CFLAGS) -c $<

clean:
	rm -f $(OBJS) $(TARGET)

.PHONY: clean
```

#### 🧱 Una regola ha tre parti

```
obiettivo: dipendenze
	comando
```

| 🧩 Parte | 📖 Significato | 🎮 Metafora |
|---|---|---|
| Obiettivo (*target*) | Il file che si vuole ottenere | Il piatto finito |
| Dipendenze | I file da cui dipende | Gli ingredienti |
| Comando (*recipe*) | Come si produce | La ricetta |

> ⚠️ Le righe dei comandi devono iniziare con una **tabulazione**, non con spazi. Se usate spazi, make risponde con il misterioso `*** missing separator. Stop.`

#### 🔤 Le variabili

Le prime quattro righe sono variabili: si definiscono con `NOME = valore` e si usano con `$(NOME)`. Se domani cambiate compilatore o opzioni, toccate una riga sola.

#### ✨ Le variabili automatiche

| 🔣 Simbolo | 📖 Vale | 💡 Nel nostro caso |
|---|---|---|
| `$@` | Il nome dell'obiettivo | `main` |
| `$<` | La **prima** dipendenza | `main.c` |
| `$^` | **Tutte** le dipendenze | `main.o PointsLib.o` |

#### 🧬 La regola generica

`%.o: %.c PointsLib.h` significa: *"per fabbricare qualunque file `X.o`, parti da `X.c` e dall'header"*. Il `%` è un jolly. Con una sola riga coprite tutti i `.c` del progetto. Aggiungendo `utils.c` basta mettere `utils.o` nella lista `OBJS`.

> 🐛 **Caccia all'errore.** Poiché `PointsLib.h` è tra le dipendenze della regola generica, modificarlo ricompila **ogni** `.o`, anche quelli che non lo usano. Va bene per un progetto piccolo, ma per quelli grandi esistono tecniche più raffinate che qui non trattiamo.

### 🔬 Make al lavoro

```
$ make
gcc -std=c99 -Wall -pedantic -c main.c
gcc -std=c99 -Wall -pedantic -c PointsLib.c
gcc -std=c99 -Wall -pedantic -o main main.o PointsLib.o

$ make
make: 'main' is up to date.

$ touch main.c
$ make
gcc -std=c99 -Wall -pedantic -c main.c
gcc -std=c99 -Wall -pedantic -o main main.o PointsLib.o
```

Al secondo giro make non fa **nulla**: niente è cambiato. Dopo `touch main.c` (che aggiorna l'orario del file) ricompila solo `main.o` e ricollega.

```mermaid
sequenceDiagram
	participant U as 👤 Voi
	participant M as 🤖 make
	participant F as 📁 File
	U->>M: make
	M->>F: main esiste? è più recente di main.o e PointsLib.o?
	F-->>M: main.c è più recente di main.o
	M->>F: gcc -c main.c
	M->>F: gcc -o main main.o PointsLib.o
	M-->>U: eseguibile aggiornato
```

### 🧹 `clean` e `.PHONY`

`clean` non produce nessun file: è un comando di servizio che elimina `.o` ed eseguibile. Con `rm -f` non c'è errore se non esistono. La riga `.PHONY: clean` dice a make che `clean` è un **nome di azione** e non un file. Senza di essa, se per caso esistesse un file chiamato `clean`, make penserebbe che sia già "fatto".

### ➕ Aggiungere un file al progetto

Supponiamo di voler creare un nuovo modulo `utils.c` con il suo `utils.h`. Con la compilazione a mano dovreste ricordarvi di aggiungerlo a ogni comando. Con make si tocca **in due punti**:

```makefile
OBJS = main.o PointsLib.o utils.o		// 1. aggiungo l'oggetto alla lista

%.o: %.c PointsLib.h utils.h				// 2. dichiaro la dipendenza dal nuovo header
	$(CC) $(CFLAGS) -c $<
```

La regola generica pensa al resto: `utils.o` viene fabbricato partendo da `utils.c`, e il comando di collegamento, che usa `$(OBJS)`, lo include da solo. Alla prima esecuzione di `make` vedrete comparire una riga in più, quella che compila `utils.c`.

Per rimuoverlo, il processo inverso. È questo il senso di **centralizzare le informazioni**: se una cosa è scritta una volta sola, si cambia una volta sola.

### ⚖️ Make contro compilazione a mano

| 🏷️ | ⌨️ A mano | 🤖 Con make |
|---|---|---|
| 🔢 Comandi da ricordare | Uno per file, più il collegamento | Uno solo: `make` |
| ⏱️ Ricompila tutto ogni volta | Sì, se non siete attenti | No, solo ciò che è cambiato |
| 🙈 Rischio di dimenticare un file | Alto | Basso |
| 📖 Documenta come si compila | No | Sì: il Makefile **è** la documentazione |
| 🔁 Riproducibile da altri | Dipende da voi | Sì, basta lanciare `make` |

### ⌨️ Il prompt: compilare, eseguire, ripulire

Ecco tutto quello che dovete digitare, per **entrambe** le versioni. I passaggi sono gli stessi perché i Makefile sono identici.

#### 🅰️ Con make

```
cd es-0					# entro nella cartella (per es-1: cd es-1)
make						# compila
./main					# esegue
make clean			# elimina .o ed eseguibile
```

#### 🅱️ A mano

```
cd es-0																										@# per es-1: cd es-1
gcc -std=c99 -Wall -pedantic -o main main.c PointsLib.c	# compila e collega
./main																										# esegue
rm -f main																								# ripulisce
```

#### 📋 Il riepilogo

| 🎬 Azione | 🤖 Con make | ⌨️ A mano |
|---|---|---|
| Compilare | `make` | `gcc -std=c99 -Wall -pedantic -o main main.c PointsLib.c` |
| Eseguire | `./main` | `./main` |
| Ripulire | `make clean` | `rm -f main` (più `rm -f *.o` se avete compilato in due fasi) |
| Ricompilare da zero | `make clean && make` | Ripetere il comando |
| Simulare senza eseguire | `make -n` | Non esiste |

#### 🧭 Cinque dettagli che salvano la giornata

1. **Il `./` davanti a `main`**. La cartella corrente non è nel percorso di ricerca dei comandi: senza `./` il terminale cerca `main` altrove e non lo trova.
2. **Eseguite il programma dalla cartella `es-0` (o `es-1`).** I nomi `pointsList.txt` e `pointsListOut.txt` sono relativi alla cartella **da cui lanciate**. Con `./es-1/main` dalla cartella superiore il file non si trova, e il programma passa alla tastiera!
3. **`make clean` non tocca i file di dati.** Non cancella `pointsListOut.txt` e non ripristina `pointsList.txt` (che in es-0 cresce a ogni corsa). Per riportarlo alle tre righe iniziali:
	```
	printf '0.12\t0.34\n0.56\t0.78\n1.00\t2.00\n' > pointsList.txt
	rm -f pointsListOut.txt
	```
	Il simbolo `>` è la versione da terminale della modalità `"w"`: cancella e riscrive.
4. **Da fuori cartella** potete compilare con `make -C es-0`, ma poi rientrate nella cartella per eseguire (punto 2).
5. **Il C23.** Per provarlo sostituite `-std=c99` con `-std=c2x` nella riga `CFLAGS` del Makefile (o `-std=c23` con un gcc recente).

> 📌 **Da ricordare:** make confronta le date dei file e ricompila solo ciò che serve. Le righe dei comandi iniziano con una tabulazione. `make` compila, `./main` esegue, `make clean` ripulisce.

#### 🧪 Provate voi

Dopo `make`, aprite `PointsLib.h`, aggiungete uno spazio vuoto, salvate e lanciate di nuovo `make`. Quali comandi vengono rieseguiti? Perché?

#### Riflessione 🎻

*Un buon Makefile è una lista della spesa scritta da qualcuno che conosce già la ricetta.*

<a id="cap09-IT"></a>
## 🔍 Capitolo 9: es-0 contro es-1, lettura guidata

### 🎬 Il replay

Ora che avete tutti gli attrezzi, riguardiamo i due programmi con occhi nuovi. Aprite i file in due finestre affiancate:

- [`es-0/main.c`](./es-0/main.c) e [`es-1/main.c`](./es-1/main.c)
- [`es-0/PointsLib.c`](./es-0/PointsLib.c) e [`es-1/PointsLib.c`](./es-1/PointsLib.c)
- [`es-0/PointsLib.h`](./es-0/PointsLib.h) e [`es-1/PointsLib.h`](./es-1/PointsLib.h)

Fanno la stessa cosa dal punto di vista di chi li usa: leggono dei punti da `pointsList.txt` e li stampano. Ma sotto il cofano sono due macchine diverse.

### 📊 Il quadro generale

| 🏷️ | 📁 es-0 | 📁 es-1 |
|---|---|---|
| 📦 Contenitore | `Point2D points[MAX_POINTS]` | `LinkedList* points` |
| 📍 Dove vive | Stack di `main` | Heap, un nodo per punto |
| 📏 Capacità | Fissa: 10 punti | Dinamica, con tetto a 10 |
| 🧠 Tipo dei dati | `Point2D` | `Node` (alias di `Point2D`) |
| 🔌 Come si passa a `readPoints` | Come puntatore all'array | Come `&points`, cioè `LinkedList**` |
| 🔢 Cosa restituisce `readPoints` | Il numero di punti letti | Il numero di punti letti |
| 🖨️ Firma di `printPoints` | `(array, size, fname)` | `(lista, fname)` |
| 🧹 Pulizia finale | Nessuna: lo stack si svuota da solo | `freeList(points)` |
| 💾 File scritto | Lo stesso che legge | Un secondo file, `pointsListOut.txt` |
| 🔬 Punto interessante | Puntatore a un elemento dell'array | Doppio puntatore e nodi concatenati |

### 🧱 Dichiarazioni a confronto

```c
// es-0: 10 posti già pronti, anche se i punti sono 3
Point2D points[MAX_POINTS];
const int POINTS_LEN = readPoints(points, MAX_POINTS, FILE_NAME);

// es-1: parto da una lista vuota, i nodi nascono durante la lettura
LinkedList* points = NULL;
readPoints(&points, MAX_POINTS, FILE_NAME);
```

Notate due dettagli. In es-0 il valore restituito è conservato, perché serve per sapere quanti elementi dell'array sono **validi**. In es-1 è ignorato, perché la lista sa già dove finisce: l'`NULL` del suo ultimo nodo basta.

### 🎯 Il cuore di es-0: il puntatore a un elemento

```c
Point2D* p = &points[POINTS_LEN > 3 ? POINTS_LEN - 2 : 0];
(*p).x = 0.01;
p->y = 0.01;
printPoints(p, 1, NULL);
```

Smontiamolo come si smonta un motore:

1. `POINTS_LEN > 3 ? POINTS_LEN - 2 : 0` è l'operatore ternario: se i punti sono più di 3 sceglie il **penultimo** (indice `POINTS_LEN - 2`), altrimenti il **primo** (indice 0).
2. `&points[...]` ne ricava l'indirizzo, e lo si conserva in `p`.
3. Con `(*p).x` e `p->y` si modifica il punto **direttamente nell'array**, perché `p` punta lì dentro.
4. `printPoints(p, 1, NULL)` passa `p` come se fosse "un array di un solo elemento": è lecito, perché un puntatore a un elemento è un puntatore all'inizio di una sequenza di lunghezza 1.

È l'esempio didattico più compatto di **puntatore a un elemento di una sequenza**. Con la lista lo stesso concetto esiste, ma sotto un'altra forma: un puntatore a un nodo.

### 🧬 Il cuore di es-1: il percorso dei nodi

```c
LinkedList* points = NULL;
readPoints(&points, MAX_POINTS, FILE_NAME);	// crea i nodi
printPoints(points, NULL);										// li stampa a video
printPoints(points, OUT_FILE_NAME);						// li accoda su file
freeList(points);															// li libera
```

Cinque righe, cinque capitoli: puntatori a puntatori ([cap. 5](#cap05-IT)), `malloc` ([cap. 3](#cap03-IT)), file ([cap. 6](#cap06-IT)), `free` ([cap. 3]((#cap03-IT))), e il tutto organizzato su più file ([cap. 7]((#cap07-IT))).

```mermaid
flowchart LR
	subgraph E0["📁 es-0"]
		direction TB
		A0["Array sullo stack"] --> B0["readPoints riempie l'array"]
		B0 --> C0["Modifica del punto p"]
		C0 --> D0["Stampa a video"]
		D0 --> E0b["Append sullo stesso file"]
	end
	subgraph E1["📁 es-1"]
		direction TB
		A1["Lista vuota"] --> B1["readPoints crea i nodi"]
		B1 --> C1["Stampa a video"]
		C1 --> D1["Append su file di output"]
		D1 --> F1["freeList"]
	end
```

### 🧠 La memoria a confronto

```mermaid
flowchart TB
	subgraph S0["📁 es-0: tutto nello stack"]
		Z0["points: 10 caselle da 16 byte = 160 byte, fissi"]
	end
	subgraph S1["📁 es-1: puntatore nello stack, nodi nell'heap"]
		Z1["points: 8 byte"] --> N1["nodo da 24 byte"]
		N1 --> N2["nodo da 24 byte"]
		N2 --> N3["nodo da 24 byte"]
	end
```

Con 3 punti [es-0](./es-0/) occupa comunque 160 byte, mentre [es-1](./es-1/) ne usa circa 72 per i dati (più l'overhead dell'allocatore, che per ogni blocco aggiunge qualche byte di contabilità). Con 10 punti i numeri si avvicinano: il vantaggio della lista non è il risparmio, è **non dover decidere in anticipo**.

### 🎞️ Una corsa di [es-1](./es-1/), fotogramma per fotogramma

Eseguiamo [`./main`](./es-1/main.c) in `es-1` con un file da tre punti. Questo è l'intero spettacolo, dal sipario in su:

```mermaid
sequenceDiagram
	participant M as main
	participant R as readPoints
	participant P as printPoints
	participant F as freeList
	M->>R: readPoints(&points, 10, file)
	R->>R: fopen "r", poi 3 volte fscanf e appendNode
	R-->>M: 3 (e points punta al nodo A)
	M->>P: printPoints(points, NULL)
	P->>P: scorre A, B, C e scrive su stdout
	M->>P: printPoints(points, OUT_FILE_NAME)
	P->>P: fopen "a", scorre A, B, C, fclose
	M->>F: freeList(points)
	F->>F: libera A, B, C
```

Sullo schermo compaiono tre righe, una per punto:

```
0.12	0.34
0.56	0.78
1.00	2.00
```

E a ogni lancio `pointsListOut.txt` si allunga di tre righe uguali. Ripetendo la corsa dieci volte, ne avete trenta.

### 🐛 La grande caccia agli errori

I due programmi contengono imperfezioni lasciate apposta, perché vi facciano da palestra. Eccole con il capitolo in cui ne abbiamo parlato e un'idea di correzione.

#### 🅰️ In es-0

| 🔢 | 🔍 Cosa non va | 📖 Dove | 🛠️ Correzione |
|---|---|---|---|
| 1 | `!feof(f)` nel `for` è ridondante | [Cap. 6](#cap06-IT) | Eliminarlo: basta `fscanf(...) == 2` |
| 2 | `if(fname != NULL \|\| outstream != stdout) fclose(...)` può chiudere `stdout` | [Cap. 6](#cap06-IT) | Usare solo `outstream != stdout` |
| 3 | Con file **vuoto**, `readPoints` restituisce 0 ma `main` stampa comunque `points[0]`, non inizializzato | [Cap. 2](#cap02-IT) | Controllare `POINTS_LEN > 0` prima di usare `p` |
| 4 | Il programma legge **e** appende sullo stesso file: raddoppia a ogni corsa | [Cap. 6](#cap06-IT) | Scrivere su un file diverso (come es-1) |
| 5 | `scanf` senza controllo del risultato: lettere digitate = ciclo infinito | [Cap. 6](#cap06-IT) | Controllare che restituisca 1 |
| 6 | `argc` e `argv` dichiarati e mai usati | Cap. 7 | Scrivere `int main(void)` |
| 7 | `(*p).x` e `p->y` mescolati | Cap. 2 | Scegliere sempre la freccia |
| 8 | `POINTS_LEN` in maiuscolo come se fosse una macro, ma è una variabile | [Cap. 7](#cap07-IT) | Chiamarla `pointsLen` |
| 9 | Blocco di commento con un array inizializzato abbandonato nel `main` | [Cap. 2](#cap07-IT) | Eliminare il codice morto |

#### 🅱️ In es-1

| 🔢 | 🔍 Cosa non va | 📖 Dove | 🛠️ Correzione |
|---|---|---|---|
| 1 | `appendNode` chiamata dentro la condizione del `while` | [Cap. 5](#cap05-IT) | Spostarla nel corpo del ciclo |
| 2 | Il tetto `MAX_POINTS` **tronca in silenzio**: il file può avere 50 righe, se ne leggono 10 | [Cap. 9](#cap09-IT) | Avvisare o togliere il limite |
| 3 | Stesso `scanf` non controllato di es-0 | [Cap. 6](#cap06-IT) | Controllare che restituisca 1 |
| 4 | `pointsListOut.txt` cresce a ogni esecuzione | [Cap. 6](#cap06-IT) | Aprire in `"w"` se si vuole l'ultimo stato soltanto |
| 5 | Il valore restituito da `readPoints` è ignorato in `main` | [Cap. 9](#cap09-IT) | Usarlo, ad esempio per stampare "letti N punti" |
| 6 | `printPoints` apre in append ma non avvisa se ripiega su `stdout` | [Cap. 6](#cap06-IT) | Segnalare l'errore su `stderr` |
| 7 | Il Makefile elenca a mano i file (`OBJS`) e dipende dall'header per tutti | [Cap. 8](#cap08-IT) | Tecniche di dipendenza automatica (fuori perimetro) |

> 🎮 Pensate a questa caccia come a un livello bonus: ogni imperfezione risolta è una stella raccolta.

### 🔀 Dal codice di es-0 a quello di es-1: l'itinerario di trasformazione

Se voleste trasformare es-0 in es-1 con le vostre mani, i passi sarebbero questi:

```mermaid
flowchart TD
	A["1. Aggiungere typedef Node e struct LinkedList nell'header"] --> B["2. Cambiare le firme: readPoints con LinkedList**, printPoints senza size"]
	B --> C["3. Scrivere appendNode con malloc e controllo NULL"]
	C --> D["4. Riscrivere il ciclo di lettura con una variabile tmp"]
	D --> E["5. Riscrivere il ciclo di stampa con cur = cur->next"]
	E --> F["6. Scrivere freeList"]
	F --> G["7. Adattare main: puntatore a NULL, &points, freeList"]
```

Ogni passo corrisponde a un capitolo di questa guida. Se riuscite a seguirli da soli, avete assimilato il percorso.

### 🔭 Quando usare l'una o l'altra

| 🎯 Situazione | 🏆 Scelta migliore |
|---|---|
| So già quanti elementi, e sono pochi | Array |
| Mi serve l'accesso per indice, spesso | Array (o array dinamico) |
| Gli elementi arrivano a ondate, quanti non so | Lista (o array dinamico con raddoppio) |
| Devo inserire o togliere in mezzo, spesso | Lista |
| Voglio la massima semplicità | Array |

> 📌 **Da ricordare:** es-0 e es-1 risolvono lo stesso problema con strumenti diversi. L'array è semplice e rigido, la lista flessibile e più impegnativa. Scegliere bene è parte del mestiere.

#### 🧪 Provate voi

Correggete in es-0 le imperfezioni 2 e 3 della tabella. Poi in es-1 aggiungete la stampa di "Letti N punti" usando il valore restituito da `readPoints`.

#### Riflessione 🐙

*Lo stesso problema può avere due soluzioni buone: capire entrambe vi rende liberi di scegliere.*

<a id="cap10-IT"></a>

## 🐛 Capitolo 10: Gli errori classici e come stanarli

### 🎢 Perché sbagliare qui è facile

Con array e variabili locali, il compilatore vi protegge molto. Con memoria dinamica e puntatori, **vi lascia fare quasi tutto**. È come guidare con il cambio manuale invece dell'automatico: più controllo, più modi di spegnere il motore.

La buona notizia è che gli errori sono pochi, sempre gli stessi, e riconoscibili. Conoscerli equivale a leggere la mappa prima di un livello difficile.

### 🦠 Il bestiario

| 🔢 | 🐲 Bestia | 🩺 Sintomo | 💻 Esempio | 🛠️ Rimedio |
|---|---|---|---|---|
| 1 | **Memory leak** | Memoria che cresce, nessun crash | `malloc` senza `free` | Un `free` per ogni `malloc` |
| 2 | **Use after free** | Dati strani o crash casuale | `free(p); p->x = 1;` | Non usare dopo `free`, mettere `p = NULL` |
| 3 | **Double free** | Crash con messaggio di corruzione | `free(p); free(p);` | Un solo `free`, `p = NULL` dopo |
| 4 | **Deriferire NULL** | Segmentation fault | Usare il risultato di un `malloc` fallito | Controllare sempre `== NULL` |
| 5 | **Fuori dai limiti** | Dati corrotti, crash lontano dalla causa | `v[10]` in un array da 10 | Controllare gli indici (`count < size`) |
| 6 | **Variabile non inizializzata** | Valori casuali | `Point2D points[10]` letto senza riempirlo | Inizializzare o contare gli elementi validi |
| 7 | **`sizeof` sbagliato** | Blocco troppo piccolo | `malloc(sizeof(p))` con `p` puntatore | `malloc(sizeof *p)` |
| 8 | **Head perso** | Lista irraggiungibile | `head = head->next` senza salvare | Usare un puntatore d'appoggio |
| 9 | **Fine lista non chiusa** | Crash scorrendo la lista | Dimenticare `newNode->next = NULL` | Inizializzare sempre `next` |
| 10 | **File non chiuso** | Dati non scritti, limite di file aperti | `fopen` senza `fclose` | Sempre `fclose` |

### 🧟 Due bestie in dettaglio

#### 🕳️ Il memory leak: la chiave persa

```c
LinkedList* head = NULL;
// ... costruisco la lista ...
head = NULL;	// ❌ ho perso l'unico puntatore: i nodi sono ancora nell'heap ma irraggiungibili
```

Come lasciare l'auto in sosta e buttare le chiavi: nessuno potrà mai più usarla né riportarla. In un programma breve nessuno se ne accorge, perché al termine il sistema recupera tutto. In un server che gira per mesi, la memoria si esaurisce.

#### 💥 L'uso dopo il free: la risposta al capitolo 3

Ricordate la domanda sullo scambio delle righe in `freeList`? Ecco la versione sbagliata:

```c
while(pList != NULL) {
	free(pList);	// ❌ la memoria è restituita
	pList = pList->next;	// ❌ ma la leggo ancora: comportamento indefinito
}
```

Dopo `free(pList)` il blocco appartiene di nuovo all'allocatore. Leggere `pList->next` è come tornare a un appartamento che avete restituito all'agenzia per prendere dalla libreria il biglietto con l'indirizzo del prossimo: *a volte funziona*, ed è proprio ciò che rende il bug subdolo. Per questo la versione corretta salva `next` **prima** di liberare.

### 🔄 Il ciclo di vita di un puntatore

```mermaid
stateDiagram-v2
	[*] --> NonInizializzato: dichiarazione senza valore
	NonInizializzato --> Nullo: p = NULL
	Nullo --> Valido: p = malloc(...)
	Valido --> Valido: uso del blocco
	Valido --> Dangling: free(p) senza azzerare
	Valido --> Nullo: free(p) poi p = NULL
	Dangling --> Pericolo: uso del puntatore
	Pericolo --> [*]
```

Un puntatore **dangling** (pendente) punta a memoria che non è più vostra. Il rimedio è semplice: inizializzare sempre a `NULL` e riportare a `NULL` dopo il `free`. Un puntatore nullo si può controllare, uno pendente no.

### 🧰 Gli attrezzi di emergenza

Quando qualcosa va storto e non capite perché, quattro livelli di aiuto, dal più semplice al più potente:

1. **Leggere gli avvisi di `-Wall` e `-pedantic`.** Già in es-0 e es-1 sono attivi: non ignorateli mai.
2. **Aggiungere `-g` e un sanitizer**, che controlla gli accessi alla memoria durante l'esecuzione:

```
gcc -std=c99 -Wall -pedantic -g -fsanitize=address -o main main.c PointsLib.c
./main
```

3. **Valgrind**, se installato, per cercare leak e accessi sbagliati:

```
valgrind --leak-check=full ./main
```

4. **`printf` strategici** per seguire i puntatori: `printf("%p\n", (void*)cur);` mostra a che punto della lista siete.

Se provate a togliere la riga `freeList(points);` da `es-1/main.c` e usate Valgrind, il rapporto dovrebbe segnalare circa **72 byte persi in 3 blocchi** con un file da 3 punti: 3 nodi da 24 byte, esattamente quelli che non avete restituito.

### 🔎 Leggere il rapporto di un sanitizer

Quando AddressSanitizer scopre un errore, stampa un rapporto lungo che spaventa. Con un po' di pratica è un ottimo amico, perché è fatto sempre allo stesso modo. Questo è un esempio **indicativo** (i dettagli e i numeri variano con la versione e con il sistema):

```
ERROR: AddressSanitizer: heap-use-after-free on address 0x602000000018
READ of size 8 at 0x602000000018
	#0 0x... in freeList PointsLib.c:NN
	#1 0x... in main main.c:NN
freed by thread T0 here:
	#0 0x... in free
	#1 0x... in freeList PointsLib.c:NN
previously allocated by thread T0 here:
	#0 0x... in malloc
	#1 0x... in appendNode PointsLib.c:NN
```

Si legge dall'alto in basso, come un referto:

| 🔖 Parte | 📖 Cosa vi dice |
|---|---|
| Prima riga | **Che tipo** di errore (qui: uso dopo `free`) |
| `READ` e i frame `#0`, `#1` | **Dove** è avvenuto lo sbaglio, e chi aveva chiamato chi |
| `freed by ... here` | Dove il blocco è stato restituito |
| `previously allocated by ... here` | Dove il blocco era stato preso |

Con questi tre indizi (dove è nato il blocco, dove è morto, dove lo avete usato) ricostruite la scena quasi sempre in pochi minuti. Il numero dopo i due punti è la **riga** del vostro codice: è lì che dovete guardare.

### 🚦 La checklist del cacciatore di bug

```mermaid
flowchart TD
	A["Il programma crolla o stampa cose strane"] --> B{"Ci sono avvisi del compilatore?"}
	B -->|Sì| C["Leggerli e correggerli: spesso è tutto qui"]
	B -->|No| D{"Segmentation fault?"}
	D -->|Sì| E["Controllare NULL e indici, poi usare -fsanitize=address"]
	D -->|No| F{"Dati sbagliati o casuali?"}
	F -->|Sì| G["Cercare variabili non inizializzate e uso dopo free"]
	F -->|No| H["Memoria che cresce? Cercare i leak con Valgrind"]
```

### 🧱 Cinque abitudini che vi salvano

1. **Inizializzate** ogni puntatore: o a un indirizzo valido o a `NULL`.
2. **Controllate sempre** il risultato di `malloc`, `realloc` e `fopen`.
3. **Associate ogni `malloc` al suo `free`** *mentre lo scrivete*, non dopo.
4. **Dopo `free`, azzerate** il puntatore.
5. **Compilate con gli avvisi accesi**, e trattateli come un compagno di squadra che grida "attenzione!".

> 📌 **Da ricordare:** quasi tutti i bug di memoria sono variazioni di cinque temi: non restituire, restituire due volte, usare dopo aver restituito, uscire dai limiti, usare NULL.

#### 🧪 Provate voi

Inserite di proposito un leak in es-1 (togliete `freeList`), poi un uso dopo il `free` (invertite le righe in `freeList`) e compilate con `-fsanitize=address`. Leggete i messaggi: riuscite a collegarli ai capitoli?

#### Riflessione 🪐

*I bug non spariscono con l'esperienza: cambiano soltanto il tempo che serve per riconoscerli.*

<a id="finali-IT"></a>

## 🏁 Considerazioni finali

### 🎬 Il riassunto del viaggio

Siete partiti da un array con dieci posti fissi e siete arrivati a una catena di nodi che cresce con i dati, si salva su file e si compila con un solo comando. Per riassumere il percorso, ecco dove trovare ciascun concetto, sia nella guida sia nel codice:

| 🧠 Concetto | 📖 Capitolo | 🔗 Dove lo vedete nel codice |
|---|---|---|
| Stack e heap | 1 | `points[MAX_POINTS]` in [`es-0/main.c`](./es-0/main.c), i nodi in [`es-1/PointsLib.c`](./es-1/PointsLib.c) |
| Strutture e `typedef` | 2 | [`es-0/PointsLib.h`](./es-0/PointsLib.h) |
| `malloc`, `sizeof`, `free` | 3 | `appendNode` e `freeList` in [`es-1/PointsLib.c`](./es-1/PointsLib.c) |
| `realloc` | 4 | Non presente: alternativa da confrontare |
| Liste concatenate | 5 | `struct LinkedList` in [`es-1/PointsLib.h`](./es-1/PointsLib.h) |
| File `r`, `w`, `a` | 6 | `readPoints` e `printPoints` in entrambe le cartelle |
| Header, sorgenti, linker | 7 | I tre file `.h`, `.c`, `main.c` |
| Make | 8 | [`es-0/Makefile`](./es-0/Makefile) e [`es-1/Makefile`](./es-1/Makefile) |

### 💡 Cinque idee da portare via

1. **Una struttura mette insieme ciò che appartiene insieme**, e si copia con un `=`.
2. **Lo stack è automatico e rigido, l'heap è manuale e flessibile.** Ciò che prendete lo restituite.
3. **Una lista è una catena di nodi:** ogni nodo conosce solo il successivo, e `NULL` chiude la catena.
4. **I file sono la memoria a lungo termine**, e le modalità `r`, `w`, `a` decidono se leggere, sovrascrivere o aggiungere.
5. **Un Makefile è la ricetta del progetto**, e make ricompila solo ciò che è cambiato.

### 📚 Glossario lampo

| 🔤 Termine | 📖 In una frase |
|---|---|
| Stack | Zona di memoria automatica e piccola, per le variabili locali |
| Heap | Zona di memoria grande, gestita a mano con `malloc` e `free` |
| Struct | Tipo che raggruppa più campi sotto un solo nome |
| Tag | Il nome dopo `struct`, indispensabile per l'auto-riferimento |
| Puntatore | Variabile che contiene un indirizzo |
| `NULL` | Puntatore che non punta a nulla: segnale di fine o di errore |
| Nodo | Elemento di una lista: dato più puntatore al successivo |
| Memory leak | Memoria presa e mai restituita |
| Dangling pointer | Puntatore a memoria già liberata |
| `FILE*` | Maniglia verso un file aperto |
| Header | File `.h` con le dichiarazioni, il "menù" |
| Linker | Strumento che unisce i file `.o` in un eseguibile |
| Target | In un Makefile, il file che si vuole ottenere |
| Include guard | Trio di righe che impedisce di includere un header due volte |

### 🧠 Autovalutazione: otto domande lampo

Senza guardare la guida, provate a rispondere. Le risposte stanno nei capitoli indicati.

1. Quale differenza c'è tra `p.x` e `p->x`, e quando si usa l'una o l'altra? (cap. 2)
2. Perché dopo un `realloc` il vecchio puntatore può non essere più valido? (cap. 4)
3. Perché in `appendNode` il controllo `newNode == NULL` viene **subito** dopo la `malloc`? (cap. 3 e 5)
4. A cosa serve `tail`, e cosa succederebbe senza? (cap. 5)
5. Perché `readPoints` riceve `LinkedList**` e non `LinkedList*`? (cap. 5)
6. Cosa cambia tra aprire un file con `"w"` e con `"a"`? (cap. 6)
7. Cosa fa make quando lo lanciate due volte di fila senza modificare nulla? (cap. 8)
8. Come si riconosce un errore del linker da uno di compilazione? (cap. 7)

### 🚀 E adesso?

Tutto ciò che abbiamo lasciato fuori dal perimetro è il materiale per la prossima stagione: file binari, lettura di righe intere, liste doppie e circolari, ricorsione sui nodi, puntatori a funzione per rendere la lista davvero generica, e debugger veri. Non servono per scrivere in autonomia ciò che abbiamo visto: servono per scrivere **cose più grandi**.

Il consiglio finale è pratico. Prendete es-1 e fate una modifica alla volta: una funzione che conta i nodi, una che cerca un punto, una che lo cancella, una che salva tutto con `"w"`. Compilate ogni volta con `make`, guardate gli avvisi, tenete d'occhio i `free`. Fatelo con un videogioco, una rubrica di amici, una lista della spesa: le liste sono dappertutto, basta saperle riconoscere.

Se dovete ricordare una sola frase, che sia questa: **chi chiede memoria è responsabile di restituirla.**

Buon codice, e alla prossima puntata. 🎬

<a id="mappa-IT"></a>
## 🗺️ Mappa dei concetti

```mermaid
mindmap
	root((Struct, Heap e Liste))
		🧱 Memoria
			Stack
				automatico
				dimensione fissa
			Heap
				malloc
				realloc
				free
		📦 Strutture
			typedef
			campi
			punto e freccia
			sizeof
		🔗 Liste
			nodo
			head e tail
			NULL come fine
			doppio puntatore
			freeList
		📂 File
			r legge
			w sovrascrive
			a aggiunge
			fscanf e fprintf
		🛠️ Progetto
			header e sorgenti
			include guard
			linker
			Makefile
		🐛 Errori
			leak
			dangling
			NULL
			fuori dai limiti
```

<a href="#TOP">&utrif; top &utrif;</a>

## 🔗 Links
[![linkedin](https://img.shields.io/badge/linkedin-0A66C2?style=for-the-badge&logo=linkedin&logoColor=white)](https://www.linkedin.com/in/biagio-rosario-greco-77145774/)
[![twitter](https://img.shields.io/badge/twitter-1DA1F2?style=for-the-badge&logo=twitter&logoColor=white)](https://twitter.com/birg_81)
[![gmail](https://img.shields.io/badge/gmail-D14836?style=for-the-badge&logo=gmail&logoColor=white)](mailto:birg81@gmail.com)