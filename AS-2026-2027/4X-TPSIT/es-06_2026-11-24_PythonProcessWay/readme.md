[![MIT License](https://img.shields.io/badge/License-MIT-green.svg)](https://choosealicense.com/licenses/mit/)
[![GPLv3 License](https://img.shields.io/badge/License-GPL%20v3-yellow.svg)](https://opensource.org/licenses/)
[![AGPL License](https://img.shields.io/badge/license-AGPL-blue.svg)](http://www.gnu.org/licenses/agpl-3.0)

<a name="TOP"></a>

<a href="#IT"><img style="height:25px" src="https://em-content.zobj.net/thumbs/60/whatsapp/352/flag-italy_1f1ee-1f1f9.png" /></a>
🤍
<a href="#EN"><img style="height:25px" src="https://em-content.zobj.net/thumbs/60/whatsapp/352/flag-united-kingdom_1f1ec-1f1e7.png" /></a>

---

![🇬🇧](https://em-content.zobj.net/thumbs/60/whatsapp/352/flag-united-kingdom_1f1ec-1f1e7.png) <a name="EN"></A>

<!-- English -->

<a id="top-EN"></a>

# 🍴 Forking Awesome: The Python Process Playbook

> 💬 *"Concurrency is not parallelism."*
>
> ✍️ Rob Pike, title of a famous 2012 talk

| 🏷️ Card | 📋 Details |
|---|---|
| 🖥️ Systems | Linux, macOS and Windows for `multiprocessing`; Unix-like only for `os.fork` |
| ⏱️ Reading time | about 45 minutes, plus the time to run the code |

## 📚 Table of contents

- [🎬 Intro: welcome to the process multiverse](#intro-EN)
- [🧠 Chapter 1: what a process really is](#cap01-EN)
- [🚦 Chapter 2: the life of a process, states](#cap02-EN)
- [🧬 Chapter 3: a quick fork() refresher in C](#cap03-EN)
- [🐍 Chapter 4: Python the C way with os.fork](#cap04-EN)
- [🅿️ Chapter 5: the pid < 0 branch, when does it really happen](#cap05-EN)
- [🌍 Chapter 6: the modern way with multiprocessing](#cap06-EN)
- [🛡️ Chapter 7: the bouncer if __name__ == '__main__'](#cap07-EN)
- [⏳ Chapter 8: join(), the cousin of wait() and waitpid()](#cap08-EN)
- [🧟 Chapter 9: zombies and orphans](#cap09-EN)
- [🔒 Chapter 10: every process gets its own memory](#cap10-EN)
- [🛠️ Chapter 11: gotchas, errors and diagnostic tools](#cap11-EN)
- [🏁 Chapter 12: main.py version 2.0](#cap12-EN)
- [🎯 Final thoughts](#finale-EN)
- [🗺️ Concept map](#mappa-EN)

<a id="intro-EN"></a>

## 🎬 Intro: welcome to the process multiverse

Stop for a second and look at your computer while you're gaming online. The game is running, Discord is piping your friends' voices in, Spotify is playing, your browser has fourteen tabs open and the antivirus is scanning in the background. All at once, maybe on an eight-core CPU. How does the operating system keep everything from melting down? 🤯

The answer has just one name: **processes**. Every running program lives in its own little private universe, with its own memory, its own ID number and its own turn on the CPU. The operating system is the conductor: it decides who plays and when.

You've already done the hardest part in C: you know `fork()` clones a process, you know it returns different values to parent and child, you've met `wait()`. So today we're **not starting from scratch**. We take what you know and carry it over to Python, where you'll find two roads:

- 🛣️ **The old-school road**: `os.fork()`, almost identical to C, but it only works on Unix-like systems.
- 🚀 **The modern road**: the `multiprocessing` module, which runs everywhere and takes some of the pain away.

By the end of this guide you'll be able to read, write and fix Python programs that create and manage processes on your own. And you'll find out why one tiny `if` can save you from a disaster. 😏

### 🗺️ Today's itinerary

```mermaid
flowchart LR
	A["🧠 What a process is"] --> B["🚦 States"]
	B --> C["🧬 fork in C"]
	C --> D["🐍 os.fork in Python"]
	D --> E["🅿️ When fork fails"]
	E --> F["🌍 multiprocessing"]
	F --> G["🛡️ The main bouncer"]
	G --> H["⏳ join"]
	H --> I["🧟 Zombies and orphans"]
	I --> J["🔒 Separate memory"]
	J --> K["🛠️ Gotchas"]
	K --> L["🏁 Version 2.0"]
```

### 📦 Today's files

The three code files that come with this guide live in the same folder as this document (the first one is in the C exercise folder). The guide only quotes the key parts: go read and run the rest yourselves.

| 📄 File | 🎯 What's inside | 🖥️ Where to run it |
|---|---|---|
| [es00_ProcessPlayground.c](../es-01_2026-09-21_C_ProcessesUnleashed/es00_ProcessPlayground.c) | The first example of process creation in C | Unix-like |
| [main-C_way.py](./main-C_way.py) | A near-literal translation of the C code into Python with `os.fork` | Unix-like only |
| [main.py](./main.py) | The modern approach with `multiprocessing` | Windows, macOS, Linux |

> 🐧 **Pro tip**: `main-C_way.py` is OS-dependent and only runs properly on a Unix-like system (Linux, macOS). If you're on Windows, try it on a Linux machine or straight in your browser with [webvm.io](https://www.webvm.io), which gives you an online Linux VM.

#### 🎮 How to use this guide

1. Read a chapter.
2. Run the related code, several times (you'll see why).
3. Break it on purpose and watch what happens.

Let's go! 🚀

<a id="cap01-EN"></a>

## 🧠 Chapter 1: what a process really is

### 🍳 Program vs process

Let's start with a distinction that looks trivial but holds up everything else.

A **program** is a file on disk: a sequence of machine instructions, sitting there, inert. A **process** is that program *running*: it has its own memory, a precise spot where execution has got to, open files, a state.

Think of a **recipe** and a **kitchen in full swing**. The recipe sits in a drawer and cooks nothing. The kitchen has burners on, ingredients on the counter and a cook who knows which step they're at. You can have ten kitchens following the same recipe, each at a different step.

Or think of a video game: the installed game is the program, but **every open match** is a process. Launch two windows of the same game and you get two processes of the same program, with two completely independent saves in memory. 🎮

| 📄 Program | ⚙️ Process |
|---|---|
| File on disk | Living entity in memory |
| Passive | Active |
| Just one | Can have many instances at once |
| The recipe | The kitchen at work |
| The installed game | The match in progress |

### 🧱 What a process is made of

A process isn't just "the code that runs". For each one, the operating system keeps a proper ID card called the **PCB** (*Process Control Block*), containing:

- 🆔 **PID**: the unique identifier, like a jersey number on a team.
- 👪 **PPID**: the PID of the parent (*Parent PID*), i.e. who created it.
- 🧠 **Address space**: the private memory, split into code, data, heap and stack.
- 📍 **CPU context**: the *program counter* and the registers, i.e. "which line I've reached".
- 📂 **Open files**: the descriptor table, standard output included.
- 🚦 **State**: ready, running, waiting... (more in the next chapter).

You've already seen all this in C: in Python **nothing changes**. A Python process is a perfectly ordinary operating-system process: under the hood there's the Python interpreter running your code. That's why `getpid()` gives you the same kind of number you'd see in C.

### 🌳 The process tree

No process comes out of nowhere: each one is created by another, so processes form a **family tree**. At the top sits the first boot process (on Linux it has PID 1).

```mermaid
flowchart TD
	A["🐧 Boot process - PID 1"] --> B["🖥️ Terminal - PID 2000"]
	B --> C["🐚 Shell - PID 2010"]
	C --> D["🐍 python main.py - PID 4242"]
	D --> E["👶 Child 1 - PID 4243"]
	D --> F["👶 Child 2 - PID 4244"]
	D --> G["👶 Child 3 - PID 4245"]
```

When you run `python main.py`, it's the shell that creates the Python process, and in our case that process will in turn create some children. This tree will come in very handy when we talk about orphans. 😉

### 🔑 Key takeaways

- Program = file, process = program alive.
- Every process has a PID, a parent and its own memory.
- Python processes are the same as C processes: only how you create them changes.

#### Reflection 🦖

*A program is a recipe in a drawer: until someone lights the burners, nothing happens.*

<a id="cap02-EN"></a>

## 🚦 Chapter 2: the life of a process, states

### 🎢 A process doesn't run all the time

If you have eight cores but a hundred processes, obviously not all of them are executing code at the same instant. So a process spends its life changing **state**, a bit like a player in a team match: sometimes on the pitch, sometimes on the bench, sometimes waiting for a dead ball.

The most common textbook model has **five states**. Here you get the English name (the one you'll use in diagrams and documentation) and, next to it, the Italian one used in class:

| 🚦 State | 🔤 Italian name | 🎮 Video game example | 📝 Meaning |
|---|---|---|---|
| 🆕 New | Nuovo | The game is loading | The process is being created |
| ✋ Ready | Pronto | You're in the matchmaking queue | It has everything it needs, it just waits for the CPU |
| 🏃 Running | In esecuzione | You're playing | The CPU is executing its instructions |
| 💤 Waiting | In attesa | The game waits for data from the server | It waits for an event, like a disk read or some input |
| 🏁 Terminated | Terminato | You closed the game | It's done, the system frees its resources |

### 🔄 The transitions

The diagram below shows how a process moves from one state to another. Note that the *Ready → Running* step is decided by the **scheduler**, the operating system component that hands out the CPU.

```mermaid
stateDiagram-v2
	direction LR
	state "🆕 New" as New
	state "✋ Ready" as Ready
	state "🏃 Running" as Running
	state "💤 Waiting" as Waiting
	state "🏁 Terminated" as Terminated
	[*] --> New
	New --> Ready: admitted
	Ready --> Running: dispatch
	Running --> Ready: interrupt
	Running --> Waiting: I/O or event wait
	Waiting --> Ready: I/O or event completion
	Running --> Terminated: exit
	Terminated --> [*]
```

Let's read the arrows with a driver's analogy 🚗:

- **admitted**: the car has been assembled and brought to the toll booth queue.
- **dispatch**: it's your turn, the barrier lifts.
- **interrupt**: your time is up (*time slice*), they send you back in line even though you weren't done.
- **I/O or event wait**: you stop because you need something that doesn't depend on you, like a payment that's lagging.
- **I/O or event completion**: the payment went through, you go back in line, you do **not** go straight to the booth.
- **exit**: you leave the motorway.

A detail that often slips by: from *Waiting* you don't go back to *Running*, you go to *Ready*. Even when the wait is over, you have to queue for the CPU again.

### 🔍 How to see these states for real

On Linux the `ps` command shows one letter per process. The five-state model is a simplification: Linux uses fewer states in some places and more in others.

| 🔠 Letter | 📝 Meaning on Linux | 🚦 State in the model |
|---|---|---|
| `R` | Running or Runnable | Running or Ready (it doesn't tell them apart) |
| `S` | Sleeping, interruptible wait | Waiting |
| `D` | Sleeping, uninterruptible wait (usually disk) | Waiting |
| `T` | Stopped by a signal | Waiting (effectively) |
| `Z` | Zombie | A special case: we'll see it in Chapter 9 |

> 🧟 Yes, you read that right: there's a "zombie" state. Hang tight, we'll get there.

### 🔑 Key takeaways

- Five states: New, Ready, Running, Waiting, Terminated.
- Only the scheduler decides who goes from Ready to Running.
- After a wait you go back to Ready, never straight to Running.

#### Reflection 🪐

*No process runs forever: even the fastest one has to sit in the CPU queue.*

<a id="cap03-EN"></a>

## 🧬 Chapter 3: a quick fork() refresher in C

### 👯 The clone trick

Before heading to Python, let's refresh, in two minutes, the piece of C we start from: [es00_ProcessPlayground.c](../es-01_2026-09-21_C_ProcessesUnleashed/es00_ProcessPlayground.c).

`fork()` does something mind-blowing: **you call it once and it returns twice**. The operating system creates a nearly perfect copy of the process (the child), and from that moment *both* keep executing from the instruction right after the call. It's like using a cloning spell in a video game: after the magic there are two identical characters, except one knows it's the original and the other knows it's the clone. 🪞

How do they tell each other apart? By the **returned value**:

| 🔢 Value of `fork()` | 👤 Who gets it | 📝 Meaning |
|---|---|---|
| less than 0 | The parent (and the child doesn't exist) | Error: no child created |
| equal to 0 | The **child** | "I'm the clone" |
| greater than 0 | The **parent** | The value is the PID of the freshly created child |

### 📜 The heart of the program

Here's the key part of the [code](../es-01_2026-09-21_C_ProcessesUnleashed/es00_ProcessPlayground.c), i.e. the three-branch structure (the prints are shortened):

```c
int pid = fork();
if (pid < 0) {
	// error: the child was not created
} else if (pid == 0) {
	// we're in the CHILD: pid is 0
	printf("[-] CHILD [pid: %d]", getpid());
} else {
	// we're in the PARENT: pid holds the child's PID
	printf("[+] PARENT [pid: %d]", getpid());
}
```

### 🎞️ What happens over time

```mermaid
sequenceDiagram
	participant P as 🧑 Parent
	participant K as 🐧 Kernel
	participant C as 👶 Child
	P->>K: fork()
	K-->>C: a copy of the parent is born
	K-->>P: returns the child's PID
	K-->>C: returns 0
	P->>P: branch pid greater than 0
	C->>C: branch pid equal to 0
```

### 🎲 The output is not deterministic

Run the program and you'll see something like this (the numbers change on every run, the tabs come from the `\t` in the `printf` calls):

```text
[+] PARENT [pid: 4242]	> child [pid: 4243]	@ Parent [pid: 4100]
[-] CHILD [pid: 4243]	> fork() value [pid: 0]	@ Parent [pid: 4242]
```

Two important remarks:

1. 🔀 **The order of the two lines isn't guaranteed**. After `fork()` parent and child are two independent processes and the scheduler decides which goes first. Run it ten times and compare.
2. 👪 In the child's line, the "Parent" (`getppid()`) matches the PID the parent printed as its own: the circle closes. In the parent's line, its own parent is the shell that launched it.

### 🔑 Key takeaways

- `fork()` returns twice: 0 to the child, the child's PID to the parent, a negative value on error.
- After the fork the two processes are independent and the order of their prints is unpredictable.
- This three-branch structure is the one you'll find (almost) unchanged in Python.

#### Reflection 🧲

*One single "fork" and the world doubles: the important question is always "who am I now?".*

<a id="cap04-EN"></a>

## 🐍 Chapter 4: Python the C way with os.fork

### 🎁 The near-literal translation

The file [main-C_way.py](./main-C_way.py) is the line-by-line translation of the C program. The name says it all: "the C way". Python's `os` module exposes the very same system calls you already know.

> 🐧 **Heads up**: this file is OS-dependent. `os.fork` only exists on Unix-like systems. Try it on Linux or macOS; if you're on Windows, use a Linux machine or the online VM [webvm.io](https://www.webvm.io). On Windows it would answer with an `ImportError` (`cannot import name 'fork'`), because the function simply isn't there.

Here's the key part:

```python
from os import fork, getpid, getppid

if __name__ == '__main__':
	pid = fork()
	if pid < 0:
		print(">>> ERROR <<< Failed to create the child process!!!...")
	elif pid == 0:
		print(f"[-] CHILD [pid: {getpid()}]	> fork() value [pid: {pid}]")
	else:
		print(f"[+] PARENT [pid: {getpid()}]	> child [pid: {pid}]")
```

If you've read [chapter 3](#cap03-EN), it's like looking in a mirror. The three-branch structure is identical, and so is the logic: `fork()` returns twice and the value tells each side who it is.

### ⚖️ Where C and Python really differ

Almost everything is the same, so we won't make a table of everything: only the points that matter.

| 🔍 Aspect | 🧬 C | 🐍 Python with `os` |
|---|---|---|
| Header or import | `#include <unistd.h>` | `from os import fork, getpid, getppid` |
| PID type | `pid_t` (often written `int`) | `int` |
| `fork()` error | Returns `-1` and sets `errno` | Raises `OSError`, it does **not** return a value |
| Printing | `printf("%d", getpid())` | `f"{getpid()}"` (f-string) |
| Portability | POSIX systems | Unix-like only |
| Entry point | The `main()` function | The `if __name__ == '__main__'` block [(Chapter 7)](#cap07-EN) |

The row that really behaves differently is the third one: we'll tell you the story in the next chapter, because it comes with a plot twist.

### 🚪 How a child created with os.fork exits

In C the child ends when it reaches `return 0` in `main()`. In Python, after the `if` block the child carries on to the bottom of the program and the interpreter shuts down normally, so there too the child ends by itself. It works, but here's a rule of thumb you'll use once your programs get complicated: a child created with `os.fork` that must exit right away can use `os._exit(0)`, which kills the process *without* running the interpreter's cleanup (otherwise that cleanup could run twice, once per process).

### 🧪 Try it yourself

1. Run `python main-C_way.py` at least ten times. Does the order of the lines change? Does the parent PID printed by the child match the one printed by the parent?
2. Look closely at the "Parent" value in the child's line: every now and then it may not be what you expect. Jot down when it happens, we'll talk about it in Chapter 9.

### 🔑 Key takeaways

- `os.fork` is the sibling of C's `fork()`: same logic, same three branches.
- It only works on Unix-like systems (Linux, macOS), not on Windows.
- On failure Python raises an exception, it doesn't return a negative number.

#### Reflection 🦑

*Translating between languages is easy when the logic is the same: you only have to watch out for the words with no exact equivalent.*

<a id="cap05-EN"></a>

## 🅿️ Chapter 5: the pid < 0 branch, when does it really happen

### 🕰️ The doomsday legend

That first branch, `if (pid < 0)`, is the one nobody ever sees run. As a joke, people say it only fires on Judgment Day. In reality it exists and it's reachable, but you need special conditions. Let's pick a more concrete image: the **full parking lot**. 🚗

`fork()` asks the operating system for a "parking spot" for a new process. If the lot is full, or the attendant tells you you've already parked too many cars, there's no spot and the request fails. At that point no child is born and `fork()` returns a negative value.

### 🔧 The real causes

| ⚠️ `errno` code | 🧾 Typical message | 🅿️ Parking lot translation |
|---|---|---|
| `EAGAIN` | Resource temporarily unavailable | You've hit the per-user process limit, or the system ran out of available PIDs |
| `ENOMEM` | Cannot allocate memory | There isn't enough memory to host the child |

The classic case is the **fork bomb**: a program that creates children forever, each one creating more, until the process table fills up and *nobody*, not even the shell, can create a process anymore. One silly mistake in a loop with `fork()` can turn your computer into a parking lot with the barriers down. Don't try this on the school computer. 😅

That's why serious programs always check the result of `fork()`: running on with a program that *thinks* it has a child when it doesn't produces bugs that are nightmares to understand.

In C, a well-done check also prints the reason for the error:

```c
if (pid < 0) {
	perror("fork failed");	// adds the reason by itself, e.g. "Resource temporarily unavailable"
	return 1;
}
```

### 🐍 And in Python?

Here comes the plot twist promised in the previous chapter. In Python `os.fork()` **never returns a negative value**: if the system can't create the child, it raises an `OSError` exception. So the `if pid < 0:` branch of [main-C_way.py](./main-C_way.py) is dead code, a faithful translation that will never run. 💀

The proper way in Python is to use `try` and `except`:

```python
try:
	pid = fork()
except OSError as error:	# in Python the error is an exception, not a negative number
	print(f">>> ERROR <<< Failed to create the child process: {error}")
	raise SystemExit(1)
```

```mermaid
flowchart TD
	A["📞 I call fork"] --> B{"🅿️ Is there room for a new process?"}
	B -->|"Yes"| C["👶 The child is born"]
	B -->|"No, in C"| D["➖ A negative value is returned"]
	B -->|"No, in Python"| E["💥 OSError is raised"]
	D --> F["🛑 The program checks pid less than 0"]
	E --> G["🛡️ The program uses try and except"]
```

| 🧬 C | 🐍 Python |
|---|---|
| You check the **return value** | You handle the **exception** |
| `if (pid < 0)` | `try: ... except OSError:` |
| Forget the check: the program carries on as if nothing happened | Forget the `try`: the program stops with a clear error |

Note the bright side: in Python, if you forget the check, the program stops right away and tells you what happened. In C, if you forget the check, it barrels on blindly.

### 🔑 Key takeaways

- The `pid < 0` branch only fires when the system can't create the process: process limit reached or memory exhausted.
- You'll rarely see it in action, but a serious program handles it anyway.
- In Python that branch doesn't exist: you use `try` and `except OSError`.

#### Reflection 🛸

*A check that never fires looks pointless, until the day you actually need it staring back at you.*

<a id="cap06-EN"></a>

## 🌍 Chapter 6: the modern way with multiprocessing

### 🧰 A different philosophy

With `os.fork` you *clone* the process and then decide, with an `if`, what each one does. The `multiprocessing` module thinks the other way round: you say **which function** the new process must run, and it takes care of creating it. It's the difference between cloning your character and then telling it what to do, or hiring an NPC with a specific job. 🎮

The main perk? **It works everywhere**: Windows, macOS, Linux. That's why it's the recommended approach, and it's the one used in [main.py](./main.py).

### 📜 Anatomy of main.py

The program launches three processes that count from 0 to 19 with a one-second pause, each named after a fruit. Here are the main pieces:

```python
from multiprocessing import Process
from time import sleep

def task(name: str = 'fruit'):
	for i in range(20):
		print(f"{name}: {i}")
		sleep(1)
	print(f"{name} has finished!")

if __name__ == '__main__':
	p1 = Process(target=task, args=('ananas',))	# I create the object, the process has NOT started yet
	p1.start()	# now it has: the system creates the real process
```

(The file has three processes, `p1`, `p2` and `p3`, with "banana" and "cherry" instead of "ananas": here we show just one so we don't repeat ourselves.)

Let's break down the four key elements:

- 🎯 `target`: the function the child will run. It's **the only thing** the child does: when `task` ends, the child ends.
- 📦 `args`: the **tuple** with the arguments. That trailing comma in `('ananas',)` isn't a typo: without it, `('ananas')` is just a string in parentheses, not a tuple, and Python would unpack it letter by letter (more in [Chapter 11](#cap11-EN)).
- 🚀 `start()`: starts the process. Before this call only the Python object exists, not a real process.
- 🆔 `pid`: the attribute holding the child's PID. It's `None` until you call `start()`.

### ⚖️ Two philosophies side by side

Here the difference is real and worth a table:

| 🔍 Question | 🧬 `fork` (C and `os.fork`) | 🌍 `multiprocessing.Process` |
|---|---|---|
| Where does the child resume? | From the line after `fork()` | At the beginning of the `target` function |
| How does it know who it is? | It looks at the return value | It doesn't need to: it does what `target` says |
| When does the child end? | When it reaches the end of the program | When `target` finishes |
| Where does it run? | Unix-like only | Everywhere |
| How do you get the child's PID? | It's the value returned by `fork()` | You read `p.pid` after `start()` |

### 🎞️ What happens when you run main.py

```mermaid
sequenceDiagram
	participant M as 🧑 Main process
	participant A as 🍍 ananas
	participant B as 🍌 banana
	participant C as 🍒 cherry
	M->>A: start
	M->>B: start
	M->>C: start
	M->>M: prints the three PIDs
	A->>A: prints ananas 0, then sleeps for 1 second
	B->>B: prints banana 0, then sleeps for 1 second
	C->>C: prints cherry 0, then sleeps for 1 second
```

The output will be a tangle of lines from three different fruits, with the order changing from run to run:

```text
P1: 4243	P2: 4244	P3: 4245
ananas: 0
banana: 0
cherry: 0
ananas: 1
cherry: 1
banana: 1
```

The beauty of it is that **it's not a bug**: these are three processes really running in parallel (or close enough), and nobody guarantees who gets to print first. A bit like three friends ordering at the counter: the barista serves in whatever order they please. 🍕

> 🆗 Remember: the line with the PIDs, in the file, needs the `f` in front of the string. Without it, Python would print the curly braces as they are, with no substitution.

### 🔑 Key takeaways

- With `multiprocessing` you say *what* the child must do (`target`), not "where" to resume.
- `Process(...)` only creates the object; it's `start()` that really launches the process.
- Arguments go in a **tuple**, even when there's only one.
- The order of prints across different processes is not guaranteed.

#### Reflection 🪁

*Handing a precise job to a new process is tidier than cloning yourself and then deciding who does what.*

<a id="cap07-EN"></a>

## 🛡️ Chapter 7: the bouncer if __name__ == '__main__'

### ❓ What it is and what it's for

You've seen it in every file today: `if __name__ == '__main__':`. In C this line doesn't exist, because in C the program *always* starts from the `main()` function and nowhere else. Python has no mandatory `main()`: the interpreter **runs the file top to bottom**, line by line, and every statement that isn't inside a function is executed right away.

So we need a way to tell two situations apart:

1. The file is **run directly**: `python main.py`.
2. The file is **imported** by another file: `import main`.

To know which one it is, Python uses a special variable, `__name__`, which the interpreter sets by itself:

| 📂 Situation | 🏷️ Value of `__name__` | ✅ Does the `if` block run? |
|---|---|---|
| I run `python main.py` | `'__main__'` | Yes |
| Another file does `import main` | `'main'` (the module name) | No |

In practice `if __name__ == '__main__':` means: **"run this block only if I'm the main program"**. It's Python's counterpart of C's `main()`. 🎯

| 🧬 C | 🐍 Python |
|---|---|
| You always start from `main()` | You start from the first line of the file |
| Functions never run on their own | Lines outside functions run as soon as the file is read |
| No ambiguity | You need the bouncer to separate "defining" from "doing" |

### 💥 Why it's mandatory with processes

With `multiprocessing` the bouncer isn't a nice habit: it's a **necessity**. The reason is subtle, but an example makes it clear.

On Windows, on macOS and (in recent Python versions) on Linux too by default, the child process **is not a clone** of the parent. It starts from scratch: it's a brand-new interpreter, which to find the `target` function has to **re-read your file** as if it were an imported module.

Now picture a file without the bouncer:

```python
# WRONG: the bouncer is missing
from multiprocessing import Process

def task():
	print("Hello from the child")

p = Process(target=task)	# these lines sit outside any if
p.start()
```

The child re-reads the file to find `task`, bumps into the `Process(...)` and `p.start()` lines and tries to create a child of its own, which re-reads the file and tries to create another child... Forever. It's like photocopying a sheet that says "photocopy this sheet": the room fills up. 📠

To prevent the disaster Python notices and stops with an error (`RuntimeError`, with a message about starting a process before the bootstrapping phase is finished). The flow, with and without the bouncer, looks like this:

```mermaid
flowchart TD
	A["▶️ The child re-reads main.py"] --> B["📜 Finds def task"]
	B --> C{"🛡️ Is there an if __name__ bouncer?"}
	C -->|"Yes"| D["✅ Skips the block that creates processes"]
	D --> E["🎯 Runs only task and ends"]
	C -->|"No"| F["❌ Runs into Process and start"]
	F --> G["♻️ Tries to create yet another child"]
	G --> A
```

The fix is always the same: everything that **creates** processes goes inside the bouncer block. Outside you leave only the `import`s and the function definitions, which are safe to re-read a thousand times.

```python
def task():	# outside the bouncer: just a definition, no side effects
	print("Hello from the child")

if __name__ == '__main__':	# inside the bouncer: only the main process runs from here down
	p = Process(target=task)
	p.start()
```

### 🧪 And what about os.fork?

The file [main-C_way.py](./main-C_way.py) uses the bouncer even though with `os.fork` it wouldn't be strictly needed: the child is an exact clone and doesn't re-read any file. You use it anyway out of **professional habit**: a well-made Python file always separates definitions from execution, so it can be imported by other files with no side effects.

> 🎮 Picture a game where, every time you entered a lobby, the whole game restarted from the main menu: chaos. The bouncer guarantees that the "game launch" happens once, in the right place.

### 🔑 Key takeaways

- `__name__` is `'__main__'` only in the file that's run directly.
- The bouncer separates "defining" from "executing", like `main()` in C.
- With `multiprocessing` it's **mandatory**: without it, the child re-reads the file and tries to create more children.
- Golden rule: process creation and startup always go inside the bouncer.

#### Reflection 🧁

*Whoever knows the right moment to act avoids repeating the same action forever.*

<a id="cap08-EN"></a>

## ⏳ Chapter 8: join(), the cousin of wait() and waitpid()

### 🕰️ Waiting for the kids

A responsible parent waits for the children to finish. In C you do it with `wait()` or `waitpid()`. In Python with `multiprocessing` the gesture is called **`join()`**: "join me", meaning "I stop here until you're done". 🤝

In [main.py](./main.py) the three `join()` calls are commented out at the bottom of the file:

```python
# p1.join()
# p2.join()
# p3.join()
```

Let's run a thought experiment with three scenarios and see what changes.

### 🔬 Scenario A: joins commented out (as in the file)

The main process starts the three children, prints the PIDs and... reaches the end of the file. You'd think the program ends right there, leaving the children to run on their own. In reality **Python waits for them anyway**: when the interpreter is about to shut down, `multiprocessing` automatically does a `join()` on all the children that are still alive (the regular ones, not the "daemons"). Visible result: the program ends after about 20 seconds and the terminal prompt only comes back after that.

So in the file as it stands you won't see any difference between A and B. 🤔 The difference shows up as soon as you **add code after** starting the processes:

```python
p1.start()
p2.start()
p3.start()
print("All done!")	# without join: printed IMMEDIATELY, while the children are still hard at work
```

Without `join()`, "All done!" shows up right after the PIDs: a blatant lie. 🤥

### ✅ Scenario B: joins uncommented

With the `join()` calls active, the main process stops at `p1.join()` until `ananas` is done, then moves on to `p2.join()` and then `p3.join()`. Only after that does the following code run.

```python
p1.join()
p2.join()
p3.join()
print("All done!")	# now it's true: printed only after all three have finished
```

```mermaid
sequenceDiagram
	participant M as 🧑 Main
	participant A as 🍍 ananas
	participant B as 🍌 banana
	participant C as 🍒 cherry
	M->>A: start
	M->>B: start
	M->>C: start
	M->>A: join, I stay put here
	A-->>M: ananas finished after about 20 seconds
	M->>B: join, already finished, returns at once
	M->>C: join, already finished, returns at once
	M->>M: prints All done
```

> ⏱️ **Trick question**: do three `join()` calls in a row make you wait 20 + 20 + 20 = 60 seconds? **No**: about 20. The three children started together and run in parallel: `join()` doesn't slow them down, it just makes you wait. By the time the main process reaches `p2.join()`, banana is already done and the `join()` returns instantly.

### ⚠️ Scenario C: the serial-start trap

There's a way to use `join()` that looks identical but throws away the whole benefit:

```python
p1.start()
p1.join()	# WRONG: I wait for ananas before starting banana
p2.start()
p2.join()
```

This way the processes run **one at a time**: 60 seconds instead of 20, as if you were queuing at a single toll booth. 🚗 The rule: **start them all first, then wait for them all**.

### ⚖️ From C to Python: the equivalence map

A comparison is useful here, because the names change but the roles are the same:

| 🧬 In C | 🌍 With `multiprocessing` | 🐍 With `os` (C style) |
|---|---|---|
| `wait(&status)`: waits for *any child* | no direct equivalent | `os.wait()` |
| `waitpid(pid, &status, 0)`: waits for *that* child | `p.join()` | `os.waitpid(pid, 0)` |
| `WEXITSTATUS(status)`: exit code | `p.exitcode` | `os.waitstatus_to_exitcode(status)` |
| `waitpid(pid, &status, WNOHANG)`: check without blocking | `p.is_alive()` or `p.join(timeout=0)` | `os.waitpid(pid, os.WNOHANG)` |

`p.join()` is therefore the closest cousin of `waitpid()`, because it says *which* child to wait for. As a bonus, `join()` accepts a maximum time: `p.join(timeout=5)` waits at most 5 seconds, like a friend saying "I'll give you five minutes, then I'm out". 😄

One **real** difference not to forget: in C, if the parent reaches the end of `main()` without `wait()`, the program ends and the children are left alone (they become orphans, Chapter 9). With `multiprocessing`, instead, Python waits for them on your behalf at shutdown. It's a handy safety net, but it's no excuse for not writing the `join()` calls: the code after the start still needs them.

### 🧪 Try it yourself

1. Run `main.py` as it is, then uncomment the three `join()` calls and add a `print("All done!")` after them. What changes?
2. Measure how long the program takes with the command `time python main.py` (on Unix-like systems) and check that it's about 20 seconds and not 60.

### 🔑 Key takeaways

- `join()` makes the parent wait until the child is done: it's the close relative of `waitpid()`.
- Without `join()` the following code runs right away, even if the children are still working.
- You start **all** the processes first, then do the `join()` calls: never alternate start and `join`.
- Three consecutive `join()` calls don't add up the times: the children run together.

#### Reflection 🦜

*Waiting doesn't slow down whoever is working: it only slows down whoever wants to declare victory too soon.*

<a id="cap09-EN"></a>

## 🧟 Chapter 9: zombies and orphans

### 👻 Two special cases in the life cycle

In Chapter 2 we saw the regular life cycle. But there are two situations where parent and child don't "say goodbye" the right way, and they have horror-movie names. 🎃

### 🧟 The zombie process

When a child terminates, the operating system frees its memory right away. But it **doesn't fully delete its entry** in the process table: it keeps it there, with its exit code, until the parent comes to collect it by calling `wait()` (or `join()`). It's like an empty movie theater still marked as "booked", because nobody dropped by to sign off on returning the keys.

A terminated child whose entry is still waiting to be collected is called a **zombie**: it's dead, but still on the list. In `ps` you spot it by the letter `Z` or the `<defunct>` label. A single zombie is harmless (it takes up almost nothing), but a parent that piles up thousands of them ends up exhausting the available PIDs, and we're back to the full parking lot of Chapter 5. 🅿️

To try it out (on Unix-like systems, with `os.fork`) all it takes is a parent that doesn't wait:

```python
import os
import time

pid = os.fork()
if pid == 0:
	os._exit(0)	# the child ends right away
time.sleep(30)	# the parent sleeps and does NOT call wait: the child stays a zombie
```

Open a second terminal and, within those 30 seconds, run `ps -o pid,ppid,stat,cmd`. You'll find a line like this:

```text
PID	PPID	STAT	CMD
4243	4242	Z+	[python] <defunct>
```

The `Z` confirms the child is a zombie. When the parent terminates (or calls `wait()`), the zombie vanishes.

### 🧹 How to avoid it

- 🧬 In C: the parent calls `wait()` or `waitpid()` for every child.
- 🌍 With `multiprocessing`: the parent calls `join()`. Python often cleans up already-finished children on its own when you start a new process, but don't count on it: write the `join()`.

### 🥀 The orphan process

The opposite case: it's the **parent** that terminates first, while the child is still alive. The child is left without a parent, i.e. it's **orphaned**. The operating system doesn't leave it alone: it has it "adopted" by the init process (usually PID 1) or by another process with that role, and its `getppid()` changes accordingly. 🤲

Remember [main-C_way.py](./main-C_way.py) from Chapter 4? The parent prints right away and ends, with no `wait()`. If the child gets to print after the parent is gone, the CHILD line will show a "Parent" different from the one the parent printed: typically `1`. That's the sign the child has been adopted.

```mermaid
flowchart TD
	A["🧑 Parent PID 4242"] -->|"fork"| B["👶 Child PID 4243"]
	A -->|"terminates first"| C["💀 Parent is gone"]
	B -->|"the parent isn't there anymore"| D["🥀 The child is an orphan"]
	D --> E["🐧 Adopted by the process with PID 1"]
	E --> F["🏁 Eventually the child ends and gets cleaned up"]
```

### 🆚 Zombie and orphan compared

| 🔍 | 🧟 Zombie | 🥀 Orphan |
|---|---|---|
| Who has terminated? | The **child** | The **parent** |
| The problem | Nobody collected its result | The child has no parent anymore |
| Who fixes it? | The parent with `wait()` or `join()` | The system, through adoption |
| Severity | Harmless, but dangerous if they pile up | Normal, the system handles it |

> 🎮 Zombie: the knocked-out teammate who stays on the sideline because the referee hasn't logged the elimination yet. Orphan: the team that stays on the pitch when the captain leaves, and gets taken over by the coach.

### 🔑 Key takeaways

- **Zombie** = a terminated child whose parent hasn't called `wait()` or `join()` yet.
- **Orphan** = a child still alive whose parent has already terminated.
- The cure for zombies is waiting for the children; for orphans the system takes care of it.
- `join()` is the good habit that prevents both problems.

#### Reflection 🧭

*Closing a story properly means someone, in the end, takes the trouble to sign off.*

<a id="cap10-EN"></a>

## 🔒 Chapter 10: every process gets its own memory

### 🏠 Everyone at their own place

This is the concept that trips people up the most, and it's identical in C and Python: **parent and child don't share variables**. At creation time the child gets a *copy* of the parent's memory; from then on each one modifies its own, and the other never notices.

Think of two players starting from the same save file: each plays their own game on their own computer. If one finds a treasure, in the other game the treasure is still sitting there. 💰

Let's check it with a minimal piece of code:

```python
from multiprocessing import Process

counter = 0	# variable of the main process

def increment():
	global counter
	counter += 1
	print(f"CHILD counter: {counter}")

if __name__ == '__main__':
	p = Process(target=increment)
	p.start()
	p.join()	# I wait for the child to finish, so the result is clear
	print(f"PARENT counter: {counter}")
```

The output is always the same:

```text
CHILD counter: 1
PARENT counter: 0
```

The child incremented **its own copy** of `counter`. The parent's one stayed at zero, even though the child has been done for a while.

```mermaid
flowchart LR
	subgraph P["🧑 Parent memory"]
		A["counter = 0"]
	end
	subgraph F["👶 Child memory"]
		B["counter = 1"]
	end
	A -->|"copied at creation time"| B
```

### 📦 And what about Process arguments?

The `args` follow the same rule: they reach the child as **copies**. If you pass a list and the child modifies it, the parent sees no change at all. This holds both in C after `fork()` and in Python.

### 🤔 So how do they talk?

If processes don't share memory, how do they exchange data? There are dedicated tools: **queues** and **pipes**, i.e. channels that one process fills and the other empties, like a tube connecting two rooms. They're the topic of the next lesson, so for now keep this spoiler: *it can be done, but you have to ask for it explicitly*. 🔮

### 🧪 Try it yourself

Change the code above so that `counter` is a **list** (`counter = []`) and the child does `counter.append(1)`. Will the parent see the list empty or full? Before running it, write down your prediction.

### 🔑 Key takeaways

- Every process has its own memory: the child's changes don't reach the parent, and vice versa.
- It holds for global variables, for local ones and for passed arguments.
- To exchange data you need dedicated mechanisms (queues and pipes: next lesson).

#### Reflection 🐙

*Sharing a starting point doesn't mean sharing the future: everyone writes their own story.*

<a id="cap11-EN"></a>

## 🛠️ Chapter 11: gotchas, errors and diagnostic tools

### 🪤 The most common errors

Whoever writes code with processes almost always trips over the same handful of spots. Learning to recognize them will save you hours.

| ❌ Symptom | 🔎 Likely cause | 🩹 Fix |
|---|---|---|
| `ImportError` on `fork` or `AttributeError: module 'os' has no attribute 'fork'` | You're using `os.fork` on Windows | Try Linux or macOS (or [webvm.io](https://www.webvm.io)), or use `multiprocessing` |
| `RuntimeError` mentioning the "bootstrapping phase" | The `if __name__ == '__main__'` bouncer is missing | Put creation and `start()` inside the bouncer (Chapter 7) |
| `TypeError: task() takes ... but 6 were given` | You wrote `args=('ananas')` without the comma | Write `args=('ananas',)` |
| "All done!" shows up too early | The `join()` calls are missing | Add them after starting all the processes (Chapter 8) |
| The program seems to take three times as long as expected | You alternated `start()` and `join()` | All the `start()` calls first, then all the `join()` calls |
| `p.pid` is `None` | You read it before `start()` | Read it after `start()` |
| Prints get mixed up in a different order on every run | No error: processes are concurrent | It's normal, you don't fix it, you learn to live with it |

The third symptom deserves an explanation. `('ananas')` is just the string `'ananas'` in parentheses, whereas `('ananas',)` is a one-element tuple. If you pass the string, Python treats it as a sequence of six characters, so it tries to call `task` with six arguments.

### 🔍 How to watch processes from the outside

While your program is running (use `sleep` to give yourself time to look!), you can observe it from another terminal. Here too, only a few differences between systems really matter:

| 🖥️ System | 🛠️ Tool | 📝 What it shows you |
|---|---|---|
| Linux, macOS | `ps -ef` | All the processes with PID and PPID |
| Linux, macOS | `pstree -p` | The family tree (if installed) |
| Linux, macOS | `top` or `htop` | Live processes and their state |
| Windows | Task Manager | The processes and their resource usage |
| Windows | `tasklist` | The list from the terminal |

A handy habit: filter by name, e.g. `ps -ef | grep python`, and compare the PID column with the PPID one. You'll instantly see who's the parent of whom, rediscovering the tree from Chapter 1.

### 🕵️ The detective method

When a program with processes acts weird, follow this path:

```mermaid
flowchart TD
	A["🐛 Weird behavior"] --> B{"🖥️ Are you using os.fork on Windows?"}
	B -->|"Yes"| C["🔁 Switch system or move to multiprocessing"]
	B -->|"No"| D{"🛡️ Is the main bouncer there?"}
	D -->|"No"| E["➕ Add it"]
	D -->|"Yes"| F{"⏳ Do the joins come after all the starts?"}
	F -->|"No"| G["🔧 Reorder start and join"]
	F -->|"Yes"| H["👀 Print the PIDs and look with ps"]
```

### 🔑 Key takeaways

- Most bugs with processes come from: wrong system, missing bouncer, forgotten comma, absent or misplaced `join` calls.
- `ps`, `top` and Task Manager are your eyes from the outside.
- The unpredictable order of prints is not a bug.

#### Reflection 🎻

*A good programmer isn't someone who never slips up, but someone who spots the mistake at first glance.*

<a id="cap12-EN"></a>

## 🏁 Chapter 12: main.py version 2.0

### 🏗️ Let's put it all together

Now that you have all the pieces, let's build a more mature version of [main.py](./main.py) that applies what you've learned. It doesn't replace your file: it's an evolution to try out in a separate file.

```python
from multiprocessing import Process
from time import sleep, perf_counter

def task(name: str = 'fruit', rounds: int = 5):
	for i in range(rounds):
		print(f"{name}: {i}")
		sleep(1)
	print(f"{name} has finished!")

if __name__ == '__main__':	# the bouncer, always
	start = perf_counter()
	names = ['ananas', 'banana', 'cherry']
	processes = [Process(target=task, args=(name, 5)) for name in names]

	for p in processes:	# first I start them all...
		p.start()
	for p in processes:	# ...then I wait for them all
		p.join()

	elapsed = perf_counter() - start
	print(f"All done in {elapsed:.1f}s")	# about 5 seconds, not 15
	print([p.exitcode for p in processes])	# [0, 0, 0] if everything went fine
```

### 🔍 What's new compared to the original

- 🔁 **A list of processes** instead of `p1`, `p2`, `p3`: adding a fourth fruit means adding one word to the list, not copying three lines.
- 🚀 **Two separate loops**, one for the `start()` calls and one for the `join()` calls: the Chapter 8 rule in two lines.
- ⏱️ **A stopwatch** (`perf_counter`) that proves the key point: three 5-second processes take about 5 seconds in total, not 15.
- ✅ **Exit codes**: `exitcode` is `0` if the child ended without errors.
- 🎚️ A `rounds` parameter to shorten the experiment, because waiting 20 seconds on every try gets old fast.

A possible output (the order of the fruits changes on every run):

```text
ananas: 0
banana: 0
cherry: 0
ananas: 1
cherry: 1
banana: 1
...
ananas has finished!
banana has finished!
cherry has finished!
All done in 5.1s
[0, 0, 0]
```

### 🧪 Final challenge

Add a line to `task` that raises an error on purpose for just one of the fruits, e.g. `raise ValueError("boom")` when `name == 'banana'`. Before running it, answer: what will you see in `exitcode`? Does the parent notice the error? Then run it and compare. Spoiler: the answer says a lot about how processes communicate... and how little they do. 😉

### ✅ The process programmer's checklist

1. 🛡️ Did I put process creation inside `if __name__ == '__main__':`?
2. 🌍 Am I using the right tool for the system (`multiprocessing` if it also has to run on Windows)?
3. 🚀 Did I do all the `start()` calls first and the `join()` calls only after?
4. 📦 Are the `args` a tuple (comma included)?
5. 🅿️ Did I plan for the case where creating a process fails?
6. 🔒 Am I not counting on the child modifying the parent's variables?

#### Reflection 🦩

*Putting in order the pieces you already know is half the job for anyone writing serious code.*

<a id="finale-EN"></a>

## 🎯 Final thoughts

### 🔁 What you're taking home

You started from `fork()` in C and ended up handling processes in Python in two different ways. Let's recap the essentials, like the end credits of a video:

- 🧠 A **process** is a running program, with a PID, its own memory and a state.
- 🚦 The basic states are **New, Ready, Running, Waiting, Terminated**, plus the special cases of zombie and orphan.
- 🧬 `os.fork()` is the Unix-only sibling of C's `fork()`, with one difference: the error is an exception, not a `-1`.
- 🌍 `multiprocessing.Process` is the portable way: you give it a `target`, you `start()` and you `join()`.
- 🛡️ The `if __name__ == '__main__'` bouncer is mandatory when the child re-reads the file.
- 🔒 Every process has its own memory: to talk you need dedicated channels.

### 🔮 Next episode

Did you notice how many times, in this guide, we said "we'll talk about it next lesson"? Here's the list of upcoming episodes:

- 🧵 **Threads**: "lightweight" processes that share memory (and bring brand-new headaches, plus a few surprises that are pure Python).
- 📬 **Queues and pipes**: the channels that let processes talk without fighting.
- 🧰 **Ready-made teams of processes**, so you don't have to hand-write the `start()` and `join()` loops.

Until then, the assignment is simple and fun: grab the three files, run them, break them, fix them. The best way to understand a process is to watch it live (and die). 😄

> 🎮 Remember: in video games you learn by dying and starting over. With processes it's the same, except here the game over is called `Ctrl+C`.

See you next time! 🚀

<a id="mappa-EN"></a>

## 🗺️ Concept map

```mermaid
mindmap
	root((🍴 Processes in Python))
		🧠 Concepts
			Program vs process
			PID and PPID
			Separate memory
		🚦 States
			New
			Ready
			Running
			Waiting
			Terminated
		🌱 Creation
			🧬 fork in C
				three branches
			🐍 os.fork
				Unix-like only
				OSError instead of minus one
			🌍 multiprocessing
				target and args
				start
				main bouncer
		⏳ Waiting
			join
			wait and waitpid
			exitcode
		💀 Special cases
			Zombie
			Orphan
			Full parking lot
		🔮 Coming soon
			Threads
			Queues and pipes
```

<a href="#top-EN">⬆️ Back to the top</a>

---

<a href="#IT"><img style="height:25px" src="https://em-content.zobj.net/thumbs/60/whatsapp/352/flag-italy_1f1ee-1f1f9.png" /></a>
🤍
<a href="#EN"><img style="height:25px" src="https://em-content.zobj.net/thumbs/60/whatsapp/352/flag-united-kingdom_1f1ec-1f1e7.png" /></a>

---

![🇮🇹](https://em-content.zobj.net/thumbs/60/whatsapp/352/flag-italy_1f1ee-1f1f9.png) <a name="IT"></A>

<!-- Italiano -->

<a id="top-IT"></a>

# 🍴 Forking Awesome: The Python Process Playbook

> 💬 *"Concurrency is not parallelism."*
>
> ✍️ Rob Pike, titolo di un celebre intervento del 2012

| 🏷️ Scheda | 📋 Dettagli |
|---|---|
| 🖥️ Sistemi | Linux, macOS e Windows per `multiprocessing`; solo Unix-like per `os.fork` |
| ⏱️ Tempo di lettura | circa 45 minuti, più il tempo per provare i codici |

## 📚 Indice

- [🎬 Introduzione: benvenuti nel multiverso dei processi](#intro-IT)
- [🧠 Capitolo 1: che cos'è davvero un processo](#cap01-IT)
- [🚦 Capitolo 2: la vita di un processo, gli stati](#cap02-IT)
- [🧬 Capitolo 3: ripasso lampo di fork() in C](#cap03-IT)
- [🐍 Capitolo 4: Python alla maniera del C con os.fork](#cap04-IT)
- [🅿️ Capitolo 5: il ramo pid < 0, quando succede davvero](#cap05-IT)
- [🌍 Capitolo 6: la via moderna con multiprocessing](#cap06-IT)
- [🛡️ Capitolo 7: il guardiano if __name__ == '__main__'](#cap07-IT)
- [⏳ Capitolo 8: join(), il cugino di wait() e waitpid()](#cap08-IT)
- [🧟 Capitolo 9: zombie e orfani](#cap09-IT)
- [🔒 Capitolo 10: ogni processo ha la sua memoria](#cap10-IT)
- [🛠️ Capitolo 11: trappole, errori e strumenti di diagnosi](#cap11-IT)
- [🏁 Capitolo 12: la versione 2.0 di main.py](#cap12-IT)
- [🎯 Considerazioni finali](#finale-IT)
- [🗺️ Mappa dei concetti](#mappa-IT)

<a id="intro-IT"></a>

## 🎬 Introduzione: benvenuti nel multiverso dei processi

Fermatevi un secondo e guardate il vostro computer mentre giocate online. Il gioco gira, Discord vi fa sentire gli amici, Spotify suona, il browser ha quattordici schede aperte e l'antivirus scansiona in background. Tutto insieme, e magari su una CPU con otto core. Come fa il sistema operativo a non far impazzire nessuno? 🤯

La risposta ha un nome solo: **processi**. Ogni programma in esecuzione vive nel suo piccolo universo privato, con la sua memoria, il suo numero di identificazione e il suo turno sulla CPU. Il sistema operativo fa da direttore d'orchestra e decide chi suona e quando.

Voi in C avete già fatto la parte più dura: sapete che `fork()` clona un processo, sapete che restituisce valori diversi a padre e figlio, avete visto `wait()`. Quindi oggi **non ripartiamo da zero**. Prendiamo quello che sapete e lo portiamo in Python, dove troverete due strade:

- 🛣️ **La strada vecchia scuola**: `os.fork()`, quasi identica al C, ma funziona solo su sistemi Unix-like.
- 🚀 **La strada moderna**: il modulo `multiprocessing`, che gira ovunque e vi toglie un po' di fatica.

Alla fine di questa guida sarete in grado di leggere, scrivere e correggere in autonomia programmi che creano e gestiscono processi in Python. E scoprirete perché un banalissimo `if` può salvarvi da un disastro. 😏

### 🗺️ L'itinerario di oggi

```mermaid
flowchart LR
	A["🧠 Cos'è un processo"] --> B["🚦 Stati"]
	B --> C["🧬 fork in C"]
	C --> D["🐍 os.fork in Python"]
	D --> E["🅿️ Quando fork fallisce"]
	E --> F["🌍 multiprocessing"]
	F --> G["🛡️ Il guardiano main"]
	G --> H["⏳ join"]
	H --> I["🧟 Zombie e orfani"]
	I --> J["🔒 Memoria separata"]
	J --> K["🛠️ Trappole"]
	K --> L["🏁 Versione 2.0"]
```

### 📦 I file di oggi

I tre codici che accompagnano la guida stanno nella stessa cartella di questo documento (il primo è nella cartella dell'esercitazione in C). Nella guida citeremo solo le parti salienti: il resto andate a leggerlo e a provarlo voi.

| 📄 File | 🎯 Cosa contiene | 🖥️ Dove provarlo |
|---|---|---|
| [es00_ProcessPlayground.c](../es-01_2026-09-21_C_ProcessesUnleashed/es00_ProcessPlayground.c) | Il primo esempio di creazione di processi in C | Unix-like |
| [main-C_way.py](./main-C_way.py) | Traduzione quasi letterale del C in Python con `os.fork` | Solo Unix-like |
| [main.py](./main.py) | L'approccio moderno con `multiprocessing` | Windows, macOS, Linux |

> 🐧 **Consiglio pratico**: `main-C_way.py` dipende dal sistema operativo e gira bene solo su un sistema Unix-like (Linux, macOS). Se usate Windows, provatelo su una macchina Linux oppure direttamente nel browser con [webvm.io](https://www.webvm.io), che mette a disposizione una VM Linux online.

#### 🎮 Come usare questa guida

1. Leggete un capitolo.
2. Lanciate il codice relativo, più volte (vedrete perché).
3. Rompetelo di proposito e osservate cosa succede.

Si parte! 🚀

<a id="cap01-IT"></a>

## 🧠 Capitolo 1: che cos'è davvero un processo

### 🍳 Programma contro processo

Partiamo da una distinzione che sembra banale ma regge tutto il resto.

Un **programma** è un file sul disco: una sequenza di istruzioni macchina, ferma e inerte. Un **processo** è quel programma *in esecuzione*: ha una memoria sua, un punto preciso dove è arrivato a eseguire, dei file aperti, uno stato.

Pensate a una **ricetta** e a una **cucina in piena attività**. La ricetta sta nel cassetto e non cuoce niente. La cucina ha fornelli accesi, ingredienti sul tavolo e un cuoco che sa a che punto è. Potete avere dieci cucine che seguono la stessa ricetta, ciascuna a un punto diverso.

Oppure pensate a un videogioco: il gioco installato è il programma, ma **ogni partita aperta** è un processo. Se lanciate due finestre dello stesso gioco, avete due processi dello stesso programma, con due salvataggi in memoria completamente indipendenti. 🎮

| 📄 Programma | ⚙️ Processo |
|---|---|
| File su disco | Entità viva in memoria |
| Passivo | Attivo |
| Uno solo | Può averne molte istanze contemporanee |
| La ricetta | La cucina in funzione |
| Il gioco installato | La partita in corso |

### 🧱 Di cosa è fatto un processo

Un processo non è solo "il codice che gira". Il sistema operativo tiene per ognuno una vera e propria scheda anagrafica, chiamata **PCB** (*Process Control Block*), con dentro:

- 🆔 **PID**: il numero identificativo univoco, come il numero di maglia in squadra.
- 👪 **PPID**: il PID del padre (*Parent PID*), cioè chi lo ha creato.
- 🧠 **Spazio di indirizzamento**: la memoria privata, divisa in codice, dati, heap e stack.
- 📍 **Contesto della CPU**: il *program counter* e i registri, cioè "a che riga sono arrivato".
- 📂 **File aperti**: la tabella dei descrittori, standard output compreso.
- 🚦 **Stato**: pronto, in esecuzione, in attesa... (ne parliamo nel prossimo capitolo).

Questi concetti li avete già visti in C: in Python **non cambia niente**. Un processo Python è un normalissimo processo del sistema operativo: dentro c'è l'interprete Python, che esegue il vostro codice. Per questo `getpid()` vi restituisce lo stesso tipo di numero che vedreste in C.

### 🌳 L'albero dei processi

Nessun processo nasce dal nulla: ognuno è creato da un altro, quindi i processi formano un **albero genealogico**. In cima c'è il primo processo di avvio del sistema (su Linux ha PID 1).

```mermaid
flowchart TD
	A["🐧 Processo di avvio - PID 1"] --> B["🖥️ Terminale - PID 2000"]
	B --> C["🐚 Shell - PID 2010"]
	C --> D["🐍 python main.py - PID 4242"]
	D --> E["👶 Figlio 1 - PID 4243"]
	D --> F["👶 Figlio 2 - PID 4244"]
	D --> G["👶 Figlio 3 - PID 4245"]
```

Quando lanciate `python main.py`, è la shell a creare il processo Python, e nel nostro caso sarà poi lui a creare dei figli. Questo albero ci tornerà utilissimo quando parleremo di orfani. 😉

### 🔑 Cosa ricordare

- Programma = file, processo = programma vivo.
- Ogni processo ha un PID, un padre e una memoria sua.
- In Python i processi sono gli stessi del C, cambia solo come li create.

#### Riflessione 🦖

*Un programma è una ricetta nel cassetto: finché nessuno accende i fornelli, non succede niente.*

<a id="cap02-IT"></a>

## 🚦 Capitolo 2: la vita di un processo, gli stati

### 🎢 Un processo non corre sempre

Se avete otto core ma cento processi, è ovvio che non tutti stanno eseguendo codice nello stesso istante. Un processo passa quindi la vita a cambiare **stato**, un po' come un giocatore in una partita a squadre: a volte è in campo, a volte in panchina, a volte aspetta il pallone fermo.

Il modello didattico più usato ha **cinque stati**. Qui trovate il nome italiano e, tra parentesi, quello inglese (che userete nei diagrammi e nella documentazione):

| 🚦 Stato | 🔤 Nome inglese | 🎮 Esempio videogioco | 📝 Significato |
|---|---|---|---|
| 🆕 Nuovo | New | Il gioco è in caricamento | Il processo sta venendo creato |
| ✋ Pronto | Ready | Siete in coda per la partita | Ha tutto il necessario, aspetta solo la CPU |
| 🏃 In esecuzione | Running | State giocando | La CPU sta eseguendo le sue istruzioni |
| 💤 In attesa | Waiting | Il gioco aspetta i dati dal server | Aspetta un evento, tipo una lettura da disco o un input |
| 🏁 Terminato | Terminated | Avete chiuso il gioco | Ha finito, il sistema libera le risorse |

### 🔄 Le transizioni

Il diagramma seguente mostra come si passa da uno stato all'altro. Notate che il passaggio *Ready → Running* lo decide lo **scheduler**, cioè il componente del sistema operativo che assegna la CPU.

```mermaid
stateDiagram-v2
	direction LR
	state "🆕 New" as New
	state "✋ Ready" as Ready
	state "🏃 Running" as Running
	state "💤 Waiting" as Waiting
	state "🏁 Terminated" as Terminated
	[*] --> New
	New --> Ready: admitted
	Ready --> Running: dispatch
	Running --> Ready: interrupt
	Running --> Waiting: I/O or event wait
	Waiting --> Ready: I/O or event completion
	Running --> Terminated: exit
	Terminated --> [*]
```

Leggiamo le frecce con un paragone da automobilisti 🚗:

- **admitted**: l'auto è stata assemblata e portata in fila al casello.
- **dispatch**: tocca a voi, il casello si apre.
- **interrupt**: il tempo a disposizione è finito (*time slice*), vi rimettono in fila anche se non avevate finito.
- **I/O or event wait**: vi fermate perché serve qualcosa che non dipende da voi, come un pagamento che tarda.
- **I/O or event completion**: il pagamento è andato, tornate in fila, **non** passate direttamente al casello.
- **exit**: uscite dall'autostrada.

Un dettaglio che spesso sfugge: da *Waiting* non si torna a *Running*, ma a *Ready*. Anche quando l'attesa finisce, bisogna rifare la coda per la CPU.

### 🔍 Come si vedono questi stati davvero

Su Linux il comando `ps` mostra una lettera per ogni processo. Il modello a cinque stati è una semplificazione: Linux ne usa di meno e di più.

| 🔠 Lettera | 📝 Significato in Linux | 🚦 Stato nel modello |
|---|---|---|
| `R` | Running o Runnable | Running oppure Ready (non li distingue) |
| `S` | Sleeping, attesa interrompibile | Waiting |
| `D` | Sleeping, attesa non interrompibile (di solito disco) | Waiting |
| `T` | Stopped, fermato da un segnale | Waiting (di fatto) |
| `Z` | Zombie | Un caso speciale: lo vedremo al Capitolo 9 |

> 🧟 Sì, avete letto bene: esiste uno stato "zombie". Pazientate, ci arriviamo.

### 🔑 Cosa ricordare

- Cinque stati: New, Ready, Running, Waiting, Terminated.
- Solo lo scheduler decide chi passa da Ready a Running.
- Dopo un'attesa si torna in Ready, mai direttamente in Running.

#### Riflessione 🪐

*Nessun processo corre per sempre: anche il più veloce fa i conti con la fila alla CPU.*

<a id="cap03-IT"></a>

## 🧬 Capitolo 3: ripasso lampo di fork() in C

### 👯 Il trucco del clone

Prima di andare in Python ripassiamo, in due minuti, il pezzo di C da cui partiamo: [es00_ProcessPlayground.c](../es-01_2026-09-21_C_ProcessesUnleashed/es00_ProcessPlayground.c).

`fork()` fa una cosa che ha dell'incredibile: **chiama una volta e ritorna due volte**. Il sistema operativo crea una copia quasi perfetta del processo (il figlio), e da quel momento *entrambi* continuano a eseguire dall'istruzione successiva alla chiamata. È come quando in un videogioco usate un incantesimo di clonazione: dopo la magia ci sono due personaggi identici, solo che uno sa di essere l'originale e l'altro il clone. 🪞

Come fanno a distinguersi? Dal **valore restituito**:

| 🔢 Valore di `fork()` | 👤 Chi lo riceve | 📝 Significato |
|---|---|---|
| minore di 0 | Il padre (e il figlio non esiste) | Errore: nessun figlio creato |
| uguale a 0 | Il **figlio** | "Sono io il clone" |
| maggiore di 0 | Il **padre** | Il valore è il PID del figlio appena creato |

### 📜 Il cuore del programma

Ecco la parte saliente del [codice](..//es-01_2026-09-21_C_ProcessesUnleashed/es00_ProcessPlayground.c), cioè la struttura a tre rami (le stampe sono accorciate):

```c
int pid = fork();
if (pid < 0) {
	// errore: il figlio non è stato creato
} else if (pid == 0) {
	// siamo nel FIGLIO: pid vale 0
	printf("[-] CHILD [pid: %d]", getpid());
} else {
	// siamo nel PADRE: pid contiene il PID del figlio
	printf("[+] PARENT [pid: %d]", getpid());
}
```

### 🎞️ Cosa succede nel tempo

```mermaid
sequenceDiagram
	participant P as 🧑 Padre
	participant K as 🐧 Kernel
	participant C as 👶 Figlio
	P->>K: fork()
	K-->>C: nasce una copia del padre
	K-->>P: ritorna il PID del figlio
	K-->>C: ritorna 0
	P->>P: ramo pid maggiore di 0
	C->>C: ramo pid uguale a 0
```

### 🎲 L'output non è deterministico

Se lanciate il programma, vedrete qualcosa del genere (i numeri cambiano a ogni esecuzione, le tabulazioni sono quelle del `\t` nei `printf`):

```text
[+] PARENT [pid: 4242]	> child [pid: 4243]	@ Parent [pid: 4100]
[-] CHILD [pid: 4243]	> fork() value [pid: 0]	@ Parent [pid: 4242]
```

Due osservazioni importanti:

1. 🔀 **L'ordine delle due righe non è garantito**. Dopo il `fork()` padre e figlio sono due processi indipendenti e lo scheduler decide quale va per primo. Provate a lanciarlo dieci volte e a confrontare.
2. 👪 Nella riga del figlio, il "Parent" (`getppid()`) coincide con il PID che il padre ha stampato come proprio: il cerchio si chiude. Nella riga del padre, il suo genitore è la shell che lo ha lanciato.

### 🔑 Cosa ricordare

- `fork()` ritorna due volte: 0 al figlio, il PID del figlio al padre, un valore negativo in caso di errore.
- Dopo il fork i due processi sono indipendenti e l'ordine delle loro stampe è imprevedibile.
- Questa struttura a tre rami è quella che ritroveremo (quasi) identica in Python.

#### Riflessione 🧲

*Un solo "fork" e il mondo si raddoppia: la domanda importante resta sempre "chi sono io adesso?".*

<a id="cap04-IT"></a>

## 🐍 Capitolo 4: Python alla maniera del C con os.fork

### 🎁 La traduzione quasi letterale

Il file [main-C_way.py](./main-C_way.py) è la traduzione, riga per riga, del programma C. Il nome dice tutto: "alla maniera del C". Il modulo `os` di Python espone le stesse chiamate di sistema che conoscete già.

> 🐧 **Attenzione**: questo file dipende dal sistema operativo. `os.fork` esiste solo sui sistemi Unix-like. Provatelo su Linux o macOS; se avete Windows, usate una macchina Linux oppure la VM online [webvm.io](https://www.webvm.io). Su Windows vi risponderebbe con un `ImportError` (`cannot import name 'fork'`), perché la funzione semplicemente non c'è.

Ecco la parte saliente:

```python
from os import fork, getpid, getppid

if __name__ == '__main__':
	pid = fork()
	if pid < 0:
		print(">>> ERROR <<< Failed to create the child process!!!...")
	elif pid == 0:
		print(f"[-] CHILD [pid: {getpid()}]	> fork() value [pid: {pid}]")
	else:
		print(f"[+] PARENT [pid: {getpid()}]	> child [pid: {pid}]")
```

Se avete letto il [capitolo 3]((#cap03-IT)), è come guardarsi allo specchio. La struttura a tre rami è identica, e lo è anche la logica: `fork()` ritorna due volte e il valore dice a ciascuno chi è.

### ⚖️ Dove il C e Python sono davvero diversi

Quasi tutto è uguale, quindi non facciamo una tabella di tutto: solo i punti in cui conta.

| 🔍 Aspetto | 🧬 C | 🐍 Python con `os` |
|---|---|---|
| Header o import | `#include <unistd.h>` | `from os import fork, getpid, getppid` |
| Tipo del PID | `pid_t` (spesso scritto `int`) | `int` |
| Errore di `fork()` | Restituisce `-1` e imposta `errno` | Solleva `OSError`, **non** restituisce un valore |
| Stampa | `printf("%d", getpid())` | `f"{getpid()}"` (f-string) |
| Portabilità | Sistemi POSIX | Solo Unix-like |
| Punto d'ingresso | La funzione `main()` | Il blocco `if __name__ == '__main__'` [(Capitolo 7)](#cap07-IT) |

La riga che ha davvero un comportamento diverso è la terza: ve la raccontiamo nel prossimo capitolo, perché ha una sorpresa.

### 🚪 Come esce un figlio creato con os.fork

In C il figlio termina quando arriva a `return 0` in `main()`. In Python, dopo il blocco `if` il figlio prosegue in fondo al programma e l'interprete termina normalmente, quindi anche lì il figlio finisce da sé. Funziona, ma vale una regola pratica che userete quando i programmi si complicano: un figlio creato con `os.fork` che deve chiudersi subito può usare `os._exit(0)`, che termina il processo *senza* eseguire le operazioni di pulizia dell'interprete (altrimenti potrebbero essere eseguite due volte, una per processo).

### 🧪 Provate voi

1. Lanciate `python main-C_way.py` almeno dieci volte. L'ordine delle righe cambia? Il PID del padre che il figlio stampa coincide con quello stampato dal padre?
2. Osservate bene il valore del "Parent" nella riga del figlio: ogni tanto potrebbe non essere quello che vi aspettate. Segnatevi quando succede, ne parliamo al Capitolo 9.

### 🔑 Cosa ricordare

- `os.fork` è il fratello di `fork()` in C: stessa logica, stessi tre rami.
- Funziona solo su Unix-like (Linux, macOS), non su Windows.
- In caso di errore Python solleva un'eccezione, non restituisce un numero negativo.

#### Riflessione 🦑

*Tradurre da un linguaggio all'altro è facile quando la logica è la stessa: bisogna solo fare attenzione alle parole che non hanno un equivalente esatto.*

<a id="cap05-IT"></a>

## 🅿️ Capitolo 5: il ramo pid < 0, quando succede davvero

### 🕰️ La leggenda del giudizio universale

Quel primo ramo, `if (pid < 0)`, è il ramo che nessuno vede mai eseguire. Per scherzo si dice che si attivi soltanto il giorno del giudizio universale. In realtà esiste ed è raggiungibile, ma servono condizioni particolari. Prendiamo un'immagine più concreta: il **parcheggio pieno**. 🚗

`fork()` chiede al sistema operativo un "posto auto" per un nuovo processo. Se il parcheggio è pieno, o il guardiano vi dice che avete già parcheggiato troppe macchine, il posto non c'è e la richiesta fallisce. A quel punto non nasce nessun figlio e `fork()` ritorna un valore negativo.

### 🔧 Le cause reali

| ⚠️ Codice `errno` | 🧾 Messaggio tipico | 🅿️ Traduzione col parcheggio |
|---|---|---|
| `EAGAIN` | Resource temporarily unavailable | Avete raggiunto il limite di processi consentiti all'utente, o il sistema ha finito i PID disponibili |
| `ENOMEM` | Cannot allocate memory | Non c'è memoria sufficiente per ospitare il figlio |

Il caso classico è la **fork bomb**: un programma che crea figli all'infinito, ognuno dei quali ne crea altri, finché la tabella dei processi si riempie e *nessuno*, nemmeno la shell, riesce più a creare un processo. Un errore sciocco in un ciclo con `fork()` può trasformare il vostro computer in un parcheggio con le sbarre abbassate. Non provateci sul computer della scuola. 😅

Per questo i programmi seri controllano sempre il risultato di `fork()`: mandare avanti un programma che *crede* di avere un figlio quando non ce l'ha produce bug difficilissimi da capire.

In C, un controllo fatto bene stampa anche il motivo dell'errore:

```c
if (pid < 0) {
	perror("fork failed");	// aggiunge da solo il motivo, ad esempio "Resource temporarily unavailable"
	return 1;
}
```

### 🐍 E in Python?

Qui c'è la sorpresa annunciata nel capitolo precedente. In Python `os.fork()` **non restituisce mai un valore negativo**: se il sistema non riesce a creare il figlio, solleva un'eccezione `OSError`. Quindi il ramo `if pid < 0:` di [main-C_way.py](./main-C_way.py) è codice morto, una traduzione fedele ma che non verrà mai eseguita. 💀

Il modo corretto in Python è usare `try` ed `except`:

```python
try:
	pid = fork()
except OSError as error:	# in Python l'errore è un'eccezione, non un numero negativo
	print(f">>> ERROR <<< Failed to create the child process: {error}")
	raise SystemExit(1)
```

```mermaid
flowchart TD
	A["📞 Chiamo fork"] --> B{"🅿️ C'è posto per un nuovo processo?"}
	B -->|"Sì"| C["👶 Nasce il figlio"]
	B -->|"No, in C"| D["➖ Ritorna un valore negativo"]
	B -->|"No, in Python"| E["💥 Viene sollevato OSError"]
	D --> F["🛑 Il programma controlla pid minore di 0"]
	E --> G["🛡️ Il programma usa try ed except"]
```

| 🧬 C | 🐍 Python |
|---|---|
| Si controlla il **valore di ritorno** | Si gestisce l'**eccezione** |
| `if (pid < 0)` | `try: ... except OSError:` |
| Dimenticare il controllo: il programma continua come se niente fosse | Dimenticare il `try`: il programma si ferma con un errore chiaro |

Notate il lato positivo: in Python, se dimenticate il controllo, il programma si ferma subito e vi dice cosa è successo. In C, se dimenticate il controllo, procede alla cieca.

### 🔑 Cosa ricordare

- Il ramo `pid < 0` si attiva solo se il sistema non può creare il processo: limite di processi raggiunto o memoria esaurita.
- Raramente lo vedrete in azione, ma un programma serio lo gestisce comunque.
- In Python quel ramo non esiste: si usa `try` ed `except OSError`.

#### Riflessione 🛸

*Un controllo che non scatta mai sembra inutile, finché il giorno in cui serve ve lo ritrovate davanti.*

<a id="cap06-IT"></a>

## 🌍 Capitolo 6: la via moderna con multiprocessing

### 🧰 Un'altra filosofia

Con `os.fork` voi *clonate* il processo e poi decidete, con un `if`, cosa fa ciascuno. Il modulo `multiprocessing` ragiona al contrario: voi dite **quale funzione** deve eseguire il nuovo processo, e lui si occupa di crearlo. È la differenza tra clonare il vostro personaggio e poi dirgli cosa fare, oppure assumere un NPC con un compito preciso. 🎮

Il vantaggio principale? **Funziona ovunque**: Windows, macOS, Linux. Per questo è l'approccio consigliato, ed è quello di [main.py](./main.py).

### 📜 Anatomia di main.py

Il programma lancia tre processi che contano da 0 a 19 con una pausa di un secondo, ognuno col nome di un frutto. Ecco i pezzi principali:

```python
from multiprocessing import Process
from time import sleep

def task(name: str = 'fruit'):
	for i in range(20):
		print(f"{name}: {i}")
		sleep(1)
	print(f"{name} has finished!")

if __name__ == '__main__':
	p1 = Process(target=task, args=('ananas',))	# creo l'oggetto, il processo NON è ancora partito
	p1.start()	# adesso sì: il sistema crea il processo vero
```

(Nel file ci sono tre processi, `p1`, `p2` e `p3`, con "banana" e "cherry" al posto di "ananas": qui ne mostriamo uno solo per non ripeterci.)

Analizziamo i quattro elementi chiave:

- 🎯 `target`: la funzione che il figlio eseguirà. È **l'unica cosa** che fa il figlio: quando `task` finisce, il figlio termina.
- 📦 `args`: la **tupla** con gli argomenti. Quella virgola finale in `('ananas',)` non è un refuso: senza, `('ananas')` è una semplice stringa tra parentesi, non una tupla, e Python la scompatterebbe lettera per lettera (ne riparliamo nel [Capitolo 11](#cap11-IT)).
- 🚀 `start()`: avvia il processo. Prima di questa chiamata esiste solo l'oggetto Python, non un processo vero.
- 🆔 `pid`: l'attributo con il PID del figlio. Vale `None` finché non chiamate `start()`.

### ⚖️ Due filosofie a confronto

Qui la differenza è reale e vale la pena di una tabella:

| 🔍 Domanda | 🧬 `fork` (C e `os.fork`) | 🌍 `multiprocessing.Process` |
|---|---|---|
| Da dove riparte il figlio? | Dalla riga dopo `fork()` | All'inizio della funzione `target` |
| Come sa chi è? | Guarda il valore di ritorno | Non ne ha bisogno: fa quello che dice `target` |
| Quando finisce il figlio? | Quando arriva in fondo al programma | Quando `target` termina |
| Dove gira? | Solo Unix-like | Ovunque |
| Come si ottiene il PID del figlio? | È il valore restituito da `fork()` | Si legge `p.pid` dopo `start()` |

### 🎞️ Cosa succede quando lanciate main.py

```mermaid
sequenceDiagram
	participant M as 🧑 Processo principale
	participant A as 🍍 ananas
	participant B as 🍌 banana
	participant C as 🍒 cherry
	M->>A: start
	M->>B: start
	M->>C: start
	M->>M: stampa i tre PID
	A->>A: stampa ananas 0, poi dorme 1 secondo
	B->>B: stampa banana 0, poi dorme 1 secondo
	C->>C: stampa cherry 0, poi dorme 1 secondo
```

L'output sarà un intreccio di righe di tre frutti diversi, con l'ordine che può cambiare a ogni giro:

```text
P1: 4243	P2: 4244	P3: 4245
ananas: 0
banana: 0
cherry: 0
ananas: 1
cherry: 1
banana: 1
```

Il bello è che **non è un errore**: sono tre processi che corrono davvero in parallelo (o quasi), e nessuno vi garantisce chi arriva a stampare per primo. Un po' come tre amici che ordinano al bancone: il barista serve nell'ordine che gli pare. 🍕

> 🆗 Ricordate: la riga con i PID, nel file, ha bisogno della `f` davanti alla stringa. Senza, Python stamperebbe le graffe così come sono, senza sostituire i valori.

### 🔑 Cosa ricordare

- Con `multiprocessing` dite *cosa* deve fare il figlio (`target`), non "da dove" ripartire.
- `Process(...)` crea solo l'oggetto; è `start()` che lancia davvero il processo.
- Gli argomenti vanno in una **tupla**, anche se ne avete uno solo.
- L'ordine delle stampe tra processi diversi non è garantito.

#### Riflessione 🪁

*Delegare un compito preciso a un nuovo processo è più ordinato che clonarsi e poi decidere chi fa cosa.*

<a id="cap07-IT"></a>

## 🛡️ Capitolo 7: il guardiano if __name__ == '__main__'

### ❓ Che cos'è e a cosa serve

L'avete già visto in ogni file di oggi: `if __name__ == '__main__':`. In C questa riga non esiste, perché in C il programma parte *sempre* dalla funzione `main()` e da nessun'altra parte. In Python non c'è un `main()` obbligatorio: l'interprete **esegue il file dall'alto verso il basso**, riga per riga, e ogni istruzione che non sta dentro una funzione viene eseguita subito.

Quindi serve un modo per distinguere due situazioni:

1. Il file viene **lanciato direttamente**: `python main.py`.
2. Il file viene **importato** da un altro file: `import main`.

Per saperlo Python usa una variabile speciale, `__name__`, che l'interprete imposta da solo:

| 📂 Situazione | 🏷️ Valore di `__name__` | ✅ Il blocco `if` viene eseguito? |
|---|---|---|
| Lancio `python main.py` | `'__main__'` | Sì |
| Un altro file fa `import main` | `'main'` (il nome del modulo) | No |

In pratica `if __name__ == '__main__':` significa: **"esegui questo blocco solo se sono io il programma principale"**. È l'equivalente Python del `main()` del C. 🎯

| 🧬 C | 🐍 Python |
|---|---|
| Si parte sempre da `main()` | Si parte dalla prima riga del file |
| Le funzioni non vengono mai eseguite da sole | Le righe fuori dalle funzioni vengono eseguite appena il file viene letto |
| Nessuna ambiguità | Serve il guardiano per separare "definire" da "fare" |

### 💥 Perché con i processi è obbligatorio

Con `multiprocessing` il guardiano non è una buona abitudine: è una **necessità**. Il motivo è sottile ma si capisce con un esempio.

Su Windows, su macOS e (dalle versioni recenti di Python) anche su Linux per impostazione predefinita, il processo figlio **non è un clone** del padre. Parte da zero: è un interprete nuovo, che per trovare la funzione `target` deve **rileggere il vostro file** come se fosse un modulo importato.

Ora immaginate un file senza guardiano:

```python
# SBAGLIATO: manca il guardiano
from multiprocessing import Process

def task():
	print("Ciao dal figlio")

p = Process(target=task)	# queste righe stanno fuori da qualsiasi if
p.start()
```

Il figlio rilegge il file per trovare `task`, incontra la riga `Process(...)` e `p.start()` e prova a creare a sua volta un figlio, che rilegge il file e prova a creare un altro figlio... All'infinito. È come fotocopiare un foglio che contiene la scritta "fotocopia questo foglio": la stanza si riempie. 📠

Per evitare il disastro Python se ne accorge e si ferma con un errore (`RuntimeError`, con un messaggio che parla di processo avviato prima del termine della fase di inizializzazione). Il flusso, con e senza guardiano, è questo:

```mermaid
flowchart TD
	A["▶️ Il figlio rilegge main.py"] --> B["📜 Trova def task"]
	B --> C{"🛡️ C'è il guardiano if __name__?"}
	C -->|"Sì"| D["✅ Salta il blocco di creazione dei processi"]
	D --> E["🎯 Esegue solo task e termina"]
	C -->|"No"| F["❌ Incontra Process e start"]
	F --> G["♻️ Prova a creare un altro figlio"]
	G --> A
```

La soluzione è sempre la stessa: tutto ciò che **crea** processi va dentro il blocco guardiano. Fuori restano solo gli `import` e le definizioni di funzione, che sono sicure da rileggere mille volte.

```python
def task():	# fuori dal guardiano: è solo una definizione, nessun effetto
	print("Ciao dal figlio")

if __name__ == '__main__':	# dentro il guardiano: solo il processo principale esegue da qui
	p = Process(target=task)
	p.start()
```

### 🧪 E nel caso di os.fork?

Il file [main-C_way.py](./main-C_way.py) usa il guardiano anche se con `os.fork` non sarebbe strettamente necessario: il figlio è un clone esatto e non rilegge nessun file. Lo si usa comunque per **abitudine professionale**: un file Python ben fatto separa sempre le definizioni dall'esecuzione, così può essere importato da altri file senza effetti collaterali.

> 🎮 Pensate a un gioco in cui, entrando in una lobby, ripartisse tutto il gioco dal menu principale: sarebbe un caos. Il guardiano garantisce che "l'avvio del gioco" avvenga una volta sola, nel posto giusto.

### 🔑 Cosa ricordare

- `__name__` vale `'__main__'` solo nel file lanciato direttamente.
- Il guardiano separa "definire" da "eseguire", come il `main()` in C.
- Con `multiprocessing` è **obbligatorio**: senza, il figlio rilegge il file e tenta di crearne altri.
- Regola d'oro: creazione e avvio dei processi sempre dentro il guardiano.

#### Riflessione 🧁

*Chi sa riconoscere il momento giusto per agire evita di ripetere all'infinito la stessa azione.*

<a id="cap08-IT"></a>

## ⏳ Capitolo 8: join(), il cugino di wait() e waitpid()

### 🕰️ Aspettare i figli

Un padre responsabile aspetta che i figli abbiano finito. In C lo si fa con `wait()` o `waitpid()`. In Python con `multiprocessing` il gesto si chiama **`join()`**: "unisciti a me", cioè "io mi fermo qui finché tu non hai finito". 🤝

In [main.py](./main.py) le tre chiamate `join()` sono commentate in fondo al file:

```python
# p1.join()
# p2.join()
# p3.join()
```

Facciamo un esperimento mentale con tre scenari e vediamo cosa cambia.

### 🔬 Scenario A: join commentati (come nel file)

Il processo principale avvia i tre figli, stampa i PID e... arriva alla fine del file. Verrebbe da pensare che il programma termini lì, lasciando i figli a correre da soli. In realtà **Python li aspetta comunque**: quando l'interprete sta per chiudersi, `multiprocessing` fa in automatico un `join()` su tutti i figli ancora vivi (quelli normali, non i "daemon"). Risultato visibile: il programma termina dopo circa 20 secondi e il prompt del terminale torna solo dopo.

Quindi nel file così com'è non vedrete differenze tra A e B. 🤔 La differenza compare appena **aggiungete del codice dopo** l'avvio dei processi:

```python
p1.start()
p2.start()
p3.start()
print("Tutti finiti!")	# senza join: viene stampato SUBITO, mentre i figli sono ancora al lavoro
```

Senza `join()`, "Tutti finiti!" compare subito dopo i PID: una bugia clamorosa. 🤥

### ✅ Scenario B: join decommentati

Con i `join()` attivi, il processo principale si ferma a `p1.join()` finché `ananas` non ha concluso, poi passa a `p2.join()` e poi a `p3.join()`. Solo dopo, il codice successivo viene eseguito.

```python
p1.join()
p2.join()
p3.join()
print("Tutti finiti!")	# ora è vero: stampato solo dopo la fine di tutti e tre
```

```mermaid
sequenceDiagram
	participant M as 🧑 Principale
	participant A as 🍍 ananas
	participant B as 🍌 banana
	participant C as 🍒 cherry
	M->>A: start
	M->>B: start
	M->>C: start
	M->>A: join, resto fermo qui
	A-->>M: ananas ha finito dopo circa 20 secondi
	M->>B: join, già finito, ritorna subito
	M->>C: join, già finito, ritorna subito
	M->>M: stampa Tutti finiti
```

> ⏱️ **Domanda trabocchetto**: tre `join()` in fila fanno aspettare 20 + 20 + 20 = 60 secondi? **No**: circa 20. I tre figli sono partiti insieme e corrono in parallelo: `join()` non li rallenta, vi fa solo aspettare. Quando il principale arriva a `p2.join()`, banana ha già finito e il `join()` ritorna all'istante.

### ⚠️ Scenario C: la trappola dell'avvio in serie

C'è un modo di usare `join()` che sembra identico ma che annulla tutto il vantaggio:

```python
p1.start()
p1.join()	# SBAGLIATO: aspetto ananas prima di far partire banana
p2.start()
p2.join()
```

Così i processi corrono **uno alla volta**: 60 secondi invece di 20, come se faceste la fila a un solo casello. 🚗 La regola è: **prima li avviate tutti, poi li aspettate tutti**.

### ⚖️ Dal C a Python: la mappa delle corrispondenze

Qui il confronto è utile, perché i nomi cambiano ma i ruoli sono gli stessi:

| 🧬 In C | 🌍 Con `multiprocessing` | 🐍 Con `os` (stile C) |
|---|---|---|
| `wait(&status)`: aspetta *un figlio qualsiasi* | non esiste un equivalente diretto | `os.wait()` |
| `waitpid(pid, &status, 0)`: aspetta *quel* figlio | `p.join()` | `os.waitpid(pid, 0)` |
| `WEXITSTATUS(status)`: codice di uscita | `p.exitcode` | `os.waitstatus_to_exitcode(status)` |
| `waitpid(pid, &status, WNOHANG)`: controllo senza bloccarsi | `p.is_alive()` oppure `p.join(timeout=0)` | `os.waitpid(pid, os.WNOHANG)` |

`p.join()` è quindi il cugino più vicino a `waitpid()`, perché indica *quale* figlio aspettare. Come bonus, `join()` accetta un tempo massimo: `p.join(timeout=5)` aspetta al più 5 secondi, come un amico che vi dice "ti do cinque minuti, poi vado". 😄

Una differenza **reale** da non dimenticare: in C, se il padre arriva alla fine di `main()` senza `wait()`, il programma termina e i figli restano da soli (diventano orfani, Capitolo 9). Con `multiprocessing`, invece, Python li aspetta per voi alla chiusura. È una rete di sicurezza comoda, ma non è una scusa per non scrivere i `join()`: il codice dopo l'avvio ne ha comunque bisogno.

### 🧪 Provate voi

1. Lanciate `main.py` com'è, poi decommentate i tre `join()` e aggiungete dopo una `print("Tutti finiti!")`. Cosa cambia?
2. Misurate quanto dura il programma con il comando `time python main.py` (su Unix-like) e controllate che siano circa 20 secondi e non 60.

### 🔑 Cosa ricordare

- `join()` fa aspettare il padre finché il figlio non ha finito: è il parente stretto di `waitpid()`.
- Senza `join()` il codice successivo parte subito, anche se i figli lavorano ancora.
- Prima si avviano **tutti** i processi, poi si fanno i `join()`: mai avvio e `join` alternati.
- Tre `join()` consecutivi non sommano i tempi: i figli corrono insieme.

#### Riflessione 🦜

*Aspettare non rallenta chi lavora: rallenta solo chi vuole dichiarare vittoria troppo presto.*

<a id="cap09-IT"></a>

## 🧟 Capitolo 9: zombie e orfani

### 👻 Due casi particolari del ciclo di vita

Nel Capitolo 2 abbiamo visto il ciclo di vita regolare. Ci sono però due situazioni in cui padre e figlio non si "salutano" nel modo giusto, e hanno nomi da film dell'orrore. 🎃

### 🧟 Il processo zombie

Quando un figlio termina, il sistema operativo libera subito la sua memoria. Però **non cancella del tutto la sua scheda** nella tabella dei processi: la tiene lì, con il suo codice di uscita, finché il padre non viene a ritirarla chiamando `wait()` (o `join()`). È come una sala cinema ormai vuota ma ancora segnata come "prenotata", perché nessuno è passato a firmare la consegna delle chiavi.

Un figlio terminato la cui scheda è ancora in attesa di essere ritirata si chiama **zombie**: è morto, ma ancora in lista. Con `ps` lo riconoscete dalla lettera `Z` o dalla scritta `<defunct>`. Un singolo zombie è innocuo (occupa quasi nulla), ma un padre che ne accumula migliaia finisce per esaurire i PID disponibili e ci ritroviamo con il parcheggio pieno del Capitolo 5. 🅿️

Per provarlo (su Unix-like, con `os.fork`) basta un padre che non aspetta:

```python
import os
import time

pid = os.fork()
if pid == 0:
	os._exit(0)	# il figlio termina subito
time.sleep(30)	# il padre dorme e NON chiama wait: il figlio resta zombie
```

Aprite un secondo terminale e, entro i 30 secondi, lanciate `ps -o pid,ppid,stat,cmd`. Troverete una riga di questo tipo:

```text
PID	PPID	STAT	CMD
4243	4242	Z+	[python] <defunct>
```

La lettera `Z` conferma che il figlio è uno zombie. Quando il padre termina (o chiama `wait()`), lo zombie sparisce.

### 🧹 Come si evita

- 🧬 In C: il padre chiama `wait()` o `waitpid()` per ogni figlio.
- 🌍 Con `multiprocessing`: il padre chiama `join()`. Python spesso ripulisce da solo i figli già terminati quando avviate un nuovo processo, ma non contateci: scrivete il `join()`.

### 🥀 Il processo orfano

Il caso opposto: è il **padre** a terminare per primo, mentre il figlio è ancora in vita. Il figlio resta senza genitore, cioè è **orfano**. Il sistema operativo non lo lascia solo: lo fa "adottare" dal processo di avvio (di solito PID 1) o da un altro processo con quel ruolo, e il suo `getppid()` cambia di conseguenza. 🤲

Ricordate il [main-C_way.py](./main-C_way.py) del Capitolo 4? Il padre stampa subito e finisce, senza `wait()`. Se il figlio fa in tempo a stampare dopo la fine del padre, la riga CHILD mostrerà un "Parent" diverso da quello che il padre aveva stampato: tipicamente `1`. È il segnale che il figlio è stato adottato.

```mermaid
flowchart TD
	A["🧑 Padre PID 4242"] -->|"fork"| B["👶 Figlio PID 4243"]
	A -->|"termina per primo"| C["💀 Padre finito"]
	B -->|"il padre non c'è più"| D["🥀 Il figlio è orfano"]
	D --> E["🐧 Adottato dal processo PID 1"]
	E --> F["🏁 Alla fine il figlio termina e viene ripulito"]
```

### 🆚 Zombie e orfano a confronto

| 🔍 | 🧟 Zombie | 🥀 Orfano |
|---|---|---|
| Chi è terminato? | Il **figlio** | Il **padre** |
| Il problema | Nessuno ha ritirato il suo esito | Il figlio non ha più un genitore |
| Chi lo risolve? | Il padre con `wait()` o `join()` | Il sistema, con l'adozione |
| Gravità | Innocuo, ma pericoloso se si accumula | Normale, il sistema se ne occupa |

> 🎮 Zombie: il compagno di squadra eliminato che resta a bordo campo perché l'arbitro non ha ancora segnato l'eliminazione. Orfano: la squadra che resta in campo quando il capitano esce, e viene presa in carico dall'allenatore.

### 🔑 Cosa ricordare

- **Zombie** = figlio terminato il cui padre non ha ancora fatto `wait()` o `join()`.
- **Orfano** = figlio ancora vivo il cui padre è già terminato.
- La cura per gli zombie è aspettare i figli; per gli orfani ci pensa il sistema.
- `join()` è la buona abitudine che previene entrambi i problemi.

#### Riflessione 🧭

*Chiudere bene una storia significa che qualcuno, alla fine, si prende la briga di firmare.*

<a id="cap10-IT"></a>

## 🔒 Capitolo 10: ogni processo ha la sua memoria

### 🏠 Ognuno a casa propria

Questo è il concetto che fa inciampare più di tutti, ed è identico in C e in Python: **padre e figlio non condividono le variabili**. Al momento della creazione il figlio riceve una *copia* della memoria del padre; da lì in poi ciascuno modifica la propria, e l'altro non se ne accorge.

Pensate a due giocatori che partono dallo stesso salvataggio: ognuno gioca la sua partita sul proprio computer. Se uno trova un tesoro, nell'altra partita il tesoro è ancora lì. 💰

Verifichiamolo con un codice minimale:

```python
from multiprocessing import Process

counter = 0	# variabile del processo principale

def increment():
	global counter
	counter += 1
	print(f"CHILD counter: {counter}")

if __name__ == '__main__':
	p = Process(target=increment)
	p.start()
	p.join()	# aspetto che il figlio abbia finito, così il risultato è chiaro
	print(f"PARENT counter: {counter}")
```

L'output è sempre lo stesso:

```text
CHILD counter: 1
PARENT counter: 0
```

Il figlio ha incrementato **la sua copia** di `counter`. Quella del padre è rimasta a zero, anche se il figlio ha già finito da un pezzo.

```mermaid
flowchart LR
	subgraph P["🧑 Memoria del padre"]
		A["counter = 0"]
	end
	subgraph F["👶 Memoria del figlio"]
		B["counter = 1"]
	end
	A -->|"copia al momento della creazione"| B
```

### 📦 E gli argomenti di Process?

Gli `args` seguono la stessa regola: arrivano al figlio come **copie**. Se passate una lista e il figlio la modifica, il padre non vede nessun cambiamento. Questo vale sia in C dopo `fork()` sia in Python.

### 🤔 Quindi come si parlano?

Se i processi non condividono la memoria, come si scambiano i dati? Esistono strumenti dedicati: **code** (*queue*) e **pipe**, cioè canali che un processo riempie e l'altro svuota, come un tubo che collega due stanze. Sono l'argomento della prossima lezione, quindi per ora tenete questo spoiler: *si può fare, ma bisogna chiederlo esplicitamente*. 🔮

### 🧪 Provate voi

Cambiate il codice di sopra in modo che `counter` sia una **lista** (`counter = []`) e il figlio faccia `counter.append(1)`. Il padre vedrà la lista vuota o piena? Prima di eseguire, scrivete la vostra previsione.

### 🔑 Cosa ricordare

- Ogni processo ha la propria memoria: le modifiche del figlio non arrivano al padre, e viceversa.
- Vale per le variabili globali, per quelle locali e per gli argomenti passati.
- Per scambiare dati servono meccanismi appositi (code e pipe: prossima lezione).

#### Riflessione 🐙

*Condividere un punto di partenza non significa condividere il futuro: ognuno scrive la sua storia.*

<a id="cap11-IT"></a>

## 🛠️ Capitolo 11: trappole, errori e strumenti di diagnosi

### 🪤 Gli errori più comuni

Chi scrive codice con i processi inciampa quasi sempre negli stessi cinque punti. Imparare a riconoscerli vi farà risparmiare ore.

| ❌ Sintomo | 🔎 Causa probabile | 🩹 Rimedio |
|---|---|---|
| `ImportError` su `fork` oppure `AttributeError: module 'os' has no attribute 'fork'` | State usando `os.fork` su Windows | Provate su Linux o macOS (o su [webvm.io](https://www.webvm.io)), oppure usate `multiprocessing` |
| `RuntimeError` che parla di "bootstrapping phase" | Manca il guardiano `if __name__ == '__main__'` | Mettete creazione e `start()` dentro il guardiano (Capitolo 7) |
| `TypeError: task() takes ... but 6 were given` | Avete scritto `args=('ananas')` senza la virgola | Scrivete `args=('ananas',)` |
| "Tutti finiti!" compare troppo presto | Mancano i `join()` | Aggiungeteli dopo aver avviato tutti i processi (Capitolo 8) |
| Il programma sembra durare il triplo del previsto | Avete alternato `start()` e `join()` | Prima tutti gli `start()`, poi tutti i `join()` |
| `p.pid` vale `None` | Lo leggete prima di `start()` | Leggetelo dopo `start()` |
| Stampe mescolate in ordine diverso a ogni lancio | Nessun errore: i processi sono concorrenti | È normale, non si risolve ma si impara a convivere |

Il terzo sintomo merita una spiegazione. `('ananas')` è semplicemente la stringa `'ananas'` tra parentesi, mentre `('ananas',)` è una tupla con un elemento. Se passate la stringa, Python la tratta come una sequenza di sei caratteri, quindi prova a chiamare `task` con sei argomenti.

### 🔍 Come guardare i processi dall'esterno

Mentre il vostro programma gira (usate `sleep` per avere il tempo di guardare!), potete osservarlo da un altro terminale. Anche qui, poche differenze davvero importanti tra sistemi:

| 🖥️ Sistema | 🛠️ Strumento | 📝 Cosa vi mostra |
|---|---|---|
| Linux, macOS | `ps -ef` | Tutti i processi con PID e PPID |
| Linux, macOS | `pstree -p` | L'albero genealogico (se installato) |
| Linux, macOS | `top` oppure `htop` | I processi in tempo reale e il loro stato |
| Windows | Gestione attività | I processi e il loro consumo |
| Windows | `tasklist` | L'elenco da terminale |

Un'abitudine utile: filtrare per nome, ad esempio `ps -ef | grep python`, e confrontare la colonna PID con quella PPID. Vedrete subito chi è padre di chi, ritrovando l'albero del Capitolo 1.

### 🕵️ Il metodo del detective

Quando un programma con i processi si comporta in modo strano, seguite questo percorso:

```mermaid
flowchart TD
	A["🐛 Comportamento strano"] --> B{"🖥️ Stai usando os.fork su Windows?"}
	B -->|"Sì"| C["🔁 Cambia sistema o passa a multiprocessing"]
	B -->|"No"| D{"🛡️ Esiste il guardiano main?"}
	D -->|"No"| E["➕ Aggiungilo"]
	D -->|"Sì"| F{"⏳ I join sono dopo tutti gli start?"}
	F -->|"No"| G["🔧 Riordina start e join"]
	F -->|"Sì"| H["👀 Stampa i PID e guarda con ps"]
```

### 🔑 Cosa ricordare

- La maggior parte dei bug sui processi viene da: sistema sbagliato, guardiano mancante, virgola dimenticata, `join` assenti o fuori posto.
- `ps`, `top` e Gestione attività sono i vostri occhi esterni.
- L'ordine imprevedibile delle stampe non è un bug.

#### Riflessione 🎻

*Un buon programmatore non è chi non sbaglia mai, ma chi riconosce l'errore al primo sguardo.*

<a id="cap12-IT"></a>

## 🏁 Capitolo 12: la versione 2.0 di main.py

### 🏗️ Mettiamo tutto insieme

Ora che avete tutti i pezzi, costruiamo una versione più matura di [main.py](./main.py) che applica quello che avete imparato. Non sostituisce il vostro file: è un'evoluzione da provare in un file a parte.

```python
from multiprocessing import Process
from time import sleep, perf_counter

def task(name: str = 'fruit', rounds: int = 5):
	for i in range(rounds):
		print(f"{name}: {i}")
		sleep(1)
	print(f"{name} has finished!")

if __name__ == '__main__':	# il guardiano, sempre
	start = perf_counter()
	names = ['ananas', 'banana', 'cherry']
	processes = [Process(target=task, args=(name, 5)) for name in names]

	for p in processes:	# prima li avvio tutti...
		p.start()
	for p in processes:	# ...poi li aspetto tutti
		p.join()

	elapsed = perf_counter() - start
	print(f"All done in {elapsed:.1f}s")	# circa 5 secondi, non 15
	print([p.exitcode for p in processes])	# [0, 0, 0] se è andato tutto bene
```

### 🔍 Cosa c'è di nuovo rispetto all'originale

- 🔁 **Una lista di processi** al posto di `p1`, `p2`, `p3`: aggiungere un quarto frutto significa aggiungere una parola alla lista, non copiare tre righe.
- 🚀 **Due cicli separati**, uno per gli `start()` e uno per i `join()`: la regola del Capitolo 8 in due righe.
- ⏱️ **Un cronometro** (`perf_counter`) che dimostra il punto chiave: tre processi da 5 secondi durano circa 5 secondi in totale, non 15.
- ✅ **I codici di uscita**: `exitcode` vale `0` se il figlio è terminato senza errori.
- 🎚️ Un parametro `rounds` per accorciare l'esperimento, perché aspettare 20 secondi a ogni prova stanca presto.

Un possibile output (l'ordine dei frutti cambia a ogni lancio):

```text
ananas: 0
banana: 0
cherry: 0
ananas: 1
cherry: 1
banana: 1
...
ananas has finished!
banana has finished!
cherry has finished!
All done in 5.1s
[0, 0, 0]
```

### 🧪 Sfida finale

Aggiungete una riga a `task` che sollevi un errore di proposito per uno solo dei frutti, ad esempio `raise ValueError("boom")` quando `name == 'banana'`. Prima di lanciare rispondete: cosa vedrete in `exitcode`? Il padre si accorge dell'errore? Poi eseguite e confrontate. Spoiler: la risposta racconta molto su come i processi comunicano... e su quanto poco. 😉

### ✅ La checklist del programmatore di processi

1. 🛡️ Ho messo la creazione dei processi dentro `if __name__ == '__main__':`?
2. 🌍 Sto usando lo strumento giusto per il sistema (`multiprocessing` se devo girare anche su Windows)?
3. 🚀 Ho fatto prima tutti gli `start()` e solo dopo i `join()`?
4. 📦 Gli `args` sono una tupla (virgola compresa)?
5. 🅿️ Ho previsto il caso in cui creare un processo fallisca?
6. 🔒 Non sto contando sul fatto che il figlio modifichi le variabili del padre?

#### Riflessione 🦩

*Mettere ordine nei pezzi che già conoscete è metà del lavoro di chi scrive codice serio.*

<a id="finale-IT"></a>

## 🎯 Considerazioni finali

### 🔁 Cosa vi portate a casa

Siete partiti da `fork()` in C e siete arrivati a gestire processi in Python con due strade diverse. Ripassiamo l'essenziale, come i titoli di coda di un video:

- 🧠 Un **processo** è un programma in esecuzione, con PID, memoria propria e uno stato.
- 🚦 Gli stati base sono **New, Ready, Running, Waiting, Terminated**, più i casi particolari di zombie e orfano.
- 🧬 `os.fork()` è il fratello Unix-only di `fork()` in C, con una differenza: l'errore è un'eccezione, non un `-1`.
- 🌍 `multiprocessing.Process` è la via portabile: si indica un `target`, si fa `start()` e si fa `join()`.
- 🛡️ Il guardiano `if __name__ == '__main__'` è obbligatorio quando il figlio rilegge il file.
- 🔒 Ogni processo ha la sua memoria: per parlare servono canali appositi.

### 🔮 Nella prossima puntata

Avete notato quante volte, in questa guida, abbiamo detto "ne parleremo la prossima lezione"? Ecco la lista dei prossimi episodi:

- 🧵 **I thread**: processi "leggeri" che condividono la memoria (e portano con sé guai nuovi, e qualche sorpresa tutta pythonica).
- 📬 **Code e pipe**: i canali per far dialogare i processi senza litigare.
- 🧰 **Squadre di processi già pronte**, per non dover scrivere a mano i cicli di `start()` e `join()`.

Fino ad allora, il compito è semplice e divertente: prendete i tre file, lanciateli, rompeteli, riparateli. Il modo migliore per capire un processo è guardarlo vivere (e morire). 😄

> 🎮 Ricordate: nei videogiochi si impara a forza di morire e ricominciare. Con i processi vale lo stesso, solo che il game over qui si chiama `Ctrl+C`.

Alla prossima! 🚀

<a id="mappa-IT"></a>

## 🗺️ Mappa dei concetti

```mermaid
mindmap
	root((🍴 Processi in Python))
		🧠 Concetti
			Programma contro processo
			PID e PPID
			Memoria separata
		🚦 Stati
			New
			Ready
			Running
			Waiting
			Terminated
		🌱 Creazione
			🧬 fork in C
				tre rami
			🐍 os.fork
				solo Unix-like
				OSError al posto di meno uno
			🌍 multiprocessing
				target e args
				start
				guardiano main
		⏳ Attesa
			join
			wait e waitpid
			exitcode
		💀 Casi particolari
			Zombie
			Orfano
			Parcheggio pieno
		🔮 Prossimamente
			Thread
			Code e pipe
```

<a href="#top-IT">⬆️ Torna all'inizio</a>

<a href="#TOP">&utrif; top &utrif;</a>

## 🔗 Links
[![linkedin](https://img.shields.io/badge/linkedin-0A66C2?style=for-the-badge&logo=linkedin&logoColor=white)](https://www.linkedin.com/in/biagio-rosario-greco-77145774/)
[![twitter](https://img.shields.io/badge/twitter-1DA1F2?style=for-the-badge&logo=twitter&logoColor=white)](https://twitter.com/birg_81)
[![gmail](https://img.shields.io/badge/gmail-D14836?style=for-the-badge&logo=gmail&logoColor=white)](mailto:birg81@gmail.com)