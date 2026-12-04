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

# 🚀 From Terminal to ReST WebAPI: Master Python, FastAPI and Jinja2 Without Fear! 💻

> Code is like a dance routine: when every step has its own beat, its own music and its own space, nobody trips, not even when the stage lights come on. 🕺✨

| 🎯 Parameter | 📌 Details |
| :--- | :--- |
| ⏱️ **Reading Time** | About 75–95 minutes of hands-on study (code, diagrams and practical challenges included) |

## 🧭 Guide Index

* 🎬 [Introduction: Why Building a ReST WebAPI Is Your Next Superpower](#intro-EN)
* 🗺️ [Chapter 1: The Treasure Map — Project Architecture and Client-Server Flow](#cap01-EN)
* 🧪 [Chapter 2: Virtual Environment and `requirements.txt` — Prepping the Playing Field](#cap02-EN)
* ⚡ [Chapter 3: What Are FastAPI, ASGI and Uvicorn — The Jet Engine of Your Backend](#cap03-EN)
* 🎛️ [Chapter 4: `main.py` and Startup — `run`, `reload`, `host` and `port`](#cap04-EN)
* 🌐 [Chapter 5: HTTP, JSON and REST — Web Call Etiquette](#cap05-EN)
* 🛡️ [Chapter 6: Pydantic and `model.py` — `BaseModel` and `Field` for Data with Muscle](#cap06-EN)
* 🔄 [Chapter 7: JSON Serialization and Deserialization — Translating Between Client and Server](#cap07-EN)
* 🎯 [Chapter 8: `Annotated` and `AfterValidator` — Custom Checks with Style](#cap08-EN)
* 🛠️ [Chapter 9: CRUD Endpoints — Create, Read, Update and Delete People](#cap09-EN)
* 🎨 [Chapter 10: Jinja2 and `people.html` — Giving the Page an HTML Face](#cap10-EN)
* 💅 [Chapter 11: Static Files and CSS — Dressing the Table with Class](#cap11-EN)
* ⚙️ [Chapter 12: JavaScript, `fetch` and `async/await` in `app.js` — Making the Browser Talk to the API](#cap12-EN)
* 🏁 [Final Thoughts: What You've Built and Where to Go Next](#conclusioni-EN)
* 🧠 [Final Concept Map](#mappa-EN)

<a id="intro-EN"></a>

## 🎬 Introduction: Why Building a ReST WebAPI Is Your Next Superpower

Welcome, folks! 👋

Imagine you're in an arcade with two teams: on one side there's the **browser** (the player with the controller in hand, mashing buttons, filling in boxes and wanting to see the updated score right away), and on the other there's the **Python server** (the director behind the scenes who takes orders, checks the rules, stores the data and answers with precision). When these two worlds talk using **HTTP**, **JSON** and a **ReST WebAPI**, something magical happens: your application stops being a simple script running in a black window and becomes a living, responsive web service, ready to chat with any client. 🌐

You're not starting from zero: you already know **Python**, you've seen a few lines of **SQL**, **HTML**, **CSS** and **JavaScript**, and you may have already bumped into static or object-oriented languages like **Java**, **C#** or **C**. That's a huge head start! Instead of explaining what a variable or a `for` loop is, we'll use your existing toolbox to draw quick, targeted parallels: you'll see how the concepts you already know morph when we go from a local script to a structured web application. 🧩

> 💡 **Study tip:** Don't just read the code like it's a novel. Open the project on your computer, follow the commands step by step, and watch what happens when you send valid data versus garbage data. That's where you really learn to program like the folks who do it every day.

To keep the journey clear and tidy, we'll work on the **People Management** project (`People Management CLI` in the FastAPI app title), a compact but complete application that manages a list of people with add, read, edit and delete, straight from a web interface and from **ReST** endpoints. We won't paste whole files in here one after another: we'll link them as we go and show only the code snippets you need to grok each piece of the puzzle. Ready to warm up the engines? Buckle up and let's roll! 🚗💨

```mermaid
flowchart LR
	A["🖥️ Browser and JS fetch"] -->|"HTTP request and JSON"| B["⚡ FastAPI on Uvicorn"]
	B -->|"Data validation"| C["🛡️ Pydantic Person and ValidId"]
	C -->|"In-memory list"| D["📋 peopleLst"]
	B -->|"HTML rendering"| E["🎨 Jinja2 people.html"]
	E -->|"Styles and icons"| F["💅 CSS and Static Files"]
```

<a id="cap01-EN"></a>

## 🗺️ Chapter 1: The Treasure Map — Project Architecture and Client-Server Flow

Before sprinting like a marathoner who just spotted the finish line, you need a map of the route. 🗺️ In computer science, understanding a project's architecture means knowing **where each responsibility lives** and **how messages travel** when the user does something. If you throw everything into the same spot with no criteria, after fifty lines the code turns into a bug factory nobody wants to read; if you split the roles properly, every file has a clear job.

### 📁 The Project Files and Their Roles

Our project has these main files, each wired to the others:

* 🐍 [`main.py`](./main.py): The backend's command center. It creates the **FastAPI** instance, hooks up the **Jinja2** templates folder, mounts static files under `/static`, defines the in-memory list `peopleLst`, sets up index checking via `ValidId`, exposes the **ReST** endpoints (`/api/people` and `/api/people/{id}`), serves the main HTML page at `/` and fires up the server with `uvicorn.run`.
* 🧬 [`model.py`](./model.py): Defines the `Person` data model by inheriting from **Pydantic**'s `BaseModel`, with the fields `firstname`, `lastname`, `age` and `isMale`, their default values and the validation constraints.
* 📦 [`requirements.txt`](./requirements.txt): Lists the Python dependencies needed to run the project (`httptools`, `uvicorn`, `fastapi`, `pydantic`, `jinja2`).
* 🖼️ [`people.html`](./templates/people.html): The HTML template handled by **Jinja2**. It loads the stylesheet, pulls in the JavaScript and draws the table with the quick-insert row and the dynamic `#peopleLst` body.
* 🎨 [`peoplestyle.css`](./static/css/peoplestyle.css): Defines colors, centered layout, the card-style look of the table, input fields, buttons and icons based on **Material Symbols Outlined**.
* ⚡ [`js/app.js`](./static/js/app.js): Handles the browser-side logic: reads the fields the user filled in, calls the backend endpoints with `fetch`, rebuilds the HTML table rows and handles inline editing and deletion.

```mermaid
flowchart TD
	subgraph Client["🌐 Client Side Browser"]
		HTML["📄 templates/people.html"]
		CSS["🎨 static/css/peoplestyle.css"]
		JS["⚡ static/js/app.js"]
	end
	subgraph Server["⚙️ Python Server Side"]
		MAIN["🐍 main.py"]
		MODEL["🧬 model.py"]
		LIST["🗂️ peopleLst in memory"]
	end
	HTML -->|"Loads styles"| CSS
	HTML -->|"Loads script"| JS
	JS -->|"GET POST PUT DELETE /api/people"| MAIN
	MAIN -->|"Validates payload"| MODEL
	MODEL -->|"Person instance"| LIST
	MAIN -->|"Renders template"| HTML
```

### 🔄 How the Client-Server Flow Works

Picture a pizzeria: the customer at the table doesn't storm into the kitchen to knead dough or fire up the oven; they ask the waiter, who carries the order to the kitchen and brings the dish back. On the web, something very similar happens:

1. 🚪 **Opening the page:** The browser asks [`main.py`](./main.py) for `GET /`. The server answers with [`people.html`](./templates/people.html) rendered by **Jinja2**, where `url_for('static', ...)` plugs in the right paths for the CSS and for `app.js`.
2. 📋 **Initial load:** When the page finishes loading (`onload="people()"`), `app.js` calls `GET /api/people`. [`main.py`](./main.py) returns the `peopleLst` list converted to **JSON**, and JavaScript generates the table rows inside `#peopleLst`.
3. ➕ **Create or edit:** When the user adds or edits a person, `app.js` sends a `POST /api/people` or `PUT /api/people/{id}` request with `Content-Type: application/json` and a **JSON** body. **Pydantic** checks that the data matches `Person` (and `ValidId` checks that the index exists), updates `peopleLst` and returns the result.
4. 🗑️ **Delete:** When the user removes a row, `app.js` sends `DELETE /api/people/{id}`. [`main.py`](./main.py) checks the index with `ValidId`, removes the element from `peopleLst` with `pop(id)` and replies with the removed element.

```mermaid
sequenceDiagram
	autonumber
	participant B as 🖥️ Browser and app.js
	participant F as ⚡ FastAPI main.py
	participant P as 🛡️ Pydantic Person ValidId
	participant L as 📋 peopleLst
	B->>F: GET /
	F-->>B: HTML people.html + CSS and JS links
	B->>F: GET /api/people
	F-->>B: JSON people list
	B->>F: POST /api/people with Person JSON
	F->>P: Validate fields with Person
	P-->>F: Valid Person object
	F->>L: append(p)
	F-->>B: JSON Person created
```

### 🔍 Connecting the Dots with What You Already Know

If you've already written programs in **C**, **Java** or **C#**, you'll spot an important architectural difference right away: in a desktop or console program in **C** you read from stdin and write to stdout inside a single local process; here you have **two separate environments** (the browser and the Python server) talking through stateless network messages. Compared with **Java** or **C#** and their heavyweight enterprise frameworks, the setup here is lean and direct, but the principles of separating the **data model**, the **endpoint logic** and the **presentation** stay the same. The **SQL** comparison is handy too: here `peopleLst` lives in the RAM of the Python process, not in a persistent on-disk table, so when the server restarts the list starts out empty again.

| 🧱 Aspect | 🖥️ Local Script or C/Java Console | 🌐 FastAPI + JS Web App |
| --- | --- | --- |
| 🗺️ Where the UI runs | Same process or local window | Browser via HTML, CSS and JavaScript |
| 📡 Data exchange | In-memory variables or files/streams | HTTP requests with JSON payloads |
| 💾 Data storage | Files or database | Here `peopleLst` in RAM (no DB) |
| 🧩 Organization | Local functions/classes | Pydantic models, FastAPI routes, templates and scripts |

### 🎯 Hands-On Challenge

1. 🧭 List the six main project files and write one line for each saying what would break if it were missing.
2. 🔄 Sketch on paper what happens when a user clicks the delete button for a person: which functions in `app.js` and in `main.py` come into play?
3. 🧠 Compare the in-memory `peopleLst` with a table in a relational **SQL** database: what happens to the data if you shut down and restart the server?

#### Reflection 🏃‍♂️

*Every well-placed step on a clear map beats a hundred blind sprints in the dark.*

<a id="cap02-EN"></a>

## 🧪 Chapter 2: Virtual Environment and [`requirements.txt`](./requirements.txt) — Prepping the Playing Field

Imagine having to enter two dance competitions on the same afternoon: a breakdance battle in super-flexible shoes and a tango contest in smooth-soled ones. 🕺 If you wore the same pair for everything, or if everything got tossed into the same unlabeled closet, sooner or later a clash would be born. In **Python**, the **Virtual Environment** (`venv`) does exactly this job: it creates an isolated environment with its own interpreter and its own installed libraries, separate from the system-wide Python install and from your other projects.

### 🛠️ Creating and Activating the Virtual Environment

Let's look at the commands to type in the terminal, starting from the project's root folder. On **Windows** (Command Prompt `cmd.exe`), the classic sequence is:

```cmd
python -m venv .env
.env\Scripts\activate.bat
```

Let's break down what each command does:

* `python -m venv .env` asks the standard `venv` module to create a `.env` folder containing a copy/link of the Python interpreter and the tools to manage isolated packages.
* `.env\Scripts\activate.bat` runs the activation script in the Windows Command Prompt, tweaking the session's environment variables (like `PATH`) so that `python` and `pip` point to the `.env` environment. When activation works, the prompt usually shows the `(.env)` prefix.

What if you work in **PowerShell** on Windows or on **Unix-like** systems (Linux or macOS)? Here are the equivalent commands:

```powershell
python -m venv .env
.env\Scripts\Activate.ps1
```

```bash
python3 -m venv .env
source .env/bin/activate
```

> ⚠️ **Heads-up:** Remember that activating the virtual environment only holds for the **single terminal session** you have open. If you close the terminal and open a new one, you'll have to reactivate `.env` before running the project's commands.

### 📦 Installing Dependencies with `requirements.txt`

Once the virtual environment is active, we need to install the libraries listed in [`requirements.txt`](./requirements.txt). Here's the file's content:

```text
httptools
uvicorn
fastapi
pydantic
jinja2
```

To install everything in one go, the recommended command on **Windows** is:

```cmd
python -m pip install -r requirements.txt
```

Using `python -m pip` is a best practice because it guarantees you're calling the `pip` tied to the very Python interpreter that's active right now, avoiding mix-ups between multiple versions installed on your computer. On **Unix-like** systems (with the environment already active) the command is the same, or you can use `python3`:

```bash
python -m pip install -r requirements.txt
```

```bash
python3 -m pip install -r requirements.txt
```

### ⚖️ Quick Comparison with Other Ecosystems

If you come from **Java** (with Maven or Gradle) or **C#** (with NuGet and `.csproj` files), you'll recognize the idea right away: a declarative file listing the project's dependencies. And if you've written **C** with external libraries, you know how touchy it can get to make headers, compiler flags and system paths line up. With `venv` plus `requirements.txt` in **Python**, you keep your system environment clean and make the installation reproducible on another machine.

### 🎯 Hands-On Challenge

1. 🧪 Create a test folder, generate a virtual environment called `.env`, activate it and use `python --version` to check which interpreter is answering.
2. 📦 Check the content of [`requirements.txt`](./requirements.txt) and install the five listed packages using `python -m pip install -r requirements.txt`.
3. 🔄 Try deactivating the environment (`deactivate`) and reactivating it, both on Windows and (if you have a Bash/WSL shell or Linux/macOS) with `source .env/bin/activate`.

#### Reflection 🕺

*A good dancer checks the floor before the first spin; a good programmer isolates the environment before installing packages.*

<a id="cap03-EN"></a>

## ⚡ Chapter 3: What Are FastAPI, ASGI and Uvicorn — The Jet Engine of Your Backend

Imagine a lightning-fast superhero who doesn't just run, but reads the flight plan, checks the fuel is the right kind and even preps the route map before taking off. 🦸‍♀️ In Python, **FastAPI** is a modern, fast web framework built on Python's standard **type hints** (type annotations) for building **WebAPIs** and web applications.

### 🚀 What FastAPI Is For and Why People Love It

When you write a web API, you have to deal with plenty of repetitive details: routing URLs to the right functions, reading parameters from the request, validating incoming data, turning results into **JSON**, handling errors and documenting endpoints. **FastAPI** automates most of that work by leaning on **Pydantic** for the data and on the **ASGI** standard for talking to the web server.

Let's look at a slice of [`main.py`](./main.py) to see the spot where the application is born:

```python
from uvicorn import run
from fastapi import FastAPI, Request
from fastapi.responses import HTMLResponse
from fastapi.staticfiles import StaticFiles
from fastapi.templating import Jinja2Templates

app = FastAPI(
	title = 'People Management CLI'
)
```

Here `app = FastAPI(title = 'People Management CLI')` creates the application's main object, to which we'll then hook up the routes (`@app.get`, `@app.post`, `@app.put`, `@app.delete`), the static files and the templates.

### 🔌 ASGI and Uvicorn: How Packets Reach Python

To understand how **FastAPI** receives requests from the network, we need to zoom in on two building blocks:

* 🌐 **ASGI** (**Asynchronous Server Gateway Interface**): The standard Python interface between an asynchronous web server and a Python web application. It lets you handle HTTP connections asynchronously (with `async` and `await`), supporting modern features beyond the classic synchronous model.
* 🦄 **Uvicorn**: A fast **ASGI** server built on `uvloop` and `httptools` (which also shows up in our [`requirements.txt`](./requirements.txt) for speedy HTTP protocol parsing). **Uvicorn** listens on the network port, receives the bytes of the HTTP request, translates them according to the **ASGI** standard and hands them to `app` in **FastAPI**.

```mermaid
flowchart LR
	Client["🌍 HTTP Client"] -->|"TCP and HTTP connection"| Uvicorn["🦄 Uvicorn ASGI Server"]
	Uvicorn -->|"ASGI event scope receive send"| FastAPI["⚡ FastAPI app"]
	FastAPI -->|"HTTP and JSON response"| Uvicorn
	Uvicorn -->|"HTTP response bytes"| Client
```

### 🔄 A Nod to Other Languages

If you've seen **Java** with Spring Boot or **C#** with ASP.NET Core, the concept of a built-in or hosted HTTP server that forwards requests to annotated controllers/handlers will ring a bell. In **Python**, splitting the **ASGI** server (**Uvicorn**) from the web framework (**FastAPI**) makes the role of each component crystal clear.

### 🎯 Hands-On Challenge

1. ⚡ Explain in your own words the difference between **FastAPI**, **ASGI** and **Uvicorn** using the analogy of a restaurant or a train station.
2. 🔍 Looking at the first lines of [`main.py`](./main.py), figure out which modules come from `fastapi` and which from `uvicorn`.
3. 🧩 Why is `httptools` in [`requirements.txt`](./requirements.txt) alongside `uvicorn`? Try to work it out from its name and its HTTP-parsing role.

#### Reflection 🦸‍♀️

*Even the fastest superhero needs a solid track to unload all that power onto.*

<a id="cap04-EN"></a>

## 🎛️ Chapter 4: `main.py` and Startup — `run`, `reload`, `host` and `port`

Imagine a supervillain who wants to pause a city's security system without rebooting the entire headquarters every time a line of the plan changes: they need a clear control panel where every knob (`host`, `port`, `reload`) has a precise effect. 🦹‍♂️ In [`main.py`](./main.py), the final block under `if __name__ == '__main__':` configures and launches the **Uvicorn** server, pointing right at the **FastAPI** `app` instance.

### 🚀 The Startup Block in `main.py`

Let's look at the final portion of [`main.py`](./main.py):

```python
if __name__ == '__main__':
	run(
		'main:app',
		http = 'httptools',
		host = '0.0.0.0',
		port = 3000,
		reload = True
	)
```

Let's go through each argument passed to `uvicorn.run(...)`:

* `'main:app'`: Names the Python module (`main`) and the attribute inside that module (`app`) that represents the **ASGI** application. Passing the string `'main:app'` instead of the already-instantiated `app` object is essential when you turn on auto-reload, because the supervisor process has to be able to re-import the module from scratch whenever files change.
* `http = 'httptools'`: Specifies which HTTP parser implementation to use to interpret incoming requests.
* `host = '0.0.0.0'`: Sets the network address the server keeps listening on. Using `0.0.0.0` means accepting connections on all the machine's available network interfaces (including `127.0.0.1` / `localhost` and, if the firewall and the local network allow it, LAN addresses too).
* `port = 3000`: Sets the TCP port the server listens on for HTTP requests (for example `http://localhost:3000` or `http://127.0.0.1:3000`).
* `reload = True`: Turns on **auto-reload** for development. When you edit and save a watched source file, the server restarts the workers so you can test changes right away without manually stopping and relaunching the command.

```mermaid
flowchart TD
	A["▶️ Running python main.py"] --> B{"__name__ == '__main__'"}
	B -->|"Yes"| C["🎛️ Calls uvicorn.run main:app"]
	C --> D["🌐 Listens on host 0.0.0.0 at port 3000"]
	C --> E["⚡ httptools HTTP parser"]
	C --> F{"reload == True"}
	F -->|"Yes file change"| G["🔄 Automatic application restart"]
	F -->|"No"| H["📌 Stable process without watch"]
```

### 💻 Starting from the Terminal on Windows and Unix-Like Systems

You can start the server by running the [`main.py`](./main.py) file directly with the `.env` virtual environment active, or by calling `uvicorn` from the command line. On **Windows** (after activating with `.env\Scripts\activate.bat`):

```cmd
python main.py
```

```cmd
uvicorn main:app --host 0.0.0.0 --port 3000 --reload
```

On **Unix-like** systems (Linux or macOS, with `.env` activated):

```bash
python main.py
```

```bash
uvicorn main:app --host 0.0.0.0 --port 3000 --reload
```

> 💡 **Practical detail:** In production you usually avoid `reload = True`, because constantly watching files for changes eats resources and is meant for local development, but during your experiments in the school lab or at home it's super handy.

### 🔗 Comparison with Other Languages

If you've set up a **Java** server (say, with a `main` class that launches an embedded server on a specific port) or a **C** program with `socket`, `bind` and `listen` on `INADDR_ANY`, you'll recognize the logic of `host` and `port` right away. In **C** you'd have to write dozens of lines to handle sockets, addresses and the accept loop; here `run(...)` wraps it all up in one readable call.

| ⚙️ Startup Parameter | 🎯 Practical Meaning | 🧪 Dev Usage Example |
| --- | --- | --- |
| `'main:app'` | Module and ASGI object to load | Imports `app` from `main.py` |
| `http = 'httptools'` | HTTP protocol parsing engine | Fast parsing of headers and requests |
| `host = '0.0.0.0'` | Network interfaces being listened on | Reachable locally and on the network interface |
| `port = 3000` | TCP port of the web service | Access via port `3000` |
| `reload = True` | Automatic reload on changes | Handy while you write code and test |

### 🎯 Hands-On Challenge

1. 🎛️ Start [`main.py`](./main.py), open your browser at the port `3000` address and watch the logs printed in the terminal when you load the page.
2. 🔄 With `reload = True` active, change the `port` value or add a comment in [`main.py`](./main.py) and save: what does **Uvicorn** note down in the console?
3. 🌐 Explain the practical difference between `host = '127.0.0.1'` and `host = '0.0.0.0'` when you're working on a PC connected to the school network.

#### Reflection 🦹‍♂️

*Even the most elaborate plan only works if you know which channel you're broadcasting on and which port you're listening on.*

<a id="cap05-EN"></a>

## 🌐 Chapter 5: HTTP, JSON and REST — Web Call Etiquette

Imagine a troupe of acrobats passing equipment to each other during a high-altitude act: they can't shout long sentences or make up new rules every second. 🤸‍♀️ They need a shared language that's clear and predictable. On the web, this etiquette rests on **HTTP**, **JSON** and the **REST** architectural style (often written **ReST**).

### 📡 HTTP: Methods, URLs and Messages

The **HTTP** protocol (**HyperText Transfer Protocol**) works like a Q&A dialogue: a **client** (like the browser or a script) sends a **request** to a **server**, and the server sends back a **response**. Every request contains:

* 🧭 An **HTTP method** that expresses the intent of the operation (`GET`, `POST`, `PUT`, `DELETE`, and others).
* 🔗 A **URL path** (for example `/` or `/api/people` or `/api/people/0`) that identifies the resource or the access point.
* 🧾 **Headers** with metadata, like `Content-Type` or `Accept`.
* 📦 A **body**, optional in `GET` or `DELETE`, but central in `POST` and `PUT` when you send structured data.

The server's response in turn includes a **status code** (like `200` for success, `404` or `422` for resources not found or invalid data, `500` for internal errors), the headers and the response body.

### 📦 JSON: The Lightweight Format for Swapping Data

**JSON** (**JavaScript Object Notation**) is a lightweight text format that's readable by humans and machines alike, based on key-value pairs (`{ ... }`) and ordered lists (`[ ... ]`). Even though it was born in the JavaScript ecosystem, today **JSON** is a universal lingua franca between **Python**, **JavaScript**, **Java**, **C#**, mobile apps and web services.

Here's an example of a person object in **JSON**, matching the fields of our project:

```json
{
	"firstname": "Ada",
	"lastname": "Lovelace",
	"age": 36,
	"isMale": false
}
```

### 🏛️ What REST / ReST Means in a WebAPI

**REST** (**Representational State Transfer**) isn't a library or a protocol different from **HTTP**, but a set of architectural conventions for designing web services. In a **ReST WebAPI**:

* 🗂️ Resources are represented by clean URLs (in our project `/api/people` for the collection of people and `/api/people/{id}` for a single element identified by its index).
* 🎭 **HTTP methods** map actions onto resources: `GET` to read, `POST` to create, `PUT` to replace/update, `DELETE` to remove.
* 🕊️ Communication is typically **stateless** (no session state kept on the server between one call and the next): each request carries everything needed to be understood.

```mermaid
flowchart LR
	GET["📥 GET /api/people"] -->|"Reads list"| R1["📋 JSON array of people"]
	POST["➕ POST /api/people"] -->|"Creates new record"| R2["✅ JSON object created"]
	PUT["✏️ PUT /api/people/id"] -->|"Updates record id"| R3["🔄 JSON object updated"]
	DEL["🗑️ DELETE /api/people/id"] -->|"Removes record id"| R4["🧹 JSON object removed"]
```

### 🔀 Path Parameter vs Query Parameter: The Key Difference

When you send information in the URL of an HTTP request, you need to tell **Path Parameters** and **Query Parameters** apart:

* 🛣️ **Path Parameter**: An integral part of the URL path that identifies a specific resource. In our [`main.py`](./main.py), in `/api/people/{id}`, `{id}` is a path parameter: for example `/api/people/2` points to the element at position `2`.
* 🔎 **Query Parameter**: Shows up after the question mark `?` as `key=value` pairs (separated by `&`), like `/api/people?limit=10&sort=asc`. It's typically used to filter, sort, search or paginate results without changing the main identity of the resource.

| 🧭 Feature | 🛣️ Path Parameter | 🔎 Query Parameter |
| --- | --- | --- |
| 📍 Position in the URL | Inside the path, before `?` | After `?`, in `key=value` format |
| 🎯 Typical purpose | Identify a specific resource | Filter, search, sort or paginate |
| 🧩 Example | `/api/people/0` | `/api/people?min_age=18&active=true` |
| 🏗️ In our code | Used in `/api/people/{id}` | Not used in the current `main.py` endpoints |

### ⚖️ Quick Comparison with SQL and Typed Languages

If you think of an **SQL** table, `GET /api/people` looks like a `SELECT` on the whole set, `POST /api/people` like an `INSERT`, `PUT /api/people/{id}` like an update on a specific row and `DELETE /api/people/{id}` like a `DELETE` on that row. Compared with **Java** or **C#**, where you often define DTO classes or records with explicit types, in **Python** **FastAPI** combines type hints and **Pydantic** to automatically read and validate path parameters and **JSON** bodies.

### 🎯 Hands-On Challenge

1. 🛣️ Look at the URL `/api/people/1` and the URL `/api/people?age=17`: say which is the **path parameter** and which is the **query parameter**.
2. 📦 Write out by hand a valid **JSON** object representing a person with first name `"Alan"`, last name `"Turing"`, age `41` and `isMale` set to `true`.
3. 🎭 Match each of the four methods `GET`, `POST`, `PUT` and `DELETE` to the corresponding operation on the project's resources.

#### Reflection 🤸‍♀️

*A clean catch mid-air only works when both of you already know where the next hand lands.*

<a id="cap06-EN"></a>

## 🛡️ Chapter 6: Pydantic and `model.py` — `BaseModel` and `Field` for Data with Muscle

Imagine a ballerina on stage: she carries herself with elegance, but under the slippers and the costume are trained muscles holding up every jump and every spin. 💃 In our backend, data coming in from the outside can't just stroll in blindfolded like some random dictionary: you need a strong structure that checks types, lengths and ranges. And that's where **Pydantic** steps in with [`model.py`](./model.py).

### 🧬 Breaking Down `model.py`

Let's open [`model.py`](./model.py) and read every single line:

```python
from pydantic import BaseModel, Field

class Person(BaseModel):
	firstname:str	=	Field(description= 'firstname', default= 'firstname', min_length= 2, max_length= 50)
	lastname:str	=	Field(description= 'lastname', default= 'lastname', min_length= 2, max_length= 50)
	age:int			=	Field(description= 'age', default= 17, ge= 0, le= 100)
	isMale:bool		=	Field(description= 'gender', default= True)
```

Let's see what this code does:

* the base class of **Pydantic** for creating validated data models, and `Field`, the function that lets you attach metadata and constraints to each field.
* `class Person`: Defines the `Person` model. By inheriting from `BaseModel`, `Person` isn't just a plain class with attributes: it knows how to validate incoming data, convert compatible types when it makes sense, expose the fields as attributes (`p.firstname`, `p.age`, etc.) and plug natively into **FastAPI** and into the API's **JSON** schema.
* Declares `firstname` as a string (`str`), with default value `'firstname'`, description `'firstname'`, a minimum length of `2` characters (`min_length= 2`) and a maximum length of `50` characters (`max_length= 50`).
* Same structure for `lastname`: a string between `2` and `50` characters, with default value `'lastname'`.
* Declares `age` as an integer (`int`), with default value `17`, and enforces two numeric constraints: `ge= 0` means **greater than or equal to** `0` and `le= 100` means **less than or equal to** `100`.
* Declares `isMale` as a boolean (`bool`), with description `'gender'` and default value `True`.

```mermaid
flowchart TD
	Input["📥 Incoming data dict or JSON"] --> BM["🛡️ Person BaseModel"]
	BM --> F1["🔤 firstname str min 2 max 50"]
	BM --> F2["🔤 lastname str min 2 max 50"]
	BM --> F3["🔢 age int ge 0 le 100"]
	BM --> F4["🔘 isMale bool default True"]
	F1 --> OK{"✅ All constraints met"}
	F2 --> OK
	F3 --> OK
	F4 --> OK
	OK -->|"Yes"| Inst["✨ Valid Person object"]
	OK -->|"No"| Err["🚫 Validation error"]
```

### 🧪 Constraints at a Glance

| 🏷️ Field | 🧬 Type | ⚙️ `Field` Constraints | 📌 Default |
| --- | --- | --- | --- |
| `firstname` | `str` | Length from `2` to `50` characters | `'firstname'` |
| `lastname` | `str` | Length from `2` to `50` characters | `'lastname'` |
| `age` | `int` | `0` less than or equal to `age` less than or equal to `100` | `17` |
| `isMale` | `bool` | No extra numeric/text constraints | `True` |

### 🔍 Comparison with Other Languages

If you know **Java** or **C#**, you can think of `Person` as a data class (or DTO / model) with typed properties and validation rules. In **C**, on the other hand, a `struct` only holds the layout of the fields in memory and doesn't automatically check the values you assign: if you write an out-of-range number or a string that's too long, you have to check everything by hand. **Pydantic** combines the clarity of a type declaration in **Python** with automatic, declarative validation.

### 🎯 Hands-On Challenge

1. 🧪 Try picturing a payload with `firstname: "A"` and `age: 150`: which `Person` constraint in [`model.py`](./model.py) gets violated in each of the two fields?
2. 🔢 Explain what the abbreviations `ge` and `le` mean when applied to `age` in the `Person` model.
3. 🧬 What are the four attributes exposed by a valid `Person` instance?

#### Reflection 💃

*Grace on stage comes from muscles trained to respect every limit without losing fluidity.*


<a id="cap07-EN"></a>

## 🔄 Chapter 7: JSON Serialization and Deserialization — Translating Between Client and Server

Imagine a superhero on an international mission who only speaks Italian and meets an ally who only understands Japanese: without a fast, reliable interpreter, they can't even swap the coordinates of the meeting point. 🦸‍♂️ On the web, the browser (with JavaScript) and the server (with Python) live in different environments and exchange data through the **HTTP** protocol. To understand each other without misunderstandings, they use **JSON** and two fundamental operations: **deserialization** and **serialization**.

### 📥 Deserialization: From JSON Text to Python Objects

When the client sends a `POST` or `PUT` request with a **JSON** body, what travels over the network is bytes/text representing a JSON structure. **Deserialization** is the process by which the server reads that JSON data, parses it, converts it into the matching types and turns it into structures/objects the Python code can use (like an instance of `Person` defined in [`model.py`](./model.py)).

Let's see how [`main.py`](./main.py) receives a `Person` object in the `POST` and `PUT` endpoints:

```python
@app.post('/api/people', tags=['people'])
async def add_person(p:Person):
	peopleLst.append(p)
	return p
```

```python
@app.put('/api/people/{id}', tags=['people'])
async def modify_person(p:Person, id:ValidId):
	peopleLst[id] = p
	return p
```

When the request with a JSON body comes in, **FastAPI** and **Pydantic** take care of deserializing the JSON payload, validating it against the `Person` rules and handing the `add_person` or `modify_person` function a ready-made `p` object, already an instance of `Person`.

### 📤 Serialization: From Python Structures to JSON in the HTTP Response

**Serialization** is the reverse trip: the server takes a Python structure or object (for example the `Person` object returned by `add_person` or the `peopleLst:list[Person]` list returned by `show_people`) and turns it into a **JSON** representation to send in the body of the HTTP response.

Let's see in [`main.py`](./main.py) how data gets returned:

```python
@app.get('/api/people', tags=['people'])
async def show_people():
	return peopleLst
```

When `show_people()` returns `peopleLst` (which holds `Person` objects), **FastAPI** serializes the list and each `Person` element into JSON so the client can receive them and read them easily in JavaScript.

```mermaid
flowchart LR
	A["🌐 Client sends JSON"] -->|"1. Deserialization and validation"| B["🛡️ Person object in Python"]
	B -->|"2. Processing in main.py"| C["📋 peopleLst"]
	C -->|"3. Serialization to JSON"| D["📡 HTTP response with JSON"]
	D -->|"4. JSON.parse or res.json"| E["⚡ Object in JavaScript"]
```

### 🧾 HTTP Headers and `Content-Type`

In **HTTP** packets, the **headers** travel with the request and the response to describe the content being exchanged. When you send **JSON** data in a request (as we'll see in more detail in the `app.js` chapter), the `Content-Type: application/json` header tells the server the request body is formatted as **JSON**. Likewise, in the response, the `Content-Type` header tells the client the format of the returned data.

| 🔄 Direction | 🧩 Operation | 📥 Input | 📤 Output |
| --- | --- | --- | --- |
| Client to Server | Deserialization | Request body in JSON format | Validated `Person` object in Python |
| Server to Client | Serialization | `Person` object or `list[Person]` | Response body in JSON format |

### ⚖️ Comparison with Other Languages

If you've ever hand-written a function in **C** to read a line of text and fill a `struct`, or saved a `struct` to a file, you know how easy it is to get offsets or types wrong. In **Java** or **C#** there are dedicated libraries (like Jackson/Gson in Java or `System.Text.Json` in C#) that map objects to JSON. In **FastAPI** with **Pydantic**, this conversion happens in a tightly integrated way with Python's type annotations.

### 🎯 Hands-On Challenge

1. 🔄 Explain in your own words the difference between **serialization** and **deserialization** in the context of a `POST /api/people` call.
2. 🧾 What is the `Content-Type: application/json` header for when the client sends data to the server?
3. 📋 What does `show_people()` in [`main.py`](./main.py) return from the Python code's point of view, and what does the client end up receiving over the web?

#### Reflection 🦸‍♂️

*A good translator doesn't change the meaning of the message: they only swap the alphabet so both sides can understand each other instantly.*

<a id="cap08-EN"></a>

## 🎯 Chapter 8: `Annotated` and `AfterValidator` — Custom Checks with Style

Imagine a supervillainess who sets a laser trap on a vault door: it's not enough for the person to be dressed nicely, they also need a valid pass for that exact corridor. 🦹‍♀️ Sometimes a field's standard constraints (like "it's an `int`") aren't enough: you need a tailor-made rule tied to the current state of the application. In [`main.py`](./main.py), this happens with the `id` index used to access the `peopleLst` list.

### 🧰 Breaking Down `check_index` and `ValidId`

Let's read the part of [`main.py`](./main.py) dedicated to the `peopleLst` list and to `ValidId`:

```python
from typing import Annotated
from pydantic import AfterValidator

peopleLst:list[Person] = []

def check_index(v: int) -> int:
	assert v >= 0 and v < len(peopleLst), 'Invalid index'
	return v

ValidId = Annotated[int, AfterValidator(check_index)]
```

Let's see how these pieces work together:

* `peopleLst:list[Person] = []`: Creates an empty in-memory list meant to hold objects of type `Person`.
* `check_index(v: int) -> int`: A validation function that receives an integer `v` and uses `assert v >= 0 and v < len(peopleLst), 'Invalid index'` to verify that the index is greater than or equal to `0` and strictly less than the current length of `peopleLst` (so it falls within the valid indexes from `0` up to `len(peopleLst) - 1`). If the check passes, it returns `v`.
* `Annotated[int, AfterValidator(check_index)]`: `Annotated` (imported from `typing`) lets you attach one or more pieces of metadata or validators to a base type (`int`). `AfterValidator(check_index)` (imported from `pydantic`) tells **Pydantic** to run `check_index` **after** the value has been parsed/validated as an `int`.
* `ValidId = Annotated[int, AfterValidator(check_index)]`: Creates a reusable type alias called `ValidId`. That way, in routes that take `id:ValidId`, **FastAPI** and **Pydantic** automatically apply validation through `check_index`.

```mermaid
flowchart TD
	Raw["🔢 Value received for id"] --> IntCheck["⚙️ Conversion and int type check"]
	IntCheck -->|"Valid as int"| After["🔎 AfterValidator check_index"]
	After --> Cond{"0 less than or equal to v and v less than len peopleLst"}
	Cond -->|"True"| ReturnV["✅ Returns v as ValidId"]
	Cond -->|"False"| Fail["❌ Validation fails Invalid index"]
```

### 🔍 Where `ValidId` Is Used in `main.py`

In [`main.py`](./main.py), `ValidId` shows up in the signature of two endpoints:

* `delete_person(id:ValidId)` on `DELETE /api/people/{id}`
* `modify_person(p:Person, id:ValidId)` on `PUT /api/people/{id}`

Thanks to `id:ValidId`, if someone asks to edit or delete a negative index or an index outside the current bounds of `peopleLst`, validation catches the problem before the operation ever hits the list.

### ⚖️ Comparison with Other Languages

In **C**, accessing `peopleLst[id]` with an out-of-bounds index can cause **undefined behavior** or an instant crash from out-of-memory access. In **Java** or **C#**, an out-of-range index throws runtime exceptions like `IndexOutOfBoundsException` or `ArgumentOutOfRangeException`. Here `Annotated` together with `AfterValidator` expresses the check right in the type of the `ValidId` parameter, making the rule explicit in the Python code.

### 🎯 Hands-On Challenge

1. 🧪 Suppose `peopleLst` holds `2` elements (so the valid indexes are `0` and `1`): what's the outcome of `check_index` for `v = 0`, `v = 2` and `v = -1`?
2. 🔎 What does the name `AfterValidator` tell you about when the `check_index` function runs?
3. 🏷️ In which two endpoints of [`main.py`](./main.py) is the `ValidId` type used?

#### Reflection 🦹‍♀️

*Checking the gateway before triggering the mechanism keeps the whole system from missing its target.*

<a id="cap09-EN"></a>

## 🛠️ Chapter 9: CRUD Endpoints — Create, Read, Update and Delete People

Imagine a marathoner who manages the entry list for a race: she has to be able to register a new athlete, read the full roster, update a participant's details and pull a bib number if someone drops out. 🏃‍♀️ In the world of **ReST WebAPIs**, these four fundamental operations are called **CRUD**: **C**reate, **R**ead, **U**pdate and **D**elete.

### 📋 The Four CRUD Operations in `main.py`

Let's examine the routes defined in [`main.py`](./main.py) under the `['people']` tag:

```python
@app.post('/api/people', tags=['people'])
async def add_person(p:Person):
	peopleLst.append(p)
	return p

@app.get('/api/people', tags=['people'])
async def show_people():
	return peopleLst

@app.delete('/api/people/{id}', tags=['people'])
async def delete_person(id:ValidId):
	return peopleLst.pop(id)

@app.put('/api/people/{id}', tags=['people'])
async def modify_person(p:Person, id:ValidId):
	peopleLst[id] = p
	return p
```

Let's go through each endpoint in detail:

* **Create (`POST /api/people` -> `add_person(p:Person)`):** Receives an object `p` validated as `Person`, adds it to the end of `peopleLst` with `peopleLst.append(p)` and returns `p`.
* **Read (`GET /api/people` -> `show_people()`):** Takes no parameters and returns the whole `peopleLst` list, which will be serialized to JSON.
* **Delete (`DELETE /api/people/{id}` -> `delete_person(id:ValidId)`):** Receives `{id}` as a path parameter validated through `ValidId`, removes and returns the element at position `id` via `peopleLst.pop(id)`.
* **Update (`PUT /api/people/{id}` -> `modify_person(p:Person, id:ValidId)`):** Receives the new object `p` (`Person`) and the index `id` (`ValidId`), overwrites the element at position `id` with `peopleLst[id] = p` and returns `p`.

```mermaid
flowchart LR
	subgraph CRUD["🛠️ CRUD Operations on peopleLst"]
		C["➕ Create POST /api/people peopleLst.append p"]
		R["📖 Read GET /api/people return peopleLst"]
		U["✏️ Update PUT /api/people/id peopleLst id = p"]
		D["🗑️ Delete DELETE /api/people/id peopleLst.pop id"]
	end
```

### 🔍 Notes on `async def` and the `['people']` Tag

Notice two recurring details in these endpoints:

* `async def`: The endpoint functions are declared as asynchronous coroutines (`async def`), in line with the async ecosystem of **FastAPI** and **Uvicorn**.
* `tags=['people']`: Groups these endpoints under the `people` label in the interactive documentation that **FastAPI** generates automatically (like Swagger UI at `/docs` or ReDoc at `/redoc`).

| 🔤 CRUD Letter | 🌐 HTTP Method | 🔗 Path | ⚙️ Function in `main.py` | 📦 Action on `peopleLst` |
| --- | --- | --- | --- | --- |
| **C**reate | `POST` | `/api/people` | `add_person(p:Person)` | `peopleLst.append(p)` |
| **R**ead | `GET` | `/api/people` | `show_people()` | Returns `peopleLst` |
| **U**pdate | `PUT` | `/api/people/{id}` | `modify_person(p:Person, id:ValidId)` | `peopleLst[id] = p` |
| **D**elete | `DELETE` | `/api/people/{id}` | `delete_person(id:ValidId)` | `peopleLst.pop(id)` |

### ⚖️ Comparison with SQL and Other Languages

In **SQL**, **C** maps to `INSERT`, **R** to `SELECT`, **U** to `UPDATE` and **D** to `DELETE`. Compared with an **SQL** query on a table with an auto-increment primary key, here the position in `peopleLst` acts as the index (`id`): when you `pop(id)`, the following elements shift down a position. That's typical behavior for in-memory indexed lists, and a classic gotcha worth keeping in mind when you use positional indexes.

### 🎯 Hands-On Challenge

1. 🛠️ Which function in [`main.py`](./main.py) runs to update the data of a person who's already in the list, and what parameters does it receive?
2. 🗑️ What exactly does `peopleLst.pop(id)` do inside `delete_person`?
3. 🏷️ What is the `tags=['people']` parameter for in the `@app.post`, `@app.get`, `@app.delete` and `@app.put` decorators?

#### Reflection 🏃‍♀️

*Every mile of the course has its own pace: add, read, fix, and let go of what you no longer need.*

<a id="cap10-EN"></a>

## 🎨 Chapter 10: Jinja2 and [`people.html`](./templates/people.html) — Giving the Page an HTML Face

Imagine a dancer who has memorized every step but still has to put on the right costume and walk out on stage in front of the audience. 🕺 So far we've seen how the backend works with **FastAPI** and **Pydantic**, but a user in the browser wants to see a nicely structured **HTML** page. This is where **Jinja2** (the template engine) and [`people.html`](./templates/people.html) come in.

### 🔗 Wiring Up `Jinja2Templates` and the `/` Route in `main.py`

Let's see how [`main.py`](./main.py) configures **Jinja2** and answers the `GET /` request:

```python
from fastapi import FastAPI, Request
from fastapi.responses import HTMLResponse
from fastapi.templating import Jinja2Templates

templates = Jinja2Templates (
	directory = 'templates'
)

@app.get('/', response_class = HTMLResponse)
async def home(req:Request):
	return templates.TemplateResponse( req, 'people.html', { } )
```

Let's look at the key details:

* `Jinja2Templates (directory = 'templates')`: Tells **FastAPI** that the HTML templates live in the [`templates`](./templates) folder.
* `@app.get('/', response_class = HTMLResponse)`: Binds the root route `/` to the `home` function and specifies that the response is of type `HTMLResponse`.
* `templates.TemplateResponse( req, 'people.html', { } )`: Takes the request `req:Request`, the template file name [`'people.html'`](./templates/people.html) and the context dictionary `{ }` (empty because in this project the table's dynamic data gets loaded later via JavaScript).

### 🧩 What's Inside [`people.html`](./templates/people.html)

Let's go through the main parts of [`people.html`](./templates/people.html):

```html
<!doctype html>
<html lang="it">
<head>
<meta charset="utf-8" />
...
<body onload="people()">
<script src="{{url_for('static', path='js/app.js')}}"></script>

```

Notice two key things:

1. **Jinja2 `{{ url_for(...) }}` expressions:** **Jinja2** evaluates the expressions wrapped in `{{ ... }}` server-side before sending the HTML to the browser. `url_for('static', path='css/peoplestyle.css')` and `url_for('static', path='js/app.js')` dynamically resolve the URL to the static files mounted at `/static`.
2. **`onload="people()"`:** As soon as the page finishes its initial load, the browser invokes the JavaScript function `people()` defined in `app.js` to populate the table.

Now let's look at the table structure in [`people.html`](./templates/people.html):

```html
<table>
<thead>
<tr>
<th>firstname</th>
<th>lastname</th>
<th>age</th>
<th>gender</th>
<th id="gear" colspan="2"><span class="ms-icon">settings</span></th>
</tr>
<tr>
<td><input type="text" id="firstname_X" placeholder="(firstname)" aria-label="firstname" required /></td>
<td><input type="text" id="lastname_X" placeholder="(lastname)" aria-label="lastname" required /></td>
<td><input type="number" id="age_X" placeholder="(age)" aria-label="age" min="0" max="100" required /></td>
<td>
<select id="isMale_X" aria-label="isMale" required >
	<option disabled selected></option>
	<option value="true">♂</option>
	<option value="false">♀</option>
</select>
</td>
<td id="backspace" onclick="erase()"><span class="ms-icon ms-btn">backspace</span></td>
<td id="add" onclick="addPerson()"><span class="ms-icon ms-btn">add</span></td>
</tr>
</thead>
<tbody id="peopleLst">
</tbody>
</table>
```

Here's how the table is organized:

* **First `<thead>` row:** Headers `firstname`, `lastname`, `age`, `gender` and a cell with `colspan="2"` (`id="gear"`) that hosts the `settings` icon.
* **Second `<thead>` row:** The quick-insert bar with inputs `#firstname_X`, `#lastname_X`, `#age_X` (with `min="0"` and `max="100"`), the `<select id="isMale_X">` dropdown with options `true` (`♂`) and `false` (`♀`), and the two action buttons `#backspace` (`onclick="erase()"`) and `#add` (`onclick="addPerson()"`).
* **`<tbody id="peopleLst">`:** The table body, initially empty, which `app.js` will fill dynamically.

```mermaid
flowchart TD
	Req["🌐 GET /"] --> Home["⚙️ main.py home req"]
	Home --> J2["🎨 Jinja2 TemplateResponse people.html"]
	J2 --> Res["📄 HTML with url_for CSS and JS"]
	Res --> Load["⚡ Browser loads CSS and JS"]
	Load --> OnLoad["🔄 onload runs people in app.js"]
```

### ⚖️ Comparison with Other Languages

If you know **Java** (say with Thymeleaf or JSP) or **C#** (with Razor), the server-side templating mechanism that generates HTML from a model or context will feel familiar. Here the `{{ ... }}` syntax belongs to **Jinja2**, one of the most widespread template engines in the Python ecosystem.

### 🎯 Hands-On Challenge

1. 🔗 What is `url_for('static', path='css/peoplestyle.css')` for inside [`people.html`](./templates/people.html)?
2. ⌨️ What are the `id`s of the quick-insert fields in the second `<thead>` row, and which functions get called when you click `backspace` and `add`?
3. 📋 Why is `<tbody id="peopleLst">` empty in the initial HTML?

#### Reflection 🕺

*The stage really lights up when the template brings the right structure together at the exact moment of the entrance.*

<a id="cap11-EN"></a>

## 💅 Chapter 11: Static Files and CSS — Dressing the Table with Class

Imagine an acrobat nailing a perfect handstand on a bar, but with the lights off and a faded costume: the technical move is there, but the visual impact is a whole different story. 🤸‍♂️ On the web, **HTML** gives the structure and **CSS** gives the look, the colors, the spacing and the icons. Let's see how **FastAPI** serves static files and how [`peoplestyle.css`](./static/css/peoplestyle.css) shapes the interface.

### 🗂️ Mounting the `/static` Folder in `main.py`

In [`main.py`](./main.py), the `static` folder is attached to the application through `StaticFiles`:

```python
from fastapi.staticfiles import StaticFiles

app.mount(
	'/static',
	app = StaticFiles(directory = 'static'),
	name = 'static'
)
```

Thanks to `app.mount('/static', app = StaticFiles(directory = 'static'), name = 'static')`, any file in the `static` folder (like `css/peoplestyle.css` or `js/app.js`) can be served straight from the server under the `/static/...` path.

### 🎨 CSS Variables, Table Cards and Action States

In [`peoplestyle.css`](./static/css/peoplestyle.css), we find several interesting styling choices:

```css
:root {
	--bg-color: #0f172a;
	--card-bg: #1e293b;
	--text-color: #f8fafc;
	--text-muted: #94a3b8;
	--accent-color: #38bdf8;
	--accent-hover: #0ea5e9;
	--danger-color: #f87171;
	--success-color: #4ade80;
	--border-color: #334155;
	--radius: 12px;
}

```

The **custom properties** (CSS variables) declared in `:root` centralize the dark palette (`#0f172a` for the background, `#1e293b` for the card, `#38bdf8` as the accent color, `#f87171` for danger/delete, `#4ade80` for save) and the corner radius (`12px`).

Let's also see how the icons and the edit/delete states are handled through `::before` pseudo-elements and **Material Symbols Outlined**:

```css
/* Normal state: edit */
.toggle_on::before {
	content: "edit";
	color: var(--accent-color);
	font-variation-settings: 'FILL' 1, 'wght' 400, 'GRAD' 0, 'opsz' 24;
}

/* Editing state: save */
.toggle_off::before {
	content: "check_circle";
	color: var(--success-color);
	font-variation-settings: 'FILL' 1, 'wght' 400, 'GRAD' 0, 'opsz' 24;
}

/* Normal state: delete */
.delete::before {
	content: "delete";
	color: var(--danger-color);
}

/* Editing state: cancel */
.abort::before {
	content: "close";
	color: var(--text-muted);
}
```

Notice how the same row can change its visual look just by swapping classes (`toggle_on` -> `toggle_off` to save, and `delete` -> `abort` to cancel the edit), showing the glyph name (`edit`, `check_circle`, `delete`, `close`) through `content` and the **Material Symbols Outlined** font.

```mermaid
flowchart LR
	Norm["✏️ Normal mode: toggle_on and delete"] -->|"Click edit"| Edit["💾 Edit mode: toggle_off and abort"]
	Edit -->|"Click save or cancel or reload"| Norm
```

### ⚖️ Comparison with Other Languages

Unlike the compute or control logic in **Python**, **Java**, **C#** or **C**, **CSS** is a declarative styling language: it describes **how** the selected elements should look and react to states like `:hover` or to a class change. Centralizing colors in `:root` has an upside similar to using constants in a program: if you want to change the accent color of the whole interface, you tweak a single spot.

### 🎯 Hands-On Challenge

1. 🎨 Which line in [`main.py`](./main.py) makes the files in the `static` folder reachable at the `/static` URL?
2. 🔄 Which CSS classes indicate, respectively, the normal state and the save state while editing a row?
3. 🌈 Try to spot in [`peoplestyle.css`](./static/css/peoplestyle.css) which variables in `:root` control the overall background (`body`) and the color tied to deletion.

#### Reflection 🤸‍♂️

*A well-calibrated balance doesn't weigh the movement down: it makes it sharp even at the limit.*

<a id="cap12-EN"></a>

## ⚙️ Chapter 12: JavaScript, `fetch` and `async/await` in `app.js` — Making the Browser Talk to the API

Imagine a ballerina chatting in real time with the stage crew during the show: she sends a signal when she enters, asks for the updated list of cues, tweaks a detail on the fly or removes a prop, without the whole theater having to close its doors and reopen. 💃 In the browser, this asynchronous dialogue with the server happens in [`app.js`](./static/js/app.js) using **`fetch`**, **Promises** and **`async/await`**.

### 📡 How `fetch` and `requestJson` Work

The global function **`fetch(url, options)`** in modern browsers fires off an **HTTP** request to `url` and returns a **Promise** that resolves with a `Response` object once the response headers arrive from the server.

Let's look at `requestJson` in [`app.js`](./static/js/app.js):

```javascript
const API_URL = './api/people';
const $ = (selector) => document.querySelector(selector);

// Perform a JSON HTTP request and throw on non-OK responses
const requestJson = async (url, options = {}) => {
	const res = await fetch(url, options);
	if (!res.ok) throw new Error(`HTTP ${res.status}`);
	return res.json();
};
```

Let's see what happens line by line:

* `const res = await fetch(url, options);`: `await` suspends the execution of the `async` function until the `Promise` returned by `fetch` resolves into `res` (`Response`), without blocking the whole browser thread.
* ``if (!res.ok) throw new Error(`HTTP ${res.status}`);``: Checks `res.ok` (which is `true` for HTTP status codes in the `200–299` range). If the response isn't `ok` (for example because of a validation error or an invalid index), it throws an error with the HTTP status code.
* `return res.json();`: Reads the body of the HTTP response and **deserializes** it from **JSON** text into JavaScript structures/objects (also through a `Promise`, awaited via `return`).

### ➕ Read, Create, Update and Delete in `app.js`

Let's see how `app.js` uses `requestJson` for all the **CRUD** operations:

```javascript
// CREATE: add a new person record
const addPerson = async () => {
	const person = {
		firstname: $('#firstname_X')?.value.trim() ?? '',
		lastname: $('#lastname_X')?.value.trim() ?? '',
		age: Number.parseInt($('#age_X')?.value.trim() ?? '', 10),
		isMale: $('#isMale_X')?.value === 'true'
	};
	if (!isValidPerson(person)) {
		alert('Something is wrong!');
		return;
	}
	try {
		await requestJson(API_URL, {
			method: 'POST',
			headers: { 'Content-Type': 'application/json' },
			body: JSON.stringify(person)
		});
		await people();
	} catch (err) {
		console.error('Failed to create person:', err);
		alert('Unable to add person.');
	}
};
```

Look at how the `POST` request is built and sent:

1. It reads the values from the `#firstname_X`, `#lastname_X`, `#age_X` and `#isMale_X` fields, converting `age` to a base-`10` integer with `Number.parseInt(..., 10)` and `isMale` to a boolean by comparing against `'true'`.
2. It checks the data on the client with `isValidPerson(person)`.
3. It calls `requestJson(API_URL, ...)` passing `method: 'POST'`, the header `headers: { 'Content-Type': 'application/json' }` and `body: JSON.stringify(person)` (which **serializes** the JavaScript `person` object into a **JSON** string).
4. After success, it waits on `await people()` to refresh the table in the DOM.

Let's also look at `personList`, `modifyPerson`, `removePerson` and `people` in [`app.js`](./static/js/app.js):

```javascript
// READ: fetch the full list of people from the server
const personList = async () => {
	try {
		const data = await requestJson(API_URL);
		return Array.isArray(data) ? data : [];
	} catch (err) {
		console.error('Failed to load people:', err);
		return [];
	}
};

// UPDATE: update an existing person record by index
const modifyPerson = async (id = -1, person = {}) => {
	try {
		const updated = await requestJson(`${API_URL}/${id}`, {
			method: 'PUT',
			headers: { 'Content-Type': 'application/json' },
			body: JSON.stringify(person)
		});
		console.log('Updated person:', updated);
		await people();
	} catch (err) {
		console.error('Failed to update person:', err);
		alert('Unable to update record.');
	}
};

// DELETE: remove a person record by index
const removePerson = async (id = -1) => {
	try {
		const deleted = await requestJson(`${API_URL}/${id}`, { method: 'DELETE' });
		console.log('Deleted person:', deleted);
		await people();
	} catch (err) {
		console.error('Failed to delete person:', err);
		alert('Unable to delete record.');
	}
};
```

Finally, `editPerson(id)` turns the cells of row `id` into `<input>` and `<select>` fields for inline editing, switches the classes of `#toggle_${id}` and `#abort_${id}` to `toggle_off` and `abort`, and fires `modifyPerson(id, updatedPerson)` on save; meanwhile `people()` regenerates the HTML inside `#peopleLst` and calls `erase()` to clear the form at the top.

```mermaid
sequenceDiagram
	autonumber
	participant U as 👆 User
	participant JS as ⚡ app.js
	participant F as 🌐 fetch HTTP
	participant API as 🐍 FastAPI main.py
	U->>JS: Click add or edit or delete
	JS->>JS: Reads fields and validates isValidPerson
	JS->>F: fetch with JSON.stringify and Content-Type application/json
	F->>API: POST or PUT or DELETE request
	API-->>F: HTTP response with JSON
	F-->>JS: res.json deserialized
	JS->>JS: Updates table with people and clears fields with erase
```

### ⚖️ Comparison with Other Languages

If you know **Java** or **C#**, the `async` / `await` construct will remind you of async handling based on `CompletableFuture` or `Task` / `async` / `await` in C#: it's for writing async code that reads top to bottom without freezing the user interface. The key difference here is that the code runs inside the browser's JavaScript engine and talks to the **Python** server via **HTTP** and **JSON**.

### 🎯 Hands-On Challenge

1. 📡 In `requestJson`, what happens if the server answers with an HTTP code outside the `200–299` range (for example a validation error)?
2. 🔄 Explain the difference between `JSON.stringify(person)` and `res.json()` in `app.js`.
3. ✏️ Which functions get wired, respectively, to the save/edit buttons (`#toggle_${id}`) and to the delete/cancel buttons (`#abort_${id}`) when a row is in edit mode?

#### Reflection 💃

*Every async step finds its rhythm when you know how to wait for the right cue without stopping the music.*

<a id="conclusioni-EN"></a>

## 🏁 Final Thoughts: What You've Built and Where to Go Next

Congrats on sticking with the whole journey! 🎉 By putting the pieces of this project together, you've built a complete **ReST WebAPI** with **FastAPI**, structured validation with **Pydantic** (`BaseModel`, `Field`, `Annotated`, `AfterValidator`), HTML rendering with **Jinja2**, styling with **CSS** and asynchronous browser-side interaction with **JavaScript** (`fetch`, `async/await`).

### 🌟 What You Can Now Do on Your Own

* 🛠️ Set up a **virtual environment** in **Python** and install dependencies from [`requirements.txt`](./requirements.txt) on Windows and Unix-like systems.
* ⚡ Launch an **ASGI** application with **Uvicorn** using parameters like `'main:app'`, `host`, `port` and `reload`.
* 🛡️ Define validated models with **Pydantic** and custom checks with `Annotated` and `AfterValidator`.
* 🔄 Handle **JSON** **serialization** and **deserialization** between client and server, and tell **Path Parameters** and **Query Parameters** apart.
* 🎨 Wire together **Jinja2** templates, **CSS** static files and asynchronous **HTTP** calls in **JavaScript** to pull off **CRUD** operations.

### 🚀 Natural Next Steps

When you're ready to push this project even further, you could look at future upgrades like hooking up a persistent database (for example via **SQL**) in place of the in-memory `peopleLst` list, beefing up the validation checks and the HTTP errors, or splitting the code into separate modules as the application grows. For now, you already have a solid base in your hands to read, understand and modify the code with confidence! 💪

<a id="mappa-EN"></a>

## 🧠 Final Concept Map

```mermaid
mindmap
	root((🚀 Python FastAPI Jinja2 ReST))
		🧪 Environment and Startup
			venv and requirements.txt
			ASGI and Uvicorn
			main:app host port reload
		🌐 Web and Protocols
			HTTP GET POST PUT DELETE
			JSON serialization and deserialization
			Path Parameter vs Query Parameter
			Content-Type header
		🛡️ Data Validation
			Pydantic BaseModel and Field
			Annotated and AfterValidator
			ValidId on peopleLst
		🎨 Frontend and Interaction
			Jinja2 templates/people.html
			StaticFiles and CSS peoplestyle.css
			JavaScript fetch and async/await
```

---

<a href="#IT"><img style="height:25px" src="https://em-content.zobj.net/thumbs/60/whatsapp/352/flag-italy_1f1ee-1f1f9.png" /></a>
🤍
<a href="#EN"><img style="height:25px" src="https://em-content.zobj.net/thumbs/60/whatsapp/352/flag-united-kingdom_1f1ec-1f1e7.png" /></a>

---

![🇮🇹](https://em-content.zobj.net/thumbs/60/whatsapp/352/flag-italy_1f1ee-1f1f9.png) <a name="IT"></A>

<!-- Italiano -->

# 🚀 Dal Terminale alla WebAPI ReST: Dominare Python, FastAPI e Jinja2 senza Paura! 💻

> Il codice è come una coreografia di ballo: se ogni passo ha il suo ritmo, la sua musica e il suo spazio, nessuno inciampa nemmeno quando il palco si accende. 🕺✨

| 🎯 Parametro | 📌 Dettaglio |
| :--- | :--- |
| ⏱️ **Tempo di Lettura** | Circa 75–95 minuti di studio attivo (con codice, schemi e sfide pratiche) |

## 🧭 Indice della Guida

* 🎬 [Introduzione: Perché Costruire una WebAPI ReST è il Tuo Prossimo Superpotere](#intro-IT)
* 🗺️ [Capitolo 1: La Mappa del Tesoro — Architettura del Progetto e Flusso Client-Server](#cap01-IT)
* 🧪 [Capitolo 2: Virtual Environment e `requirements.txt` — Preparare il Campo da Gioco](#cap02-IT)
* ⚡ [Capitolo 3: Cos'è FastAPI, ASGI e Uvicorn — Il Motore a Reazione del Tuo Backend](#cap03-IT)
* 🎛️ [Capitolo 4: `main.py` e l'Avvio — `run`, `reload`, `host` e `port`](#cap04-IT)
* 🌐 [Capitolo 5: HTTP, JSON e REST — Il Galateo delle Chiamate sul Web](#cap05-IT)
* 🛡️ [Capitolo 6: Pydantic e `model.py` — `BaseModel` e `Field` per Dati con i Muscoli](#cap06-IT)
* 🔄 [Capitolo 7: Serializzazione e Deserializzazione JSON — Tradurre Lingue tra Client e Server](#cap07-IT)
* 🎯 [Capitolo 8: `Annotated` e `AfterValidator` — Controlli Personalizzati con Stile](#cap08-IT)
* 🛠️ [Capitolo 9: Gli Endpoint CRUD — Creare, Leggere, Aggiornare e Cancellare Persone](#cap09-IT)
* 🎨 [Capitolo 10: Jinja2 e `people.html` — Dare un Volto HTML alla Pagina](#cap10-IT)
* 💅 [Capitolo 11: File Statici e CSS — Vestire la Tabella con Classe](#cap11-IT)
* ⚙️ [Capitolo 12: JavaScript, `fetch` e `async/await` in `app.js` — Far Parlare il Browser con l'API](#cap12-IT)
* 🏁 [Considerazioni Finali: Cosa Hai Costruito e Dove Andare Ora](#conclusioni-IT)
* 🧠 [Mappa Finale dei Concetti](#mappa-IT)

<a id="intro-IT"></a>

## 🎬 Introduzione: Perché Costruire una WebAPI ReST è il Tuo Prossimo Superpotere

Benvenuti, ragazze e ragazzi! 👋

Immaginate di essere in una sala giochi dove ci sono due squadre: da una parte c'è il **browser** (il giocatore con il controller in mano, che clicca pulsanti, compila caselle e vuole vedere subito il punteggio aggiornato), e dall'altra c'è il **server Python** (il regista dietro le quinte che riceve ordini, controlla le regole, conserva i dati e risponde con precisione). Quando questi due mondi si parlano usando **HTTP**, **JSON** e una **WebAPI ReST**, succede qualcosa di magico: la vostra applicazione smette di essere un semplice script che gira in una finestra nera e diventa un servizio web vivo, reattivo e pronto a dialogare con qualsiasi client. 🌐

Voi partite già da una base solida: conoscete **Python**, avete visto qualche riga di **SQL**, **HTML**, **CSS** e **JavaScript**, e magari avete già incrociato linguaggi statici o orientati agli oggetti come **Java**, **C#** o **C**. Questo è un vantaggio enorme! Invece di spiegarvi cosa sia una variabile o un ciclo `for`, useremo il vostro bagaglio per fare collegamenti rapidi e mirati: vedrete come i concetti che già conoscete si trasformano quando passiamo da uno script locale a un'applicazione web strutturata. 🧩

> 💡 **Consiglio da studio:** Non limitatevi a leggere il codice come se fosse un romanzo. Aprite il progetto sul vostro computer, seguite i comandi passo passo, osservate cosa succede quando inviate dati validi e cosa succede quando inviate dati sballati. È lì che si impara davvero a programmare come chi ci lavora ogni giorno.

Per rendere il viaggio chiaro e ordinato, lavoreremo sul progetto **People Management** (`People Management CLI` nel titolo dell'applicazione FastAPI), un'applicazione compatta ma completa che gestisce una lista di persone con aggiunta, lettura, modifica ed eliminazione direttamente da interfaccia web e da endpoint **ReST**. Non incolleremo qui dentro i file interi uno dopo l'altro: li collegheremo man mano e mostreremo solo le porzioni di codice necessarie per capire ogni singolo pezzo del puzzle. Pronti a scaldare i motori? Allacciamo le cinture e partiamo! 🚗💨

```mermaid
flowchart LR
	A["🖥️ Browser e JS fetch"] -->|"Richiesta HTTP e JSON"| B["⚡ FastAPI su Uvicorn"]
	B -->|"Validazione dati"| C["🛡️ Pydantic Person e ValidId"]
	C -->|"Lista in memoria"| D["📋 peopleLst"]
	B -->|"Rendering HTML"| E["🎨 Jinja2 people.html"]
	E -->|"Stile e icone"| F["💅 CSS e File Statici"]
```

<a id="cap01-IT"></a>

## 🗺️ Capitolo 1: La Mappa del Tesoro — Architettura del Progetto e Flusso Client-Server

Prima di correre come un maratoneta che ha appena visto il traguardo, serve una mappa del percorso. 🗺️ In informatica, capire l'architettura di un progetto significa sapere **dove vive ogni responsabilità** e **come viaggiano i messaggi** quando l'utente compie un'azione. Se mescolate tutto nello stesso punto senza criterio, dopo cinquanta righe il codice diventa un groviglio difficile da leggere; se invece dividete bene i ruoli, ogni file ha un compito chiaro.

### 📁 I File del Progetto e il Loro Ruolo

Nel nostro progetto troviamo questi file principali, ciascuno collegato agli altri:

* 🐍 [`main.py`](./main.py): È il centro di comando del backend. Crea l'istanza di **FastAPI**, collega la cartella dei template **Jinja2**, monta i file statici sotto `/static`, definisce la lista in memoria `peopleLst`, imposta il controllo sull'indice tramite `ValidId`, espone gli endpoint **ReST** (`/api/people` e `/api/people/{id}`), serve la pagina HTML principale su `/` e avvia il server con `uvicorn.run`.
* 🧬 [`model.py`](./model.py): Definisce il modello dati `Person` ereditando da `BaseModel` di **Pydantic**, con i campi `firstname`, `lastname`, `age` e `isMale`, i relativi valori predefiniti e i vincoli di validazione.
* 📦 [`requirements.txt`](./requirements.txt): Elenca le dipendenze Python necessarie per far girare il progetto (`httptools`, `uvicorn`, `fastapi`, `pydantic`, `jinja2`).
* 🖼️ [`people.html`](./templates/people.html): È il template HTML gestito tramite **Jinja2**. Carica il foglio di stile, include lo script JavaScript e disegna la tabella con la riga di inserimento rapido e il corpo dinamico `#peopleLst`.
* 🎨 [`peoplestyle.css`](./static/css/peoplestyle.css): Definisce colori, layout centrato, aspetto a card della tabella, campi di input, pulsanti e icone basate su **Material Symbols Outlined**.
* ⚡ [`js/app.js`](./static/js/app.js): Gestisce la logica lato browser: legge i campi inseriti dall'utente, chiama gli endpoint del backend con `fetch`, ricostruisce le righe della tabella HTML e gestisce la modifica inline e l'eliminazione.

```mermaid
flowchart TD
	subgraph Client["🌐 Lato Client Browser"]
		HTML["📄 templates/people.html"]
		CSS["🎨 static/css/peoplestyle.css"]
		JS["⚡ static/js/app.js"]
	end
	subgraph Server["⚙️ Lato Server Python"]
		MAIN["🐍 main.py"]
		MODEL["🧬 model.py"]
		LIST["🗂️ peopleLst in memoria"]
	end
	HTML -->|"Carica stile"| CSS
	HTML -->|"Carica script"| JS
	JS -->|"GET POST PUT DELETE /api/people"| MAIN
	MAIN -->|"Valida payload"| MODEL
	MODEL -->|"Istanza Person"| LIST
	MAIN -->|"Renderizza template"| HTML
```

### 🔄 Come Scorre il Flusso Client-Server

Immaginate una pizzeria: il cliente al tavolo non entra in cucina a impastare la pizza o ad aprire il forno; chiede al cameriere, che porta l'ordine in cucina e riporta il piatto. Nel web accade qualcosa di molto simile:

1. 🚪 **Apertura della pagina:** Il browser chiede `GET /` a [`main.py`](./main.py). Il server risponde con [`people.html`](./templates/people.html) generato da **Jinja2**, dove `url_for('static', ...)` inserisce i percorsi corretti per il CSS e per `app.js`.
2. 📋 **Caricamento iniziale:** Quando la pagina termina di caricarsi (`onload="people()"`), `app.js` invoca `GET /api/people`. [`main.py`](./main.py) restituisce la lista `peopleLst` convertita in **JSON**, e JavaScript genera le righe della tabella dentro `#peopleLst`.
3. ➕ **Creazione o modifica:** Quando l'utente aggiunge o modifica una persona, `app.js` invia una richiesta `POST /api/people` o `PUT /api/people/{id}` con `Content-Type: application/json` e un corpo **JSON**. **Pydantic** verifica che i dati rispettino `Person` (e `ValidId` verifica che l'indice esista), aggiorna `peopleLst` e restituisce il risultato.
4. 🗑️ **Cancellazione:** Quando l'utente elimina una riga, `app.js` invia `DELETE /api/people/{id}`. [`main.py`](./main.py) controlla l'indice con `ValidId`, rimuove l'elemento da `peopleLst` con `pop(id)` e risponde con l'elemento rimosso.

```mermaid
sequenceDiagram
	autonumber
	participant B as 🖥️ Browser e app.js
	participant F as ⚡ FastAPI main.py
	participant P as 🛡️ Pydantic Person ValidId
	participant L as 📋 peopleLst
	B->>F: GET /
	F-->>B: HTML people.html + link CSS e JS
	B->>F: GET /api/people
	F-->>B: JSON lista persone
	B->>F: POST /api/people con JSON Person
	F->>P: Valida campi con Person
	P-->>F: Oggetto Person valido
	F->>L: append(p)
	F-->>B: JSON Person creata
```

### 🔍 Connessione con le Vostre Conoscenze Pregresse

Se avete già scritto programmi in **C**, **Java** o **C#**, notate subito una differenza importante di architettura: in un programma desktop o console in **C** leggete da stdin e scrivete su stdout dentro un unico processo locale; qui invece avete **due ambienti separati** (il browser e il server Python) che comunicano tramite messaggi di rete stateless. Rispetto a **Java** o **C#** con framework enterprise pesanti, qui il setup è snello e diretto, ma i principi di separazione tra **modello dati**, **logica di endpoint** e **presentazione** restano gli stessi. Anche il confronto con **SQL** è utile: qui `peopleLst` vive nella RAM del processo Python e non su una tabella persistente su disco, quindi al riavvio del server la lista riparte vuota.

| 🧱 Aspetto | 🖥️ Script Locale o Console C/Java | 🌐 Applicazione Web FastAPI + JS |
| --- | --- | --- |
| 🗺️ Dove gira la UI | Stesso processo o finestra locale | Browser tramite HTML, CSS e JavaScript |
| 📡 Scambio dati | Variabili in memoria o file/stream | Richieste HTTP con payload JSON |
| 💾 Conservazione dati | File o database | Qui `peopleLst` in memoria RAM (nessun DB) |
| 🧩 Organizzazione | Funzioni/classi locali | Modelli Pydantic, route FastAPI, template e script |

### 🎯 Sfida Pratica

1. 🧭 Elencate i sei file principali del progetto e scrivete in una riga per ciascuno quale problema risolverebbe se mancasse.
2. 🔄 Tracciate su carta cosa accade quando un utente clicca sul pulsante di eliminazione di una persona: quali funzioni in `app.js` e in `main.py` entrano in gioco?
3. 🧠 Confrontate `peopleLst` in memoria con una tabella di un database relazionale in **SQL**: cosa succede ai dati se chiudete e riavviate il server?

#### Riflessione 🏃‍♂️

*Ogni passo ben piazzato su una mappa chiara vale più di cento corse a vuoto nel buio.*

<a id="cap02-IT"></a>

## 🧪 Capitolo 2: Virtual Environment e [`requirements.txt`](./requirements.txt) — Preparare il Campo da Gioco

Immaginate di dover partecipare a due gare di ballo lo stesso pomeriggio: una di breakdance con scarpe super flessibili e una di tango con scarpe dalla suola liscia. 🕺 Se usaste lo stesso paio di scarpe per tutto, o se mettessero tutto nello stesso armadio senza etichette, prima o poi nascerà un conflitto. In **Python**, il **Virtual Environment** (`venv`) serve esattamente a questo: crea un ambiente isolato con il proprio interprete e le proprie librerie installate, separato dall'installazione globale di Python sul sistema e dagli altri progetti.

### 🛠️ Creare e Attivare l'Ambiente Virtuale

Vediamo i comandi da dare nel terminale partendo dalla cartella radice del progetto. Su **Windows** (Prompt dei comandi `cmd.exe`), la sequenza classica è:

```cmd
python -m venv .env
.env\Scripts\activate.bat
```

Analizziamo cosa fa ogni comando:

* `python -m venv .env` chiede al modulo standard `venv` di creare una cartella `.env` contenente una copia/collegamento all'interprete Python e gli strumenti per gestire i pacchetti isolati.
* `.env\Scripts\activate.bat` esegue lo script di attivazione nel Prompt dei comandi di Windows, modificando le variabili d'ambiente della sessione (come `PATH`) affinché `python` e `pip` puntino all'ambiente `.env`. Quando l'attivazione riesce, nel prompt compare di solito il prefisso `(.env)`.

E se lavorate su **PowerShell** su Windows oppure su sistemi **Unix-like** (Linux o macOS)? Ecco i comandi equivalenti:

```powershell
python -m venv .env
.env\Scripts\Activate.ps1
```

```bash
python3 -m venv .env
source .env/bin/activate
```

> ⚠️ **Nota operativa:** Ricordate che l'attivazione del virtual environment vale per la **singola sessione di terminale** aperta. Se chiudete il terminale e ne aprite uno nuovo, dovrete riattivare `.env` prima di lanciare i comandi del progetto.

### 📦 Installare le Dipendenze con `requirements.txt`

Una volta attivato l'ambiente virtuale, dobbiamo installare le librerie elencate in [`requirements.txt`](./requirements.txt). Vediamo il contenuto del file:

```text
httptools
uvicorn
fastapi
pydantic
jinja2
```

Per installare tutto in un colpo solo, il comando consigliato su **Windows** è:

```cmd
python -m pip install -r requirements.txt
```

Usare `python -m pip` è una best practice perché garantisce di invocare il `pip` associato proprio all'interprete Python attivo in quel momento, evitando confusione tra più versioni installate sul computer. Su sistemi **Unix-like** (con ambiente già attivato) il comando è identico, oppure con `python3`:

```bash
python -m pip install -r requirements.txt
```

```bash
python3 -m pip install -r requirements.txt
```

### ⚖️ Confronto Rapido con Altri Ecosistemi

Chi arriva da **Java** (con Maven o Gradle) o da **C#** (con NuGet e file `.csproj`) riconoscerà subito l'idea di un file dichiarativo che elenca le dipendenze del progetto, mentre chi ha scritto **C** con librerie esterne sa quanto possa essere delicato far combaciare header, flag del compilatore e percorsi di sistema. Con `venv` più `requirements.txt` in **Python** tenete pulito l'ambiente di sistema e rendete riproducibile l'installazione su un'altra macchina.

### 🎯 Sfida Pratica

1. 🧪 Create una cartella di prova, generate un virtual environment chiamato `.env`, attivatelo e verificate con `python --version` quale interprete sta rispondendo.
2. 📦 Controllate il contenuto di [`requirements.txt`](./requirements.txt) e installate i cinque pacchetti elencati usando `python -m pip install -r requirements.txt`.
3. 🔄 Provate a disattivare l'ambiente (`deactivate`) e a riattivarlo sia su Windows sia (se avete una shell Bash/WSL o Linux/macOS) con `source .env/bin/activate`.

#### Riflessione 🕺

*Un buon ballerino controlla il pavimento prima del primo giro; un buon programmatore isola l'ambiente prima di installare pacchetti.*

<a id="cap03-IT"></a>

## ⚡ Capitolo 3: Cos'è FastAPI, ASGI e Uvicorn — Il Motore a Reazione del Tuo Backend

Immaginate un supereroe velocissimo che non si limita a correre, ma legge il piano di volo, controlla che il carburante sia del tipo giusto e prepara pure la mappa del percorso prima ancora di partire. 🦸‍♀️ In Python, **FastAPI** è un framework web moderno, veloce e basato sulle **type hints** (annotazioni di tipo) standard di Python per costruire **WebAPI** e applicazioni web.

### 🚀 A Cosa Serve FastAPI e Perché Piace Tanto

Quando scrivete un'API web, dovete occuparvi di tanti dettagli ripetitivi: instradare gli URL verso le funzioni giuste, leggere i parametri dalla richiesta, validare i dati in ingresso, trasformare i risultati in **JSON**, gestire gli errori e documentare gli endpoint. **FastAPI** automatizza gran parte di questo lavoro appoggiandosi a **Pydantic** per i dati e allo standard **ASGI** per la comunicazione con il server web.

Vediamo una porzione di [`main.py`](./main.py) per osservare il punto in cui nasce l'applicazione:

```python
from uvicorn import run
from fastapi import FastAPI, Request
from fastapi.responses import HTMLResponse
from fastapi.staticfiles import StaticFiles
from fastapi.templating import Jinja2Templates

app = FastAPI(
	title = 'People Management CLI'
)
```

Qui `app = FastAPI(title = 'People Management CLI')` crea l'oggetto principale dell'applicazione, a cui poi collegheremo le route (`@app.get`, `@app.post`, `@app.put`, `@app.delete`), i file statici e i template.

### 🔌 ASGI e Uvicorn: Come Arrivano i Pacchetti a Python

Per capire come **FastAPI** riceva le richieste dalla rete, dobbiamo mettere a fuoco due tasselli:

* 🌐 **ASGI** (**Asynchronous Server Gateway Interface**): È l'interfaccia standard in Python tra un server web asincrono e un'applicazione web Python. Permette di gestire connessioni HTTP in modo asincrono (con `async` e `await`), supportando anche funzionalità moderne oltre il classico modello sincrono.
* 🦄 **Uvicorn**: È un server **ASGI** veloce, costruito su `uvloop` e `httptools` (che compare anche nel nostro [`requirements.txt`](./requirements.txt) per il parsing veloce del protocollo HTTP). **Uvicorn** ascolta la porta di rete, riceve i byte della richiesta HTTP, li traduce secondo lo standard **ASGI** e li passa a `app` in **FastAPI**.

```mermaid
flowchart LR
	Client["🌍 Client HTTP"] -->|"Connessione TCP e HTTP"| Uvicorn["🦄 Uvicorn Server ASGI"]
	Uvicorn -->|"Evento ASGI scope receive send"| FastAPI["⚡ FastAPI app"]
	FastAPI -->|"Risposta HTTP e JSON"| Uvicorn
	Uvicorn -->|"Byte risposta HTTP"| Client
```

### 🔄 Accenno a Altri Linguaggi

Se avete visto **Java** con Spring Boot o **C#** con ASP.NET Core, il concetto di un server HTTP integrato o ospitato che inoltra le richieste a controller/handler annotati vi suonerà familiare. In **Python**, separare il server **ASGI** (**Uvicorn**) dal framework web (**FastAPI**) rende il ruolo di ciascun componente molto trasparente.

### 🎯 Sfida Pratica

1. ⚡ Spiegate con parole vostre la differenza tra **FastAPI**, **ASGI** e **Uvicorn** usando l'analogia di un ristorante o di una stazione ferroviaria.
2. 🔍 Guardando le prime righe di [`main.py`](./main.py), individuate quali moduli arrivano da `fastapi` e quali da `uvicorn`.
3. 🧩 Perché `httptools` è presente in [`requirements.txt`](./requirements.txt) insieme a `uvicorn`? Cercate di intuirlo dal nome e dal ruolo di parsing HTTP.

#### Riflessione 🦸‍♀️

*Anche il supereroe più rapido ha bisogno di un binario solido su cui scaricare tutta la sua potenza.*

<a id="cap04-IT"></a>

## 🎛️ Capitolo 4: `main.py` e l'Avvio — `run`, `reload`, `host` e `port`

Immaginate un super cattivo che vuole mettere in pausa il sistema di sicurezza di una città senza dover riavviare l'intero quartier generale ogni volta che cambia una riga del suo piano: ha bisogno di un pannello di controllo chiaro, dove ogni manopola (`host`, `port`, `reload`) abbia un effetto preciso. 🦹‍♂️ In [`main.py`](./main.py), il blocco finale sotto `if __name__ == '__main__':` configura e avvia il server **Uvicorn** puntando proprio all'istanza `app` di **FastAPI**.

### 🚀 Il Blocco di Avvio in `main.py`

Osserviamo la porzione finale di [`main.py`](./main.py):

```python
if __name__ == '__main__':
	run(
		'main:app',
		http = 'httptools',
		host = '0.0.0.0',
		port = 3000,
		reload = True
	)
```

Analizziamo ciascun argomento passato a `uvicorn.run(...)`:

* `'main:app'`: Indica il modulo Python (`main`) e l'attributo all'interno di quel modulo (`app`) che rappresenta l'applicazione **ASGI**. Passare la stringa `'main:app'` anziché l'oggetto `app` già istanziato è fondamentale quando si attiva il ricaricamento automatico, perché il processo supervisore deve poter reimportare il modulo da zero quando i file cambiano.
* `http = 'httptools'`: Specifica l'implementazione del parser HTTP da utilizzare per interpretare le richieste in arrivo.
* `host = '0.0.0.0'`: Indica l'indirizzo di rete su cui il server resta in ascolto. Usare `0.0.0.0` significa accettare connessioni su tutte le interfacce di rete disponibili della macchina (incluso `127.0.0.1` / `localhost` e, se consentito dal firewall e dalla rete locale, anche indirizzi della LAN).
* `port = 3000`: Imposta la porta TCP su cui il server ascolta le richieste HTTP (ad esempio `http://localhost:3000` o `http://127.0.0.1:3000`).
* `reload = True`: Attiva il **reload automatico** in fase di sviluppo. Quando modificate e salvate un file sorgente monitorato, il server riavvia i worker così potete testare subito le modifiche senza interrompere e rilanciare manualmente il comando.

```mermaid
flowchart TD
	A["▶️ Esecuzione python main.py"] --> B{"__name__ == '__main__'"}
	B -->|"Sì"| C["🎛️ Chiama uvicorn.run main:app"]
	C --> D["🌐 Ascolta host 0.0.0.0 su porta 3000"]
	C --> E["⚡ Parser HTTP httptools"]
	C --> F{"reload == True"}
	F -->|"Sì modifica file"| G["🔄 Riavvio automatico applicazione"]
	F -->|"No"| H["📌 Processo stabile senza watch"]
```

### 💻 Avvio da Terminale su Windows e Sistemi Unix-Like

Potete avviare il server eseguendo direttamente il file [`main.py`](./main.py) con l'ambiente virtuale `.env` attivo, oppure richiamando `uvicorn` da riga di comando. Su **Windows** (dopo aver attivato `.env\Scripts\activate.bat`):

```cmd
python main.py
```

```cmd
uvicorn main:app --host 0.0.0.0 --port 3000 --reload
```

Sui sistemi **Unix-like** (Linux o macOS, con `.env` attivato):

```bash
python main.py
```

```bash
uvicorn main:app --host 0.0.0.0 --port 3000 --reload
```

> 💡 **Dettaglio pratico:** In produzione di solito si evita `reload = True` perché il controllo continuo delle modifiche sui file consuma risorse ed è pensato per lo sviluppo locale, ma durante le vostre prove in laboratorio scolastico o a casa è comodissimo.

### 🔗 Confronto con Altri Linguaggi

Chi ha configurato un server **Java** (ad esempio con una classe `main` che avvia un server integrato su una porta specifica) o un programma **C** con `socket`, `bind` e `listen` su `INADDR_ANY` riconoscerà subito la logica di `host` e `port`. In **C** dovreste scrivere decine di righe per gestire socket, indirizzi e loop di accettazione; qui `run(...)` racchiude tutto in una chiamata leggibile.

| ⚙️ Parametro di Avvio | 🎯 Significato Operativo | 🧪 Esempio d'Uso in Sviluppo |
| --- | --- | --- |
| `'main:app'` | Modulo e oggetto ASGI da caricare | Importa `app` da `main.py` |
| `http = 'httptools'` | Motore di parsing del protocollo HTTP | Analisi veloce di intestazioni e richieste |
| `host = '0.0.0.0'` | Interfacce di rete in ascolto | Raggiungibile in locale e sull'interfaccia di rete |
| `port = 3000` | Porta TCP del servizio web | Accesso tramite porta `3000` |
| `reload = True` | Ricaricamento automatico su modifiche | Comodo mentre scrivete codice e testate |

### 🎯 Sfida Pratica

1. 🎛️ Avviate [`main.py`](./main.py), aprite il browser all'indirizzo della porta `3000` e osservate i log stampati nel terminale quando caricate la pagina.
2. 🔄 Con `reload = True` attivo, cambiate il valore di `port` o aggiungete un commento in [`main.py`](./main.py) e salvate: cosa annota **Uvicorn** nella console?
3. 🌐 Spiegate la differenza pratica tra `host = '127.0.0.1'` e `host = '0.0.0.0'` quando lavorate su un PC collegato alla rete della scuola.

#### Riflessione 🦹‍♂️

*Anche il piano più elaborato funziona solo se sai su quale canale stai trasmettendo e su quale porta stai ascoltando.*

<a id="cap05-IT"></a>

## 🌐 Capitolo 5: HTTP, JSON e REST — Il Galateo delle Chiamate sul Web

Immaginate un gruppo di acrobati che si passano attrezzi durante un numero ad alta quota: non possono urlare frasi lunghe o improvvisare regole ogni secondo. 🤸‍♀️ Serve un linguaggio condiviso, chiaro e prevedibile. Sul web, questo galateo si basa su **HTTP**, **JSON** e sullo stile architetturale **REST** (spesso indicato come **ReST**).

### 📡 HTTP: Metodi, URL e Messaggi

Il protocollo **HTTP** (**HyperText Transfer Protocol**) funziona come un dialogo a domande e risposte: un **client** (come il browser o uno script) invia una **richiesta** a un **server**, e il server restituisce una **risposta**. Ogni richiesta contiene:

* 🧭 Un **metodo HTTP** che esprime l'intento dell'operazione (`GET`, `POST`, `PUT`, `DELETE`, e altri).
* 🔗 Un **percorso URL** (ad esempio `/` oppure `/api/people` oppure `/api/people/0`) che identifica la risorsa o il punto di accesso.
* 🧾 **Headers** (intestazioni) con metadati, come `Content-Type` o `Accept`.
* 📦 Un **body** (corpo), opzionale in `GET` o `DELETE`, ma centrale in `POST` e `PUT` quando si inviano dati strutturati.

La risposta del server include a sua volta un **codice di stato** (come `200` per successo, `404` o `422` per risorse non trovate o dati non validi, `500` per errori interni), gli header e il corpo della risposta.

### 📦 JSON: Il Formato Leggero per Scambiare Dati

**JSON** (**JavaScript Object Notation**) è un formato testuale leggero e leggibile sia dagli esseri umani sia dalle macchine, basato su coppie chiave-valore (`{ ... }`) e liste ordinate (`[ ... ]`). Anche se nasce nell'ecosistema JavaScript, oggi **JSON** è una lingua franca universale tra **Python**, **JavaScript**, **Java**, **C#**, app mobile e servizi web.

Ecco un esempio di oggetto persona in **JSON** coerente con i campi del nostro progetto:

```json
{
	"firstname": "Ada",
	"lastname": "Lovelace",
	"age": 36,
	"isMale": false
}
```

### 🏛️ Cosa Significa REST / ReST in una WebAPI

**REST** (**Representational State Transfer**) non è una libreria o un protocollo diverso da **HTTP**, ma un insieme di convenzioni architetturali per progettare servizi web. In una **WebAPI ReST**:

* 🗂️ Le risorse sono rappresentate da URL chiari (nel nostro progetto `/api/people` per la collezione di persone e `/api/people/{id}` per un singolo elemento identificato dall'indice).
* 🎭 I **metodi HTTP** mappano le azioni sulle risorse: `GET` per leggere, `POST` per creare, `PUT` per sostituire/aggiornare, `DELETE` per rimuovere.
* 🕊️ La comunicazione è tipicamente **stateless** (senza stato di sessione salvato sul server tra una chiamata e l'altra): ogni richiesta porta con sé le informazioni necessarie a essere compresa.

```mermaid
flowchart LR
	GET["📥 GET /api/people"] -->|"Legge lista"| R1["📋 Array JSON persone"]
	POST["➕ POST /api/people"] -->|"Crea nuovo record"| R2["✅ Oggetto JSON creato"]
	PUT["✏️ PUT /api/people/id"] -->|"Aggiorna record id"| R3["🔄 Oggetto JSON aggiornato"]
	DEL["🗑️ DELETE /api/people/id"] -->|"Rimuove record id"| R4["🧹 Oggetto JSON rimosso"]
```

### 🔀 Path Parameter vs Query Parameter: La Differenza Chiave

Quando inviate informazioni nell'URL di una richiesta HTTP, dovete distinguere tra **Path Parameter** e **Query Parameter**:

* 🛣️ **Path Parameter** (parametro di percorso): Fa parte integrante del percorso dell'URL e identifica una risorsa specifica. Nel nostro [`main.py`](./main.py), in `/api/people/{id}`, `{id}` è un path parameter: ad esempio `/api/people/2` indica l'elemento in posizione `2`.
* 🔎 **Query Parameter** (parametro di query): Appare dopo il punto interrogativo `?` sotto forma di coppie `chiave=valore` (separate da `&`), come `/api/people?limit=10&sort=asc`. Viene usato tipicamente per filtrare, ordinare, cercare o impaginare risultati senza cambiare l'identità principale della risorsa.

| 🧭 Caratteristica | 🛣️ Path Parameter | 🔎 Query Parameter |
| --- | --- | --- |
| 📍 Posizione nell'URL | Dentro il percorso, prima di `?` | Dopo `?`, in formato `chiave=valore` |
| 🎯 Scopo tipico | Identificare una risorsa specifica | Filtrare, cercare, ordinare o paginare |
| 🧩 Esempio | `/api/people/0` | `/api/people?min_age=18&active=true` |
| 🏗️ Nel nostro codice | Usato in `/api/people/{id}` | Non usato negli endpoint attuali di `main.py` |

### ⚖️ Confronto Rapido con SQL e Linguaggi Tipizzati

Se pensate a una tabella **SQL**, `GET /api/people` assomiglia a una `SELECT` sull'insieme, `POST /api/people` a una `INSERT`, `PUT /api/people/{id}` a un aggiornamento su una riga specifica e `DELETE /api/people/{id}` a una `DELETE` su quella riga. Rispetto a **Java** o **C#**, dove spesso si definiscono classi DTO o record con tipi espliciti, in **Python** **FastAPI** unisce type hints e **Pydantic** per leggere e validare automaticamente path parameter e corpi **JSON**.

### 🎯 Sfida Pratica

1. 🛣️ Osservate l'URL `/api/people/1` e l'URL `/api/people?age=17`: indicate qual è il **path parameter** e qual è il **query parameter**.
2. 📦 Scrivete a mano un oggetto **JSON** valido che rappresenti una persona di nome `"Alan"`, cognome `"Turing"`, età `41` e `isMale` impostato a `true`.
3. 🎭 Collegate ciascuno dei quattro metodi `GET`, `POST`, `PUT` e `DELETE` all'operazione corrispondente sulle risorse del progetto.

#### Riflessione 🤸‍♀️

*Una presa pulita a mezz'aria funziona solo quando entrambi sanno già dove cade la mano successiva.*

<a id="cap06-IT"></a>

## 🛡️ Capitolo 6: Pydantic e `model.py` — `BaseModel` e `Field` per Dati con i Muscoli

Immaginate una ballerina sul palco: ha un portamento elegante, ma sotto le scarpette e il costume ha muscoli allenati che reggono ogni salto e ogni rotazione. 💃 Nel nostro backend, i dati che arrivano dall'esterno non possono entrare alla cieca come un dizionario qualsiasi: serve una struttura forte che verifichi tipi, lunghezze e intervalli. Ed è qui che entra in scena **Pydantic** con [`model.py`](./model.py).

### 🧬 Analisi di `model.py`

Apriamo [`model.py`](./model.py) e leggiamo ogni singola riga:

```python
from pydantic import BaseModel, Field

class Person(BaseModel):
	firstname:str	=	Field(description= 'firstname', default= 'firstname', min_length= 2, max_length= 50)
	lastname:str	=	Field(description= 'lastname', default= 'lastname', min_length= 2, max_length= 50)
	age:int			=	Field(description= 'age', default= 17, ge= 0, le= 100)
	isMale:bool		=	Field(description= 'gender', default= True)
```

Vediamo cosa fa questo codice:

* la classe base di **Pydantic** per creare modelli dati validati, e `Field`, la funzione che permette di aggiungere metadati e vincoli a ciascun campo.
* `class Person`: Definisce il modello `Person`. Ereditando da `BaseModel`, `Person` non è solo una semplice classe con attributi: sa validare i dati in ingresso, convertire tipi compatibili quando ha senso, esporre i campi come attributi (`p.firstname`, `p.age`, ecc.) e integrarsi nativamente con **FastAPI** e con lo schema **JSON** dell'API.
* Dichiara `firstname` come stringa (`str`), con valore predefinito `'firstname'`, descrizione `'firstname'`, lunghezza minima di `2` caratteri (`min_length= 2`) e lunghezza massima di `50` caratteri (`max_length= 50`).
* Stessa struttura per `lastname`: stringa tra `2` e `50` caratteri, con valore predefinito `'lastname'`.
* Dichiara `age` come intero (`int`), con valore predefinito `17`, e impone due vincoli numerici: `ge= 0` significa **greater than or equal to** `0` (maggiore o uguale a `0`) e `le= 100` significa **less than or equal to** `100` (minore o uguale a `100`).
* Dichiara `isMale` come booleano (`bool`), con descrizione `'gender'` e valore predefinito `True`.

```mermaid
flowchart TD
	Input["📥 Dati in ingresso dizionario o JSON"] --> BM["🛡️ Person BaseModel"]
	BM --> F1["🔤 firstname str min 2 max 50"]
	BM --> F2["🔤 lastname str min 2 max 50"]
	BM --> F3["🔢 age int ge 0 le 100"]
	BM --> F4["🔘 isMale bool default True"]
	F1 --> OK{"✅ Tutti i vincoli soddisfatti"}
	F2 --> OK
	F3 --> OK
	F4 --> OK
	OK -->|"Sì"| Inst["✨ Oggetto Person valido"]
	OK -->|"No"| Err["🚫 Errore di validazione"]
```

### 🧪 Vincoli a Colpo d'Occhio

| 🏷️ Campo | 🧬 Tipo | ⚙️ Vincoli `Field` | 📌 Default |
| --- | --- | --- | --- |
| `firstname` | `str` | Lunghezza da `2` a `50` caratteri | `'firstname'` |
| `lastname` | `str` | Lunghezza da `2` a `50` caratteri | `'lastname'` |
| `age` | `int` | `0` minore o uguale a `age` minore o uguale a `100` | `17` |
| `isMale` | `bool` | Nessun vincolo numerico/testuale extra | `True` |

### 🔍 Confronto con Altri Linguaggi

Se conoscete **Java** o **C#**, potete pensare a `Person` come a una classe dati (o DTO / model) con proprietà tipizzate e regole di validazione. In **C** invece una `struct` contiene solo la disposizione dei campi in memoria e non esegue automaticamente controlli sui valori assegnati: se scrivete un numero fuori range o una stringa troppo lunga, dovete controllare tutto manualmente. **Pydantic** unisce la chiarezza della dichiarazione di tipo in **Python** a una validazione automatica dichiarativa.

### 🎯 Sfida Pratica

1. 🧪 Provate a immaginare un payload con `firstname: "A"` e `age: 150`: quale vincolo di `Person` in [`model.py`](./model.py) viene violato in ciascuno dei due campi?
2. 🔢 Spiegate cosa significano le sigle `ge` e `le` applicate ad `age` nel modello `Person`.
3. 🧬 Quali sono i quattro attributi esposti da un'istanza valida di `Person`?

#### Riflessione 💃

*La grazia sul palco nasce da muscoli allenati a rispettare ogni limite senza perdere fluidità.*


<a id="cap07-IT"></a>

## 🔄 Capitolo 7: Serializzazione e Deserializzazione JSON — Tradurre Lingue tra Client e Server

Immaginate un supereroe in missione internazionale che parla solo italiano e incontra un alleato che capisce solo giapponese: senza un interprete rapido e affidabile, non riescono a scambiarsi nemmeno le coordinate del punto di ritrovo. 🦸‍♂️ Nel web, il browser (con JavaScript) e il server (con Python) vivono in ambienti diversi e si scambiano dati tramite il protocollo **HTTP**. Per capirsi senza fraintendimenti, usano **JSON** e due operazioni fondamentali: **deserializzazione** e **serializzazione**.

### 📥 Deserializzazione: Dal Testo JSON agli Oggetti Python

Quando il client invia una richiesta `POST` o `PUT` con un corpo **JSON**, sulla rete viaggiano byte/testo che rappresentano una struttura JSON. La **deserializzazione** è il processo con cui il server legge quei dati JSON, li analizza, li converte nei tipi corrispondenti e li trasforma in strutture/oggetti utilizzabili dal codice Python (come un'istanza di `Person` definita in [`model.py`](./model.py)).

Vediamo come [`main.py`](./main.py) riceve un oggetto `Person` negli endpoint `POST` e `PUT`:

```python
@app.post('/api/people', tags=['people'])
async def add_person(p:Person):
	peopleLst.append(p)
	return p
```

```python
@app.put('/api/people/{id}', tags=['people'])
async def modify_person(p:Person, id:ValidId):
	peopleLst[id] = p
	return p
```

Quando arriva la richiesta con corpo JSON, **FastAPI** e **Pydantic** si occupano di deserializzare il payload JSON, validarlo secondo le regole di `Person` e passare alla funzione `add_person` o `modify_person` un oggetto `p` già pronto come istanza di `Person`.

### 📤 Serializzazione: Dalle Strutture Python al JSON nella Risposta HTTP

La **serializzazione** è il percorso inverso: il server prende una struttura o un oggetto Python (per esempio l'oggetto `Person` restituito da `add_person` o la lista `peopleLst:list[Person]` restituita da `show_people`) e lo trasforma in una rappresentazione **JSON** da inviare nel corpo della risposta HTTP.

Osserviamo in [`main.py`](./main.py) come vengono restituiti i dati:

```python
@app.get('/api/people', tags=['people'])
async def show_people():
	return peopleLst
```

Quando `show_people()` restituisce `peopleLst` (che contiene oggetti `Person`), **FastAPI** serializza la lista e ciascun elemento `Person` in JSON così che il client possa riceverli e leggerli facilmente in JavaScript.

```mermaid
flowchart LR
	A["🌐 Client invia JSON"] -->|"1. Deserializzazione e validazione"| B["🛡️ Oggetto Person in Python"]
	B -->|"2. Elaborazione in main.py"| C["📋 peopleLst"]
	C -->|"3. Serializzazione in JSON"| D["📡 Risposta HTTP con JSON"]
	D -->|"4. JSON.parse o res.json"| E["⚡ Oggetto in JavaScript"]
```

### 🧾 Header HTTP e `Content-Type`

Nei pacchetti **HTTP**, gli **header** (intestazioni) accompagnano richiesta e risposta per descrivere il contenuto scambiato. Quando inviate dati **JSON** in una richiesta (come vedremo meglio nel capitolo su `app.js`), l'header `Content-Type: application/json` informa il server che il corpo della richiesta è formattato come **JSON**. Allo stesso modo, nella risposta, l'header `Content-Type` indica al client il formato dei dati restituiti.

| 🔄 Direzione | 🧩 Operazione | 📥 Ingresso | 📤 Uscita |
| --- | --- | --- | --- |
| Client verso Server | Deserializzazione | Corpo richiesta in formato JSON | Oggetto `Person` validato in Python |
| Server verso Client | Serializzazione | Oggetto `Person` o `list[Person]` | Corpo risposta in formato JSON |

### ⚖️ Confronto con Altri Linguaggi

Se in **C** avete mai scritto a mano una funzione per leggere una stringa di testo e riempire una `struct`, oppure salvato una `struct` su file, sapete quanto sia facile sbagliare offset o tipi. In **Java** o **C#** esistono librerie dedicate (come Jackson/Gson in Java o `System.Text.Json` in C#) che mappano oggetti su JSON. In **FastAPI** con **Pydantic**, questa conversione avviene in modo strettamente integrato con le annotazioni di tipo di Python.

### 🎯 Sfida Pratica

1. 🔄 Spiegate con parole vostre la differenza tra **serializzazione** e **deserializzazione** nel contesto di una chiamata `POST /api/people`.
2. 🧾 A cosa serve l'header `Content-Type: application/json` quando il client invia dati al server?
3. 📋 Cosa restituisce `show_people()` in [`main.py`](./main.py) dal punto di vista del codice Python e cosa riceve alla fine il client sul web?

#### Riflessione 🦸‍♂️

*Un buon traduttore non cambia il senso del messaggio: cambia solo l'alfabeto così che entrambe le parti possano capirsi al volo.*

<a id="cap08-IT"></a>

## 🎯 Capitolo 8: `Annotated` e `AfterValidator` — Controlli Personalizzati con Stile

Immaginate una super cattiva che mette una trappola laser su una porta blindata: non basta che la persona sia vestita bene, deve anche avere il pass valido per quel corridoio preciso. 🦹‍♀️ A volte i vincoli standard di un campo (come "è un `int`") non bastano: serve una regola su misura legata allo stato attuale dell'applicazione. In [`main.py`](./main.py), questo accade con l'indice `id` usato per accedere alla lista `peopleLst`.

### 🧰 Analisi di `check_index` e `ValidId`

Leggiamo la porzione di [`main.py`](./main.py) dedicata alla lista `peopleLst` e a `ValidId`:

```python
from typing import Annotated
from pydantic import AfterValidator

peopleLst:list[Person] = []

def check_index(v: int) -> int:
	assert v >= 0 and v < len(peopleLst), 'Invalid index'
	return v

ValidId = Annotated[int, AfterValidator(check_index)]
```

Vediamo come lavorano insieme questi elementi:

* `peopleLst:list[Person] = []`: Crea una lista vuota in memoria destinata a contenere oggetti di tipo `Person`.
* `check_index(v: int) -> int`: È una funzione di validazione che riceve un intero `v` e verifica con `assert v >= 0 and v < len(peopleLst), 'Invalid index'` che l'indice sia maggiore o uguale a `0` e strettamente minore della lunghezza attuale di `peopleLst` (in modo da rientrare negli indici validi da `0` fino a `len(peopleLst) - 1`). Se il controllo passa, restituisce `v`.
* `Annotated[int, AfterValidator(check_index)]`: `Annotated` (importato da `typing`) permette di affiancare a un tipo base (`int`) uno o più metadati o validatori. `AfterValidator(check_index)` (importato da `pydantic`) dice a **Pydantic** di eseguire `check_index` **dopo** che il valore è stato analizzato/validato come `int`.
* `ValidId = Annotated[int, AfterValidator(check_index)]`: Crea un alias di tipo riutilizzabile chiamato `ValidId`. Così, nelle route che ricevono `id:ValidId`, **FastAPI** e **Pydantic** applicano automaticamente la validazione tramite `check_index`.

```mermaid
flowchart TD
	Raw["🔢 Valore ricevuto per id"] --> IntCheck["⚙️ Conversione e controllo tipo int"]
	IntCheck -->|"Valido come int"| After["🔎 AfterValidator check_index"]
	After --> Cond{"0 minore o uguale v e v minore di len peopleLst"}
	Cond -->|"Vero"| ReturnV["✅ Restituisce v come ValidId"]
	Cond -->|"Falso"| Fail["❌ Fallisce validazione Invalid index"]
```

### 🔍 Dove Viene Usato `ValidId` in `main.py`

In [`main.py`](./main.py), `ValidId` compare nella firma di due endpoint:

* `delete_person(id:ValidId)` su `DELETE /api/people/{id}`
* `modify_person(p:Person, id:ValidId)` su `PUT /api/people/{id}`

Grazie a `id:ValidId`, se qualcuno chiede di modificare o cancellare un indice negativo oppure un indice fuori dai limiti attuali di `peopleLst`, la validazione intercetta il problema prima che l'operazione vada a segno sulla lista.

### ⚖️ Confronto con Altri Linguaggi

In **C**, accedere a `peopleLst[id]` con un indice fuori dai limiti può causare **undefined behavior** (comportamento indefinito) o crash immediato per accesso fuori memoria. In **Java** o **C#**, un indice fuori range solleva eccezioni a runtime come `IndexOutOfBoundsException` o `ArgumentOutOfRangeException`. Qui `Annotated` insieme ad `AfterValidator` esprime il controllo direttamente nel tipo del parametro `ValidId`, rendendo esplicita la regola nel codice Python.

### 🎯 Sfida Pratica

1. 🧪 Supponete che `peopleLst` contenga `2` elementi (quindi indici validi `0` e `1`): quale esito ha `check_index` per `v = 0`, `v = 2` e `v = -1`?
2. 🔎 Cosa significa il nome `AfterValidator` rispetto al momento in cui viene eseguita la funzione `check_index`?
3. 🏷️ In quali due endpoint di [`main.py`](./main.py) viene utilizzato il tipo `ValidId`?

#### Riflessione 🦹‍♀️

*Controllare il varco prima di far scattare il meccanismo evita che l'intero sistema finisca fuori bersaglio.*

<a id="cap09-IT"></a>

## 🛠️ Capitolo 9: Gli Endpoint CRUD — Creare, Leggere, Aggiornare e Cancellare Persone

Immaginate una maratoneta che gestisce il registro dei partecipanti a una corsa: deve poter iscrivere un nuovo atleta, leggere l'elenco completo, aggiornare i dati di un iscritto e ritirare un pettorale se qualcuno rinuncia. 🏃‍♀️ Nel mondo delle **WebAPI ReST**, queste quattro operazioni fondamentali si chiamano **CRUD**: **C**reate, **R**ead, **U**pdate e **D**elete.

### 📋 Le Quattro Operazioni CRUD in `main.py`

Esaminiamo le route definite in [`main.py`](./main.py) sotto il tag `['people']`:

```python
@app.post('/api/people', tags=['people'])
async def add_person(p:Person):
	peopleLst.append(p)
	return p

@app.get('/api/people', tags=['people'])
async def show_people():
	return peopleLst

@app.delete('/api/people/{id}', tags=['people'])
async def delete_person(id:ValidId):
	return peopleLst.pop(id)

@app.put('/api/people/{id}', tags=['people'])
async def modify_person(p:Person, id:ValidId):
	peopleLst[id] = p
	return p
```

Analizziamo ciascun endpoint nel dettaglio:

* **Create (`POST /api/people` -> `add_person(p:Person)`):** Riceve un oggetto `p` validato come `Person`, lo aggiunge in fondo a `peopleLst` con `peopleLst.append(p)` e restituisce `p`.
* **Read (`GET /api/people` -> `show_people()`):** Non richiede parametri e restituisce l'intera lista `peopleLst`, che verrà serializzata in JSON.
* **Delete (`DELETE /api/people/{id}` -> `delete_person(id:ValidId)`):** Riceve `{id}` come path parameter validato tramite `ValidId`, rimuove e restituisce l'elemento in posizione `id` tramite `peopleLst.pop(id)`.
* **Update (`PUT /api/people/{id}` -> `modify_person(p:Person, id:ValidId)`):** Riceve il nuovo oggetto `p` (`Person`) e l'indice `id` (`ValidId`), sovrascrive l'elemento alla posizione `id` in `peopleLst[id] = p` e restituisce `p`.

```mermaid
flowchart LR
	subgraph CRUD["🛠️ Operazioni CRUD su peopleLst"]
		C["➕ Create POST /api/people peopleLst.append p"]
		R["📖 Read GET /api/people return peopleLst"]
		U["✏️ Update PUT /api/people/id peopleLst id = p"]
		D["🗑️ Delete DELETE /api/people/id peopleLst.pop id"]
	end
```

### 🔍 Osservazioni su `async def` e sul Tag `['people']`

Notate due dettagli ricorrenti in questi endpoint:

* `async def`: Le funzioni degli endpoint sono dichiarate come coroutines asincrone (`async def`), in linea con l'ecosistema asincrono di **FastAPI** e **Uvicorn**.
* `tags=['people']`: Raggruppa questi endpoint sotto l'etichetta `people` nella documentazione interattiva generata automaticamente da **FastAPI** (come Swagger UI su `/docs` o ReDoc su `/redoc`).

| 🔤 Lettera CRUD | 🌐 Metodo HTTP | 🔗 Percorso | ⚙️ Funzione in `main.py` | 📦 Azione su `peopleLst` |
| --- | --- | --- | --- | --- |
| **C**reate | `POST` | `/api/people` | `add_person(p:Person)` | `peopleLst.append(p)` |
| **R**ead | `GET` | `/api/people` | `show_people()` | Restituisce `peopleLst` |
| **U**pdate | `PUT` | `/api/people/{id}` | `modify_person(p:Person, id:ValidId)` | `peopleLst[id] = p` |
| **D**elete | `DELETE` | `/api/people/{id}` | `delete_person(id:ValidId)` | `peopleLst.pop(id)` |

### ⚖️ Confronto con SQL e Altri Linguaggi

In **SQL**, **C** corrisponde a `INSERT`, **R** a `SELECT`, **U** a `UPDATE` e **D** a `DELETE`. Rispetto a una query **SQL** su tabella con chiave primaria autoincrementale, qui la posizione in `peopleLst` funge da indice (`id`): quando fate `pop(id)`, gli elementi successivi scalano di posizione, un comportamento tipico delle liste indicizzate in memoria di cui è utile tenere conto quando si usano indici posizionali.

### 🎯 Sfida Pratica

1. 🛠️ Quale funzione di [`main.py`](./main.py) viene eseguita per aggiornare i dati di una persona già presente e quali parametri riceve?
2. 🗑️ Cosa fa esattamente `peopleLst.pop(id)` dentro `delete_person`?
3. 🏷️ A cosa serve il parametro `tags=['people']` nei decoratori `@app.post`, `@app.get`, `@app.delete` e `@app.put`?

#### Riflessione 🏃‍♀️

*Ogni chilometro del percorso ha il suo passo: aggiungere, leggere, correggere e lasciare andare ciò che non serve più.*

<a id="cap10-IT"></a>

## 🎨 Capitolo 10: Jinja2 e [`people.html`](./templates/people.html) — Dare un Volto HTML alla Pagina

Immaginate un ballerino che ha imparato a memoria tutti i passi, ma deve ancora indossare il costume giusto e salire sul palcoscenico davanti al pubblico. 🕺 Finora abbiamo visto come funziona il backend con **FastAPI** e **Pydantic**, ma un utente sul browser vuole vedere una pagina **HTML** ben strutturata. Qui entrano in gioco **Jinja2** (il motore di template) e [`people.html`](./templates/people.html).

### 🔗 Collegare `Jinja2Templates` e la Route `/` in `main.py`

Vediamo come [`main.py`](./main.py) configura **Jinja2** e risponde alla richiesta `GET /`:

```python
from fastapi import FastAPI, Request
from fastapi.responses import HTMLResponse
from fastapi.templating import Jinja2Templates

templates = Jinja2Templates (
	directory = 'templates'
)

@app.get('/', response_class = HTMLResponse)
async def home(req:Request):
	return templates.TemplateResponse( req, 'people.html', { } )
```

Osserviamo i dettagli chiave:

* `Jinja2Templates (directory = 'templates')`: Indica a **FastAPI** che i template HTML si trovano nella cartella [`templates`](./templates).
* `@app.get('/', response_class = HTMLResponse)`: Associa la route radice `/` alla funzione `home` e specifica che la risposta è di tipo `HTMLResponse`.
* `templates.TemplateResponse( req, 'people.html', { } )`: Riceve la richiesta `req:Request`, il nome del file template [`'people.html'`](./templates/people.html) e il dizionario di contesto `{ }` (vuoto perché in questo progetto i dati dinamici della tabella vengono poi caricati via JavaScript).

### 🧩 Cosa Contiene [`people.html`](./templates/people.html)

Esaminiamo le parti principali di [`people.html`](./templates/people.html):

```html
<!doctype html>
<html lang="it">
<head>
<meta charset="utf-8" />
...
<body onload="people()">
<script src="{{url_for('static', path='js/app.js')}}"></script>

```

Notate due cose fondamentali:

1. **Espressioni Jinja2 `{{ url_for(...) }}`:** **Jinja2** valuta le espressioni racchiuse tra `{{ ... }}` lato server prima di inviare l'HTML al browser. `url_for('static', path='css/peoplestyle.css')` e `url_for('static', path='js/app.js')` risolvono dinamicamente l'URL verso i file statici montati su `/static`.
2. **`onload="people()"`:** Appena la pagina completa il caricamento iniziale, il browser invoca la funzione JavaScript `people()` definita in `app.js` per popolare la tabella.

Vediamo ora la struttura della tabella in [`people.html`](./templates/people.html):

```html
<table>
<thead>
<tr>
<th>firstname</th>
<th>lastname</th>
<th>age</th>
<th>gender</th>
<th id="gear" colspan="2"><span class="ms-icon">settings</span></th>
</tr>
<tr>
<td><input type="text" id="firstname_X" placeholder="(firstname)" aria-label="firstname" required /></td>
<td><input type="text" id="lastname_X" placeholder="(lastname)" aria-label="lastname" required /></td>
<td><input type="number" id="age_X" placeholder="(age)" aria-label="age" min="0" max="100" required /></td>
<td>
<select id="isMale_X" aria-label="isMale" required >
	<option disabled selected></option>
	<option value="true">♂</option>
	<option value="false">♀</option>
</select>
</td>
<td id="backspace" onclick="erase()"><span class="ms-icon ms-btn">backspace</span></td>
<td id="add" onclick="addPerson()"><span class="ms-icon ms-btn">add</span></td>
</tr>
</thead>
<tbody id="peopleLst">
</tbody>
</table>
```

Ecco come è organizzata la tabella:

* **Prima riga di `<thead>`:** Intestazioni `firstname`, `lastname`, `age`, `gender` e una cella con `colspan="2"` (`id="gear"`) che ospita l'icona `settings`.
* **Seconda riga di `<thead>`:** Barra di inserimento rapido con input `#firstname_X`, `#lastname_X`, `#age_X` (con `min="0"` e `max="100"`), la tendina `<select id="isMale_X">` con opzioni `true` (`♂`) e `false` (`♀`), e i due pulsanti azione `#backspace` (`onclick="erase()"`) e `#add` (`onclick="addPerson()"`).
* **`<tbody id="peopleLst">`:** Corpo della tabella inizialmente vuoto, che verrà riempito dinamicamente da `app.js`.

```mermaid
flowchart TD
	Req["🌐 GET /"] --> Home["⚙️ main.py home req"]
	Home --> J2["🎨 Jinja2 TemplateResponse people.html"]
	J2 --> Res["📄 HTML con url_for CSS e JS"]
	Res --> Load["⚡ Browser carica CSS e JS"]
	Load --> OnLoad["🔄 onload esegue people in app.js"]
```

### ⚖️ Confronto con Altri Linguaggi

Se conoscete **Java** (ad esempio con Thymeleaf o JSP) o **C#** (con Razor), il meccanismo di template server-side che genera HTML a partire da un modello o contesto vi sarà familiare. Qui la sintassi `{{ ... }}` appartiene a **Jinja2**, uno dei template engine più diffusi nell'ecosistema Python.

### 🎯 Sfida Pratica

1. 🔗 A cosa serve `url_for('static', path='css/peoplestyle.css')` dentro [`people.html`](./templates/people.html)?
2. ⌨️ Quali sono gli `id` dei campi di inserimento rapido nella seconda riga di `<thead>` e quali funzioni vengono richiamate cliccando su `backspace` e su `add`?
3. 📋 Perché `<tbody id="peopleLst">` è vuoto nell'HTML iniziale?

#### Riflessione 🕺

*Il palco si illumina davvero quando il template unisce la struttura giusta al momento esatto dell'ingresso.*

<a id="cap11-IT"></a>

## 💅 Capitolo 11: File Statici e CSS — Vestire la Tabella con Classe

Immaginate un acrobata che esegue una verticale perfetta su una barra, ma con le luci spente e un costume sbiadito: il gesto tecnico c'è, ma l'impatto visivo è tutt'altra cosa. 🤸‍♂️ Nel web, **HTML** dà la struttura e il **CSS** dà l'aspetto visivo, i colori, gli spazi e le icone. Vediamo come **FastAPI** espone i file statici e come [`peoplestyle.css`](./static/css/peoplestyle.css) modella l'interfaccia.

### 🗂️ Montare la Cartella `/static` in `main.py`

In [`main.py`](./main.py), la cartella `static` viene collegata all'applicazione tramite `StaticFiles`:

```python
from fastapi.staticfiles import StaticFiles

app.mount(
	'/static',
	app = StaticFiles(directory = 'static'),
	name = 'static'
)
```

Grazie a `app.mount('/static', app = StaticFiles(directory = 'static'), name = 'static')`, qualsiasi file presente nella cartella `static` (come `css/peoplestyle.css` o `js/app.js`) può essere servito direttamente dal server sotto il percorso `/static/...`.

### 🎨 Variabili CSS, Card della Tabella e Stati delle Azioni

In [`peoplestyle.css`](./static/css/peoplestyle.css), troviamo diverse scelte stilistiche interessanti:

```css
:root {
	--bg-color: #0f172a;
	--card-bg: #1e293b;
	--text-color: #f8fafc;
	--text-muted: #94a3b8;
	--accent-color: #38bdf8;
	--accent-hover: #0ea5e9;
	--danger-color: #f87171;
	--success-color: #4ade80;
	--border-color: #334155;
	--radius: 12px;
}

```

Le **custom properties** (variabili CSS) dichiarate in `:root` centralizzano la palette scura (`#0f172a` per lo sfondo, `#1e293b` per la card, `#38bdf8` come colore d'accento, `#f87171` per il pericolo/eliminazione, `#4ade80` per il salvataggio) e il raggio degli angoli (`12px`).

Vediamo anche come vengono gestite le icone e gli stati di modifica/eliminazione tramite pseudo-elementi `::before` e **Material Symbols Outlined**:

```css
/* Stato normale: modifica */
.toggle_on::before {
	content: "edit";
	color: var(--accent-color);
	font-variation-settings: 'FILL' 1, 'wght' 400, 'GRAD' 0, 'opsz' 24;
}

/* Stato in modifica: salva */
.toggle_off::before {
	content: "check_circle";
	color: var(--success-color);
	font-variation-settings: 'FILL' 1, 'wght' 400, 'GRAD' 0, 'opsz' 24;
}

/* Stato normale: elimina */
.delete::before {
	content: "delete";
	color: var(--danger-color);
}

/* Stato in modifica: annulla */
.abort::before {
	content: "close";
	color: var(--text-muted);
}
```

Notate come la stessa riga possa cambiare aspetto visivo cambiando classe (`toggle_on` -> `toggle_off` per salvare, e `delete` -> `abort` per annullare la modifica), mostrando il nome del glifo (`edit`, `check_circle`, `delete`, `close`) tramite `content` e il font **Material Symbols Outlined**.

```mermaid
flowchart LR
	Norm["✏️ Modalità normale: toggle_on e delete"] -->|"Click modifica"| Edit["💾 Modalità modifica: toggle_off e abort"]
	Edit -->|"Click salva o annulla o ricarica"| Norm
```

### ⚖️ Confronto con Altri Linguaggi

A differenza della logica di calcolo o controllo in **Python**, **Java**, **C#** o **C**, il **CSS** è un linguaggio dichiarativo di stile: descrive **come** gli elementi selezionati devono apparire e reagire a stati come `:hover` o al cambio di classe. Centralizzare i colori in `:root` ha un vantaggio simile all'uso di costanti in un programma: se volete cambiare il colore d'accento dell'intera interfaccia, modificate un solo punto.

### 🎯 Sfida Pratica

1. 🎨 Quale riga in [`main.py`](./main.py) rende accessibili i file della cartella `static` all'URL `/static`?
2. 🔄 Quali classi CSS indicano rispettivamente lo stato normale di modifica e lo stato di salvataggio durante la modifica di una riga?
3. 🌈 Provate a individuare in [`peoplestyle.css`](./static/css/peoplestyle.css) quali variabili in `:root` controllano lo sfondo generale (`body`) e il colore associato all'eliminazione.

#### Riflessione 🤸‍♂️

*Un equilibrio ben calibrato non appesantisce il movimento: lo rende nitido anche al limite.*

<a id="cap12-IT"></a>

## ⚙️ Capitolo 12: JavaScript, `fetch` e `async/await` in `app.js` — Far Parlare il Browser con l'API

Immaginate una ballerina che dialoga in tempo reale con la regia durante lo spettacolo: manda un segnale quando entra in scena, chiede l'elenco delle battute aggiornate, aggiorna un dettaglio al volo o rimuove un oggetto di scena, senza che l'intero teatro debba chiudere le porte e riaprire. 💃 Nel browser, questo dialogo asincrono con il server avviene in [`app.js`](./static/js/app.js) usando **`fetch`**, **Promises** e **`async/await`**.

### 📡 Come Funziona `fetch` e `requestJson`

La funzione globale **`fetch(url, options)`** nei browser moderni avvia una richiesta **HTTP** verso `url` e restituisce una **Promise** che si risolve con un oggetto `Response` quando arrivano gli header della risposta dal server.

Osserviamo `requestJson` in [`app.js`](./static/js/app.js):

```javascript
const API_URL = './api/people';
const $ = (selector) => document.querySelector(selector);

// Perform a JSON HTTP request and throw on non-OK responses
const requestJson = async (url, options = {}) => {
	const res = await fetch(url, options);
	if (!res.ok) throw new Error(`HTTP ${res.status}`);
	return res.json();
};
```

Vediamo cosa accade riga per riga:

* `const res = await fetch(url, options);`: `await` sospende l'esecuzione della funzione `async` finché la `Promise` restituita da `fetch` non si risolve in `res` (`Response`), senza bloccare l'intero thread del browser.
* `if (!res.ok) throw new Error(\`HTTP ${res.status}`);`: Controlla `res.ok`(che è`true`per i codici di stato HTTP nella fascia`200–299`). Se la risposta non è `ok` (per esempio per un errore di validazione o un indice non valido), lancia un errore con il codice di stato HTTP.
* `return res.json();`: Legge il corpo della risposta HTTP e lo **deserializza** da testo **JSON** in strutture/oggetti JavaScript (anch'esso tramite una `Promise` attesa con `return`).

### ➕ Lettura, Creazione, Modifica ed Eliminazione in `app.js`

Vediamo come [`app.js`](./static/js/app.js) usa `requestJson` per tutte le operazioni **CRUD**:

```javascript
// CREATE: add a new person record
const addPerson = async () => {
	const person = {
		firstname: $('#firstname_X')?.value.trim() ?? '',
		lastname: $('#lastname_X')?.value.trim() ?? '',
		age: Number.parseInt($('#age_X')?.value.trim() ?? '', 10),
		isMale: $('#isMale_X')?.value === 'true'
	};
	if (!isValidPerson(person)) {
		alert('Something is wrong!');
		return;
	}
	try {
		await requestJson(API_URL, {
			method: 'POST',
			headers: { 'Content-Type': 'application/json' },
			body: JSON.stringify(person)
		});
		await people();
	} catch (err) {
		console.error('Failed to create person:', err);
		alert('Unable to add person.');
	}
};
```

Osservate come viene costruita e inviata la richiesta `POST`:

1. Legge i valori dai campi `#firstname_X`, `#lastname_X`, `#age_X` e `#isMale_X`, convertendo `age` in intero base `10` con `Number.parseInt(..., 10)` e `isMale` in booleano confrontando con `'true'`.
2. Controlla i dati sul client con `isValidPerson(person)`.
3. Chiama `requestJson(API_URL, ...)` passando `method: 'POST'`, l'header `headers: { 'Content-Type': 'application/json' }` e `body: JSON.stringify(person)` (che **serializza** l'oggetto JavaScript `person` in una stringa **JSON**).
4. Dopo il successo, attende `await people()` per aggiornare la tabella sul DOM.

Vediamo anche `personList`, `modifyPerson`, `removePerson` e `people` in [`app.js`](./static/js/app.js):

```javascript
// READ: fetch the full list of people from the server
const personList = async () => {
	try {
		const data = await requestJson(API_URL);
		return Array.isArray(data) ? data : [];
	} catch (err) {
		console.error('Failed to load people:', err);
		return [];
	}
};

// UPDATE: update an existing person record by index
const modifyPerson = async (id = -1, person = {}) => {
	try {
		const updated = await requestJson(`${API_URL}/${id}`, {
			method: 'PUT',
			headers: { 'Content-Type': 'application/json' },
			body: JSON.stringify(person)
		});
		console.log('Updated person:', updated);
		await people();
	} catch (err) {
		console.error('Failed to update person:', err);
		alert('Unable to update record.');
	}
};

// DELETE: remove a person record by index
const removePerson = async (id = -1) => {
	try {
		const deleted = await requestJson(`${API_URL}/${id}`, { method: 'DELETE' });
		console.log('Deleted person:', deleted);
		await people();
	} catch (err) {
		console.error('Failed to delete person:', err);
		alert('Unable to delete record.');
	}
};
```

Infine, `editPerson(id)` trasforma le celle della riga `id` in campi `<input>` e `<select>` per la modifica inline, cambia le classi di `#toggle_${id}` e `#abort_${id}` in `toggle_off` e `abort`, e invia `modifyPerson(id, updatedPerson)` al salvataggio; mentre `people()` rigenera l'HTML dentro `#peopleLst` e chiama `erase()` per svuotare il form in alto.

```mermaid
sequenceDiagram
	autonumber
	participant U as 👆 Utente
	participant JS as ⚡ app.js
	participant F as 🌐 fetch HTTP
	participant API as 🐍 FastAPI main.py
	U->>JS: Click aggiungi o modifica o elimina
	JS->>JS: Legge campi e valida isValidPerson
	JS->>F: fetch con JSON.stringify e Content-Type application/json
	F->>API: Richiesta POST o PUT o DELETE
	API-->>F: Risposta HTTP con JSON
	F-->>JS: res.json deserializzato
	JS->>JS: Aggiorna tabella con people e svuota campi con erase
```

### ⚖️ Confronto con Altri Linguaggi

Se conoscete **Java** o **C#**, il costrutto `async` / `await` vi ricorderà la gestione asincrona basata su `CompletableFuture` o `Task` / `async` / `await` in C#: serve a scrivere codice asincrono leggibile in sequenza senza bloccare l'interfaccia utente. La differenza chiave qui è che il codice gira dentro il motore JavaScript del browser e comunica con il server **Python** tramite **HTTP** e **JSON**.

### 🎯 Sfida Pratica

1. 📡 In `requestJson`, cosa succede se il server risponde con un codice HTTP fuori dall'intervallo `200–299` (per esempio errore di validazione)?
2. 🔄 Spiegate la differenza tra `JSON.stringify(person)` e `res.json()` in `app.js`.
3. ✏️ Quali funzioni vengono collegate rispettivamente ai pulsanti di salvataggio/modifica (`#toggle_${id}`) e di eliminazione/annullamento (`#abort_${id}`) quando una riga è in modalità modifica?

#### Riflessione 💃

*Ogni passo asincrono trova il suo ritmo quando sai aspettare la battuta giusta senza fermare la musica.*

<a id="conclusioni-IT"></a>

## 🏁 Considerazioni Finali: Cosa Hai Costruito e Dove Andare Ora

Complimenti per aver seguito tutto il percorso! 🎉 Mettendo insieme i pezzi di questo progetto avete costruito una **WebAPI ReST** completa con **FastAPI**, validazione strutturata con **Pydantic** (`BaseModel`, `Field`, `Annotated`, `AfterValidator`), rendering HTML con **Jinja2**, stile con **CSS** e interazione asincrona lato browser con **JavaScript** (`fetch`, `async/await`).

### 🌟 Cosa Avete Imparato a Fare in Autonomia

* 🛠️ Impostare un **virtual environment** in **Python** e installare le dipendenze da [`requirements.txt`](./requirements.txt) su Windows e sistemi Unix-like.
* ⚡ Avviare un'applicazione **ASGI** con **Uvicorn** usando parametri come `'main:app'`, `host`, `port` e `reload`.
* 🛡️ Definire modelli validati con **Pydantic** e controlli personalizzati con `Annotated` e `AfterValidator`.
* 🔄 Gestire **serializzazione** e **deserializzazione** **JSON** tra client e server e distinguere tra **Path Parameter** e **Query Parameter**.
* 🎨 Collegare template **Jinja2**, file statici **CSS** e chiamate **HTTP** asincrone in **JavaScript** per realizzare operazioni **CRUD**.

### 🚀 Prossimi Passi Naturali

Quando vorrete spingere ancora oltre questo progetto, potrete valutare in futuro evoluzioni come collegare un database persistente (per esempio tramite **SQL**) al posto della lista in memoria `peopleLst`, rafforzare i controlli di validazione e gli errori HTTP, oppure strutturare il codice in moduli separati man mano che l'applicazione cresce. Per ora, avete già tra le mani una base solida per leggere, capire e modificare il codice con sicurezza! 💪

<a id="mappa-IT"></a>

## 🧠 Mappa Finale dei Concetti

```mermaid
mindmap
	root((🚀 Python FastAPI Jinja2 ReST))
		🧪 Ambiente e Avvio
			venv e requirements.txt
			ASGI e Uvicorn
			main:app host port reload
		🌐 Web e Protocolli
			HTTP GET POST PUT DELETE
			JSON serializzazione e deserializzazione
			Path Parameter vs Query Parameter
			Header Content-Type
		🛡️ Validazione Dati
			Pydantic BaseModel e Field
			Annotated e AfterValidator
			ValidId su peopleLst
		🎨 Frontend e Interazione
			Jinja2 templates/people.html
			StaticFiles e CSS peoplestyle.css
			JavaScript fetch e async/await
```

<a href="#TOP">&utrif; top &utrif;</a>

## 🔗 Links
[![linkedin](https://img.shields.io/badge/linkedin-0A66C2?style=for-the-badge&logo=linkedin&logoColor=white)](https://www.linkedin.com/in/biagio-rosario-greco-77145774/)
[![twitter](https://img.shields.io/badge/twitter-1DA1F2?style=for-the-badge&logo=twitter&logoColor=white)](https://twitter.com/birg_81)
[![gmail](https://img.shields.io/badge/gmail-D14836?style=for-the-badge&logo=gmail&logoColor=white)](mailto:birg81@gmail.com)
