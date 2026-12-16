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
- [🔍 Capitolo 9: es0 contro es1, lettura guidata](#cap09-IT) (7 min)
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
	H --> I["🔍 es0 vs es1"]
	I --> J["🐛 Errori classici"]
```

L'ordine non è casuale. Prima capiamo **dove** vivono i dati (cap. 1), poi **come** li impacchettiamo (cap. 2), poi come ne chiediamo di nuovi (cap. 3 e 4) e come li colleghiamo (cap. 5). Solo dopo li salviamo su disco (cap. 6) e organizziamo il progetto (cap. 7 e 8). Alla fine mettiamo tutto alla prova leggendo due programmi veri (cap. 9) e imparando a non farli esplodere (cap. 10).

### 📂 Il campo di gioco: le cartelle es0 ed es1

Lavoreremo su **due versioni dello stesso programma**. Entrambe leggono punti 2D (coppie `x`, `y`) da un file di testo, li tengono in memoria e li stampano. Cambia il modo in cui li tengono.

```
readme-IT.md
es0/
	main.c
	PointsLib.c
	PointsLib.h
	pointsList.txt
	Makefile
es1/
	main.c
	PointsLib.c
	PointsLib.h
	pointsList.txt
	Makefile
```

| 🏷️ | 📁 es0 | 📁 es1 |
|---|---|---|
| 🧠 Contenitore dei punti | Array di struct, dimensione fissa | Lista concatenata, dimensione variabile |
| 📍 Dove vivono i dati | Stack | Heap |
| 💾 Persistenza | Lettura e scrittura (append) su file | Lettura da file, scrittura (append) su un secondo file |
| 🔗 Codice | [`main.c`](./es0/main.c), [`PointsLib.c`](./es0/PointsLib.c), [`PointsLib.h`](./es0/PointsLib.h) | [`main.c`](./es1/main.c), [`PointsLib.c`](./es1/PointsLib.c), [`PointsLib.h`](./es1/PointsLib.h) |

> 🎯 In tutta la guida vedrete solo **spezzoni** di codice. Il codice completo è nei file linkati: apriteli accanto alla guida, leggerli per intero fa parte dell'allenamento.

### 🎯 Perché proprio i punti 2D

Un punto sul piano è l'esempio ideale per cominciare: ha **due campi** (abbastanza per giustificare una struttura), si legge e si scrive facilmente in una riga di testo, e non richiede matematica. Dietro quei due numeri, però, si nascondono tutte le questioni di cui parleremo: dove tenere molti punti, come farli crescere, come salvarli e come ritrovarli. Se domani al posto di `x` e `y` ci fossero nome, punteggio e livello di un giocatore, la **struttura del programma** resterebbe identica.

### 🧭 Come leggere questa guida

Alcune icone ricorrono e vi dicono subito che tipo di blocco avete davanti.

| 🔖 Icona | 📖 Significato |
|---|---|
| 🎮 | Esempio dalla vita reale: videogiochi, macchine, cibo, uscite con gli amici |
| 🐛 | Caccia all'errore: un'imperfezione **voluta** nel codice di es0 o es1 |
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

Il caso di es1 è l'ultimo: `points` è una piccola variabile da 8 byte nello stack di `main`. Man mano che si leggono i punti, la variabile comincerà a puntare a un nodo nell'heap, che a sua volta punta a un altro nodo, e così via.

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

In `es0` la funzione `main` dichiara l'array e chiama `readPoints`. Ecco cosa succede allo stack:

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

Nel file [`PointsLib.h`](./es0/PointsLib.h) di es0 trovate:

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

La freccia è solo una scorciatoia: `ptr->x` e `(*ptr).x` sono la stessa identica cosa. Le parentesi servono perché il punto lega più forte dell'asterisco. Nel [`main.c`](./es0/main.c) di es0 trovate entrambe le forme una accanto all'altra, apposta:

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

In [es0](./es-0/) la [funzione di lettura](./es-0/PointsLib.c) riceve un puntatore al primo elemento dell'array e lavora per indice:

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

In [`main.c`](./es0/main.c) di es0 l'array ha 10 posti, fissati dalla macro `MAX_POINTS`. Se il file ne contiene 11, l'undicesimo viene ignorato. Se ne contiene 2, otto posti restano inutilizzati. Per cambiare il limite dovete **modificare il codice e ricompilare**.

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

### 🔨 Il caso reale in es1

Aprite [`PointsLib.c`](./es1/PointsLib.c) in es1. La funzione `appendNode` comincia così:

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

La funzione `freeList` di es1 mostra la prima regola in azione su molti blocchi:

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

Vediamo un caso concreto in cui `malloc` sostituisce l'array di es0, per capire la differenza di approccio. Il numero di punti lo decide l'utente a esecuzione in corso:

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

> 🧭 `realloc` non è usato nei file es0 ed es1. Lo studiamo perché è **l'alternativa naturale** alla lista: confrontarli vi farà capire perché la lista esiste.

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

Ogni tappa è un **nodo**: un dato più un puntatore al nodo successivo. Ecco la dichiarazione in [`PointsLib.h`](./es1/PointsLib.h) di es1:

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

| 🏷️ | 📏 Array (es0) | 🔗 Lista (es1) |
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

Per visitare tutti i nodi si parte da `head` e si segue `next` fino a trovare `NULL`. Questo è il cuore della funzione `printPoints` di es1:

```c
for(const LinkedList* cur = pList; cur != NULL; cur = cur->next)
	fprintf(outstream, "%.2f\t%.2f\n", cur->node.x, cur->node.y);
```

Mettetelo accanto al ciclo di es0:

```c
// es0: array
for(int i = 0; i < size && pList != NULL; i++)
	fprintf(outstream, "%.2f\t%.2f\n", pList[i].x, pList[i].y);

// es1: lista
for(const LinkedList* cur = pList; cur != NULL; cur = cur->next)
	fprintf(outstream, "%.2f\t%.2f\n", cur->node.x, cur->node.y);
```

L'indice `i` è diventato il puntatore `cur`, e `i++` è diventato `cur = cur->next`. La condizione di arresto non è più un numero, è un `NULL`. Notate anche che **la lista non ha bisogno del parametro `size`**: sa da sola quando finisce.

> 🐛 **Caccia all'errore.** In es0 la condizione `pList != NULL` è dentro il `for`, e viene controllata a *ogni* giro anche se `pList` non cambia mai. È una ridondanza voluta: un controllo prima del ciclo basterebbe.

### ➕ Aggiungere in coda: `appendNode`

Il cuore di es1 è questa [funzione](./es-1/PointsLib.c):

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

Notate che il nodo viene **allocato solo dopo** aver letto con successo un punto: nella condizione del `while` di `readPoints`, l'ordine `fscanf(...) == 2 && appendNode(...)` garantisce che non si crei mai un nodo vuoto. Mentre in es0 si scrive direttamente in `pList[count]`, in es1 si legge prima in una variabile d'appoggio (`Node tmp`) e solo se tutto va bene si crea il nodo.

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

In `main.c` di es1 la prima riga lo mostra bene: si dichiara `LinkedList* points = NULL;` e si passa `&points`.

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

Lo svantaggio è che l'ordine si **inverte**: il file `A, B, C` produrrebbe la lista `C, B, A`. Per questo es1 inserisce in coda.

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

I file **di testo** sono i più semplici: contengono caratteri leggibili, apribili con qualsiasi editor. Il vostro [`pointsList.txt`](./es1/pointsList.txt) è fatto così:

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

In [`PointsLib.c`](./es0/PointsLib.c) di es0 il ciclo contiene `!feof(f)`. Sembra ragionevole ("finché il file non è finito"), ma `feof` diventa vero **solo dopo** un tentativo di lettura fallito. Il controllo corretto è già il `fscanf(...) == 2`: l'altro è ridondante.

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

> 🐛 **Caccia all'errore.** In es0 la chiusura è `if(fname != NULL || outstream != stdout) fclose(outstream);`. Se `fopen` fallisce, `outstream` torna a `stdout` ma `fname != NULL` è ancora vero: il programma **chiude lo schermo**! In es1 la condizione è semplificata in `outstream != stdout`. Sapete spiegare perché basta?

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

### 📈 Cosa succede ad ogni esecuzione di es0

Qui c'è una sorpresa, voluta. In es0 il programma **legge** da `pointsList.txt` e poi **aggiunge** in append gli stessi punti allo stesso file. Partendo da 3 righe:

| 🔢 Esecuzione | 📖 Punti letti | ➕ Punti aggiunti | 📄 Righe a fine corsa |
|---|---|---|---|
| Inizio | | | 3 |
| 1ª | 3 | 3 | 6 |
| 2ª | 6 | 6 | 12 |
| 3ª | 10 (tetto) | 10 | 22 |
| 4ª | 10 | 10 | 32 |

Il file raddoppia finché non raggiunge il tetto di `MAX_POINTS`, poi cresce di 10 alla volta. È come mettere in loop la fotocopiatrice sul foglio da copiare.

In es1 la scelta è diversa: si legge da `pointsList.txt` e si scrive in append su un **secondo file**, `pointsListOut.txt`. L'input non cambia mai e l'output è un registro che cresce a ogni corsa, come un diario.

> 📌 **Da ricordare:** `"r"` legge (e il file deve esistere), `"w"` cancella e riparte, `"a"` aggiunge in fondo. Si controlla `fopen`, si controlla `fscanf == 2`, si chiude con `fclose`.

#### 🧪 Provate voi

Cambiate in es1 la modalità di apertura da `"a"` a `"w"` e lanciate il programma tre volte: cosa contiene `pointsListOut.txt`? Poi ripristinate `"a"` e ripetete.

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

Nel nostro progetto: [`PointsLib.h`](./es1/PointsLib.h) è il menù, [`PointsLib.c`](./es1/PointsLib.c) la cucina e [`main.c`](./es1/main.c) il cliente che ordina.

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

In [`PointsLib.c`](./es1/PointsLib.c) di es1 la funzione `appendNode` è dichiarata `static`. Significa che è visibile **solo dentro quel file**: `main.c` non può chiamarla, e non compare nell'header. È la cucina che ha un attrezzo che non figura nel menù. Per il programma principale conta solo `readPoints`, mentre `appendNode` è un dettaglio interno.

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

È identico in [`es0`](./es0/Makefile) e in [`es1`](./es1/Makefile): funziona in entrambi perché i **nomi dei file** sono gli stessi.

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
cd es0					# entro nella cartella (per es1: cd es1)
make						# compila
./main					# esegue
make clean			# elimina .o ed eseguibile
```

#### 🅱️ A mano

```
cd es0																										@# per es1: cd es1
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
2. **Eseguite il programma dalla cartella `es0` (o `es1`).** I nomi `pointsList.txt` e `pointsListOut.txt` sono relativi alla cartella **da cui lanciate**. Con `./es1/main` dalla cartella superiore il file non si trova, e il programma passa alla tastiera!
3. **`make clean` non tocca i file di dati.** Non cancella `pointsListOut.txt` e non ripristina `pointsList.txt` (che in es0 cresce a ogni corsa). Per riportarlo alle tre righe iniziali:
	```
	printf '0.12\t0.34\n0.56\t0.78\n1.00\t2.00\n' > pointsList.txt
	rm -f pointsListOut.txt
	```
	Il simbolo `>` è la versione da terminale della modalità `"w"`: cancella e riscrive.
4. **Da fuori cartella** potete compilare con `make -C es0`, ma poi rientrate nella cartella per eseguire (punto 2).
5. **Il C23.** Per provarlo sostituite `-std=c99` con `-std=c2x` nella riga `CFLAGS` del Makefile (o `-std=c23` con un gcc recente).

> 📌 **Da ricordare:** make confronta le date dei file e ricompila solo ciò che serve. Le righe dei comandi iniziano con una tabulazione. `make` compila, `./main` esegue, `make clean` ripulisce.

#### 🧪 Provate voi

Dopo `make`, aprite `PointsLib.h`, aggiungete uno spazio vuoto, salvate e lanciate di nuovo `make`. Quali comandi vengono rieseguiti? Perché?

#### Riflessione 🎻

*Un buon Makefile è una lista della spesa scritta da qualcuno che conosce già la ricetta.*

<a id="cap09-IT"></a>
## 🔍 Capitolo 9: es0 contro es1, lettura guidata

### 🎬 Il replay

Ora che avete tutti gli attrezzi, riguardiamo i due programmi con occhi nuovi. Aprite i file in due finestre affiancate:

- [`es0/main.c`](./es0/main.c) e [`es1/main.c`](./es1/main.c)
- [`es0/PointsLib.c`](./es0/PointsLib.c) e [`es1/PointsLib.c`](./es1/PointsLib.c)
- [`es0/PointsLib.h`](./es0/PointsLib.h) e [`es1/PointsLib.h`](./es1/PointsLib.h)

Fanno la stessa cosa dal punto di vista di chi li usa: leggono dei punti da `pointsList.txt` e li stampano. Ma sotto il cofano sono due macchine diverse.

### 📊 Il quadro generale

| 🏷️ | 📁 es0 | 📁 es1 |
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
// es0: 10 posti già pronti, anche se i punti sono 3
Point2D points[MAX_POINTS];
const int POINTS_LEN = readPoints(points, MAX_POINTS, FILE_NAME);

// es1: parto da una lista vuota, i nodi nascono durante la lettura
LinkedList* points = NULL;
readPoints(&points, MAX_POINTS, FILE_NAME);
```

Notate due dettagli. In es0 il valore restituito è conservato, perché serve per sapere quanti elementi dell'array sono **validi**. In es1 è ignorato, perché la lista sa già dove finisce: l'`NULL` del suo ultimo nodo basta.

### 🎯 Il cuore di es0: il puntatore a un elemento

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

### 🧬 Il cuore di es1: il percorso dei nodi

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
	subgraph E0["📁 es0"]
		direction TB
		A0["Array sullo stack"] --> B0["readPoints riempie l'array"]
		B0 --> C0["Modifica del punto p"]
		C0 --> D0["Stampa a video"]
		D0 --> E0b["Append sullo stesso file"]
	end
	subgraph E1["📁 es1"]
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
	subgraph S0["📁 es0: tutto nello stack"]
		Z0["points: 10 caselle da 16 byte = 160 byte, fissi"]
	end
	subgraph S1["📁 es1: puntatore nello stack, nodi nell'heap"]
		Z1["points: 8 byte"] --> N1["nodo da 24 byte"]
		N1 --> N2["nodo da 24 byte"]
		N2 --> N3["nodo da 24 byte"]
	end
```

Con 3 punti [es0](./es-0/) occupa comunque 160 byte, mentre [es1](./es-1/) ne usa circa 72 per i dati (più l'overhead dell'allocatore, che per ogni blocco aggiunge qualche byte di contabilità). Con 10 punti i numeri si avvicinano: il vantaggio della lista non è il risparmio, è **non dover decidere in anticipo**.

### 🎞️ Una corsa di [es1](./es-1/), fotogramma per fotogramma

Eseguiamo [`./main`](./es-1/main.c) in `es1` con un file da tre punti. Questo è l'intero spettacolo, dal sipario in su:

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

#### 🅰️ In es0

| 🔢 | 🔍 Cosa non va | 📖 Dove | 🛠️ Correzione |
|---|---|---|---|
| 1 | `!feof(f)` nel `for` è ridondante | [Cap. 6](#cap06-IT) | Eliminarlo: basta `fscanf(...) == 2` |
| 2 | `if(fname != NULL \|\| outstream != stdout) fclose(...)` può chiudere `stdout` | [Cap. 6](#cap06-IT) | Usare solo `outstream != stdout` |
| 3 | Con file **vuoto**, `readPoints` restituisce 0 ma `main` stampa comunque `points[0]`, non inizializzato | [Cap. 2](#cap02-IT) | Controllare `POINTS_LEN > 0` prima di usare `p` |
| 4 | Il programma legge **e** appende sullo stesso file: raddoppia a ogni corsa | [Cap. 6](#cap06-IT) | Scrivere su un file diverso (come es1) |
| 5 | `scanf` senza controllo del risultato: lettere digitate = ciclo infinito | [Cap. 6](#cap06-IT) | Controllare che restituisca 1 |
| 6 | `argc` e `argv` dichiarati e mai usati | Cap. 7 | Scrivere `int main(void)` |
| 7 | `(*p).x` e `p->y` mescolati | Cap. 2 | Scegliere sempre la freccia |
| 8 | `POINTS_LEN` in maiuscolo come se fosse una macro, ma è una variabile | [Cap. 7](#cap07-IT) | Chiamarla `pointsLen` |
| 9 | Blocco di commento con un array inizializzato abbandonato nel `main` | [Cap. 2](#cap07-IT) | Eliminare il codice morto |

#### 🅱️ In es1

| 🔢 | 🔍 Cosa non va | 📖 Dove | 🛠️ Correzione |
|---|---|---|---|
| 1 | `appendNode` chiamata dentro la condizione del `while` | [Cap. 5](#cap05-IT) | Spostarla nel corpo del ciclo |
| 2 | Il tetto `MAX_POINTS` **tronca in silenzio**: il file può avere 50 righe, se ne leggono 10 | [Cap. 9](#cap09-IT) | Avvisare o togliere il limite |
| 3 | Stesso `scanf` non controllato di es0 | [Cap. 6](#cap06-IT) | Controllare che restituisca 1 |
| 4 | `pointsListOut.txt` cresce a ogni esecuzione | [Cap. 6](#cap06-IT) | Aprire in `"w"` se si vuole l'ultimo stato soltanto |
| 5 | Il valore restituito da `readPoints` è ignorato in `main` | [Cap. 9](#cap09-IT) | Usarlo, ad esempio per stampare "letti N punti" |
| 6 | `printPoints` apre in append ma non avvisa se ripiega su `stdout` | [Cap. 6](#cap06-IT) | Segnalare l'errore su `stderr` |
| 7 | Il Makefile elenca a mano i file (`OBJS`) e dipende dall'header per tutti | [Cap. 8](#cap08-IT) | Tecniche di dipendenza automatica (fuori perimetro) |

> 🎮 Pensate a questa caccia come a un livello bonus: ogni imperfezione risolta è una stella raccolta.

### 🔀 Dal codice di es0 a quello di es1: l'itinerario di trasformazione

Se voleste trasformare es0 in es1 con le vostre mani, i passi sarebbero questi:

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

> 📌 **Da ricordare:** es0 e es1 risolvono lo stesso problema con strumenti diversi. L'array è semplice e rigido, la lista flessibile e più impegnativa. Scegliere bene è parte del mestiere.

#### 🧪 Provate voi

Correggete in es0 le imperfezioni 2 e 3 della tabella. Poi in es1 aggiungete la stampa di "Letti N punti" usando il valore restituito da `readPoints`.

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

1. **Leggere gli avvisi di `-Wall` e `-pedantic`.** Già in es0 e es1 sono attivi: non ignorateli mai.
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

Se provate a togliere la riga `freeList(points);` da `es1/main.c` e usate Valgrind, il rapporto dovrebbe segnalare circa **72 byte persi in 3 blocchi** con un file da 3 punti: 3 nodi da 24 byte, esattamente quelli che non avete restituito.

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

Inserite di proposito un leak in es1 (togliete `freeList`), poi un uso dopo il `free` (invertite le righe in `freeList`) e compilate con `-fsanitize=address`. Leggete i messaggi: riuscite a collegarli ai capitoli?

#### Riflessione 🪐

*I bug non spariscono con l'esperienza: cambiano soltanto il tempo che serve per riconoscerli.*

<a id="finali-IT"></a>

## 🏁 Considerazioni finali

### 🎬 Il riassunto del viaggio

Siete partiti da un array con dieci posti fissi e siete arrivati a una catena di nodi che cresce con i dati, si salva su file e si compila con un solo comando. Per riassumere il percorso, ecco dove trovare ciascun concetto, sia nella guida sia nel codice:

| 🧠 Concetto | 📖 Capitolo | 🔗 Dove lo vedete nel codice |
|---|---|---|
| Stack e heap | 1 | `points[MAX_POINTS]` in [`es0/main.c`](./es0/main.c), i nodi in [`es1/PointsLib.c`](./es1/PointsLib.c) |
| Strutture e `typedef` | 2 | [`es0/PointsLib.h`](./es0/PointsLib.h) |
| `malloc`, `sizeof`, `free` | 3 | `appendNode` e `freeList` in [`es1/PointsLib.c`](./es1/PointsLib.c) |
| `realloc` | 4 | Non presente: alternativa da confrontare |
| Liste concatenate | 5 | `struct LinkedList` in [`es1/PointsLib.h`](./es1/PointsLib.h) |
| File `r`, `w`, `a` | 6 | `readPoints` e `printPoints` in entrambe le cartelle |
| Header, sorgenti, linker | 7 | I tre file `.h`, `.c`, `main.c` |
| Make | 8 | [`es0/Makefile`](./es0/Makefile) e [`es1/Makefile`](./es1/Makefile) |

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

Il consiglio finale è pratico. Prendete es1 e fate una modifica alla volta: una funzione che conta i nodi, una che cerca un punto, una che lo cancella, una che salva tutto con `"w"`. Compilate ogni volta con `make`, guardate gli avvisi, tenete d'occhio i `free`. Fatelo con un videogioco, una rubrica di amici, una lista della spesa: le liste sono dappertutto, basta saperle riconoscere.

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
