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

# 🚀 Processes and Threads in Python: From C/Java/C# to Real Multitasking! 🐍⚡

> *Adding lanes to the highway is pointless if every car still has to squeeze through a single tollbooth... unless you know when to open new lanes and when to carpool the passengers!* 🛣️🚗💨

| 📋 Parameter | 📌 Detail | 💡 Why You Need to Know This |
| --- | --- | --- |
| 📖 **Reading Time** | About **40–55 minutes** in total (best enjoyed in chunks!) ⏳☕ | Grab a slice of pizza or a coffee: it's a guided marathon, not an obstacle course! 🍕☕ |
| 🛠️ **Tools** | Standard modules `threading`, `multiprocessing`, `os`, `time`, `queue` 📦🔧 | No messy external dependencies: all you need is your editor and a terminal! 🖥️ |

## 🗂️ Guide Index

* 🎬 [Introduction: Welcome to Real Multitasking!](#intro-EN)
* 1️⃣ [Chapter 1: From C/Java/C# to Python — What Really Changes?](#cap01-EN)
* 2️⃣ [Chapter 2: Processes vs Threads — Two Philosophies Head to Head](#cap02-EN)
* 3️⃣ [Chapter 3: `fork`, `spawn` and Operating Systems — Why the OS Calls the Shots](#cap03-EN)
* 4️⃣ [Chapter 4: `Thread`, `start()`, `join()` and `sleep()` — The Lifecycle on the Pitch](#cap04-EN)
* 5️⃣ [Chapter 5: Why Do Python Threads Feel "Slow"? (GIL vs Free-Threaded)](#cap05-EN)
* 6️⃣ [Chapter 6: `multiprocessing` in Python — Putting Every Core to Work](#cap06-EN)
* 7️⃣ [Chapter 7: Essential Synchronization — `Lock`, `Queue` and `Event` Without the Headache](#cap07-EN)
* 8️⃣ [Chapter 8: Picking the Right Weapon — Benchmarks, Gotchas and Best Practices](#cap08-EN)
* 🏁 [Final Thoughts: What to Take Home](#conclusioni-EN)
* 🧠 [Final Concept Map](#mappa-EN)

<a name="intro-EN"></a>

## 🎬 Introduction: Welcome to Real Multitasking!

Hi everyone, and welcome to this guide! 👋 If you're here, you've probably already written programs in **C**, **Java** or **C#**, you've already wrestled with a stray semicolon or curly brace, you know **Object-Oriented Programming** (classes, methods, instances, encapsulation) 🧱 and in **C** you may even have called `fork()` to split a process in two and see what happened in the terminal! 🖥️✨

Now comes the fun part: **how do you do all of this in Python?** 🤔 Many students think that moving from C or Java/C# to Python is like going from a Formula 1 car to an electric scooter. In reality, when it comes to **processes and threads**, Python plays by its own rules, has some clever shortcuts and a few surprises that make you do a double take at first! 👀⚡

Picture hosting a night with friends at your place: 🍕🎮

* One friend is making pizzas in the kitchen 🔥🍕
* Another is setting up the tournament on the couch with two controllers 🎮🕹️
* A third is watching who rings the doorbell and managing the music playlist 🔔🎶

If you try to do it all yourself, sprinting back and forth, you burn the pizza and lose the match! If instead you split the tasks well — or put several hands on the same table — everything runs much more smoothly. In computing, **processes** and **threads** are exactly how our program organizes its work! 🧩

In this guide we'll walk together, step by step, using what you already know about **C**, **Java** and **C#** as a springboard 🏊‍♂️. We won't write an endless treatise on operating systems, but we'll give you everything you need to **read, understand and write concurrent Python code with confidence**! 💪🐍

<a name="cap01-EN"></a>

## 1️⃣ Chapter 1: From C/Java/C# to Python — What Really Changes?

When you land in Python coming from **C**, **Java** or **C#**, the first feeling is lightness: no type declarations scribbled everywhere, no mandatory `main()` with ten keywords in front of it, and a clean syntax that reads almost like English. 📝✨ But under the hood, how does the way you think about code change?

### 🧩 The OOP You Already Know Feels at Home in Python

In **Java** and **C#** you live and breathe classes: nearly everything is an object, methods live inside a class, and inheritance or interfaces drive the design. In **C**, OOP doesn't exist natively, but you're used to `struct`s and function pointers to bundle data and behavior together. 📦🔧

In Python, **Object-Oriented Programming** is **first-class**: 📦🐍

* Every variable, function, module or class is an **object** in memory 🧠
* No curly braces `{}` needed: indentation defines code blocks 📐
* When you create a `Thread` or a `Process` in Python, you're literally **instantiating an object** (or inheriting from a class), just like you do in Java or C#! 🏗️

### ⚖️ Quick Comparison: C vs Java/C# vs Python (General Approach)

| 🔍 Aspect | 🛠️ C | ☕/♯ Java & C# | 🐍 Python 3.15 |
| --- | --- | --- | --- |
| **Memory control** | Manual (`malloc` / `free`), explicit pointers 🎯 | Managed by the runtime and the Garbage Collector 🗑️ | Managed by the Python runtime, everything is an object 🧠 |
| **Writing code** | Compiled, very explicit and close to the hardware ⚙️ | Compiled to bytecode/IL + JIT / runtime ⚡ | Interpreted, concise syntax, high readability 📖 |
| **Process creation** | POSIX `fork()`, `exec*()`, `waitpid()` / OS APIs 🔀 | Process API (`ProcessBuilder` / `Process`) 📦 | `multiprocessing` module (`Process`, `Pool`) 🐣 |
| **Threads** | `pthread` (external/POSIX library) 🧵 | Native `Thread` / `Task` classes in the runtime 🧵 | `threading` module (`Thread`) 🧵 |

### 🚗 Practical Example: A Drive on a Mountain Road

Picture a road trip with friends on a mountain road: 🏔️🚙

* In **C** you're driving a manual car with zero electronic aids: total control over gears, clutch and steering, but if you grind a gear or forget a pointer... *crunch*! 💥
* In **Java** or **C#** you're driving a modern car with an automatic gearbox and electronic safety nets: comfy, fast, well-engineered, with strict rules ⚙️✨
* In **Python** you're driving a nimble car with a super-friendly GPS: you get to the point fast and write code in a hurry, but you have to know when the road narrows to a single lane or when it's smarter to swap cars! 🗺️🚗

```python
# Simple class and method in Python: feels a lot like Java/C#, but without mandatory types
class RaceCar:
	def __init__(self, driver: str, lap_time: float):
		# Instance attribute assigned to the current object
		self.driver = driver
		self.lap_time = lap_time

	def announce(self) -> None:
		# Prints a formatted message using an f-string
		print(f"Driver {self.driver} completed lap in {self.lap_time:.2f}s")

if __name__ == "__main__":
	# Let's create two instances of the RaceCar class
	car_one = RaceCar("Alex", 42.50)
	car_two = RaceCar("Sam", 41.85)
	car_one.announce()
	car_two.announce()
```

### ⚠️ Two C/Java/C# Habits to Adjust Right Away

1. **No magic automatic `main()`:** in Python the entry point is the top level of the file, and the `if __name__ == "__main__":` guard becomes **essential** when we work with processes! 🛡️
2. **Passing object references:** in Python, variables are references to objects; understanding what gets shared and what gets copied between one process and another is the secret to not running a mystery bug factory! 🔍

#### Reflection 🧭

*Every new language changes the outfit but not the logic: if you already know how to structure a problem in C, Java or C#, you already have the compass you need to find your way around Python.*


<a name="cap02-EN"></a>

## 2️⃣ Chapter 2: Processes vs Threads — Two Philosophies Head to Head

Here we are at the heart of the matter! ❤️‍🔥 If you've already used `fork()` in **C** and seen `Thread` in **Java** and **C#**, you already know a program can split into multiple lines of execution.
But **processes** and **threads** are not the same thing:
they play by very different rules for memory, isolation and communication! 🧠⚔️

### 🍕 Real Life: Separate Kitchens vs the Same Workbench

Imagine cooking dinner for a group of friends: 🍝🍕

* **Processes are like separate kitchens:** each kitchen has its own fridge, its own stove, its own knives and its own countertop. If a pot hits the floor in one kitchen, the other kitchen stays clean and keeps running! But if you need to pass a tray of lasagna from one kitchen to the other, you have to walk it down the hallway and hand it over explicitly. 🧑‍🍳🍳
* **Threads are like several cooks in the same kitchen:** they all work at the same counter and dip into the same ingredients. Passing the salt or checking a recipe on the tablet is instant, but if two cooks reach for the same knife at the same instant... watch out for cuts and misunderstandings! 🔪🧄

```mermaid
flowchart TD
	OS["🖥️ Operating System"] --> P1["📦 Process A<br/>Private memory space"]
	OS --> P2["📦 Process B<br/>Private memory space"]
	P1 --> T1["🧵 Thread A1<br/>Own stack"]
	P1 --> T2["🧵 Thread A2<br/>Own stack"]
	P2 --> T3["🧵 Thread B1<br/>Own stack"]
```

### 🔬 What Do They Share and What Do They Keep Separate?

In **C**, when you call `fork()`, the child process gets a logical copy of the parent's address space (with *copy-on-write* on modern systems), while threads created with `pthread` share the process's global space but each has its own call stack. In **Python**, with `multiprocessing.Process` and `threading.Thread`, the basic logic stays the same, but it's wrapped in Python objects! 🐍📦

| 🔑 Feature | 📦 Process (`multiprocessing.Process`) | 🧵 Thread (`threading.Thread`) |
| --- | --- | --- |
| **Heap memory / global variables** | **Separate** for each process (copy/isolation) 🛡️ | **Shared** among all threads of the same process 🤝 |
| **Execution stack** | Each process has its own independent stack 📚 | Each thread has its own stack inside the same process 📖 |
| **Creation cost** | Higher (new address space / possibly a new interpreter) 🐢➡️🚀 | Lower (born inside an already running process) ⚡ |
| **Impact of a serious crash** | If one process crashes, the others stay alive (usually) 🛟 | A fatal error in the process can take down all the threads 💥 |
| **Communication between workers** | Needs an explicit channel (`Queue`, `Pipe`, shared memory) 📬 | Direct access to objects in memory (handle with care!) 🔗 |

### 🔍 Let's Look at the Code of `main.py` Right Away!

If you open the file [main.py](./main.py) in the current folder, you'll find a crystal-clear example with three threads working in the **same process**! 👀👇

```python
from os import getpid
from time import sleep
from threading import Thread

def task(name: str = 'fruit'):
	for i in range(20):
		print(f"{name}: {i}")
		sleep(1)
	print(f'{name} has finished!')

if __name__ == '__main__':
	t1 = Thread(target= task, args= ('papaya',))		# 🥭
	t2 = Thread(target= task, args= ('durian',))		# 🍈
	t3 = Thread(target= task, args= ('pomelo',))		# 🍊

	t1.start()
	t2.start()
	t3.start()
```

Look at what's going on here! 🎯

We create three `Thread` objects (`t1`, `t2`, `t3`) that all run the same `task` function, but with different arguments (`'papaya'`, `'durian'`, `'pomelo'`). All three live **inside the same process**! If you printed `getpid()` inside `task`, you'd always see the same **PID** (*Process ID*), while each thread has its own identity (`ident` / `native_id`) and its own `name`. 🆔🧵

### 🎮 Second Example: An Online Game Lobby

Think of a multiplayer game server: 🎮🌐

* A **process** can handle an isolated game room (or a separate service like authentication or saving matches), so if one room goes haywire it doesn't take the whole server down. 🛡️
* Inside a process, various **threads** can wait for network connections, send position updates or read files without blocking the entire application. 🌐📡

```python
from threading import Thread
from time import sleep

def monitor_ping(player_name: str, interval: float) -> None:
	# Simulate the periodic latency check of a player
	for tick in range(3):
		print(f"[{player_name}] Ping check #{tick + 1} on active session")
		sleep(interval)

if __name__ == "__main__":
	# Two threads monitoring two players at the same time
	ping_player_one = Thread(target=monitor_ping, args=("PlayerOne", 0.4,))
	ping_player_two = Thread(target=monitor_ping, args=("PlayerTwo", 0.6,))

	ping_player_one.start()
	ping_player_two.start()

	ping_player_one.join()
	ping_player_two.join()
	print("All ping monitors finished cleanly!")
```

### ⚠️ Similarities and Differences Compared to C, Java and C#

* **`fork()` in C vs Python `Process`:** in C, `fork()` clones the process and returns a different value to the parent (`> 0`) and the child (`0`), forcing you to write an `if (pid == 0)` to split the branches. In Python, you just hand the `target` function straight to the `Process` object, which makes the code far more readable and object-oriented! 🧩
* **Java/C# vs Python `Thread`:** in Java you extend `Thread` or implement `Runnable`, in C# you use `Thread` or `Task`. In Python you can either pass `target=my_function` or subclass `Thread` and override `run()`! 🏗️

#### Reflection 🪫

*Having more workers doesn't automatically mean running twice as fast: it means knowing whether you need isolation between kitchens or sharing at the same workbench.*

<a name="cap03-EN"></a>

## 3️⃣ Chapter 3: `fork`, `spawn` and Operating Systems — Why the OS Calls the Shots

If you've written programs with `fork()` in **C**, you've already seen the operating system step onto the stage like a true orchestra conductor! 🎼🖥️ But in **Python**, the way a new process is born isn't always the same across operating systems: it changes depending on whether you use **`fork`**, **`spawn`** (or `forkserver` on Unix-like systems). 🌍⚙️

### 🖥️ Why Does the Operating System Change the Rules of the Game?

Windows, macOS and Linux have different histories, memory architectures and security models. When you ask Python to create a new process with `multiprocessing`, the module picks a **start method** suited to the platform or to whatever you've configured! 🛠️

```mermaid
sequenceDiagram
	autonumber
	participant Main as 🐍 Parent Process
	participant OS as 🖥️ Operating System
	participant Child as 🐣 Child Process

	Main->>OS: Requests new process (start)
	alt fork method (typical Unix/Linux)
		OS->>Child: Clones the parent's address space
		Child-->>Main: Starts right at the fork point with copied state
	else spawn method (Windows / macOS / explicit)
		OS->>Child: Launches a new Python interpreter
		Child->>Child: Re-imports the main module and target
		Child-->>Main: Runs the target function in the new interpreter
	end
```

### 🔀 `fork`: The Quick Photocopy (Very Familiar If You Come from C)

If you come from **C**, `fork()` already rings a bell: the operating system creates a new process (the child) from an existing one (the parent). ⚡📋

* **Pros of `fork`:** it's often **fast to start**, because it doesn't have to boot a brand-new Python interpreter from scratch or re-import all the modules. 🚀
* **Risks of `fork`:** if the parent process has already started **threads** or is holding open file descriptors, locks or connections, cloning the process midway can leave the child with a lock already held by a thread that, in the child... doesn't exist anymore! 🔒👻 *Deadlock* guaranteed if you're not careful!

### 🐣 `spawn`: Clear the Table and Boot a Fresh Interpreter

With **`spawn`**, the operating system doesn't just clone the existing process in place: it launches a **brand-new, clean Python process**, loads the interpreter, imports the needed module and runs the target function (`target`). 🌱🖥️

* **Why does it exist?** On **Windows** there's no POSIX-style `fork()`, and on **macOS** `spawn` became the default method to avoid problems with system frameworks and multi-threaded applications. 🍎🪟
* **What must you always remember?** When you use `spawn` (or you're on Windows/macOS), the new process re-runs the module's top-level code during import. Without `if __name__ == "__main__":`, the child process could keep spawning more children forever, like a photocopier gone rogue! 🖨️🔁

### 📊 Comparing Operating Systems and Start Methods

| 💻 Operating System | 🌟 Historical/Common Default Method | ⚖️ Practical Traits | 🛡️ Golden Rule |
| ---: | --- | --- | --- |
| **Linux** | Often `fork` (but `spawn` is increasingly recommended in multi-threaded code) | `fork` is fast, `spawn` is safer with threads | Always use `if __name__ == "__main__":` |
| **macOS** | `spawn` | Avoids stability issues tied to `fork` on macOS | Always protect the entry point |
| **Windows** | `spawn` | Doesn't use POSIX `fork`; launches a new Python process | `if __name__ == "__main__":` is mandatory |

### 🍕 Real-Life Example: Opening a New Pizzeria vs Cloning a Pizza Chef

Imagine you run a pizzeria: 🍕👨‍🍳

* Doing a **`fork`** is like taking an exact snapshot of the pizza counter at one precise instant and instantly opening an identical counter right next to it: lightning fast, but if a peel was stuck halfway into the oven at that moment, the other counter inherits that situation too! 📉
* Doing a **`spawn`** is like opening a new shop on another street, lighting the oven from scratch, prepping clean dough and only then starting to bake: it takes a few extra seconds to get going, but the environment is fresh, tidy and free of inherited dirty state! 🏪🔥

```python
import multiprocessing as mp
import os

def show_process_info(worker_label: str) -> None:
	# Show the PID of the current process and the PID of the parent process
	print(f"[{worker_label}] PID={os.getpid()} | PPID={os.getppid()} | StartMethod={mp.get_start_method()}")

if __name__ == "__main__":
	# Explicitly set 'spawn' for consistent and safe behavior
	mp.set_start_method("spawn", force=True)
	show_process_info("MainProcess")

	worker = mp.Process(target=show_process_info, args=("SpawnWorker",))
	worker.start()
	worker.join()
```

### 🧪 A Little Brain Teaser (1 Minute of Thinking)

Try to picture this: you're writing a small script on **Windows** or **macOS** with `mp.Process(target=compute_square, args=(4,))`, but you **forget** `if __name__ == "__main__":` and put `mp.Process(...).start()` straight at the top level of the file. What happens when the child process starts with `spawn`? 🤔

*(Answer: the child process imports the file to find `compute_square`, runs the top-level code again, creates another child, which re-imports the file, and so on until you hit a recursion/spawn error or run out of resources! 💥)*

#### Reflection 🛸

*The operating system decides how processes are born: knowing the difference between cloning an existing environment and starting a clean one saves you from bugs that seem to vanish on one computer and blow up on another.*


<a name="cap04-EN"></a>

## 4️⃣ Chapter 4: `Thread`, `start()`, `join()` and `sleep()` — The Lifecycle on the Pitch

Now let's hit the practical ground! 👟🏟️ If in **Java** you've called `.start()` and `.join()` on a `Thread`, or in **C#** you've launched a `Thread` and called `.Join()`, the tune here will sound familiar right away — just with a few nuances to catch on the fly! 🎶🐍

### 🔄 The Main States of a Thread in Python

A `Thread` object doesn't start running the moment you instantiate it: first it's born as an "engine ready in the pit lane", then it's fired up with `start()`, does its job (maybe pausing for a moment with `sleep()` or waiting on something) and finally finishes! 🏎️💨

```mermaid
stateDiagram-v2
	[*] --> Created : Thread(target=...)
	Created --> Started : start()
	Started --> Paused : sleep(seconds) / I/O wait
	Paused --> Started : time elapsed / event ready
	Started --> Finished : target function ends
	Finished --> [*]
```

### 🔍 Let's Break Down `main.py` Line by Line!

Let's take another look at the file [main.py](./main.py) you attached: 👀📄

```python
from os import getpid
from time import sleep
from threading import Thread

def task(name: str = 'fruit'):
	for i in range(20):
		print(f"{name}: {i}")
		sleep(1)
	print(f'{name} has finished!')

if __name__ == '__main__':
	t1 = Thread(target= task, args= ('papaya',))		# 🥭
	t2 = Thread(target= task, args= ('durian',))		# 🍈
	t3 = Thread(target= task, args= ('pomelo',))		# 🍊

	t1.start()
	t2.start()
	t3.start()

	print(
f'''
PID: {getpid()}\tNAME: {t1.name}\tTID: {t1.ident}\tNative: {t1.native_id}
PID: {getpid()}\tNAME: {t2.name}\tTID: {t2.ident}\tNative: {t2.native_id}
PID: {getpid()}\tNAME: {t3.name}\tTID: {t3.ident}\tNative: {t3.native_id}
'''
	)

	# Wait for all threads to finish
	#t1.join()
	#t2.join()
	#t3.join()
```

Look at how many interesting details this little script is hiding! 🕵️‍♂️✨

1. **Creation vs Start (`Thread(...)` vs `.start()`):** when you write `t1 = Thread(target=task, args=('papaya',))`, the object exists but `task` hasn't kicked off yet. Important gotcha: `args` is a **tuple** (`('papaya',)`)! If you forget the comma with a single argument, Python doesn't build a tuple and you're in for some weird errors! ⚠️
2. **Identifiers (`PID`, `name`, `ident`, `native_id`):**
* `getpid()` always prints the same **PID** because all three threads belong to the same process. 🆔
* `t1.name` is the thread's name (for example `Thread-1 (task)` or a name you can assign yourself). 🏷️
* `t1.ident` is the thread's identifier inside the `threading` module (heads-up: before you call `start()`, `ident` is `None`!). 🔢
* `t1.native_id` is the native ID the operating system assigned to the thread. 🖥️

3. **The commented-out `# t1.join()` lines!** Check out what's going on in [main.py](./main.py): in the original code the three `join()` calls are commented out! If the main thread finishes before the non-daemon threads, Python still waits for the non-daemon threads before shutting down the process, **but** if after the print you wanted a final recap (something like `"All the fruits are ready!"`), without `join()` that recap would fire immediately, **before** the threads have finished! ⏳🍉

### ⏱️ What Does `sleep(1)` Really Do?

When a thread calls `sleep(1)`, it doesn't freeze the whole computer in an empty loop: it tells the operating system *"Hey, put me on hold for about a second, run somebody else in the meantime!"* 😴💤

Think about when you're gaming on your console and you pause the game to go grab a glass of water: 🥤🎮 you don't switch off the room, you just make space for something else while the moment passes. In code, `sleep()` releases the CPU while waiting, letting the other threads print their messages in what looks like near-parallel!

### 🎮 Bonus Example: Countdown for a Football Match or a Race

Let's look at a compact example where `start()`, `sleep()` and `join()` work together in an orderly way: ⚽⏱️

```python
from threading import Thread
from time import sleep

def countdown(team_name: str, seconds: int) -> None:
	# Repeats the countdown, waiting one second between each step
	for remaining in range(seconds, 0, -1):
		print(f"[{team_name}] Kickoff check in {remaining}...")
		sleep(1)
	print(f"[{team_name}] Ready on the pitch!")

if __name__ == "__main__":
	# Start two threads for two teams finishing their warm-up
	home_thread = Thread(target=countdown, args=("Team Alpha", 3), name="AlphaWarmup")
	away_thread = Thread(target=countdown, args=("Team Beta", 2), name="BetaWarmup")

	home_thread.start()
	away_thread.start()

	# We wait for both threads to finish before blowing the whistle
	home_thread.join()
	away_thread.join()
	print("Referee whistle: match begins!")
```

### 💡 Quick Comparison: `Thread` in Python vs Java and C#

| 🧩 Concept | ☕ Java (`java.lang.Thread`) | ♯ C# (`System.Threading.Thread`) | 🐍 Python (`threading.Thread`) |
| --- | --- | --- | --- |
| **Starting execution** | `t.start()` | `t.Start()` | `t.start()` |
| **Waiting for completion** | `t.join()` | `t.Join()` | `t.join()` |
| **Temporary pause** | `Thread.sleep(ms)` | `Thread.Sleep(ms)` | `time.sleep(sec)` |
| **Passing arguments** | Class fields / `Runnable` | `ParameterizedThreadStart` / lambda | `args=(...)` or `kwargs={...}` |

#### Reflection 🎯

*Starting a thread with `start()` sets the work in motion, but it's `join()` that lets you synchronize the finish line instead of running around blindly.*

<a name="cap05-EN"></a>

## 5️⃣ Chapter 5: Why Do Python Threads Feel "Slow"? (GIL vs Free-Threaded)

And here's the question that throws almost everyone off when they arrive from **C**, **Java** or **C#**! 🤯 *"Wait a second... I've got a CPU with 8 or 16 cores, I spun up multiple threads in Python, but when I run a heavy math calculation the total time barely drops. Why?!"* 🤔🔥

### 🐢 The Paradox of Heavy Computation with Threads

In **C**, **Java** or **C#**, if you have several cores available and you launch two threads doing heavy, independent number crunching, you often see the cores genuinely working in parallel on the hardware. In the classic **CPython** implementation (standard Python), though, there's historically a mechanism called the **GIL** (*Global Interpreter Lock*)! 🔒🐍

In plain words, without weighing ourselves down with too many internals: the **GIL** is a global lock that lets **only one thread at a time** execute Python bytecode inside a single CPython process. 💡

```mermaid
flowchart LR
	subgraph SingleProcess["📦 Single CPython Process (with GIL)"]
		GIL["🔒 Only one thread runs bytecode at a time"]
		T1["🧵 Thread 1"] -.->|"waits for its turn"| GIL
		T2["🧵 Thread 2"] -.->|"waits for its turn"| GIL
	end
	GIL --> Core1["⚙️ CPU Core 1"]
	Core2["⚙️ CPU Core 2"] -.-x GIL
```

### 🍔 Real Life: A Single Pizza Chef Facing Three Ovens

Imagine you have **three ovens fired up** (your CPU cores), but **just one pizza chef** holding the peel (the thread that owns the GIL): 🍕👨‍🍳

* If the chef has to **knead and bake nonstop** (CPU-intensive work), having three ovens doesn't let them make three doughs in the same microsecond: they have to take turns! 🔄
* If instead the chef **slides a pizza into the oven and waits** while checking their phone or answering a message (**I/O** operations or `sleep`), then while waiting they can move on to another pizza! 📱⏳

That's why Python threads shine when there's **waiting** (network, files, `sleep`, external requests), while they struggle when there's **pure CPU computation** in traditional CPython! ⚡🐢

### 🔍 Let's Look at `main_test.py`!

Open [main_test.py](./main_test.py) among the attached files: it's the perfect example to get your hands on this behavior! 🧪📊

```python
from multiprocessing import Process
from threading import Thread
from time import time

def heavy_calculation():
	total = 0
	for i in range(50_000_000):
		total += i

if __name__ == '__main__':
	# 2. Test with Processes
	start_time = time()
	p1 = Process(target = heavy_calculation)
	p2 = Process(target = heavy_calculation)

	p1.start()
	p2.start()
	p1.join()
	p2.join()
	process_time = time() - start_time

	# Thread
	start_time = time()
	t1 = Thread(target = heavy_calculation)
	t2 = Thread(target = heavy_calculation)

	t1.start()
	t2.start()
	t1.join()
	t2.join()
	thread_time = time() - start_time

	print(
f'''
Processes: {process_time:.4f} sec.
Threads: {thread_time:.4f} sec.
ratio time: {process_time / thread_time :.2f}
''')
```

Check out what [main_test.py](./main_test.py) does: 🔬

1. It defines `heavy_calculation()`, a `50_000_000`-iteration loop that keeps the CPU busy adding up numbers. 🧮
2. First it creates and starts **two processes** (`p1` and `p2`), waits for both with `.join()` and measures `process_time`. 📦📦
3. Then it creates and starts **two threads** (`t1` and `t2`) on the same calculation, waits for them with `.join()` and measures `thread_time`. 🧵🧵
4. Finally it prints the two times and the `process_time / thread_time` ratio! 📈

With the **GIL enabled** on a multi-core machine, the two processes can run on separate cores, while the two threads in the same process fight over who gets to execute Python bytecode — so `process_time` often comes out clearly lower than `thread_time` (and the `process_time / thread_time` ratio drops below `1.00`)! 📉⚡

### 🔓 So What Changes with Free-Threaded (`no-GIL`) in Python 3.15?

Things in Python are evolving! 🚀 With **free-threaded** builds (often called `no-GIL` or `free-threaded Python`), the interpreter can run multiple Python threads in **true parallel** across multiple cores without that global lock! 🔓⚙️

* **With the GIL on (standard build):** on pure CPU work the threads take turns executing Python bytecode; processes remain the classic way to use multiple cores without GIL friction. 🔒
* **With free-threaded (`no-GIL`):** threads can scale better across multiple cores even on CPU workloads, but you need to pay even more attention to **shared-data safety** (because two threads can really touch data structures at the very same instant)! 🧩⚠️

### 📋 Recap: GIL vs Free-Threaded at a Glance

| 🔎 Aspect | 🔒 Standard CPython (With GIL) | 🔓 Free-Threaded CPython (`no-GIL`) |
| --- | --- | --- |
| **Multi-threaded bytecode execution** | Serialized by a global lock in the process | Multiple threads can run in parallel on multiple cores |
| **I/O / `sleep` workloads** | Threads do fine, waiting without blocking everything | Great here too, with careful state management |
| **Pure CPU-bound workloads** | Threads often don't scale across cores; processes are better | Threads can use multiple cores, but shared data needs care |
| **Complexity with shared data** | Softened by the global lock (but logical *race conditions* still exist!) | Demands rigorous synchronization discipline |

#### Reflection 🧲

*A thread isn't slow by magic: it's the way the interpreter coordinates access to cores and memory that decides whether you get real parallelism or just a fast baton pass.*

<a name="cap06-EN"></a>

## 6️⃣ Chapter 6: `multiprocessing` in Python — Putting Every Core to Work

If in the previous chapter you saw the limits of threads on heavy computation in traditional CPython, here comes the comeback! 💥 With the `multiprocessing` module you can make **multiple processes work in parallel**, truly tapping into more of your CPU's cores! 🖥️⚡

### 🚀 How Does `multiprocessing.Process` Work?

The interface of `multiprocessing.Process` was designed on purpose to look like `threading.Thread`! 🤝 If you already know how to use `Thread(target=..., args=...)`, `start()` and `join()`, you already know 80% of the job with `Process`!

```mermaid
flowchart TD
	Main["🐍 Main Process<br/>if __name__ == '__main__':"] --> P1["📦 Child Process 1<br/>heavy_calculation()"]
	Main --> P2["📦 Child Process 2<br/>heavy_calculation()"]
	P1 --> Wait["⏳ p1.join() and p2.join()"]
	P2 --> Wait
	Wait --> Done["🏁 All processes completed"]
```

### 🔍 Back to `main_test.py`: The Head-to-Head!

Let's look again at the block dedicated to processes in [main_test.py](./main_test.py): 👀📦

```python
from multiprocessing import Process
from threading import Thread
from time import time

def heavy_calculation():
	total = 0
	for i in range(50_000_000):
		total += i

if __name__ == '__main__':
	# 2. Test with Processes
	start_time = time()
	p1 = Process(target = heavy_calculation)
	p2 = Process(target = heavy_calculation)

	p1.start()
	p2.start()
	p1.join()
	p2.join()
	process_time = time() - start_time
```

What's going on here? 🎯

1. `p1` and `p2` are created as `Process` objects with `heavy_calculation` as the target. 📦
2. With `p1.start()` and `p2.start()` the operating system launches two distinct processes, each with its own memory space and its own interpreter/state. ⚙️
3. With `p1.join()` and `p2.join()` the main process waits for both to finish the `50_000_000`-iteration loop before computing `process_time = time() - start_time`! ⏱️

### 🕹️ Practical Example: Simulating Levels or Computing Scores in Parallel

Imagine a video game that needs to compute stats or simulate independent scenarios for two maps before loading the menu: 🎮🗺️

```python
from multiprocessing import Process
import os

def simulate_arena(arena_code: str, rounds: int) -> None:
	# Each process runs an independent simulation on its own core
	score_sum = 0
	for step in range(1, rounds + 1):
		score_sum += (step * 7) % 13
	print(f"[Arena {arena_code}] PID={os.getpid()} | Simulated checksum={score_sum}")

if __name__ == "__main__":
	# Start two parallel processes to simulate two arenas
	arena_a = Process(target=simulate_arena, args=("Alpha", 2_000_000))
	arena_b = Process(target=simulate_arena, args=("Omega", 2_000_000))

	arena_a.start()
	arena_b.start()

	arena_a.join()
	arena_b.join()
	print("All arenas simulated!")
```

### ⚠️ Heads-Up: Variables Don't Get Shared "by Magic" Between Processes!

If you come from **C** with `fork()` or from **Java/C#** with threads, it's super easy to fall into this gotcha: if you modify a global variable inside a `Process`, the parent process does **not** see the change in its own global variable, because processes have separate memory spaces! 🧠🚫

```python
from multiprocessing import Process

counter = 0

def increment_local_copy() -> None:
	global counter
	# Only modifies the local copy inside this child process
	counter += 10
	print(f"Inside child process: counter={counter}")

if __name__ == "__main__":
	proc = Process(target=increment_local_copy)
	proc.start()
	proc.join()
	# In the main process the global value stays 0!
	print(f"Inside main process: counter={counter}")
```

If you need to exchange data or results between processes, you need dedicated tools — which we'll see right away in the next chapter! 📦➡️📬

### 📋 Comparison: `fork()` in C vs `multiprocessing.Process` in Python

| 📌 Aspect | 🛠️ `fork()` in C | 🐍 `multiprocessing.Process` in Python |
| --- | --- | --- |
| **How the code is split** | Check on the return value (`pid == 0` vs `pid > 0`) | Explicitly passing `target` and `args` to the `Process` object |
| **Programming style** | Procedural / low-level with descriptors and pointers | Object-oriented, high-level and readable |
| **Waiting for the child** | `wait()` or `waitpid()` | `process.join()` |
| **Cross-OS portability** | Typical of the POSIX / Unix world | Supports `spawn`, `fork` and `forkserver` depending on OS/configuration |

#### Reflection 🛰️

*Isolating processes buys you stability and true multi-core parallelism, but it demands explicit channels whenever two separate worlds need to talk to each other.*


<a name="cap07-EN"></a>

## 7️⃣ Chapter 7: Essential Synchronization — `Lock`, `Queue` and `Event` Without the Headache

When several threads or several processes work at the same time, sooner or later a practical question pops up: **how do we keep them from stepping on each other's toes or losing data along the way?** 👣😅

If you've already programmed in **C**, **Java** or **C#**, you know the problem of *race conditions*: two workers reading and modifying the same resource in the same window of time produce unpredictable results! 🎲⚠️ In Python we have clear, concise tools: let's look at the three most useful in real life: **`Lock`**, **`Queue`** and **`Event`**. 🛠️✨

### 🔒 `Lock`: The Bathroom with the Key on the Door

Picture a party with friends and only one bathroom: 🚿🎉 If one person goes in at a time and locks the door, no chaos; if three walk in together... well, you get the picture! 😄

A **`Lock`** (in `threading.Lock` or `multiprocessing.Lock`) works exactly like that: it lets **only one worker at a time** enter a **critical section** (a block of code that touches a shared resource, like a counter or a file).

```python
from threading import Lock, Thread

shared_points = 0
points_lock = Lock()

def add_bonus_points(player_tag: str, hits: int) -> None:
	global shared_points
	for _ in range(hits):
		# Safely acquires the lock using the 'with' context
		with points_lock:
			shared_points += 1
	print(f"[{player_tag}] Finished adding {hits} points")

if __name__ == "__main__":
	t_left = Thread(target=add_bonus_points, args=("LeftPad", 50_000))
	t_right = Thread(target=add_bonus_points, args=("RightPad", 50_000))

	t_left.start()
	t_right.start()
	t_left.join()
	t_right.join()

	# Without the lock we could lose increments; with the lock we get 100000
	print(f"Final shared_points: {shared_points}")
```

### 📬 `Queue`: The Conveyor Belt Between Producers and Consumers

When you work with **multiple processes** (or with threads passing messages to each other), sharing global variables isn't enough or becomes risky. A **`Queue`** (`multiprocessing.Queue` for processes, `queue.Queue` for threads) is a **FIFO queue** (*First-In, First-Out*) that's ready out of the box for concurrency: one process drops an item in with `.put(...)` and another picks it up with `.get(...)`! 📦➡️📥

Think of a pizzeria: one process prepares the margherita pizzas and puts them on the heated shelf (`put`), while another process grabs them and slides them into the oven (`get`)! 🍕🔥

```python
from multiprocessing import Process, Queue

def bake_orders(order_queue: Queue) -> None:
	# Pulls orders from the queue until it receives the stop signal (None)
	while True:
		order = order_queue.get()
		if order is None:
			break
		print(f"[OvenProcess] Baking order: {order}")

if __name__ == "__main__":
	orders = Queue()
	oven = Process(target=bake_orders, args=(orders,))
	oven.start()

	for dish in ["Margherita", "Diavola", "Capricciosa"]:
		orders.put(dish)

	# 'None' sentinel to signal that there are no more orders
	orders.put(None)
	oven.join()
	print("All orders baked!")
```

### 🚦 `Event`: The Green Light to Get Everyone Going at Once

Sometimes you don't need to protect a variable or pass a queue of objects: you just need to **give a signal**! 🚩 With an **`Event`** (`threading.Event` or `multiprocessing.Event`), one or more workers can park themselves on `.wait()` until a coordinator calls `.set()`!

Imagine your friends lined up at the front door with their shoes tied, waiting for whoever has the keys to say *"Go, we're heading out!"* 👟🔑

```python
from threading import Event, Thread
from time import sleep

def racer(name: str, start_flag: Event) -> None:
	print(f"[{name}] Waiting for green light...")
	# Blocks the thread until start_flag becomes True
	start_flag.wait()
	print(f"[{name}] Go! Running lap!")

if __name__ == "__main__":
	green_light = Event()
	racers = [
		Thread(target=racer, args=("Runner1", green_light)),
		Thread(target=racer, args=("Runner2", green_light)),
	]

	for r in racers:
		r.start()

	sleep(1)
	print("Coordinator: green light ON!")
	green_light.set()

	for r in racers:
		r.join()
```

### 🧭 Quick Table: Which Tool Should You Use?

| 🧩 Tool | 🎯 Typical Use Case | Everyday Life Analogy |
| --- | --- | --- |
| **`Lock`** | Protecting exclusive access to a shared resource | Bathroom key during a party 🚿🔑 |
| **`Queue`** | Passing data or tasks in an orderly way between producers and consumers | Conveyor belt or kitchen pass-through window 🍕➡️ |
| **`Event`** | Waking up or unblocking workers waiting for a signal | Referee's whistle or the go-ahead to start 🚦 |

#### Reflection 🧭

*Synchronization tools aren't there to complicate your code: they're there to turn the chaos of many simultaneous workers into an orderly rhythm.*

<a name="cap08-EN"></a>

## 8️⃣ Chapter 8: Picking the Right Weapon — Benchmarks, Gotchas and Best Practices

We've reached the last technical chapter! 🎯 By now you've seen how `Thread` and `Process` work, why `fork` and `spawn` shuffle the deck across operating systems, why in standard CPython threads struggle with pure CPU computation compared to processes (with an eye on `free-threaded` / `no-GIL` in Python 3.15), and how `Lock`, `Queue` and `Event` bring order to the chaos! 🧩⚡

### 📊 How to Read a Benchmark Without Getting Fooled

When you run scripts like [main_test.py](./main_test.py), the numbers on your screen tell a very specific story, but they need to be read with a critical eye: 📉📈

* **Total time (`process_time` vs `thread_time`):** it measures how much time passes from launch to completion of all the workers (including creating the processes or threads and waiting for them with `.join()`). ⏱️
* **Time ratio (`ratio time`):** in [main_test.py](./main_test.py) you'll find `process_time / thread_time`. If the value is **less than `1.00`**, the processes finished the heavy computation in less time than the threads (typical in CPython with the GIL on CPU-bound work). If it's **greater than `1.00`**, the threads were faster (for example because the overhead of creating/starting processes weighed more on a job that was too short, or because the context was different). ⚖️
* **Workload size:** a tiny computation can be dominated by process startup time (especially with `spawn`), while a medium-to-large computation shows off the ability to scale across multiple cores! 🧪

```mermaid
flowchart TD
	Start["🎯 What kind of task do you need to run?"] --> Calc{"🧮 Heavy CPU computation<br/>(e.g. heavy_calculation)?"}
	Calc -->|"Yes (in CPython with GIL)"| Proc["📦 Pick multiprocessing.Process<br/>to use more cores"]
	Calc -->|"Yes (with free-threaded / no-GIL build)"| Eval["⚖️ Evaluate Thread or Process<br/>by measuring on your hardware"]
	Calc -->|"No: I/O waits, network, sleep,<br/>light coordination"| Thr["🧵 threading.Thread is often enough<br/>and lighter to start"]
```

### 🚗 Rule of Thumb: Sports Car or Little Van?

Think about picking a vehicle for a day out with friends: 🚘🚐

* If you need to carry **a bag with two sandwiches** to the end of the street (small task, or lots of waiting), firing up a giant van for each sandwich is a waste of startup time: a lightweight ride or a single well-planned trip is often enough! 🥪🛵
* If you need to haul **heavy loads across multiple lanes in parallel** (intensive computations on multiple cores), then having several independent processes is the choice that makes the difference! 📦🚛

### ⚠️ The 5 Most Common Gotchas (and How to Dodge Them!)

1. **Forgetting `if __name__ == "__main__":`:** when you use `multiprocessing` (especially with `spawn`, on Windows/macOS or for portability), always protect the process launch inside this block. 🛡️
2. **Forgetting `.join()` when you need to wait:** in [main.py](./main.py) the `join()` calls are commented out; remember that if the main thread/process must only move on after the children are done, `.join()` is essential. ⏳
3. **Passing a one-element tuple without the comma:** write `args=("papaya",)` and not `args=("papaya")` (which would pass a string iterated character by character!). 🔤⚠️
4. **Sharing global variables and expecting them to sync on their own:** between processes they aren't shared automatically, and between threads you need to watch out for *race conditions* (use `Lock`, `Queue` or `Event`). 🔒📦
5. **Never measuring on your own machine:** the number of cores, the operating system (`fork` vs `spawn`) and the Python build (with GIL or free-threaded) change the real-world results: always try it out with `time` or `perf_counter`! 📊🖥️

### 📋 Operational Recap for Writing Clean Code

| 🛠️ Situation | ✅ What to Do | ❌ What to Avoid |
| --- | --- | --- |
| **Launching processes in a script** | Put `Process(...).start()` inside `if __name__ == "__main__":` | Launching processes at module level without a guard |
| **Updating a shared variable** | Use `with lock:` or send messages through a `Queue` | Modifying shared state without coordination |
| **Waiting for completion before the recap** | Call `.join()` on threads and processes | Assuming the order or the end lines up with the main |
| **Performance comparison** | Repeat the test and watch the time ratio | Generalizing from a single run or from a different OS |

#### Reflection 🧰

*The best technique isn't the most complex one on paper: it's the one that stays readable, safe and measurable on the problem in front of you.*

<a name="conclusioni-EN"></a>

## 🏁 Final Thoughts: What to Take Home

Congrats on making it this far! 🎉 If you've read these chapters keeping in mind what you already know about **C**, **Java** and **C#**, you've taken a huge step: you're no longer "copying instructions by rote" in Python, you're **understanding what happens behind the scenes** between interpreter, processes, threads and operating system! 🧠✨

Remember these four pillars every time you open a new `.py` file: 🏛️

1. **Start from your fundamentals:** the OOP you use in Java and C#, and the process logic you saw in C, help you read the structure of `Thread` and `Process` in Python right away. 🧩
2. **Always tell isolation and sharing apart:** **processes** separate memory and help with multi-core computation; **threads** share the process's space and are lightweight, but they require attention to how the interpreter handles execution (`GIL` vs `free-threaded`). ⚖️
3. **Respect the operating system:** `fork` and `spawn` aren't abstract details; they affect startup, inherited state and the need for `if __name__ == "__main__":`. 🖥️
4. **Synchronize with simplicity:** `Lock`, `Queue` and `Event` are enough to solve most everyday needs without getting tangled up in overly heavy architectures. 🔒📬🚦

Keep experimenting by tweaking [main.py](./main.py) and [main_test.py](./main_test.py), changing iteration counts, adding `join()` where it's missing and watching what changes on your screen. That's how you become a confident, curious programmer! 🚀💻

<a name="mappa-EN"></a>

## 🧠 Final Concept Map

```mermaid
mindmap
	root(("🐍 Processes and Threads in Python"))
		("🎓 Foundations from C, Java and C#")
			("📦 OOP: classes, instances, methods")
			("🔀 fork() logic and native threads")
			("🛡️ Guard if __name__ == '__main__':")
		("⚖️ Processes vs Threads")
			("📦 Process: separate memory, more isolation")
			("🧵 Thread: shared memory, own stack")
			("⏱️ Lifecycle: start(), join(), sleep()")
		("🖥️ OS and Process Startup")
			("🔀 fork: fast cloning, watch out for threads")
			("🐣 spawn: fresh interpreter, safe on Windows/macOS")
		("⚡ Performance and Interpreter")
			("🔒 GIL: one bytecode thread at a time in standard CPython")
			("🔓 Free-threaded (no-GIL): multiple parallel threads on the cores")
			("🧮 CPU-bound vs I/O and waiting")
		("🧩 Essential Synchronization")
			("🔒 Lock: exclusive critical section")
			("📬 Queue: orderly producer/consumer exchange")
			("🚦 Event: go-ahead signal")
```

---

<a href="#IT"><img style="height:25px" src="https://em-content.zobj.net/thumbs/60/whatsapp/352/flag-italy_1f1ee-1f1f9.png" /></a>
🤍
<a href="#EN"><img style="height:25px" src="https://em-content.zobj.net/thumbs/60/whatsapp/352/flag-united-kingdom_1f1ec-1f1e7.png" /></a>

---

![🇮🇹](https://em-content.zobj.net/thumbs/60/whatsapp/352/flag-italy_1f1ee-1f1f9.png) <a name="IT"></A>

<!-- Italiano -->

# 🚀 Processi e Thread in Python: Dal C/Java/C# al Multitasking Reale! 🐍⚡

> *Non basta aggiungere corsie all'autostrada se tutte le auto devono passare da un solo casello... a meno che non sappiate quando aprire nuove corsie e quando far viaggiare i passeggeri insieme!* 🛣️🚗💨

| 📋 Parametro | 📌 Dettaglio | 💡 Perché Vi Serve Saperlo |
| --- | --- | --- |
| 📖 **Tempo di Lettura** | Circa **40–55 minuti** totali (ideale a blocchi!) ⏳☕ | Prendetevi una fetta di pizza o un caffè: è una maratona ragionata, non una corsa a ostacoli! 🍕☕ |
| 🛠️ **Strumenti** | Moduli standard `threading`, `multiprocessing`, `os`, `time`, `queue` 📦🔧 | Niente dipendenze esterne complicate: basta il vostro editor e un terminale! 🖥️ |

## 🗂️ Indice della Guida

* 🎬 [Introduzione: Benvenuti nel Multitasking Reale!](#intro-IT)
* 1️⃣ [Capitolo 1: Dal C/Java/C# a Python — Cosa Cambia Davvero?](#cap01-IT)
* 2️⃣ [Capitolo 2: Processi vs Thread — Due Filosofie a Confronto](#cap02-IT)
* 3️⃣ [Capitolo 3: `fork`, `spawn` e Sistemi Operativi — Perché l'OS Comanda](#cap03-IT)
* 4️⃣ [Capitolo 4: `Thread`, `start()`, `join()` e `sleep()` — Il Ciclo di Vita sul Campo](#cap04-IT)
* 5️⃣ [Capitolo 5: Perché i Thread in Python Sembrano "Lenti"? (GIL vs Free-Threaded)](#cap05-IT)
* 6️⃣ [Capitolo 6: `multiprocessing` in Python — Portare il Calcolo su Tutti i Core](#cap06-IT)
* 7️⃣ [Capitolo 7: Sincronizzazione Essenziale — `Lock`, `Queue` ed `Event` Senza Mal di Testa](#cap07-IT)
* 8️⃣ [Capitolo 8: Scegliere l'Arma Giusta — Benchmark, Trappole e Buone Pratiche](#cap08-IT)
* 🏁 [Considerazioni Finali: Cosa Portarvi a Casa](#conclusioni-IT)
* 🧠 [Mappa Finale dei Concetti](#mappa-IT)

<a name="intro-IT"></a>

## 🎬 Introduzione: Benvenuti nel Multitasking Reale!

Ciao a tutti e benvenuti in questa guida! 👋 Se siete qui, probabilmente avete già scritto programmi in **C**, **Java** o **C#**, avete già litigato con qualche punto e virgola o parentesi graffa di troppo, conoscete la **Programmazione Orientata agli Oggetti** (classi, metodi, istanze, incapsulamento) 🧱 e in **C** avete magari già chiamato `fork()` per sdoppiare un processo e vedere cosa succedeva sul terminale! 🖥️✨

Ora arriva il bello: **come si fa tutto questo in Python?** 🤔 Molti studenti pensano che passare dal C o da Java/C# a Python sia come passare da una Formula 1 a un monopattino elettrico. In realtà, quando si parla di **processi e thread**, Python ha regole sue, scorciatoie geniali e qualche sorpresa che all'inizio fa strabuzzare gli occhi! 👀⚡

Immaginate di organizzare una serata con gli amici a casa vostra: 🍕🎮

* Un amico sta preparando le pizze in cucina 🔥🍕
* Un altro sta configurando il torneo sul divano con due controller 🎮🕹️
* Un terzo sta controllando chi suona al citofono e gestendo la playlist musicale 🔔🎶

Se provate a fare tutto da soli correndo avanti e indietro, bruciate la pizza e perdete la partita! Se invece dividete bene i compiti — o affiancate più mani sullo stesso tavolo — tutto scorre molto meglio. In informatica, **processi** e **thread** sono proprio i modi con cui il nostro programma organizza il lavoro! 🧩

In questa guida cammineremo insieme, passo dopo passo, usando ciò che già sapete di **C**, **Java** e **C#** come trampolino di lancio 🏊‍♂️. Non faremo un trattato infinito sui sistemi operativi, ma vi daremo tutto ciò che serve per **leggere, capire e scrivere codice concorrente in Python con sicurezza**! 💪🐍

<a name="cap01-IT"></a>

## 1️⃣ Capitolo 1: Dal C/Java/C# a Python — Cosa Cambia Davvero?

Quando arrivate a Python venendo da **C**, **Java** o **C#**, la prima sensazione è di leggerezza: niente tipi scritti a mano ovunque, niente `main()` obbligatorio con dieci parole chiave prima, e una sintassi pulita che sembra quasi inglese. 📝✨ Ma sotto il cofano, come cambia il modo di pensare il codice?

### 🧩 La OOP che Già Conoscete Ritrova Casa in Python

In **Java** e **C#** vivete a pane e classi: quasi tutto è un oggetto, i metodi vivono dentro una classe e l'ereditarietà o le interfacce guidano il progetto. In **C**, invece, la OOP non esiste nativamente, ma siete abituati alle `struct` e ai puntatori a funzione per raggruppare dati e comportamenti. 📦🔧

In Python la **Programmazione Orientata agli Oggetti** è **di prima classe**: 📦🐍

* Ogni variabile, funzione, modulo o classe è un **oggetto** in memoria 🧠
* Non servono le parentesi graffe `{}`: l'indentazione definisce i blocchi di codice 📐
* Quando create un `Thread` o un `Process` in Python, state letteralmente **istanziando un oggetto** (o ereditando da una classe), proprio come fate in Java o C#! 🏗️

### ⚖️ Confronto Rapido: C vs Java/C# vs Python (Approccio Generale)

| 🔍 Aspetto | 🛠️ C | ☕/♯ Java & C# | 🐍 Python 3.15 |
| --- | --- | --- | --- |
| **Controllo memoria** | Manuale (`malloc` / `free`), puntatori espliciti 🎯 | Gestita da runtime e Garbage Collector 🗑️ | Gestita da runtime Python, tutto è oggetto 🧠 |
| **Scrittura codice** | Compilato, molto esplicito e vicino all'hardware ⚙️ | Compilato in bytecode/IL + JIT / runtime ⚡ | Interpretato, sintassi sintetica, leggibilità alta 📖 |
| **Creazione processi** | `fork()`, `exec*()`, `waitpid()` POSIX / API OS 🔀 | API di processo (`ProcessBuilder` / `Process`) 📦 | Modulo `multiprocessing` (`Process`, `Pool`) 🐣 |
| **Thread** | `pthread` (libreria esterna/POSIX) 🧵 | Classe `Thread` / `Task` nativi nel runtime 🧵 | Modulo `threading` (`Thread`) 🧵 |

### 🚗 Esempio Pratico: Una Corsa su Strada di Montagna

Pensate a una gita in macchina con gli amici su una strada di montagna: 🏔️🚙

* In **C** guidate un'auto manuale senza aiuti elettronici: avete controllo totale su marce, frizione e sterzo, ma se sbagliate marcia o dimenticate un puntatore... *crunch*! 💥
* In **Java** o **C#** guidate un'auto moderna con cambio automatico e controlli elettronici: comoda, veloce, ben strutturata, con regole precise ⚙️✨
* In **Python** guidate un'auto agile con un navigatore super amichevole: arrivate subito al punto e scrivete in fretta, ma dovete sapere quando la strada ha una sola corsia o quando conviene prendere un'altra auto! 🗺️🚗

```python
# Esempio semplice di classe e metodo in Python: ricorda molto Java/C#, ma senza tipi obbligatori
class RaceCar:
	def __init__(self, driver: str, lap_time: float):
		# Attributo di istanza assegnato all'oggetto corrente
		self.driver = driver
		self.lap_time = lap_time

	def announce(self) -> None:
		# Stampa un messaggio formattato usando una f-string
		print(f"Driver {self.driver} completed lap in {self.lap_time:.2f}s")

if __name__ == "__main__":
	# Creiamo due istanze della classe RaceCar
	car_one = RaceCar("Alex", 42.50)
	car_two = RaceCar("Sam", 41.85)
	car_one.announce()
	car_two.announce()
```

### ⚠️ Due Abitudini del C/Java/C# da Adattare Subito

1. **Niente `main()` magico automatico:** in Python il punto di ingresso è il livello superiore del file, e la guardia `if __name__ == "__main__":` diventa **fondamentale** quando lavoriamo con i processi! 🛡️
2. **Passaggio di riferimenti a oggetti:** in Python le variabili sono riferimenti a oggetti; capire cosa viene condiviso e cosa viene copiato tra un processo e l'altro è il segreto per non avere bug misteriosi! 🔍

#### Riflessione 🧭

*Ogni nuovo linguaggio cambia l'abito ma non la logica: se sapete già strutturare un problema in C, Java o C#, avete già la bussola per orientarvi in Python.*

<a name="cap02-IT"></a>

## 2️⃣ Capitolo 2: Processi vs Thread — Due Filosofie a Confronto

Eccoci al cuore del discorso! ❤️‍🔥 Se avete già usato `fork()` in **C** e avete visto `Thread` in **Java** e **C#**, sapete già che un programma può dividersi in più linee di esecuzione.
Ma **processi** e **thread** non sono la stessa cosa:
lavorano con regole di memoria, isolamento e comunicazione molto diverse! 🧠⚔️

### 🍕 Vita Reale: Cucine Separate vs Stesso Tavolo di Lavoro

Immaginate di preparare una cena per un gruppo di amici: 🍝🍕

* **I Processi sono come cucine separate:** ogni cucina ha il suo frigorifero, i suoi fornelli, i suoi coltelli e il suo piano di lavoro. Se in una cucina cade un pentolino per terra, l'altra cucina non si sporca e non si ferma! Però, se dovete passare una teglia di lasagne da una cucina all'altra, dovete attraversare il corridoio e consegnarla esplicitamente. 🧑‍🍳🍳
* **I Thread sono come più cuochi nella stessa cucina:** lavorano tutti sullo stesso bancone e attingono agli stessi ingredienti. Passarsi il sale o controllare una ricetta sul tablet è istantaneo, ma se due cuochi allungano la mano sullo stesso coltello nello stesso istante... attenzione ai tagli e ai malintesi! 🔪🧄

```mermaid
flowchart TD
	OS["🖥️ Sistema Operativo"] --> P1["📦 Processo A<br/>Spazio di memoria privato"]
	OS --> P2["📦 Processo B<br/>Spazio di memoria privato"]
	P1 --> T1["🧵 Thread A1<br/>Stack proprio"]
	P1 --> T2["🧵 Thread A2<br/>Stack proprio"]
	P2 --> T3["🧵 Thread B1<br/>Stack proprio"]
```

### 🔬 Cosa Condividono e Cosa Tengono Separato?

In **C**, quando chiamate `fork()`, il processo figlio ottiene una copia logica dello spazio di indirizzamento del processo padre (con *copy-on-write* nei sistemi moderni), mentre i thread creati con `pthread` condividono lo spazio globale del processo ma hanno ciascuno il proprio stack di chiamata. In **Python**, con `multiprocessing.Process` e `threading.Thread`, la logica di base resta la stessa, ma è incapsulata in oggetti Python! 🐍📦

| 🔑 Caratteristica | 📦 Processo (`multiprocessing.Process`) | 🧵 Thread (`threading.Thread`) |
| --- | --- | --- |
| **Memoria heap / variabili globali** | **Separata** per ciascun processo (copia/isolamento) 🛡️ | **Condivisa** tra tutti i thread dello stesso processo 🤝 |
| **Stack di esecuzione** | Ogni processo ha il proprio stack indipendente 📚 | Ogni thread ha il proprio stack dentro lo stesso processo 📖 |
| **Costo di creazione** | Più alto (nuovo spazio di indirizzamento / eventuale nuovo interprete) 🐢➡️🚀 | Più basso (nasce dentro un processo già attivo) ⚡ |
| **Impatto di un crash grave** | Se un processo va in crash, gli altri restano vivi (di norma) 🛟 | Un errore fatale nel processo può tirare giù tutti i thread 💥 |
| **Comunicazione tra esecutori** | Serve un canale esplicito (`Queue`, `Pipe`, memoria condivisa) 📬 | Accesso diretto agli oggetti in memoria (serve attenzione!) 🔗 |

### 🔍 Guardiamo Subito il Codice di `main.py`!

Se aprite il file [main.py](./main.py) nella cartella corrente, trovate un esempio chiarissimo con tre thread che lavorano nello **stesso processo**! 👀👇

```python
from os import getpid
from time import sleep
from threading import Thread

def task(name: str = 'fruit'):
	for i in range(20):
		print(f"{name}: {i}")
		sleep(1)
	print(f'{name} has finished!')

if __name__ == '__main__':
	t1 = Thread(target= task, args= ('papaya',))		# 🥭
	t2 = Thread(target= task, args= ('durian',))		# 🍈
	t3 = Thread(target= task, args= ('pomelo',))		# 🍊

	t1.start()
	t2.start()
	t3.start()
```

Guardate cosa succede qui! 🎯

Creiamo tre oggetti `Thread` (`t1`, `t2`, `t3`) che eseguono tutti la stessa funzione `task`, ma con argomenti diversi (`'papaya'`, `'durian'`, `'pomelo'`). Tutti e tre vivono **dentro lo stesso processo**! Se stampaste `getpid()` dentro `task`, vedreste sempre lo stesso **PID** (*Process ID*), mentre ogni thread ha una propria identità (`ident` / `native_id`) e un proprio `name`. 🆔🧵

### 🎮 Secondo Esempio: Lobby di un Videogioco Online

Pensate a un server di un videogioco multiplayer: 🎮🌐

* Un **processo** può gestire una stanza di gioco isolata (o un servizio separato come l'autenticazione o il salvataggio partite), così se una stanza impazzisce non fa cadere tutto il server. 🛡️
* All'interno di un processo, vari **thread** possono attendere connessioni di rete, inviare aggiornamenti di posizione o leggere file senza bloccare l'intera applicazione. 🌐📡

```python
from threading import Thread
from time import sleep

def monitor_ping(player_name: str, interval: float) -> None:
	# Simuliamo il controllo periodico della latenza di un giocatore
	for tick in range(3):
		print(f"[{player_name}] Ping check #{tick + 1} on active session")
		sleep(interval)

if __name__ == "__main__":
	# Due thread che monitorano due giocatori contemporaneamente
	ping_player_one = Thread(target=monitor_ping, args=("PlayerOne", 0.4,))
	ping_player_two = Thread(target=monitor_ping, args=("PlayerTwo", 0.6,))

	ping_player_one.start()
	ping_player_two.start()

	ping_player_one.join()
	ping_player_two.join()
	print("All ping monitors finished cleanly!")
```

### ⚠️ Similitudini e Differenze Rispetto a C, Java e C#

* **In C con `fork()` vs Python `Process`:** in C `fork()` clona il processo e restituisce un valore diverso al padre (`> 0`) e al figlio (`0`), costringendovi a scrivere un `if (pid == 0)` per separare i rami. In Python, invece, passate direttamente la funzione `target` all'oggetto `Process`, rendendo il codice molto più leggibile e orientato agli oggetti! 🧩
* **In Java/C# vs Python `Thread`:** in Java estendete `Thread` o implementate `Runnable`, in C# usate `Thread` o `Task`. In Python potete sia passare `target=mia_funzione` sia creare una sottoclasse di `Thread` sovrascrivendo `run()`! 🏗️

#### Riflessione 🪫

*Avere più esecutori non significa automaticamente correre il doppio: significa saper scegliere se serve isolamento tra cucine o condivisione sullo stesso tavolo.*

<a name="cap03-IT"></a>

## 3️⃣ Capitolo 3: `fork`, `spawn` e Sistemi Operativi — Perché l'OS Comanda

Se in **C** avete scritto programmi con `fork()`, avete già visto il sistema operativo entrare in scena come un vero direttore d'orchestra! 🎼🖥️ Ma in **Python**, la modalità con cui nasce un nuovo processo non è sempre identica su tutti i sistemi operativi: cambia a seconda che si usi **`fork`**, **`spawn`** (o `forkserver` sui sistemi Unix-like). 🌍⚙️

### 🖥️ Perché il Sistema Operativo Cambia le Regole del Gioco?

Windows, macOS e Linux hanno storie, architetture di memoria e modelli di sicurezza diversi. Quando chiedete a Python di creare un nuovo processo con `multiprocessing`, il modulo sceglie un **metodo di avvio** (*start method*) adatto alla piattaforma o a ciò che avete impostato! 🛠️

```mermaid
sequenceDiagram
	autonumber
	participant Main as 🐍 Processo Padre
	participant OS as 🖥️ Sistema Operativo
	participant Child as 🐣 Processo Figlio

	Main->>OS: Richiede nuovo processo (start)
	alt Metodo fork (tipico Unix/Linux)
		OS->>Child: Clona spazio di indirizzamento del padre
		Child-->>Main: Parte subito dal punto di fork con stato copiato
	else Metodo spawn (Windows / macOS / esplicito)
		OS->>Child: Avvia un nuovo interprete Python
		Child->>Child: Reimporta il modulo principale e target
		Child-->>Main: Esegue la funzione target nel nuovo interprete
	end
```

### 🔀 `fork`: La Fotocopia Rapida (Molto Familiare a Chi Viene dal C)

Se venite dal **C**, `fork()` vi suona già familiare: il sistema operativo crea un nuovo processo (il figlio) a partire da quello esistente (il padre). ⚡📋

* **Vantaggi di `fork`:** è spesso **veloce all'avvio**, perché non deve far partire un nuovo interprete Python da zero né reimportare tutti i moduli. 🚀
* **Rischi di `fork`:** se il processo padre ha già avviato dei **thread** oppure tiene aperti descrittori di file, lock o connessioni, clonare il processo a metà strada può lasciare il figlio con un lock già bloccato da un thread che nel figlio... non esiste più! 🔒👻 *Deadlock* assicurato se non si sta attenti!

### 🐣 `spawn`: Ripulire il Tavolo e Far Partire un Interprete Fresco

Con **`spawn`**, il sistema operativo non fa una semplice clonazione in-place del processo esistente: avvia un **nuovo processo Python pulito**, carica l'interprete, importa il modulo necessario ed esegue la funzione bersaglio (`target`). 🌱🖥️

* **Perché esiste?** Su **Windows** non esiste `fork()` nello stile POSIX, e su **macOS** `spawn` è diventato il metodo predefinito per evitare problemi con framework di sistema e applicazioni multi-threaded. 🍎🪟
* **Cosa dovete ricordare sempre?** Quando si usa `spawn` (o su Windows/macOS), il nuovo processo riesegue il codice di livello superiore del modulo durante l'importazione. Senza `if __name__ == "__main__":`, il processo figlio potrebbe creare altri figli all'infinito come una fotocopiatrice impazzita! 🖨️🔁

### 📊 Confronto Tra Sistemi Operativi e Metodi di Avvio

| 💻 Sistema Operativo | 🌟 Metodo Predefinito Storico/Comune | ⚖️ Caratteristiche Pratiche | 🛡️ Regola d'Oro |
| ---: | --- | --- | --- |
| **Linux** | Spesso `fork` (ma `spawn` è sempre più consigliato in codice multi-thread) | `fork` è veloce, `spawn` è più sicuro con i thread | Usare sempre `if __name__ == "__main__":` |
| **macOS** | `spawn` | Evita problemi di stabilità legati a `fork` su macOS | Proteggere sempre il punto di ingresso |
| **Windows** | `spawn` | Non usa `fork` POSIX; avvia nuovo processo Python | Obbligatorio `if __name__ == "__main__":` |

### 🍕 Esempio di Vita Reale: Aprire una Nuova Pizzeria vs Clonare un Pizzaiolo

Immaginate di avere una pizzeria: 🍕👨‍🍳

* Fare un **`fork`** è come prendere una fotografia identica del banco pizze in un preciso istante e aprire subito un banco uguale accanto: velocissimo, ma se in quel momento una pala era bloccata a metà forno, anche l'altro banco eredita quella situazione! 📉
* Fare uno **`spawn`** è come aprire un nuovo locale in un'altra via, accendere il forno da capo, preparare gli impasti puliti e poi iniziare a sfornare: richiede qualche secondo in più all'avvio, ma l'ambiente è fresco, ordinato e privo di stati sporchi ereditati! 🏪🔥

```python
import multiprocessing as mp
import os

def show_process_info(worker_label: str) -> None:
	# Mostriamo il PID del processo corrente e il PID del processo padre
	print(f"[{worker_label}] PID={os.getpid()} | PPID={os.getppid()} | StartMethod={mp.get_start_method()}")

if __name__ == "__main__":
	# Impostiamo esplicitamente 'spawn' per avere un comportamento coerente e sicuro
	mp.set_start_method("spawn", force=True)
	show_process_info("MainProcess")

	worker = mp.Process(target=show_process_info, args=("SpawnWorker",))
	worker.start()
	worker.join()
```

### 🧪 Piccola Sfida Didattica (1 Minuto di Ragionamento)

Provate a immaginare: state scrivendo su **Windows** o **macOS** un piccolo script con `mp.Process(target=compute_square, args=(4,))`, ma **dimenticate** `if __name__ == "__main__":` e mettete `mp.Process(...).start()` direttamente a livello superiore del file. Cosa accade quando parte il processo figlio con `spawn`? 🤔

*(Risposta: il processo figlio importa il file per trovare `compute_square`, esegue di nuovo il codice di livello superiore, crea un altro figlio, che reimporta il file, e così via fino a un errore di ricorsione/spawn o esaurimento risorse! 💥)*

#### Riflessione 🛸

*Il sistema operativo decide come nascono i processi: conoscere la differenza tra clonare un ambiente esistente e avviare uno pulito vi salva da bug che su un computer sembrano sparire e su un altro esplodono.*

<a name="cap04-IT"></a>

## 4️⃣ Capitolo 4: `Thread`, `start()`, `join()` e `sleep()` — Il Ciclo di Vita sul Campo

Ora scendiamo sul terreno pratico! 👟🏟️ Se in **Java** avete chiamato `.start()` e `.join()` su un `Thread`, o in **C#** avete avviato un `Thread` e chiamato `.Join()`, la musica qui vi sembrerà subito familiare — ma con qualche sfumatura da cogliere al volo! 🎶🐍

### 🔄 Gli Stati Principali di un Thread in Python

Un oggetto `Thread` non comincia a correre nel momento stesso in cui lo istanziate: prima nasce come un "motore pronto in pit-lane", poi viene acceso con `start()`, svolge il suo lavoro (magari fermandosi un attimo con `sleep()` o aspettando qualcosa) e infine termina! 🏎️💨

```mermaid
stateDiagram-v2
	[*] --> Creato : Thread(target=...)
	Creato --> Avviato : start()
	Avviato --> InPausa : sleep(secondi) / attesa I/O
	InPausa --> Avviato : tempo scaduto / evento pronto
	Avviato --> Terminato : fine funzione target
	Terminato --> [*]
```

### 🔍 Analizziamo `main.py` Riga per Riga!

Torniamo a dare un'occhiata al file [main.py](./main.py) che avete allegato: 👀📄

```python
from os import getpid
from time import sleep
from threading import Thread

def task(name: str = 'fruit'):
	for i in range(20):
		print(f"{name}: {i}")
		sleep(1)
	print(f'{name} has finished!')

if __name__ == '__main__':
	t1 = Thread(target= task, args= ('papaya',))		# 🥭
	t2 = Thread(target= task, args= ('durian',))		# 🍈
	t3 = Thread(target= task, args= ('pomelo',))		# 🍊

	t1.start()
	t2.start()
	t3.start()

	print(
f'''
PID: {getpid()}\tNAME: {t1.name}\tTID: {t1.ident}\tNative: {t1.native_id}
PID: {getpid()}\tNAME: {t2.name}\tTID: {t2.ident}\tNative: {t2.native_id}
PID: {getpid()}\tNAME: {t3.name}\tTID: {t3.ident}\tNative: {t3.native_id}
'''
	)

	# Wait for all threads to finish
	#t1.join()
	#t2.join()
	#t3.join()
```

Guardate quanti dettagli interessanti nasconde questo piccolo script! 🕵️‍♂️✨

1. **Creazione vs Avvio (`Thread(...)` vs `.start()`):** quando scrivete `t1 = Thread(target=task, args=('papaya',))`, l'oggetto esiste ma `task` non è ancora partito. Nota importante: `args` è una **tupla** (`('papaya',)`)! Se dimenticate la virgola con un solo argomento, Python non crea una tupla e rischiate errori strani! ⚠️
2. **Identificatori (`PID`, `name`, `ident`, `native_id`):**
* `getpid()` stampa sempre lo stesso **PID** perché tutti e tre i thread appartengono allo stesso processo. 🆔
* `t1.name` è il nome del thread (ad esempio `Thread-1 (task)` o un nome che potete assegnare voi). 🏷️
* `t1.ident` è l'identificatore del thread all'interno del modulo `threading` (nota: prima di chiamare `start()`, `ident` è `None`!). 🔢
* `t1.native_id` è l'ID nativo assegnato dal sistema operativo al thread. 🖥️

3. **Le righe commentate `# t1.join()`!** Guardate cosa succede in [main.py](./main.py): nel codice originale le tre `join()` sono commentate! Se il main thread finisce prima dei thread non-daemon, Python attende comunque i thread non-daemon prima di chiudere il processo, **ma** se dopo la stampa aveste voluto fare un riepilogo finale (tipo `"Tutti i frutti sono pronti!"`), senza `join()` quel riepilogo partirebbe subito, **prima** che i thread abbiano finito! ⏳🍉

### ⏱️ Cosa Fa Davvero `sleep(1)`?

Quando un thread chiama `sleep(1)`, non blocca tutto il computer in un loop vuoto: dice al sistema operativo *"Ehi, mettimi in pausa per circa un secondo, intanto fai girare qualcun altro!"* 😴💤

Pensate a quando state giocando alla console e mettete il gioco in pausa per bere un bicchiere d'acqua: 🥤🎮 non spegnete la stanza, semplicemente lasciate spazio ad altro mentre aspettate che passi il momento. Nel codice, `sleep()` rilascia la CPU durante l'attesa, permettendo agli altri thread di stampare i loro messaggi quasi in parallelo apparente!

### 🎮 Esempio Aggiuntivo: Conto alla Rovescia per un Match di Calcio o una Gara

Vediamo un esempio compatto in cui `start()`, `sleep()` e `join()` lavorano insieme in modo ordinato: ⚽⏱️

```python
from threading import Thread
from time import sleep

def countdown(team_name: str, seconds: int) -> None:
	# Ripete il conto alla rovescia attendendo un secondo tra un passo e l'altro
	for remaining in range(seconds, 0, -1):
		print(f"[{team_name}] Kickoff check in {remaining}...")
		sleep(1)
	print(f"[{team_name}] Ready on the pitch!")

if __name__ == "__main__":
	# Avviamo due thread per due squadre che completano il riscaldamento
	home_thread = Thread(target=countdown, args=("Team Alpha", 3), name="AlphaWarmup")
	away_thread = Thread(target=countdown, args=("Team Beta", 2), name="BetaWarmup")

	home_thread.start()
	away_thread.start()

	# Attendiamo che entrambi i thread terminino prima di fischiare l'inizio
	home_thread.join()
	away_thread.join()
	print("Referee whistle: match begins!")
```

### 💡 Confronto Veloce: `Thread` in Python vs Java e C#

| 🧩 Concetto | ☕ Java (`java.lang.Thread`) | ♯ C# (`System.Threading.Thread`) | 🐍 Python (`threading.Thread`) |
| --- | --- | --- | --- |
| **Avvio esecuzione** | `t.start()` | `t.Start()` | `t.start()` |
| **Attesa completamento** | `t.join()` | `t.Join()` | `t.join()` |
| **Pausa temporanea** | `Thread.sleep(ms)` | `Thread.Sleep(ms)` | `time.sleep(sec)` |
| **Passaggio argomenti** | Campi della classe / `Runnable` | `ParameterizedThreadStart` / lambda | `args=(...)` o `kwargs={...}` |

#### Riflessione 🎯

*Avviare un thread con `start()` mette in moto il lavoro, ma è `join()` che vi permette di sincronizzare il punto d'arrivo senza correre a caso.*

<a name="cap05-IT"></a>

## 5️⃣ Capitolo 5: Perché i Thread in Python Sembrano "Lenti"? (GIL vs Free-Threaded)

Ed eccoci alla domanda che spiazza quasi tutti quando arrivano da **C**, **Java** o **C#**! 🤯 *"Aspetta un attimo... ho un processore con 8 o 16 core, ho creato più thread in Python, ma quando faccio un calcolo pesante di matematica il tempo totale non scende quasi per niente! Perché?!"* 🤔🔥

### 🐢 Il Paradosso del Calcolo Pesante con i Thread

In **C**, **Java** o **C#**, se avete più core disponibili e lanciate due thread che fanno pesanti calcoli numerici indipendenti, spesso vedete i core lavorare davvero in parallelo sull'hardware. Nell'implementazione classica di **CPython** (il Python standard), invece, esiste storicamente un meccanismo chiamato **GIL** (*Global Interpreter Lock*)! 🔒🐍

In parole semplici e senza appesantirci con dettagli interni troppo tecnici: il **GIL** è un lucchetto globale che consente a **un solo thread alla volta** di eseguire bytecode Python all'interno di un singolo processo CPython. 💡

```mermaid
flowchart LR
	subgraph SingleProcess["📦 Singolo Processo CPython (con GIL)"]
		GIL["🔒 Un solo thread esegue bytecode alla volta"]
		T1["🧵 Thread 1"] -.->|"attende il turno"| GIL
		T2["🧵 Thread 2"] -.->|"attende il turno"| GIL
	end
	GIL --> Core1["⚙️ Core CPU 1"]
	Core2["⚙️ Core CPU 2"] -.-x GIL
```

### 🍔 Vita Reale: Un Solo Pizzaiolo Davanti a Tre Forni

Immaginate di avere **tre forni accesi** (i vostri core della CPU), ma **un solo pizzaiolo** con la pala (il thread che detiene il GIL): 🍕👨‍🍳

* Se il pizzaiolo deve **impastare e infornare continuamente** (calcolo intensivo su CPU), il fatto che ci siano tre forni non gli permette di fare tre impasti nello stesso microsecondo: deve alternarsi! 🔄
* Se invece il pizzaiolo **mette una pizza in forno e aspetta** mentre controlla il telefono o risponde a un messaggio (operazioni di **I/O** o `sleep`), mentre aspetta può passare ad occuparsi di un'altra pizza! 📱⏳

Ecco perché i thread in Python brillano quando c'è **attesa** (rete, file, `sleep`, richieste esterne), mentre arrancano quando c'è **calcolo puro su CPU** in CPython tradizionale! ⚡🐢

### 🔍 Guardiamo `main_test.py`!

Aprite [main_test.py](./main_test.py) tra i file allegati: è l'esempio perfetto per toccare con mano questo comportamento! 🧪📊

```python
from multiprocessing import Process
from threading import Thread
from time import time

def heavy_calculation():
	total = 0
	for i in range(50_000_000):
		total += i

if __name__ == '__main__':
	# 2. Test con i Processi
	start_time = time()
	p1 = Process(target = heavy_calculation)
	p2 = Process(target = heavy_calculation)

	p1.start()
	p2.start()
	p1.join()
	p2.join()
	process_time = time() - start_time

	# Thread
	start_time = time()
	t1 = Thread(target = heavy_calculation)
	t2 = Thread(target = heavy_calculation)

	t1.start()
	t2.start()
	t1.join()
	t2.join()
	thread_time = time() - start_time

	print(
f'''
Processes: {process_time:.4f} sec.
Threads: {thread_time:.4f} sec.
ratio time: {process_time / thread_time :.2f}
''')
```

Guardate cosa fa [main_test.py](./main_test.py): 🔬

1. Definisce `heavy_calculation()`, un ciclo da `50_000_000` iterazioni che tiene impegnata la CPU a sommare numeri. 🧮
2. Prima crea e avvia **due processi** (`p1` e `p2`), aspettando entrambi con `.join()` e misurando `process_time`. 📦📦
3. Poi crea e avvia **due thread** (`t1` e `t2`) sullo stesso calcolo, aspettandoli con `.join()` e misurando `thread_time`. 🧵🧵
4. Infine stampa i due tempi e il rapporto `process_time / thread_time`! 📈

Con **GIL attivo** su un computer multi-core, i due processi possono girare su core separati, mentre i due thread nello stesso processo si contendono l'esecuzione del bytecode Python — quindi `process_time` risulta spesso nettamente inferiore a `thread_time` (e il rapporto `process_time / thread_time` scende sotto `1.00`)! 📉⚡

### 🔓 E Cosa Cambia con Free-Threaded (`no-GIL`) in Python 3.15?

Le cose in Python stanno evolvendo! 🚀 Con le build **free-threaded** (spesso chiamate `no-GIL` o `free-threaded Python`), l'interprete può eseguire più thread Python **in parallelo reale** su più core senza quel lucchetto globale! 🔓⚙️

* **Con GIL attivo (build standard):** su calcolo puro CPU i thread si alternano nell'esecuzione del bytecode Python; i processi restano la via classica per sfruttare più core senza frizioni da GIL. 🔒
* **Con free-threaded (`no-GIL`):** i thread possono scalare meglio su più core anche su carichi CPU, ma bisogna prestare ancora più attenzione alla **sicurezza dei dati condivisi** (perché due thread possono davvero toccare strutture dati nello stesso istante)! 🧩⚠️

### 📋 Riepilogo: GIL vs Free-Threaded in Breve

| 🔎 Aspetto | 🔒 CPython Standard (Con GIL) | 🔓 CPython Free-Threaded (`no-GIL`) |
| --- | --- | --- |
| **Esecuzione bytecode multi-thread** | Serializzata da un lock globale nel processo | Più thread possono girare in parallelo su più core |
| **Carichi I/O / `sleep**` | I thread lavorano bene attendendo senza bloccare tutto | Ottimo anche qui, con gestione attenta dello stato |
| **Carichi CPU-bound puri** | I thread spesso non scalano sui core; meglio i processi | I thread possono sfruttare più core, ma serve cura sui dati condivisi |
| **Complessità su dati condivisi** | Mitigata dal lock globale (ma le *race condition* logiche esistono comunque!) | Richiede disciplina rigorosa sulla sincronizzazione |

#### Riflessione 🧲

*Un thread non è lento per magia: è il modo in cui l'interprete coordina l'accesso ai core e alla memoria a determinare se c'è vero parallelismo o solo un rapido cambio di testimone.*

<a name="cap06-IT"></a>

## 6️⃣ Capitolo 6: `multiprocessing` in Python — Portare il Calcolo su Tutti i Core

Se nel capitolo precedente avete visto i limiti dei thread su calcoli pesanti in CPython tradizionale, qui arriva la rivincita! 💥 Con il modulo `multiprocessing` potete far lavorare **più processi in parallelo**, sfruttando davvero più core della vostra CPU! 🖥️⚡

### 🚀 Come Funziona `multiprocessing.Process`?

L'interfaccia di `multiprocessing.Process` è stata disegnata apposta per somigliare a `threading.Thread`! 🤝 Se sapete già usare `Thread(target=..., args=...)`, `start()` e `join()`, sapete già fare l'80% del lavoro con `Process`!

```mermaid
flowchart TD
	Main["🐍 Processo Principale<br/>if __name__ == '__main__':"] --> P1["📦 Processo Figlio 1<br/>heavy_calculation()"]
	Main --> P2["📦 Processo Figlio 2<br/>heavy_calculation()"]
	P1 --> Wait["⏳ p1.join() e p2.join()"]
	P2 --> Wait
	Wait --> Done["🏁 Tutti i processi completati"]
```

### 🔍 Torniamo a `main_test.py`: Il Confronto Diretto!

Guardiamo ancora il blocco dedicato ai processi in [main_test.py](./main_test.py): 👀📦

```python
from multiprocessing import Process
from threading import Thread
from time import time

def heavy_calculation():
	total = 0
	for i in range(50_000_000):
		total += i

if __name__ == '__main__':
	# 2. Test con i Processi
	start_time = time()
	p1 = Process(target = heavy_calculation)
	p2 = Process(target = heavy_calculation)

	p1.start()
	p2.start()
	p1.join()
	p2.join()
	process_time = time() - start_time
```

Cosa accade qui? 🎯

1. `p1` e `p2` vengono creati come oggetti `Process` con target `heavy_calculation`. 📦
2. Con `p1.start()` e `p2.start()` il sistema operativo avvia due processi distinti, ciascuno con il proprio spazio di memoria e il proprio interprete/stato. ⚙️
3. Con `p1.join()` e `p2.join()` il processo principale aspetta che entrambi abbiano terminato il ciclo da `50_000_000` iterazioni prima di calcolare `process_time = time() - start_time`! ⏱️

### 🕹️ Esempio Pratico: Simulazione di Livelli o Calcolo Punteggi in Parallelo

Immaginate un videogioco che deve calcolare statistiche o simulare scenari indipendenti per due mappe prima di caricare il menu: 🎮🗺️

```python
from multiprocessing import Process
import os

def simulate_arena(arena_code: str, rounds: int) -> None:
	# Ogni processo esegue una simulazione indipendente sul proprio core
	score_sum = 0
	for step in range(1, rounds + 1):
		score_sum += (step * 7) % 13
	print(f"[Arena {arena_code}] PID={os.getpid()} | Simulated checksum={score_sum}")

if __name__ == "__main__":
	# Avviamo due processi paralleli per simulare due arene
	arena_a = Process(target=simulate_arena, args=("Alpha", 2_000_000))
	arena_b = Process(target=simulate_arena, args=("Omega", 2_000_000))

	arena_a.start()
	arena_b.start()

	arena_a.join()
	arena_b.join()
	print("All arenas simulated!")
```

### ⚠️ Attenzione: Le Variabili Non Si Condividono "Per Magia" Tra Processi!

Se venite da **C** con `fork()` o da **Java/C#** con i thread, è facilissimo cadere in questo tranello: se modificate una variabile globale dentro un `Process`, il processo padre **non** vede la modifica nella propria variabile globale, perché i processi hanno spazi di memoria separati! 🧠🚫

```python
from multiprocessing import Process

counter = 0

def increment_local_copy() -> None:
	global counter
	# Modifica solo la copia locale dentro questo processo figlio
	counter += 10
	print(f"Inside child process: counter={counter}")

if __name__ == "__main__":
	proc = Process(target=increment_local_copy)
	proc.start()
	proc.join()
	# Nel processo principale il valore globale resta 0!
	print(f"Inside main process: counter={counter}")
```

Se dovete scambiare dati o risultati tra processi, servono strumenti appositi — che vedremo subito nel prossimo capitolo! 📦➡️📬

### 📋 Confronto: `fork()` in C vs `multiprocessing.Process` in Python

| 📌 Aspetto | 🛠️ `fork()` in C | 🐍 `multiprocessing.Process` in Python |
| --- | --- | --- |
| **Come si separa il codice** | Controllo sul valore di ritorno (`pid == 0` vs `pid > 0`) | Passaggio esplicito di `target` e `args` all'oggetto `Process` |
| **Stile di programmazione** | Procedurale / basso livello con descrittori e puntatori | Orientato agli oggetti, ad alto livello e leggibile |
| **Attesa del figlio** | `wait()` o `waitpid()` | `process.join()` |
| **Portabilità cross-OS** | Tipico del mondo POSIX / Unix | Supporta `spawn`, `fork` e `forkserver` secondo OS/configurazione |

#### Riflessione 🛰️

*Isolare i processi regala stabilità e vero parallelismo multi-core, ma richiede canali espliciti quando due mondi separati devono parlarsi.*

<a name="cap07-IT"></a>

## 7️⃣ Capitolo 7: Sincronizzazione Essenziale — `Lock`, `Queue` ed `Event` Senza Mal di Testa

Quando più thread o più processi lavorano nello stesso momento, prima o poi nasce una domanda pratica: **come evitiamo che si pestino i piedi o che si perdano i dati per strada?** 👣😅

Se avete già programmato in **C**, **Java** o **C#**, conoscete il problema delle *race condition* (condizioni di corsa): due esecutori che leggono e modificano la stessa risorsa nello stesso intervallo di tempo producono risultati imprevedibili! 🎲⚠️ In Python abbiamo strumenti chiari e sintetici: vediamo i tre più utili nella vita reale: **`Lock`**, **`Queue`** ed **`Event`**. 🛠️✨

### 🔒 `Lock`: Il Bagno con la Chiave Sulla Porta

Immaginate una festa tra amici con un solo bagno: 🚿🎉 Se entra una persona alla volta e chiude a chiave, non c'è confusione; se entrano in tre insieme... beh, capite bene! 😄

Un **`Lock`** (in `threading.Lock` o `multiprocessing.Lock`) funziona esattamente così: permette a **un solo esecutore alla volta** di entrare in una **sezione critica** (un blocco di codice che tocca una risorsa condivisa, come un contatore o un file).

```python
from threading import Lock, Thread

shared_points = 0
points_lock = Lock()

def add_bonus_points(player_tag: str, hits: int) -> None:
	global shared_points
	for _ in range(hits):
		# Acquisisce il lock in modo sicuro con il contesto 'with'
		with points_lock:
			shared_points += 1
	print(f"[{player_tag}] Finished adding {hits} points")

if __name__ == "__main__":
	t_left = Thread(target=add_bonus_points, args=("LeftPad", 50_000))
	t_right = Thread(target=add_bonus_points, args=("RightPad", 50_000))

	t_left.start()
	t_right.start()
	t_left.join()
	t_right.join()

	# Senza lock potremmo perdere incrementi; con il lock otteniamo 100000
	print(f"Final shared_points: {shared_points}")
```

### 📬 `Queue`: Il Nastro Trasportatore Tra Produttori e Consumatori

Quando lavorate con **più processi** (o con thread che si passano messaggi), condividere variabili globali non basta o diventa rischioso. Una **`Queue`** (`multiprocessing.Queue` per i processi, `queue.Queue` per i thread) è una **coda FIFO** (*First-In, First-Out*) già pronta per la concorrenza: un processo mette un elemento con `.put(...)` e un altro lo preleva con `.get(...)`! 📦➡️📥

Pensate a una pizzeria: un processo prepara le pizze margherita e le mette sullo scaffale caldo (`put`), mentre un altro processo le prende e le inforna (`get`)! 🍕🔥

```python
from multiprocessing import Process, Queue

def bake_orders(order_queue: Queue) -> None:
	# Estrae gli ordini dalla coda finché non riceve il segnale di stop (None)
	while True:
		order = order_queue.get()
		if order is None:
			break
		print(f"[OvenProcess] Baking order: {order}")

if __name__ == "__main__":
	orders = Queue()
	oven = Process(target=bake_orders, args=(orders,))
	oven.start()

	for dish in ["Margherita", "Diavola", "Capricciosa"]:
		orders.put(dish)

	# Sentinella 'None' per indicare che non ci sono altri ordini
	orders.put(None)
	oven.join()
	print("All orders baked!")
```

### 🚦 `Event`: Il Semaforo Verde per Far Partire Tutti Insieme

A volte non dovete proteggere una variabile né passare una coda di oggetti: dovete solo **dare un segnale**! 🚩 Con un **`Event`** (`threading.Event` o `multiprocessing.Event`), uno o più worker possono mettersi in attesa su `.wait()` finché un coordinatore non chiama `.set()`!

Immaginate gli amici pronti davanti alla porta di casa con le scarpe allacciate, in attesa che chi ha le chiavi dica *"Via, si esce!"* 👟🔑

```python
from threading import Event, Thread
from time import sleep

def racer(name: str, start_flag: Event) -> None:
	print(f"[{name}] Waiting for green light...")
	# Blocca il thread finché start_flag non diventa True
	start_flag.wait()
	print(f"[{name}] Go! Running lap!")

if __name__ == "__main__":
	green_light = Event()
	racers = [
		Thread(target=racer, args=("Runner1", green_light)),
		Thread(target=racer, args=("Runner2", green_light)),
	]

	for r in racers:
		r.start()

	sleep(1)
	print("Coordinator: green light ON!")
	green_light.set()

	for r in racers:
		r.join()
```

### 🧭 Tabella Rapida: Quale Strumento Usare?

| 🧩 Strumento | 🎯 Caso d'Uso Tipico | analogy Vita Quotidiana |
| --- | --- | --- |
| **`Lock`** | Proteggere l'accesso esclusivo a una risorsa condivisa | Chiave del bagno durante una festa 🚿🔑 |
| **`Queue`** | Passare dati o compiti in modo ordinato tra produttori e consumatori | Nastro trasportatore o passavivande in cucina 🍕➡️ |
| **`Event`** | Sveglire o sbloccare esecutori in attesa di un segnale | Fischio dell'arbitro o via libera per partire 🚦 |

#### Riflessione 🧭

*Gli strumenti di sincronizzazione non servono a complicare il codice: servono a trasformare il caos di più esecutori simultanei in un ritmo ordinato.*

<a name="cap08-IT"></a>

## 8️⃣ Capitolo 8: Scegliere l'Arma Giusta — Benchmark, Trappole e Buone Pratiche

Siamo arrivati all'ultimo capitolo tecnico! 🎯 Ora avete già visto come funzionano `Thread` e `Process`, perché `fork` e `spawn` cambiano le carte in tavola sui vari sistemi operativi, perché in CPython standard i thread faticano sui calcoli puri su CPU rispetto ai processi (con lo sguardo aperto verso `free-threaded` / `no-GIL` in Python 3.15) e come `Lock`, `Queue` ed `Event` mettono ordine! 🧩⚡

### 📊 Come Leggere un Benchmark Senza Farsi Ingannare

Quando eseguite script come [main_test.py](./main_test.py), i numeri che vedete a schermo raccontano una storia precisa, ma vanno letti con spirito critico: 📉📈

* **Tempo totale (`process_time` vs `thread_time`):** misura quanto tempo passa dall'avvio al completamento di tutti i worker (inclusa la creazione dei processi o thread e la loro attesa con `.join()`). ⏱️
* **Rapporto dei tempi (`ratio time`):** in [main_test.py](./main_test.py) trovate `process_time / thread_time`. Se il valore è **minore di `1.00**`, i processi hanno completato il carico pesante di calcolo in meno tempo dei thread (tipico in CPython con GIL su CPU-bound). Se è **maggiore di `1.00**`, i thread sono stati più rapidi (ad esempio perché l'overhead di creazione/avvio dei processi ha pesato di più su un lavoro troppo breve o perché il contesto era diverso). ⚖️
* **Dimensione del carico di lavoro:** un calcolo minuscolo può essere dominato dal tempo di avvio del processo (soprattutto con `spawn`), mentre un calcolo medio-grande mette in luce la capacità di scalare su più core! 🧪

```mermaid
flowchart TD
	Start["🎯 Che tipo di compito dovete eseguire?"] --> Calc{"🧮 Calcolo pesante su CPU<br/>(es. heavy_calculation)?"}
	Calc -->|"Sì (in CPython con GIL)"| Proc["📦 Scegliete multiprocessing.Process<br/>per usare più core"]
	Calc -->|"Sì (con build free-threaded / no-GIL)"| Eval["⚖️ Valutate Thread o Process<br/>misurando sul vostro hardware"]
	Calc -->|"No: attese I/O, rete, sleep,<br/>coordinamento leggero"| Thr["🧵 threading.Thread spesso basta<br/>ed è più leggero da avviare"]
```

### 🚗 Regola Pratica: Auto Sportiva o Furgoncino?

Pensate a scegliere un mezzo per una giornata con gli amici: 🚘🚐

* Se dovete portare **una busta con due panini** fino all'angolo della strada (compito piccolo o con molta attesa), prendere un furgone enorme per ogni panino è uno spreco di tempo all'avvio: spesso basta un mezzo leggero o un singolo percorso ben organizzato! 🥪🛵
* Se dovete trasportare **carichi pesanti su più corsie in parallelo** (calcoli intensivi su più core), allora avere più processi autonomi è la scelta che fa la differenza! 📦🚛

### ⚠️ Le 5 Trappole Più Frequenti (e Come Evitarle!)

1. **Dimenticare `if __name__ == "__main__":`:** quando usate `multiprocessing` (soprattutto con `spawn`, su Windows/macOS o per portabilità), proteggete sempre l'avvio dei processi dentro questo blocco. 🛡️
2. **Dimenticare `.join()` quando serve attendere:** in [main.py](./main.py) le `join()` sono commentate; ricordate che se il thread/processo principale deve proseguire solo dopo il lavoro dei figli, `.join()` è essenziale. ⏳
3. **Passare una tupla con un solo elemento senza virgola:** scrivete `args=("papaya",)` e non `args=("papaya")` (che passerebbe una stringa iterata carattere per carattere!). 🔤⚠️
4. **Condividere variabili globali pensando che si sincronizzino da sole:** tra processi non si condividono automaticamente, e tra thread serve attenzione alle *race condition* (usate `Lock`, `Queue` o `Event`). 🔒📦
5. **Non misurare mai sul proprio computer:** il numero di core, il sistema operativo (`fork` vs `spawn`) e la build di Python (con GIL o free-threaded) cambiano i risultati concreti: provate sempre con `time` o `perf_counter`! 📊🖥️

### 📋 Riepilogo Operativo per Scrivere Codice Pulito

| 🛠️ Situazione | ✅ Cosa Fare | ❌ Cosa Evitare |
| --- | --- | --- |
| **Avvio di processi in uno script** | Inserire `Process(...).start()` dentro `if __name__ == "__main__":` | Avviare processi a livello di modulo senza guardia |
| **Aggiornamento di una variabile condivisa** | Usare `with lock:` oppure inviare messaggi tramite `Queue` | Modificare stati condivisi senza coordinamento |
| **Attesa del completamento prima del riepilogo** | Chiamare `.join()` su thread e processi | Dare per scontato che l'ordine o la fine coincidano col main |
| **Confronto prestazioni** | Ripetere il test e osservare il rapporto dei tempi | Generalizzare da un singolo lancio o da un altro OS |

#### Riflessione 🧰

*La tecnica migliore non è quella più complessa sulla carta: è quella che resta leggibile, sicura e misurabile sul problema che avete davanti.*

<a name="conclusioni-IT"></a>

## 🏁 Considerazioni Finali: Cosa Portarvi a Casa

Complimenti per essere arrivati fin qui! 🎉 Se avete letto questi capitoli tenendo a mente ciò che già conoscete di **C**, **Java** e **C#**, avete fatto un passo enorme: non state più "copiando a memoria" istruzioni in Python, ma state **capendo cosa succede dietro le quinte** tra interprete, processi, thread e sistema operativo! 🧠✨

Ricordate questi quattro pilastri ogni volta che aprite un nuovo file `.py`: 🏛️

1. **Partite dalle vostre basi:** la OOP che usate in Java e C# e la logica dei processi che avete visto in C vi aiutano a leggere subito la struttura di `Thread` e `Process` in Python. 🧩
2. **Distinguete sempre isolamento e condivisione:** i **processi** separano la memoria e aiutano sul calcolo multi-core; i **thread** condividono lo spazio del processo e sono leggeri, ma richiedono attenzione a come l'interprete gestisce l'esecuzione (`GIL` vs `free-threaded`). ⚖️
3. **Rispettate il sistema operativo:** `fork` e `spawn` non sono dettagli astratti; influenzano avvio, stato ereditato e necessità di `if __name__ == "__main__":`. 🖥️
4. **Sincronizzate con semplicità:** `Lock`, `Queue` ed `Event` bastano per risolvere la gran parte delle esigenze quotidiane senza incastrarsi in architetture troppo pesanti. 🔒📬🚦

Continuate a sperimentare modificando [main.py](./main.py) e [main_test.py](./main_test.py), cambiando numeri di iterazioni, aggiungendo `join()` dove manca e osservando cosa cambia sul vostro schermo. È così che si diventa programmatori sicuri e curiosi! 🚀💻

<a name="mappa-IT"></a>

## 🧠 Mappa Finale dei Concetti

```mermaid
mindmap
	root(("🐍 Processi e Thread in Python"))
		("🎓 Basi da C, Java e C#")
			("📦 OOP: classi, istanze, metodi")
			("🔀 Logica di fork() e thread nativi")
			("🛡️ Guardia if __name__ == '__main__':")
		("⚖️ Processi vs Thread")
			("📦 Processo: memoria separata, più isolamento")
			("🧵 Thread: memoria condivisa, stack proprio")
			("⏱️ Ciclo di vita: start(), join(), sleep()")
		("🖥️ OS e Avvio Processi")
			("🔀 fork: clonazione rapida, attenti ai thread")
			("🐣 spawn: interprete fresco, sicuro su Windows/macOS")
		("⚡ Prestazioni e Interprete")
			("🔒 GIL: un solo thread bytecode alla volta in CPython standard")
			("🔓 Free-threaded (no-GIL): più thread paralleli sui core")
			("🧮 CPU-bound vs I/O e attese")
		("🧩 Sincronizzazione Essenziale")
			("🔒 Lock: sezione critica esclusiva")
			("📬 Queue: scambio ordinato produttore/consumatore")
			("🚦 Event: segnale di via libera")
```

<a href="#TOP">&utrif; top &utrif;</a>

## 🔗 Links
[![linkedin](https://img.shields.io/badge/linkedin-0A66C2?style=for-the-badge&logo=linkedin&logoColor=white)](https://www.linkedin.com/in/biagio-rosario-greco-77145774/)
[![twitter](https://img.shields.io/badge/twitter-1DA1F2?style=for-the-badge&logo=twitter&logoColor=white)](https://twitter.com/birg_81)
[![gmail](https://img.shields.io/badge/gmail-D14836?style=for-the-badge&logo=gmail&logoColor=white)](mailto:birg81@gmail.com)
