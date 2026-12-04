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

(write here)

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

Vediamo come `app.js` usa `requestJson` per tutte le operazioni **CRUD**:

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