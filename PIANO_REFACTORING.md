# Piano di riordino di `tamagotchi/` (refactoring)

> File di lavoro per Chiara: **non va mandato su GitHub** (non aggiungerlo ai commit).
> Contiene: analisi, struttura proposta, confronto, memoria, controllo di comportamento, rischi, domande aperte, e per ogni fase modello/effort e il prompt da incollare in una sessione nuova.

---

## 1. Analisi (com'è oggi)

- 31 file, circa 2.900 righe. 22 `.ino` uniti dall'IDE in ordine alfabetico, 6 `.h`.
- `dati.h` ha **circa 110 variabili globali**. Più di metà le usa **un solo modulo** (sono dati interni messi in comune solo per l'ordine alfabetico): es. `carezzaVelX`, `elasticoX`, `bufferMic`, `festaPronta`, `orchestraNotaMia`, `animBianco`…
- Globali usate da molti moduli (i veri "contratti"): `aspetto` (10 file), `bisogni` (11), `sensi` (8), `festaAttiva` (7), `schermataCorrente` (6), `costellazioneStelle` (6), `tempoContinuoS` (5), `dragX/dragY` (5), `voceAttiva` (3).
- `tamagotchi.ino` stampa ~25 valori interni di 9 moduli: è il motivo per cui quasi tutto deve stare in globale.
- `logica_stato.ino` chiama 25 funzioni in un ordine preciso: è il punto di aggancio della vita della stella.
- Dipendenze incrociate: bisogni ↔ carezza ↔ movimento/festa (si leggono a vicenda `festaAttiva`, `tempoContinuoS`, `scossaRecente`); radio ↔ unisono (la radio legge `aspetto.colore`, `stellaDisponibile()`, `unisonoFase`; l'unisono legge l'elenco della radio); costellazione/animazione ↔ menu ↔ stato (cambiano `schermataCorrente` e ritoccano `aspetto`).
- Regole violate oggi (da sistemare spostando, senza cambiare comportamento): `logica_memoria.ino` legge il tocco direttamente (`CoreS3.Touch`), `setup()` e `aggiornaSlider()` chiamano `CoreS3.Speaker.setVolume` fuori da `sensori`.
- **Codice morto** (mai chiamato): `aggiornaSlider()`, `disegnaSlider()`, `disegnaValori()`, la variabile `sliderInUso` (sempre falsa), le costanti `SLIDER_*`, `VALORI_*` e `VOLUME_SUONO` ("non più usato").

### Simulazione delle 5 richieste tipiche (file toccati)

| Richiesta | Oggi | Dopo il riordino |
|---|---|---|
| Nuovo stato (es. NOTTE) | nuovo `.ino` + `dati.h` + `config_comune.h` + `logica_stato.ino` (+ `tipi.h` se serve un campo, + `tamagotchi.ino` per la stampa) → **4–6** | nuovo modulo `src/notte/` + 2 righe in `src/stato/stato.cpp` + costanti in un `config_*.h` (+1 riga in diagnostica) → **1 nuovo + 2–3** |
| Nuovo sensore (es. luce) | `sensori.ino` + `tipi.h` + `dati.h` + `config_comune.h` + `tamagotchi.ino` → **5** | 1 file nuovo in `src/sensori/` + 1 campo in `sensori.h` + 1 chiamata in `sensori.cpp` + costanti → **1 nuovo + 3 righe** |
| Nuova schermata | `tipi.h` + `tamagotchi.ino` (switch) + `schermate.ino` + `logica_stato.ino` + `dati.h` + `config_comune.h` + 2 `.ino` nuovi → **2 nuovi + 6** | nuovo modulo + `schermate.h` (1 voce) + `schermate.cpp` (2 `case`) + costanti → **1 nuovo + 3** |
| Nuovo effetto sulla stella | nuovo `.ino` + `dati.h` + `config_comune.h` + `logica_stato.ino` (+ `tipi.h` e `disegno_stella.ino` se è una proprietà grafica nuova) → **4–6** | nuovo modulo + 2 righe in `stato.cpp` + costanti (+ `base.h` e `stella.cpp` solo se serve una proprietà grafica nuova) → **1 nuovo + 2–4** |
| Nuovo parametro nel menu | `logica_menu.ino` + `disegno_menu.ino` + `tipi.h` + `dati.h` + `config_comune.h` + modulo bersaglio → **6** | `menu.cpp` + `config_menu.h` + modulo bersaglio (1 funzione) → **3** |

## 2. Struttura proposta (arrivo)

```
tamagotchi/
  tamagotchi.ino          setup() e loop(): avvia i moduli, LEGGI -> AGGIORNA -> DISEGNA
  personaggio.h           quale stella (Chiara)                     } file per
  config.h                raccoglie le configurazioni + enum *_TIPO  } chi tara:
  config_sirio.h  config_vega.h                                      } numeri e
  config_cielo.h  config_stella.h  config_bisogni.h  config_suoni.h  } commenti
  config_menu.h  config_costellazione.h  config_unisono.h            } semplici
  colori.h                rgb() e palette
  ARCHITETTURA.md         mappa dei moduli + ricette (per Claude)
  src/
    base/          base.h base.cpp           AspettoStella, Bisogni, Molla, aggiornaMolla, curve dolci, colori derivati
    sensori/       sensori.h sensori.cpp audio.cpp sensori_interno.h   IMU, tocco, orologio | microfono e altoparlante
    radio/         radio.h radio.cpp         ESP-NOW, elenco stelle vicine
    orientamento/  orientamento.h .cpp       matrice del cielo, elastico, drag
    cielo/         cielo.h .cpp              punti, respiro, disegno del cielo
    stella/        stella.h .cpp             disegno halftone di una AspettoStella
    bisogni/       bisogni.h .cpp            nutrimento, socialita, energia, salute, colore, buco, lampeggio
    memoria/       memoria.h .cpp            memoria permanente (Preferences), reset
    carezza/       carezza.h .cpp            carezza, crescita, tremolio
    ascolto/       ascolto.h .cpp            reazione alla voce
    festa/         festa.h .cpp              festa dell'energia al 100% (percorso + suono)
    movimento/     movimento.h .cpp          attivita, orbite, profondita
    suoni/         suoni.h .cpp              richiamo, melodia del pieno, battito
    menu/          menu.h .cpp               menu delle impostazioni (logica + disegno)
    costellazione/ costellazione.h .cpp animazione.cpp costellazione_interno.h
    unisono/       unisono.h .cpp galassia.cpp orchestra.cpp unisono_interno.h
    stato/         stato.h .cpp              aspetto della stella + ordine degli aggiornamenti
    schermate/     schermate.h .cpp          enum Schermata, schermata corrente, aggiorna/disegna per schermata
    diagnostica/   diagnostica.h .cpp        righe al secondo sul Monitor seriale
```

Regole dei moduli: interfaccia in `<modulo>.h` (poche funzioni), dati interni `static` nel `.cpp` (se un modulo ha più `.cpp`, un `<modulo>_interno.h` usato solo nella sua cartella). L'unico dato condiviso scrivibile resta `Sensi sensi` (l'uscita di LEGGI; il menu ci spegne i tocchi), più la `tela` in `tamagotchi.ino`. Funzioni pubbliche: `aggiornaX/disegnaX/avviaX/applicaX`, e per leggere un valore `<modulo><Cosa>()` (es. `carezzaInCorso()`, `bisogniValori()`): dal nome si capisce in che cartella cercare.

### Interfacce (firme di arrivo)

```cpp
// base.h
struct Molla; struct AspettoStella; struct Bisogni;            // come oggi in tipi.h
void aggiornaMolla(Molla& m, float obiettivo, float frequenza, float smorzamento, float dt);
float partenzaArrivoDolci(float t);  float frazioneDolce(float t, float da, float a);
uint16_t scurisciColore(uint16_t c, float k);  uint16_t schiarisciColore(uint16_t c, float k);
void componentiColore(uint16_t c, float out[3]);
// sensori.h
struct Sensi;  extern Sensi sensi;
void calibraGiroscopio();  void leggiSensori();  bool sensoriDitoAllAvvio();
void suona(float hz, uint32_t durataMs);  void suonaSuCanale(float hz, uint32_t durataMs, int canale);
void impostaVolume(uint8_t v);  void impostaVolumeCanale(int canale, uint8_t v);
void sensoriPausaMicrofono(bool pausa);  void stampaSensori();
// radio.h
struct MessaggioUnisono; struct StellaVicina;
void avviaRadio();  void aggiornaRadio(uint32_t ora, uint16_t colore, bool disponibile, bool inAttesa);
bool radioAccesa();  int radioCopiaStelleVicine(StellaVicina dest[]);  const uint8_t* radioMioIndirizzo();
bool stellaVicinaConfermata(const StellaVicina& v);  void copiaRitmo(char* dest, const char* ritmo);  void stampaRadio();
// orientamento.h
typedef float Matrice3[3][3];
void aggiornaOrientamento(float dt);  void aggiornaDragStella(float dt);
const Matrice3& orientamentoAttuale();  const Matrice3& orientamentoPrecedente();
float orientamentoDragX();  float orientamentoDragY();
// cielo.h
void creaCielo();  void aggiornaRespiroCielo(uint32_t ora);
void disegnaCielo(M5Canvas& c, const float m[3][3], const float mPrima[3][3]);
void cieloImpostaFrazione(float f);  void stampaCielo();
// stella.h
void disegnaStella(M5Canvas& c, int cx, int cy, const AspettoStella& a);
// bisogni.h
void aggiornaNutrimento(float dt); void aggiornaSocialita(uint32_t ora, float dt); void aggiornaEnergia(uint32_t ora, float dt);
void aggiornaSalute(); void aggiornaLampeggio(uint32_t ora); void aggiornaBuco(float dt); void aggiornaColoreSalute(uint32_t ora);
const Bisogni& bisogniValori();  void bisogniImposta(const Bisogni& b);  void bisogniSocialitaPiena();
int calcolaLivelloSalute(float salute);  int bisogniLivello();  uint16_t bisogniColore();
float bisogniBuco();  float bisogniLuminosita();  bool bisogniVoceAttiva();  bool bisogniScossaRecente();  void stampaBisogni();
// memoria.h
bool caricaStato();   /* ritorna "azzera" */   void salvaStato(uint32_t ora);
int memoriaLeggiIntero(const char* k, int pred); void memoriaScriviIntero(const char* k, int v);
uint32_t memoriaLeggiNaturale(const char* k, uint32_t pred); void memoriaScriviNaturale(const char* k, uint32_t v); void memoriaCancella(const char* k);
// carezza.h
void aggiornaCarezza(uint32_t ora, float dt, float centroX, float centroY, float raggioStella);
bool carezzaInCorso(); float carezzaSecondiContinui(); float carezzaScala(); float carezzaTremolioX(); float carezzaTremolioY(); void stampaCarezza();
// ascolto.h
void aggiornaAscolto(float dt);  void applicaAscolto(AspettoStella& a);  void stampaAscolto();
// festa.h
void aggiornaFesta(uint32_t ora);  bool festaInCorso();  bool festaSuonoInCorso();  float festaSpostamentoX();  float festaSpostamentoY();  void stampaFesta();
// movimento.h
void aggiornaAttivita(float dt);  void aggiornaMovimento(uint32_t ora);  void applicaMovimento(AspettoStella& a);
float movimentoSpostamentoX();  float movimentoSpostamentoY();  void stampaMovimento();
// suoni.h
void aggiornaSuonoNutrimento(uint32_t ora); void aggiornaMelodiaPieno(uint32_t ora); void aggiornaSuonoCarezza(uint32_t ora);
bool suoniMelodiaInCorso();   // richiamo o melodia del pieno
// menu.h
void aggiornaMenu(uint32_t ora, float dt);  void disegnaMenu(M5Canvas& c, int x0);  int menuPosizioneX();
bool menuAperto();  void chiudiMenuSubito();  int menuVolume();
// costellazione.h
void caricaCostellazione(bool azzera);  void aggiornaCostellazione(uint32_t ora, float dt, int centroX, int centroY);
void aggiornaCerchioCostellazione(uint32_t ora, float dt);  void applicaCostellazione(const AspettoStella& principale);
void disegnaCostellazione(M5Canvas& c, int cx, int cy);  int costellazioneNumeroStelle();  void impostaStelleCostellazione(int n);
int minutiAllaProssimaStella(uint32_t ora);  void stampaCostellazione();
bool animazioneCostellazioneFinita(uint32_t ora);  void fineAnimazioneCostellazione();
void aggiornaAnimazioneCostellazione(uint32_t ora, AspettoStella& principale);
void disegnaAnimazioneCostellazione(M5Canvas& c, int cx, int cy, const AspettoStella& principale);
// unisono.h
void aggiornaRadioUnisono(uint32_t ora, uint16_t colore);  void controllaIncontroUnisono(uint32_t ora);
void aggiornaUnisono(uint32_t ora, float dt, const AspettoStella& principale);  void disegnaGalassia(M5Canvas& c);  void stampaUnisono();
// stato.h
void aggiornaVitaStella(uint32_t ora, float dt);  void aggiornaAspettoStella(uint32_t ora);
AspettoStella& statoAspetto();  void statoCentroStella(int& x, int& y);
// schermate.h
enum Schermata { HOME, ANIMAZIONE_COSTELLAZIONE, MENU, UNISONO };
Schermata schermataAttuale();  void vaiASchermata(Schermata s);  void avviaSchermate(uint32_t ora);
void aggiornaSchermata();  void disegnaSchermata(M5Canvas& c);
// diagnostica.h
void aggiornaDiagnostica();   // conta i fotogrammi, una volta al secondo chiama le stampa*() dei moduli
```

## 3. Memoria di partenza (arduino-cli, oggi su `main`)

| Stella | Flash (programma) | RAM (variabili globali) |
|---|---|---|
| Sirio | 1.178.639 byte (37%) | 57.952 byte (17%) |
| Vega | 1.178.347 byte (37%) | 57.952 byte (17%) |

Soglia di allarme: flash oltre **+10 KB** o RAM oltre **+1 KB** rispetto alla partenza → la fase si ferma e lo segnala. (La prova con un modulo `.cpp` in `src/` ha dato +88 byte di flash e +8 byte di RAM.)

## 4. Controllo di comportamento senza la board: il "banco di prova" sul PC

Chiara non carica prove sulla board: il controllo lo fa Claude da solo, **sul PC**, dopo ogni fase. Strumenti: il compilatore WinLibs (GCC per Windows, installato il 15/11/2026 con winget) e `arduino-cli`. Tutto sta **fuori dalla repository**, in `C:\Users\Chiara\Documents\ClaudeCode_Interaction\prova_confronto\`, e si cancella alla fine.

Come funziona:
- `arduino-cli compile --preprocess` produce lo sketch unito come lo vede l'IDE (prototipi compresi); i `.cpp` di `src/` si compilano così come sono. Si compila tutto per il PC al posto dell'ESP32.
- Al posto delle librerie M5Stack c'è un **hardware finto** (`finto/`): giroscopio, accelerometro, tocco, microfono, orologio, memoria permanente e radio rispondono secondo un **copione fisso di 105 secondi** (fermo, rotazione, carezza, voce, scossa fino alla festa, menu con due tocchi, una nuova stella della costellazione con animazione, una "Vega" finta che arriva via radio e fa partire Unisono). L'orologio è finto: ogni giro del loop vale lo stesso tempo.
- Gira il **vero `setup()` e il vero `loop()`** dello sketch, senza ganci da adattare: il banco funziona uguale a ogni fase.
- Si registra tutto ciò che la stella "fa" verso l'esterno: ogni cosa disegnata sulla tela (forma, posizione, colore), ogni nota suonata, ogni messaggio radio mandato, ogni riga sul Monitor seriale. Alla fine: `FIRMA Sirio disegno=… suoni=… radio=… seriale=…`.
- Con i calcoli in virgola mobile fissati (`-ffp-contract=off`) il risultato è identico al bit finché il comportamento è lo stesso: dopo ogni fase le firme devono essere **uguali** a quelle della fase 0. Se una differisce, Claude trova il primo fotogramma diverso.

Limiti: non prova il vero hardware (tempi reali, schermo, altoparlante): per questo c'è **un controllo sulla board solo alla fine** (fase 11), con l'elenco di cose da guardare raccolto fase per fase in `prova_confronto\controlli_board.md`. Ogni proposta di modifica (pull request) dice che è controllata sul PC e non ancora sulla board.

## 5. Rischi

- **Nessuna prova sulla board fino alla fine**: le fasi 1–10 entrano in `main` controllate solo sul PC. Se alla fine sulla board qualcosa non va (hardware, tempi), si cerca la fase colpevole proposta per proposta. Le parti più legate all'hardware (microfono/altoparlante, radio) il banco le prova solo con il suo hardware finto.
- **Hardware finto incompleto**: se una fase usa una funzione M5Stack che il banco non conosce, il banco non compila: va aggiunta al finto (dichiarandolo), senza cambiare il copione.
- **Ordine degli aggiornamenti**: costellazione, animazione e Unisono ritoccano l'aspetto in punti precisi; le fasi 8–10 devono mantenere esattamente l'ordine. Per questo sono date a un modello più capace.
- **Radio (fase 3)**: i messaggi arrivano "di nascosto" durante il loop; il lucchetto va mantenuto. Il banco simula una Vega che manda messaggi, ma non il vero tempo radio: l'Unisono vero con due board si controlla alla fine.
- **Tempo di compilazione**: più file `.cpp` = compilazione più lunga (una tantum, poi l'IDE riusa i pezzi già pronti).
- **Fasi in sequenza**: ogni fase parte da `main` con la precedente già unita. Non si possono fare in parallelo (toccano gli stessi file di transizione).

## 6. Domande aperte — RISPOSTE DI CHIARA (15/11/2026): 1 sì, 2 sì, 3 sì, 4 sì, 5 sì; 6: nessuna prova sulla board, banco di prova sul PC; board solo alla fine del lavoro. I prompt sono già scritti così.

1. **`.cpp` in `src/` oppure solo `.ino`/`.h`?** Consiglio `.cpp` in `src/`: è l'unico modo per avere dati davvero privati per modulo e non dipendere dall'ordine alfabetico. Verificato: compila, l'IDE lo apre come oggi.
2. **Dividere `config_comune.h` in 7 file per tema** (`config_cielo.h`, `config_stella.h`, `config_bisogni.h`, `config_suoni.h`, `config_menu.h`, `config_costellazione.h`, `config_unisono.h`)? Consiglio sì: per tarare la festa si apre `config_stella.h` invece di scorrere 325 righe, e meno conflitti git fra compagne. Alternativa: tenere un file unico.
3. **Codice morto** (slider del volume, valori in alto a sinistra, `VOLUME_SUONO`): consiglio di **toglierlo** nelle fasi in cui lo si sposta (commit separato). Non cambia nulla sulla stella, ma oggi inganna chi legge (sembra che lo slider esista). La regola "non ripulire codice che funziona" del CLAUDE.md lo vieterebbe: serve il tuo ok.
4. **Righe del Monitor seriale**: per non dover esporre 25 valori interni, propongo di **riordinare i campi** delle righe al secondo (stessi valori, stessa frequenza, raggruppati per modulo: ogni modulo stampa il suo pezzo). Le stringhe dei messaggi ("festa", "costellazione: animazione"…) restano identiche.
5. **Regola dei commenti in conflitto**: `.claude/rules/codice.md` chiede commenti in italiano semplice e un'intestazione "cosa fa, cosa legge, cosa scrive"; questo riordino chiede intestazioni per Claude ("cosa fa, cosa espone, chi lo usa", anche tecniche). Proposta: intestazioni dei file tecniche per Claude; commenti sopra le funzioni e nelle configurazioni restano in italiano semplice. Anche le regole su "sezioni numerate con banner" e "una schermata = voce nello switch del loop" vanno sostituite (descrivono la vecchia struttura).
6. **Chi carica la prova**: superata. Chiara non carica prove sulla board: il controllo è il banco di prova sul PC (sezione 4), e c'è una sola prova sulla board, alla fine del lavoro (fase 11).

## 7. Fasi

| Fase | Contenuto | Modello | Effort | Prerequisito |
|---|---|---|---|---|
| 0 | Banco di prova sul PC + uscita di partenza | claude-opus-5-5 | high | nessuno |
| 1 | Fondamenta: `src/base`, globali di transizione, diagnostica riordinata, `ARCHITETTURA.md` | claude-sonnet-5-5 | high | 0 fatta |
| 2 | Configurazione divisa per tema | claude-haiku-5-5 | medium | 1 su main |
| 3 | Hardware: `sensori` + `radio` | claude-sonnet-5-5 | high | 2 su main |
| 4 | Spazio: `orientamento` + `cielo` + `stella` | claude-sonnet-5-5 | medium | 3 su main |
| 5 | `bisogni` + `memoria` | claude-sonnet-5-5 | high | 4 su main |
| 6 | Effetti: `carezza` + `ascolto` + `festa` + `movimento` | claude-opus-5-5 | high | 5 su main |
| 7 | `suoni` + `menu` | claude-sonnet-5-5 | medium | 6 su main |
| 8 | `costellazione` + animazione | claude-opus-5-5 | high | 7 su main |
| 9 | `unisono` + galassia + orchestra | claude-opus-5-5 | high | 8 su main |
| 10 | `stato` + `schermate` + `diagnostica`, via i file di transizione | claude-opus-5-5 | xhigh | 9 su main |
| 11 | Chiusura: documentazione, confronto finale, pulizia | claude-sonnet-5-5 | high | 10 su main |

Motivazioni in una riga:
- 0: è la rete di sicurezza di tutto il riordino: hardware finto per molte API M5Stack, radio simulata, ripetibilità al bit.
- 1: tanti spostamenti meccanici ma delicati (globali da dichiarazioni a definizioni).
- 2: solo spostare costanti fra file; il controllo è che la memoria resti identica.
- 3: hardware e radio con lucchetto: interfacce nuove ma piccole.
- 4: quasi solo spostamenti, poche dipendenze.
- 5: `bisogni` è letto da 11 file: tante sostituzioni da fare senza errori.
- 6: quattro moduli che si leggono a vicenda e ritoccano l'aspetto in un ordine preciso.
- 7: spostamenti con poche dipendenze.
- 8: l'animazione interrompe la vita normale e ritocca l'aspetto: ordine critico.
- 9: tre file, stato interno condiviso, radio e tempo dell'orchestra.
- 10: chiude tutto: tocca il cuore del programma e cancella i file di transizione.
- 11: scrittura di documentazione e confronto finale; nessuna logica nuova.

Ogni prompt qui sotto è autosufficiente. Prima di usarlo: la fase precedente deve essere **unita su `main`**. Se una fase finisce con nomi o firme diversi da quelli scritti qui, li trova la fase dopo in `tamagotchi/ARCHITETTURA.md` (il prompt glielo dice), quindi i prompt non vanno ritoccati; vanno ritoccati solo se cambi una risposta alle domande aperte.

---

### Fase 0 — Banco di prova sul PC

Modello: **claude-opus-5-5**, effort **high**. Prerequisiti: nessuno (il compilatore WinLibs è già installato). Non cambia la repository (niente branch né proposta di modifica). Chiara non deve caricare niente sulla board.

```text
Contesto: stiamo per riordinare la cartella tamagotchi/ (sketch Arduino per M5Stack CoreS3, stelle Sirio e Vega) senza cambiare il comportamento. Questa è la fase 0 di 12 (fasi 0-11). Criterio guida del riordino: struttura ottimizzata per Claude, niente over-engineering. Chiara NON può caricare prove sulla board: costruisci un "banco di prova" che gira sul PC, che tu esegui da solo dopo ogni fase e che dice se la stella fa esattamente le stesse cose. In questa fase NON modificare nulla nella repository: niente branch, niente commit.

Leggi prima: CLAUDE.md, .claude/rules/codice.md, tutti i file di tamagotchi/ (per sapere quali funzioni M5Stack, ESP32 e Arduino usa lo sketch). Fai il setup git del CLAUDE.md e porta main allineato (solo lettura).

Strumenti già pronti:
- compilatore per il PC: C:\Users\Chiara\AppData\Local\Microsoft\WinGet\Packages\BrechtSanders.WinLibs.POSIX.UCRT_Microsoft.Winget.Source_8wekyb3d8bbwe\mingw64\bin\g++.exe (GCC 16, non è nel PATH: usa il percorso completo o aggiungilo al PATH solo nel comando);
- arduino-cli (percorso in .claude/rules/codice.md). Verificato: "arduino-cli compile --fqbn m5stack:esp32:m5stack_cores3 --build-path <cartella temporanea> --preprocess <cartella sketch>" stampa lo sketch unito come lo vede l'IDE (tutti i .ino in un solo file, con i prototipi aggiunti e #include <Arduino.h> in cima).
- Non c'è Python: gli script sono bash (Git Bash).

Cartella di lavoro (fuori dalla repository): C:\Users\Chiara\Documents\ClaudeCode_Interaction\prova_confronto\
Crea:
1. finto\ — l'hardware finto: header con gli stessi nomi delle librerie (Arduino.h, M5CoreS3.h, M5GFX.h, Preferences.h, WiFi.h, esp_now.h, esp_wifi.h, esp_system.h, più quelli che servono) e un finto.cpp. Implementa solo ciò che lo sketch usa, nel modo più semplice:
   - tempo: millis() restituisce un orologio finto; delay(ms) lo fa avanzare di ms; nient'altro lo fa avanzare tranne il banco.
   - Serial: begin, print, println, printf -> su stdout; ogni byte entra anche nella firma "seriale".
   - CoreS3/M5: config(), begin(), update(); Display (setBrightness, fillScreen, setTextColor, drawCenterString...); Imu (isEnabled = true; getGyro/getAccel dal copione); Touch.getDetail() (wasPressed, isPressed, x, y, wasClicked, wasFlicked, distanceX, distanceY dal copione); Mic (begin, end, isEnabled, isRecording = false, record riempie il buffer con un valore costante scelto dal copione per ottenere il volume voluto, con la stessa formula di leggiMicrofono in sensori.ino); Speaker (begin, end, setVolume, setChannelVolume, tone(hz, ms[, canale]) registrato nella firma "suoni" con l'ora finta, isPlaying = ora < fine dell'ultima nota); Rtc.isEnabled = false; ESP.getFreeHeap/getMinFreeHeap/getPsramSize = numeri fissi.
   - M5Canvas: costruttore dal Display, setColorDepth, createSprite (riesce), e ogni funzione di disegno usata (fillScreen, fillRect, fillCircle, drawCircle, drawLine, drawFastHLine, drawFastVLine, drawPixel, drawString, setTextColor, setTextSize, setTextDatum, top_left, middle_center ...) aggiunge alla firma "disegno" il nome dell'operazione e tutti gli argomenti (testo compreso). pushSprite chiude il fotogramma.
   - Preferences: in memoria, vuota all'avvio (begin, remove, getBytesLength, getBytes, putBytes, getInt, putInt, getUInt, putUInt).
   - esp_reset_reason() = ESP_RST_POWERON; RTC_NOINIT_ATTR vuoto; portMUX_TYPE, portMUX_INITIALIZER_UNLOCKED, portENTER_CRITICAL/portEXIT_CRITICAL che non fanno niente.
   - Radio: WiFi.mode/disconnect, esp_wifi_set_channel, esp_wifi_get_mac (indirizzo fisso 24:0A:C4:00:00:01), esp_now_init, esp_now_register_recv_cb (salva la funzione), esp_now_add_peer, esp_now_send (registra i byte mandati nella firma "radio"), tipi esp_now_recv_info_t (src_addr, rx_ctrl->rssi), esp_now_peer_info_t, WIFI_STA, WIFI_IF_STA, WIFI_SECOND_CHAN_NONE, ESP_OK.
   - min/max come nel core ESP32 (using std::min; using std::max), constrain, PI, isfinite e il resto di Arduino.h che serve.
2. banco.cpp — il main() del banco: chiama il vero setup() e poi 3300 volte il vero loop(). Prima di ogni loop(): fa avanzare l'orologio di 32 ms (con il delay(1) del loop fa 33 ms a giro), imposta l'hardware finto secondo il copione e, se è il momento, consegna un messaggio radio chiamando la funzione registrata. Dopo ogni pushSprite stampa ogni 30 fotogrammi una riga "P t=<secondi finti> disegno=%08X operazioni=%d" (firma del fotogramma). Alla fine stampa "FIRMA <stella> disegno=%08X suoni=%08X radio=%08X seriale=%08X fotogrammi=%d" (firme FNV-1a a 32 bit di tutto il percorso) ed esce. Le note suonate escono anche come righe "S t=... hz=... ms=... canale=..." e i messaggi radio mandati come "R t=... byte=...".
   Copione (t = secondi finti dall'inizio del loop):
     sempre: giroscopio fermo, accelerazione 1 g (nessuna scossa), nessun tocco, microfono a volume 0,05.
     4,0-9,0 s: giroscopio x=15, y=40 gradi al secondo (oltre all'offset 0 della calibrazione).
     16,0-26,0 s: carezza: dito premuto, x = 160 + 40*sin(2*PI*t/0,6), y = 120 (wasPressed vero solo nel primo fotogramma).
     27,0-37,0 s: microfono a volume 0,9.
     38,0-48,0 s: scossa di 1,5 g oltre la gravità.
     58,0 s (un fotogramma): flick con distanceX = -120, distanceY = 0 (apre il menu).
     59,5 s (un fotogramma): click in (280, 50) (volume +).   61,0 s: click in (280, 115) (stelle +).
     63,0 s (un fotogramma): flick con distanceX = +120 (chiude il menu).
     da 66,0 s a 110,0 s, una volta al secondo: arriva un messaggio radio di una "Vega" finta (indirizzo 24:0A:C4:00:00:09, rssi -50) con lo stesso formato della struct MessaggioUnisono dello sketch (firma "UNIS", versione 1, nome "Vega", colore azzurro, 7 punte, vita 0,3, affilatura 5, disponibile 1, contatore crescente, accesaDaMs = ora finta, il ritmo di Vega di config_vega.h). Definisci nel banco una copia della struct con un commento che dice da dove viene.
   Costanti di prova (solo nella copia che il banco compila, cercate per nome in qualunque file di configurazione): COSTELLAZIONE_SALUTE_SOGLIA = 40 (così una stella della costellazione arriva dopo circa 5 s). Nessun'altra costante cambia.
   Ragionando sul codice, verifica che nell'uscita compaiano "costellazione: animazione", "nutrimento al 100%: melodia" (almeno per una stella), "energia al 100%: festa", "menu: aperto", "menu: chiuso", "unisono: galassia", "unisono: finito". Se uno non può comparire, sposta i tempi del copione (non il codice) e dimmelo.
3. esegui_banco.sh — uno script che, dato "sirio" o "vega": copia tamagotchi/ della repository (il percorso della repository come primo argomento facoltativo, se no quello di Chiara) in prova_confronto\lavoro\<stella>\tamagotchi\ (cancellando la copia vecchia), cambia personaggio.h per vega, applica le costanti di prova, produce lo sketch unito con arduino-cli --preprocess, compila con g++ (-std=gnu++17 -O2 -ffp-contract=off -I finto) lo sketch unito + tutti i .cpp della copia (anche in src/, ricorsivamente, quando ci saranno) + finto.cpp + banco.cpp, esegue, salva l'uscita in risultati\ultima_<stella>.txt e stampa la riga FIRMA e il confronto con il riferimento (prima riga diversa, se c'è). Lo script non deve dipendere dai nomi dei file dello sketch: deve funzionare uguale quando i .ino spariranno e il codice passerà in src/.
4. ISTRUZIONI.md — breve, per una sessione Claude che non conosce questa conversazione: cosa fa il banco, come eseguirlo (bash esegui_banco.sh sirio, poi vega), quali sono i riferimenti (risultati\fase0_sirio.txt e fase0_vega.txt; dalla fase 1 in poi la firma "seriale" va confrontata con fase1_*.txt, perché la fase 1 riordina di proposito le righe al secondo), cosa fare se una firma differisce (trovare la prima riga P/S/R diversa e la causa), cosa fare se il banco non compila per una funzione M5Stack nuova (aggiungerla al finto, mai cambiare il copione), che il banco non sostituisce la prova finale sulla board.
5. misure.md — tabella delle dimensioni di compilazione per la board (arduino-cli). Prima riga (partenza, main prima del riordino): Sirio flash 1.178.639 B, RAM 57.952 B; Vega flash 1.178.347 B, RAM 57.952 B. Ricompila main ora e verifica che siano ancora questi numeri; se no scrivi quelli nuovi e avvisami.
6. controlli_board.md — vuoto con un titolo: ogni fase ci aggiungerà le cose da guardare sulla board nella prova finale.
7. risultati\ — con fase0_sirio.txt e fase0_vega.txt (le uscite di main di oggi).

Verifiche prima di finire:
- esegui il banco due volte per stella: le uscite devono essere identiche byte per byte (niente memoria non inizializzata, niente ora vera). Se no, trova cosa non è ripetibile e correggi.
- prova che il banco se ne accorge: in una copia temporanea (mai nella repository) cambia un numero piccolo, per esempio PULSAZIONE_AMPIEZZA da 0.10 a 0.11, ed esegui: la firma disegno deve cambiare. Poi cancella la copia.
- lo sketch vero non deve cambiare: la cartella tamagotchi/ della repository resta identica (git status pulito).

Fine fase: spiegami in italiano semplice (3-8 righe) cosa fa il banco di prova e cosa vuol dire quando le firme sono uguali, e i suoi limiti (non prova il vero hardware: per questo c'è la prova sulla board alla fine). Non c'è niente da mandare su GitHub.
```

---

### Fase 1 — Fondamenta

Modello: **claude-sonnet-5-5**, effort **high**. Prerequisiti: fase 0 fatta (cartella `prova_confronto` con le uscite di partenza).

```text
Contesto: riordino della cartella tamagotchi/ (sketch Arduino per M5Stack CoreS3, stelle Sirio e Vega) senza cambiare il comportamento. Fase 1 di 12 (fasi 0-11). Criterio guida: struttura ottimizzata per Claude che modifica il codice (moduli profondi, modifiche locali, poco contesto da leggere), niente over-engineering (funzioni e struct semplici, niente classi/template). Questa fase prepara le fondamenta: la cartella src/, il modulo base, le globali "di transizione" (dichiarate in un header, definite in un .cpp) così che i moduli possano passare uno alla volta in src/.

REGOLE COMUNI
- Prima di tutto: setup e allineamento git come da CLAUDE.md. Poi crea il branch indicato sotto da main aggiornato. Mai commit su main.
- Leggi CLAUDE.md, .claude/rules/codice.md e, se esiste, tamagotchi/ARCHITETTURA.md (prevale su questo prompt per i nomi reali di file e funzioni già spostati).
- Refactoring puro: stesso comportamento, stessi numeri, stesse costanti (anche *_TIPO e SEGNO_ASSE_*), stessi messaggi sul monitor seriale salvo dove il prompt dice altro. Non rinominare né cambiare valori di configurazione, non riformattare codice che non sposti, non toccare i commenti delle funzioni.
- Prima sposta, poi modifica: commit 1 = spostamento meccanico (git mv dove possibile, solo include/dichiarazioni per compilare); commit successivi = cambi di interfaccia. Commit piccoli con messaggio in italiano.
- Moduli: src/<modulo>/<modulo>.h (interfaccia pubblica, poche funzioni) + <modulo>.cpp. Dati interni = variabili static nel .cpp (se il modulo ha più .cpp: <modulo>_interno.h con extern, incluso solo nella sua cartella). In ogni .cpp: prima <Arduino.h> o <M5CoreS3.h> o <M5GFX.h>, poi "../../config.h" e "../../colori.h", poi gli header dei moduli. Nessuna libreria nuova. Non affidarti ai prototipi automatici dell'IDE né all'ordine alfabetico: ogni funzione usata fuori dal suo file è dichiarata in un header.
- Nomi delle funzioni pubbliche: verbo+Cosa (aggiornaX, disegnaX, avviaX, applicaX) oppure, per leggere un valore, <modulo><Cosa>() (es. carezzaInCorso()). Se un nome collide con una variabile interna, rinomina la variabile interna.
- In testa a ogni file nuovo o spostato: commento di 2-3 righe per Claude (può essere tecnico): cosa fa, cosa espone, chi lo usa.
- LEGGI -> AGGIORNA -> DISEGNA: solo sensori (e radio) parla con l'hardware; la logica non disegna; il disegno non legge i sensori.
- Non toccare archivio/, riferimenti/, docs/, .claude/settings.json.
- Compila entrambe le stelle con arduino-cli (procedura in .claude/rules/codice.md; Vega su una copia temporanea fuori dalla repository con personaggio.h cambiato). Correggi finché compilano.
- Memoria: partenza (prima del riordino) Sirio flash 1.178.639 B e RAM 57.952 B; Vega flash 1.178.347 B e RAM 57.952 B. Riporta le misure di questa fase con la differenza dalla partenza e dalla fase precedente (C:\Users\Chiara\Documents\ClaudeCode_Interaction\prova_confronto\misure.md: aggiungi una riga). Se la flash cresce di oltre 10 KB o la RAM di oltre 1 KB rispetto alla partenza, fermati e spiegami.
- Banco di prova sul PC (lo esegui tu: Chiara non carica niente sulla board): segui C:\Users\Chiara\Documents\ClaudeCode_Interaction\prova_confronto\ISTRUZIONI.md, esegui il banco per Sirio e per Vega e confronta con risultati\fase0_sirio.txt e fase0_vega.txt: le righe FIRMA e l'uscita devono essere identiche. Se il banco non compila perché usi una funzione M5Stack che l'hardware finto non conosce, aggiungila al finto (mai cambiare il copione) e dichiaralo. Se una firma è diversa, trova il primo fotogramma diverso e la causa, e correggi prima di proseguire. Riporta l'esito a Chiara.
- Aggiorna tamagotchi/ARCHITETTURA.md per quello che questa fase cambia (mappa, interfacce, ricette).
- Chiara prova sulla board solo dopo la fase 11: i punti "da controllare sulla board" di questa fase aggiungili a C:\Users\Chiara\Documents\ClaudeCode_Interaction\prova_confronto\controlli_board.md (non chiederli ora), e nella descrizione della proposta di modifica scrivi che è controllata col banco di prova sul PC e non ancora sulla board.
- Fine fase, come da CLAUDE.md: spiegazione semplice, tabella delle costanti spostate (con il nuovo file; "nessuna" se non ne sposti), cosa controllare sulla board, file nuovi e modificati. Poi chiedimi se mandare su GitHub; solo dopo il mio ok usa la skill pubblica (proposta di modifica (pull request) verso main).

BRANCH: modifica/riordino-1-fondamenta

PARTENZA (tamagotchi/): tamagotchi.ino, personaggio.h, config.h, config_comune.h, config_sirio.h, config_vega.h, colori.h, tipi.h, dati.h, sensori.ino, radio.ino, schermate.ino, logica_{animazione_costellazione,ascolto,bisogni,carezza,costellazione,memoria,menu,movimento,orchestra,orientamento,stato,suoni,unisono}.ino, disegno_{cielo,costellazione,galassia,interfaccia,menu,stella}.ino

ARRIVO (tamagotchi/):
  tamagotchi.ino, personaggio.h, config.h (+ gli enum dei comportamenti), config_comune.h, config_sirio.h, config_vega.h, colori.h, ARCHITETTURA.md (nuovo)
  tutti i .ino di logica e disegno come prima (meno le funzioni spostate in base)
  src/base/base.h, src/base/base.cpp
  src/transizione/tipi.h      (tipi.h spostato, meno ciò che va in base.h e config.h)
  src/transizione/dati.h      (le globali di dati.h come dichiarazioni extern)
  src/transizione/dati.cpp    (le definizioni con i valori iniziali, identici)
  src/transizione/prototipi.h (dichiarazioni delle funzioni ancora nei .ino che un .cpp di src/ deve chiamare; per ora può essere quasi vuoto)
  I file di src/transizione/ sono temporanei: le fasi 3-9 li svuotano, la fase 10 li cancella.

COSA FARE
1. config.h: sposta qui da tipi.h gli enum TipoAscolto, TipoCrescita, TipoOrbita, TipoFesta (prima degli include delle configurazioni) e aggiungi #include <Arduino.h> in cima. Aggiorna il commento "(le possibilità sono scritte in tipi.h ...)" in config_sirio.h e config_vega.h perché dica config.h.
2. src/base/base.h + base.cpp: struct Molla, AspettoStella, Bisogni (da tipi.h, identiche) e queste funzioni spostate senza cambiarle:
   void aggiornaMolla(Molla& m, float obiettivo, float frequenza, float smorzamento, float dt);   // da logica_orientamento.ino
   float partenzaArrivoDolci(float t);                                                          // da logica_carezza.ino
   float frazioneDolce(float t, float da, float a);                                             // da logica_animazione_costellazione.ino
   uint16_t scurisciColore(uint16_t c, float k);                                                 // da disegno_costellazione.ino
   uint16_t schiarisciColore(uint16_t c, float k);                                               // da logica_unisono.ino
   void componentiColore(uint16_t c, float out[3]);                                             // da logica_bisogni.ino
3. tipi.h -> src/transizione/tipi.h (git mv), togliendo ciò che è andato in base.h e config.h.
4. dati.h -> src/transizione/dati.h (git mv) con solo dichiarazioni extern; definizioni identiche (stessi valori iniziali, RTC_NOINIT_ATTR compreso) in src/transizione/dati.cpp. La tela (M5Canvas tela) si sposta in tamagotchi.ino e resta lì.
5. tamagotchi.ino: include "config.h", "colori.h", "src/base/base.h", "src/transizione/tipi.h", "src/transizione/dati.h", "src/transizione/prototipi.h".
6. Diagnostica (ultimo commit della fase, approvato da Chiara): riordina i campi delle righe che tamagotchi.ino stampa ogni secondo, stessi valori e stessi formati numerici, raggruppati per modulo così che nelle fasi seguenti ogni modulo possa stampare il suo pezzo:
   "FPS %d   punti visibili %d"
   "giro x %.0f y %.0f z %.0f   volume voce %.2f   microfono %d   scossa %.2f g   orologio %d (%u s)"
   "nutrimento %.0f   socialita %.0f   energia %.0f   umore %.0f   salute %.0f   livello %d   voce attiva %d (soglia %.2f)   luminosita %.0f   scuotendo %d   tempo scossa %.1f s"
   "carezza %d   tempo continuo %.1f s   grandezza %.2f   ascolto %.2f   statica %d   attivita %.2f   festa %d"
   "costellazione %d/%d   salute al 100%% da %.1f s   prossima stella fra %d min"
   "memoria libera %u   minima %u   psram %u"
   poi stampaRadio() come oggi. Scrivi il blocco in modo che ogni gruppo (sensori | cielo | bisogni | carezza | ascolto | movimento | festa | costellazione) sia un pezzo separato e facile da spostare in una funzione stampa<Modulo>() che stampa senza andare a capo.
7. ARCHITETTURA.md (una pagina, per Claude): regole dei moduli (quelle delle REGOLE COMUNI), mappa dei moduli (tabella: modulo | file | espone | usato da), elenco di ciò che è ancora .ino in radice e nei file di transizione, sezione "Ricette" (provvisoria: come aggiungere uno stato, un sensore, una schermata, un suono, una costante tarabile, durante e dopo il riordino), sezione "Stato del riordino" (fase 1 fatta). In .claude/rules/codice.md, in testa alla sezione Architettura, aggiungi una sola riga: "Riordino in corso: la struttura reale è in tamagotchi/ARCHITETTURA.md, che prevale su questa sezione."

FILE DA LEGGERE: tutti quelli di tamagotchi/. FILE DA CREARE: src/base/*, src/transizione/dati.cpp, src/transizione/prototipi.h, ARCHITETTURA.md. FILE DA MODIFICARE: tamagotchi.ino, config.h, config_sirio.h e config_vega.h (solo il commento), i .ino da cui togli le funzioni di base, tipi.h e dati.h (spostati), .claude/rules/codice.md (una riga). NON toccare: config_comune.h, personaggio.h, colori.h (salvo include), il resto.

DA CONTROLLARE SULLA BOARD A FINE RIORDINO (scrivilo in controlli_board.md): la stella si accende e si comporta come prima; sul Monitor seriale le righe al secondo hanno i campi in un ordine nuovo ma gli stessi valori.
NOTA SUL BANCO: in questa fase cambia di proposito l'ordine dei campi delle righe al secondo, quindi la firma "seriale" e le righe di diagnostica cambiano rispetto alla fase 0. Fai così: commit della diagnostica per ultimo; esegui il banco sul commit prima di quello (tutte le firme identiche alla fase 0); poi sul commit finale (disegno, suoni e radio identici; seriale diverso solo nelle righe al secondo, controllalo con un confronto riga per riga). Poi salva le nuove uscite come risultati\fase1_sirio.txt e fase1_vega.txt e scrivi in ISTRUZIONI.md che da qui in poi il riferimento per la firma "seriale" è la fase 1 (per disegno, suoni e radio resta la fase 0).
```

---

### Fase 2 — Configurazione divisa per tema

Modello: **claude-haiku-5-5**, effort **medium**. Prerequisiti: fase 1 unita su `main`.

```text
Contesto: riordino della cartella tamagotchi/ (sketch Arduino per M5Stack CoreS3, stelle Sirio e Vega) senza cambiare il comportamento. Fase 2 di 12 (fasi 0-11). Criterio guida: struttura ottimizzata per Claude, niente over-engineering; le costanti tarabili restano in pochi file in radice, per tema, con commenti in italiano semplice per chi non programma. Questa fase divide config_comune.h (325 righe) in 7 file per tema. Solo spostamento di righe: nessun valore, nome o commento cambia.

REGOLE COMUNI
- Prima di tutto: setup e allineamento git come da CLAUDE.md. Poi crea il branch indicato sotto da main aggiornato. Mai commit su main.
- Leggi CLAUDE.md, .claude/rules/codice.md e tamagotchi/ARCHITETTURA.md (prevale su questo prompt per i nomi reali di file e funzioni già spostati).
- Refactoring puro: stesso comportamento, stessi numeri, stesse costanti (anche *_TIPO e SEGNO_ASSE_*), stessi messaggi sul monitor seriale. Non rinominare né cambiare valori di configurazione, non riformattare, non toccare i commenti.
- Non toccare archivio/, riferimenti/, docs/, .claude/settings.json.
- Compila entrambe le stelle con arduino-cli (procedura in .claude/rules/codice.md; Vega su una copia temporanea fuori dalla repository con personaggio.h cambiato).
- Memoria: partenza (prima del riordino) Sirio flash 1.178.639 B e RAM 57.952 B; Vega flash 1.178.347 B e RAM 57.952 B. Riporta le misure di questa fase con la differenza dalla partenza e dalla fase precedente (C:\Users\Chiara\Documents\ClaudeCode_Interaction\prova_confronto\misure.md: aggiungi una riga). In questa fase le misure devono essere IDENTICHE a quelle della fase 1 (ultima riga di misure.md): se cambiano anche di un byte, fermati e spiegami.
- Banco di prova sul PC (lo esegui tu: Chiara non carica niente sulla board): segui C:\Users\Chiara\Documents\ClaudeCode_Interaction\prova_confronto\ISTRUZIONI.md, esegui il banco per Sirio e per Vega e confronta con i riferimenti indicati in ISTRUZIONI.md: le firme devono essere identiche. Riporta l'esito a Chiara.
- Aggiorna tamagotchi/ARCHITETTURA.md (sezione configurazione e ricetta "costante tarabile").
- Chiara prova sulla board solo dopo la fase 11: i punti "da controllare sulla board" di questa fase aggiungili a C:\Users\Chiara\Documents\ClaudeCode_Interaction\prova_confronto\controlli_board.md (non chiederli ora), e nella descrizione della proposta di modifica scrivi che è controllata col banco di prova sul PC e non ancora sulla board.
- Fine fase, come da CLAUDE.md: spiegazione semplice, tabella con OGNI gruppo di costanti spostato e il nuovo file, cosa controllare sulla board. Poi chiedimi se mandare su GitHub; solo dopo il mio ok usa la skill pubblica (proposta di modifica (pull request) verso main).

BRANCH: modifica/riordino-2-configurazione

PARTENZA: tamagotchi/config.h include personaggio.h, config_comune.h e config_sirio.h o config_vega.h.
ARRIVO: config_comune.h non c'è più; al suo posto, in tamagotchi/:
  config_cielo.h          schermo (LUMINOSITA_SCHERMO, INTERVALLO_STAMPA_MS), cielo, rotazione col giroscopio (SEGNO_ASSE_*, MOLLA_PASSO_MAX_S), elasticità e motion blur, respiro, drag
  config_stella.h         stella, buco, feedback di ascolto, carezza (crescita, tremolio, battito: BATTITO_*), movimento attivo/orbite, festa (percorsi, FESTA_RIARMO_SOGLIA, FESTA_FERMO_S)
  config_bisogni.h        bisogni e salute, socialità e microfono (MIC_*), carezza -> nutrimento (CAREZZA_DURATA_MIN_S, NUTRIMENTO_AUMENTO_PUNTI_S ...), energia, memoria dei bisogni, valori in alto a sinistra
  config_suoni.h          richiamo del nutrimento, melodia del pieno, suono della festa (FESTA_PAUSA_MS), slider del volume
  config_menu.h           menu delle impostazioni e livelli del volume (VOLUME_*)
  config_costellazione.h  costellazione, orologio, animazione
  config_unisono.h        tutte le sezioni "Unisono — ..." e l'orchestra
  config.h                in fondo una sezione "Numeri fissi (non vanno tarati)": LARGHEZZA, ALTEZZA, GRADI_A_RADIANTI e le costanti marcate "non va tarato"/"non serve cambiarlo" se non sono usate dentro un array di un altro file prima di essere definite.
Regole dello spostamento: mantieni righe, commenti di gruppo e ordine interno; ogni file nuovo ha in testa il banner nello stesso stile degli altri config_*.h, che dice in italiano semplice cosa contiene e che le costanti diverse fra Sirio e Vega sono in config_sirio.h / config_vega.h. config.h include i file nell'ordine che rispetta le dipendenze (una costante usata da un'altra va prima). Se una costante sembra stare in due temi, mettila dove la cercherebbe chi tara e dichiaralo. Aggiorna i commenti che citano "config_comune.h" (config_vega.h, config_sirio.h, tamagotchi.ino, ARCHITETTURA.md, .claude/rules/progetto.md tabella dei file, CLAUDE.md riga sui conflitti in config.h -> config_*.h).

FILE DA LEGGERE: config.h, config_comune.h, config_sirio.h, config_vega.h, ARCHITETTURA.md; cerca con grep dove è citato config_comune. FILE DA CREARE: i 7 config_*.h. FILE DA MODIFICARE: config.h, commenti che citano config_comune.h, .claude/rules/progetto.md, CLAUDE.md (solo quella riga). DA CANCELLARE: config_comune.h (git rm dopo lo spostamento). NON toccare: codice .ino/.cpp (salvo commenti), config_sirio.h e config_vega.h (salvo commenti).

DA CONTROLLARE SULLA BOARD A FINE RIORDINO (scrivilo in controlli_board.md): niente di nuovo; tamagotchi.ino si apre in Arduino IDE e compila; in radice ci sono i nuovi file config_*.h.
```

---

### Fase 3 — Hardware: sensori e radio

Modello: **claude-sonnet-5-5**, effort **high**. Prerequisiti: fase 2 unita su `main`.

```text
Contesto: riordino della cartella tamagotchi/ (sketch Arduino per M5Stack CoreS3, stelle Sirio e Vega) senza cambiare il comportamento. Fase 3 di 12 (fasi 0-11). Criterio guida: struttura ottimizzata per Claude (moduli profondi con interfaccia piccola, dati interni privati), niente over-engineering. Questa fase porta in src/ i due moduli che parlano con l'hardware: sensori e radio.

REGOLE COMUNI
- Prima di tutto: setup e allineamento git come da CLAUDE.md. Poi crea il branch indicato sotto da main aggiornato. Mai commit su main.
- Leggi CLAUDE.md, .claude/rules/codice.md e tamagotchi/ARCHITETTURA.md (prevale su questo prompt per i nomi reali di file e funzioni già spostati).
- Refactoring puro: stesso comportamento, stessi numeri, stesse costanti (anche *_TIPO e SEGNO_ASSE_*), stessi messaggi sul monitor seriale salvo dove il prompt dice altro. Non rinominare né cambiare valori di configurazione, non riformattare codice che non sposti, non toccare i commenti delle funzioni.
- Prima sposta, poi modifica: commit 1 = spostamento meccanico (git mv dove possibile, solo include/dichiarazioni per compilare); commit successivi = cambi di interfaccia. Commit piccoli con messaggio in italiano.
- Moduli: src/<modulo>/<modulo>.h (interfaccia pubblica, poche funzioni) + <modulo>.cpp. Dati interni = variabili static nel .cpp (se il modulo ha più .cpp: <modulo>_interno.h con extern, incluso solo nella sua cartella). In ogni .cpp: prima <Arduino.h> o <M5CoreS3.h> o <M5GFX.h>, poi "../../config.h" e "../../colori.h", poi gli header dei moduli. Nessuna libreria nuova. Non affidarti ai prototipi automatici dell'IDE né all'ordine alfabetico: ogni funzione usata fuori dal suo file è dichiarata in un header. Togli dai file di src/transizione/ (dati.h, dati.cpp, tipi.h, prototipi.h) ciò che passa nei moduli; aggiungi a prototipi.h solo le funzioni ancora in .ino che un .cpp deve chiamare.
- Nomi delle funzioni pubbliche: verbo+Cosa (aggiornaX, disegnaX, avviaX, applicaX) oppure, per leggere un valore, <modulo><Cosa>(). Se un nome collide con una variabile interna, rinomina la variabile interna.
- In testa a ogni file nuovo o spostato: commento di 2-3 righe per Claude (può essere tecnico): cosa fa, cosa espone, chi lo usa.
- LEGGI -> AGGIORNA -> DISEGNA: solo sensori (e radio) parla con l'hardware; la logica non disegna; il disegno non legge i sensori.
- Non toccare archivio/, riferimenti/, docs/, .claude/settings.json.
- Compila entrambe le stelle con arduino-cli (procedura in .claude/rules/codice.md; Vega su una copia temporanea fuori dalla repository con personaggio.h cambiato). Correggi finché compilano.
- Memoria: partenza (prima del riordino) Sirio flash 1.178.639 B e RAM 57.952 B; Vega flash 1.178.347 B e RAM 57.952 B. Riporta le misure di questa fase con la differenza dalla partenza e dalla fase precedente (C:\Users\Chiara\Documents\ClaudeCode_Interaction\prova_confronto\misure.md: aggiungi una riga). Se la flash cresce di oltre 10 KB o la RAM di oltre 1 KB rispetto alla partenza, fermati e spiegami.
- Banco di prova sul PC (lo esegui tu: Chiara non carica niente sulla board): segui C:\Users\Chiara\Documents\ClaudeCode_Interaction\prova_confronto\ISTRUZIONI.md, esegui il banco per Sirio e per Vega e confronta con risultati\fase0_sirio.txt e fase0_vega.txt: le righe FIRMA e l'uscita devono essere identiche. Se il banco non compila perché usi una funzione M5Stack che l'hardware finto non conosce, aggiungila al finto (mai cambiare il copione) e dichiaralo. Se una firma è diversa, trova il primo fotogramma diverso e la causa, e correggi prima di proseguire. Riporta l'esito a Chiara.
- Aggiorna tamagotchi/ARCHITETTURA.md per quello che questa fase cambia (mappa, interfacce, ricette).
- Chiara prova sulla board solo dopo la fase 11: i punti "da controllare sulla board" di questa fase aggiungili a C:\Users\Chiara\Documents\ClaudeCode_Interaction\prova_confronto\controlli_board.md (non chiederli ora), e nella descrizione della proposta di modifica scrivi che è controllata col banco di prova sul PC e non ancora sulla board.
- Fine fase, come da CLAUDE.md: spiegazione semplice, tabella delle costanti spostate (con il nuovo file; "nessuna" se non ne sposti), cosa controllare sulla board, file nuovi e modificati. Poi chiedimi se mandare su GitHub; solo dopo il mio ok usa la skill pubblica (proposta di modifica (pull request) verso main).

BRANCH: modifica/riordino-3-sensori-radio

PARTENZA: tamagotchi/sensori.ino, tamagotchi/radio.ino (in radice); globali dei sensori e della radio in src/transizione/dati.h; Sensi, MessaggioUnisono, StellaVicina in src/transizione/tipi.h.
ARRIVO:
  src/sensori/sensori.h          interfaccia pubblica
  src/sensori/sensori.cpp        IMU (calibrazione, zona morta, giroscopio, scossa), tocco, orologio RTC
  src/sensori/audio.cpp          microfono e altoparlante (suona, suonaSuCanale, volumi, leggiMicrofono)
  src/sensori/sensori_interno.h  leggiMicrofono(ora) e ciò che i due .cpp si passano
  src/radio/radio.h, src/radio/radio.cpp
  sensori.ino e radio.ino non ci sono più.

INTERFACCE
// sensori.h
struct Sensi { ... come oggi ... };
extern Sensi sensi;                       // l'uscita di LEGGI, definita in sensori.cpp; il menu può azzerarne i tocchi
void calibraGiroscopio();
void leggiSensori();
bool sensoriDitoAllAvvio();               // il ciclo di 10 letture del tocco oggi in caricaStato() (logica_memoria.ino), spostato qui identico
void suona(float hz, uint32_t durataMs);
void suonaSuCanale(float hz, uint32_t durataMs, int canale);
void impostaVolume(uint8_t volume);
void impostaVolumeCanale(int canale, uint8_t volume);
void sensoriPausaMicrofono(bool pausa);   // sostituisce la globale suonoInCorso (diventa static in audio.cpp)
void stampaSensori();                     // il pezzo "giro x ... orologio %d (%u s)" della diagnostica, senza a capo
// radio.h
struct MessaggioUnisono { ... come oggi ... };  struct StellaVicina { ... come oggi ... };
void avviaRadio();
void aggiornaRadio(uint32_t ora, uint16_t colore, bool disponibile, bool inAttesa);   // colore = aspetto.colore, disponibile = stellaDisponibile(ora), inAttesa = (unisonoFase == UNISONO_ATTESA)
bool radioAccesa();
int  radioCopiaStelleVicine(StellaVicina dest[UNISONO_MAX_STELLE]);   // copia sotto lucchetto, ritorna quante
const uint8_t* radioMioIndirizzo();
bool stellaVicinaConfermata(const StellaVicina& v);
void copiaRitmo(char* destinazione, const char* ritmo);   // spostata da logica_orchestra.ino (fa parte del formato del messaggio)
void stampaRadio();   // solo la riga della radio ("radio: spenta" oppure "radio: inviate ..."), senza la riga "unisono: fase ..."

COSA CAMBIA FUORI DAI DUE MODULI (minimo, e dichiaralo)
- tamagotchi.ino: include dei due header; setup usa impostaVolume(volumeCorrente) al posto di CoreS3.Speaker.setVolume; nel loop: uint32_t ora = millis(); aggiornaRadio(ora, aspetto.colore, stellaDisponibile(ora), unisonoFase == UNISONO_ATTESA); la stampa: stampaSensori() al posto dei campi dei sensori; stampaRadio(); if (radioAccesa()) stampaUnisono();  (così l'uscita resta uguale: oggi la riga "unisono: fase ..." esce solo con la radio accesa).
- logica_unisono.ino: nuova funzione stampaUnisono() con la riga "unisono: fase ..." spostata identica da radio.ino; stellaVeraPronta() e aggiungiStelleVere() usano radioCopiaStelleVicine().
- logica_orchestra.ino: scegliDirettore() usa radioMioIndirizzo() e radioCopiaStelleVicine(); suonoInCorso = true -> sensoriPausaMicrofono(true); copiaRitmo arriva da radio.h.
- logica_stato.ino: l'assegnazione finale a suonoInCorso diventa sensoriPausaMicrofono(<stessa espressione>).
- logica_memoria.ino: usa sensoriDitoAllAvvio().
- logica_suoni.ino (aggiornaSlider): CoreS3.Speaker.setVolume -> impostaVolume.
- stellaDisponibile() oggi viene chiamata solo quando la radio invia; ora viene calcolata a ogni giro: è una lettura senza effetti, quindi il comportamento non cambia (verificalo).

FILE DA LEGGERE: sensori.ino, radio.ino, tamagotchi.ino, logica_unisono.ino, logica_orchestra.ino, logica_stato.ino, logica_memoria.ino, logica_suoni.ino, logica_menu.ino, src/transizione/*, ARCHITETTURA.md. FILE DA CREARE: quelli di ARRIVO. FILE DA MODIFICARE: quelli elencati sopra e src/transizione/*. NON toccare: configurazioni, gli altri .ino.

DA CONTROLLARE SULLA BOARD A FINE RIORDINO (scrivilo in controlli_board.md): la voce fa reagire la stella e i suoni partono come prima (microfono e altoparlante si alternano); con due board vicine Sirio e Vega si trovano ed entrano in Unisono come prima (righe "radio:" sul monitor).
```

---

### Fase 4 — Spazio: orientamento, cielo, stella

Modello: **claude-sonnet-5-5**, effort **medium**. Prerequisiti: fase 3 unita su `main`.

```text
Contesto: riordino della cartella tamagotchi/ (sketch Arduino per M5Stack CoreS3, stelle Sirio e Vega) senza cambiare il comportamento. Fase 4 di 12 (fasi 0-11). Criterio guida: struttura ottimizzata per Claude (moduli profondi con interfaccia piccola, dati interni privati), niente over-engineering. Questa fase porta in src/ lo "spazio": orientamento col giroscopio e drag, il cielo di punti, il disegno halftone della stella.

REGOLE COMUNI
- Prima di tutto: setup e allineamento git come da CLAUDE.md. Poi crea il branch indicato sotto da main aggiornato. Mai commit su main.
- Leggi CLAUDE.md, .claude/rules/codice.md e tamagotchi/ARCHITETTURA.md (prevale su questo prompt per i nomi reali di file e funzioni già spostati).
- Refactoring puro: stesso comportamento, stessi numeri, stesse costanti (anche *_TIPO e SEGNO_ASSE_*), stessi messaggi sul monitor seriale salvo dove il prompt dice altro. Non rinominare né cambiare valori di configurazione, non riformattare codice che non sposti, non toccare i commenti delle funzioni.
- Prima sposta, poi modifica: commit 1 = spostamento meccanico (git mv dove possibile, solo include/dichiarazioni per compilare); commit successivi = cambi di interfaccia. Commit piccoli con messaggio in italiano.
- Moduli: src/<modulo>/<modulo>.h (interfaccia pubblica, poche funzioni) + <modulo>.cpp. Dati interni = variabili static nel .cpp (se il modulo ha più .cpp: <modulo>_interno.h con extern, incluso solo nella sua cartella). In ogni .cpp: prima <Arduino.h> o <M5CoreS3.h> o <M5GFX.h>, poi "../../config.h" e "../../colori.h", poi gli header dei moduli. Nessuna libreria nuova. Non affidarti ai prototipi automatici dell'IDE né all'ordine alfabetico: ogni funzione usata fuori dal suo file è dichiarata in un header. Togli dai file di src/transizione/ (dati.h, dati.cpp, tipi.h, prototipi.h) ciò che passa nei moduli; aggiungi a prototipi.h solo le funzioni ancora in .ino che un .cpp deve chiamare.
- Nomi delle funzioni pubbliche: verbo+Cosa (aggiornaX, disegnaX, avviaX, applicaX) oppure, per leggere un valore, <modulo><Cosa>(). Se un nome collide con una variabile interna, rinomina la variabile interna.
- In testa a ogni file nuovo o spostato: commento di 2-3 righe per Claude (può essere tecnico): cosa fa, cosa espone, chi lo usa.
- LEGGI -> AGGIORNA -> DISEGNA: solo sensori (e radio) parla con l'hardware; la logica non disegna; il disegno non legge i sensori.
- Non toccare archivio/, riferimenti/, docs/, .claude/settings.json.
- Compila entrambe le stelle con arduino-cli (procedura in .claude/rules/codice.md; Vega su una copia temporanea fuori dalla repository con personaggio.h cambiato). Correggi finché compilano.
- Memoria: partenza (prima del riordino) Sirio flash 1.178.639 B e RAM 57.952 B; Vega flash 1.178.347 B e RAM 57.952 B. Riporta le misure di questa fase con la differenza dalla partenza e dalla fase precedente (C:\Users\Chiara\Documents\ClaudeCode_Interaction\prova_confronto\misure.md: aggiungi una riga). Se la flash cresce di oltre 10 KB o la RAM di oltre 1 KB rispetto alla partenza, fermati e spiegami.
- Banco di prova sul PC (lo esegui tu: Chiara non carica niente sulla board): segui C:\Users\Chiara\Documents\ClaudeCode_Interaction\prova_confronto\ISTRUZIONI.md, esegui il banco per Sirio e per Vega e confronta con risultati\fase0_sirio.txt e fase0_vega.txt: le righe FIRMA e l'uscita devono essere identiche. Se il banco non compila perché usi una funzione M5Stack che l'hardware finto non conosce, aggiungila al finto (mai cambiare il copione) e dichiaralo. Se una firma è diversa, trova il primo fotogramma diverso e la causa, e correggi prima di proseguire. Riporta l'esito a Chiara.
- Aggiorna tamagotchi/ARCHITETTURA.md per quello che questa fase cambia (mappa, interfacce, ricette).
- Chiara prova sulla board solo dopo la fase 11: i punti "da controllare sulla board" di questa fase aggiungili a C:\Users\Chiara\Documents\ClaudeCode_Interaction\prova_confronto\controlli_board.md (non chiederli ora), e nella descrizione della proposta di modifica scrivi che è controllata col banco di prova sul PC e non ancora sulla board.
- Fine fase, come da CLAUDE.md: spiegazione semplice, tabella delle costanti spostate (con il nuovo file; "nessuna" se non ne sposti), cosa controllare sulla board, file nuovi e modificati. Poi chiedimi se mandare su GitHub; solo dopo il mio ok usa la skill pubblica (proposta di modifica (pull request) verso main).

BRANCH: modifica/riordino-4-spazio

PARTENZA: logica_orientamento.ino (raddrizza, aggiornaOrientamento, aggiornaDragStella, aggiornaRespiroCielo), disegno_cielo.ino, disegno_stella.ino in radice; orientamento, orientamentoPrecedente, elastico*, dragX/Y, cielo[], statoCasuale, puntiVisibili, cieloFrazione in src/transizione/dati.h; PuntoCielo in src/transizione/tipi.h.
ARRIVO:
  src/orientamento/orientamento.h + .cpp   matrice, elastico, drag (da logica_orientamento.ino)
  src/cielo/cielo.h + .cpp                 PuntoCielo (privato), creaCielo, casuale01, aggiornaRespiroCielo (da logica_orientamento.ino), proietta, scie, disegnaCielo
  src/stella/stella.h + .cpp               densitaStella (privata), disegnaStella
  i tre .ino non ci sono più.

INTERFACCE
// orientamento.h
typedef float Matrice3[3][3];
void aggiornaOrientamento(float dt);
void aggiornaDragStella(float dt);
const Matrice3& orientamentoAttuale();
const Matrice3& orientamentoPrecedente();
float orientamentoDragX();     // = dragX.valore di oggi
float orientamentoDragY();
// cielo.h
void creaCielo();
void aggiornaRespiroCielo(uint32_t ora);
void disegnaCielo(M5Canvas& c, const float m[3][3], const float mPrima[3][3]);
void cieloImpostaFrazione(float f);   // la usa l'animazione della costellazione al posto di scrivere cieloFrazione
void stampaCielo();                   // il pezzo "punti visibili %d", senza a capo
// stella.h
void disegnaStella(M5Canvas& c, int cx, int cy, const AspettoStella& a);

NOTE
- In setup oggi c'è memcpy(orientamentoPrecedente, orientamento, ...): sostituiscilo con un'inizializzazione statica di orientamentoPrecedente uguale all'identità (stesso valore, perché a quel punto orientamento è ancora l'identità) oppure con una funzione avviaOrientamento(); dichiara quale scegli.
- Tutti gli usi di dragX.valore / dragY.valore fuori dal modulo diventano orientamentoDragX()/orientamentoDragY(); orientamento/orientamentoPrecedente passati a disegnaCielo diventano orientamentoAttuale()/orientamentoPrecedente().

FILE DA LEGGERE: i tre .ino, schermate.ino, logica_carezza.ino, logica_animazione_costellazione.ino, logica_unisono.ino, logica_stato.ino, disegno_costellazione.ino, disegno_galassia.ino, tamagotchi.ino, src/transizione/*, ARCHITETTURA.md. FILE DA CREARE: quelli di ARRIVO. FILE DA MODIFICARE: chi usa drag, orientamento, cieloFrazione, puntiVisibili, disegnaStella (solo l'include, se serve), src/transizione/*. NON toccare: configurazioni, src/sensori, src/radio, src/base.

DA CONTROLLARE SULLA BOARD A FINE RIORDINO (scrivilo in controlli_board.md): girando il dispositivo il cielo ruota e la stella resta un po' indietro e torna al centro come prima; le scie dei punti come prima. Se un movimento va al contrario non è colpa di questa fase (i SEGNO_ASSE_* non sono cambiati): dimmelo.
```

---

### Fase 5 — Bisogni e memoria

Modello: **claude-sonnet-5-5**, effort **high**. Prerequisiti: fase 4 unita su `main`.

```text
Contesto: riordino della cartella tamagotchi/ (sketch Arduino per M5Stack CoreS3, stelle Sirio e Vega) senza cambiare il comportamento. Fase 5 di 12 (fasi 0-11). Criterio guida: struttura ottimizzata per Claude (moduli profondi con interfaccia piccola, dati interni privati), niente over-engineering. Questa fase porta in src/ i bisogni (nutrimento, socialità, energia, salute, colore, buco, lampeggio) e la memoria permanente.

REGOLE COMUNI
- Prima di tutto: setup e allineamento git come da CLAUDE.md. Poi crea il branch indicato sotto da main aggiornato. Mai commit su main.
- Leggi CLAUDE.md, .claude/rules/codice.md e tamagotchi/ARCHITETTURA.md (prevale su questo prompt per i nomi reali di file e funzioni già spostati).
- Refactoring puro: stesso comportamento, stessi numeri, stesse costanti (anche *_TIPO e SEGNO_ASSE_*), stessi messaggi sul monitor seriale salvo dove il prompt dice altro. Non rinominare né cambiare valori di configurazione, non riformattare codice che non sposti, non toccare i commenti delle funzioni.
- Prima sposta, poi modifica: commit 1 = spostamento meccanico (git mv dove possibile, solo include/dichiarazioni per compilare); commit successivi = cambi di interfaccia. Commit piccoli con messaggio in italiano.
- Moduli: src/<modulo>/<modulo>.h (interfaccia pubblica, poche funzioni) + <modulo>.cpp. Dati interni = variabili static nel .cpp (se il modulo ha più .cpp: <modulo>_interno.h con extern, incluso solo nella sua cartella). In ogni .cpp: prima <Arduino.h> o <M5CoreS3.h> o <M5GFX.h>, poi "../../config.h" e "../../colori.h", poi gli header dei moduli. Nessuna libreria nuova. Non affidarti ai prototipi automatici dell'IDE né all'ordine alfabetico: ogni funzione usata fuori dal suo file è dichiarata in un header. Togli dai file di src/transizione/ (dati.h, dati.cpp, tipi.h, prototipi.h) ciò che passa nei moduli; aggiungi a prototipi.h solo le funzioni ancora in .ino che un .cpp deve chiamare.
- Nomi delle funzioni pubbliche: verbo+Cosa (aggiornaX, disegnaX, avviaX, applicaX) oppure, per leggere un valore, <modulo><Cosa>(). Se un nome collide con una variabile interna, rinomina la variabile interna.
- In testa a ogni file nuovo o spostato: commento di 2-3 righe per Claude (può essere tecnico): cosa fa, cosa espone, chi lo usa.
- LEGGI -> AGGIORNA -> DISEGNA: solo sensori (e radio) parla con l'hardware; la logica non disegna; il disegno non legge i sensori.
- Non toccare archivio/, riferimenti/, docs/, .claude/settings.json.
- Compila entrambe le stelle con arduino-cli (procedura in .claude/rules/codice.md; Vega su una copia temporanea fuori dalla repository con personaggio.h cambiato). Correggi finché compilano.
- Memoria: partenza (prima del riordino) Sirio flash 1.178.639 B e RAM 57.952 B; Vega flash 1.178.347 B e RAM 57.952 B. Riporta le misure di questa fase con la differenza dalla partenza e dalla fase precedente (C:\Users\Chiara\Documents\ClaudeCode_Interaction\prova_confronto\misure.md: aggiungi una riga). Se la flash cresce di oltre 10 KB o la RAM di oltre 1 KB rispetto alla partenza, fermati e spiegami.
- Banco di prova sul PC (lo esegui tu: Chiara non carica niente sulla board): segui C:\Users\Chiara\Documents\ClaudeCode_Interaction\prova_confronto\ISTRUZIONI.md, esegui il banco per Sirio e per Vega e confronta con risultati\fase0_sirio.txt e fase0_vega.txt: le righe FIRMA e l'uscita devono essere identiche. Se il banco non compila perché usi una funzione M5Stack che l'hardware finto non conosce, aggiungila al finto (mai cambiare il copione) e dichiaralo. Se una firma è diversa, trova il primo fotogramma diverso e la causa, e correggi prima di proseguire. Riporta l'esito a Chiara.
- Aggiorna tamagotchi/ARCHITETTURA.md per quello che questa fase cambia (mappa, interfacce, ricette).
- Chiara prova sulla board solo dopo la fase 11: i punti "da controllare sulla board" di questa fase aggiungili a C:\Users\Chiara\Documents\ClaudeCode_Interaction\prova_confronto\controlli_board.md (non chiederli ora), e nella descrizione della proposta di modifica scrivi che è controllata col banco di prova sul PC e non ancora sulla board.
- Fine fase, come da CLAUDE.md: spiegazione semplice, tabella delle costanti spostate (con il nuovo file; "nessuna" se non ne sposti), cosa controllare sulla board, file nuovi e modificati. Poi chiedimi se mandare su GitHub; solo dopo il mio ok usa la skill pubblica (proposta di modifica (pull request) verso main).

BRANCH: modifica/riordino-5-bisogni-memoria

PARTENZA: logica_bisogni.ino, logica_memoria.ino in radice; bisogni, livelloCorrente, coloreStellaRGB, coloreDa, cambioColoreMs, bucoCorrente, luminositaStella, ultimaVoceMs, voceAttiva, ultimaScossaMs, scossaRecente, tempoScossaS, memoria, firmaRiavvio, bisogniSalvati, livelloSalvato, ultimoSalvataggioMs in src/transizione/dati.h.
ARRIVO: src/bisogni/bisogni.h + .cpp, src/memoria/memoria.h + .cpp; i due .ino non ci sono più. Le globali di carezza e festa che i bisogni leggono (carezzando, tempoContinuoS, festaAttiva) restano per ora in src/transizione/dati.h: le userà bisogni.cpp tramite quell'header (le sistemerà la fase 6).

INTERFACCE
// bisogni.h
void aggiornaNutrimento(float dt);
void aggiornaSocialita(uint32_t ora, float dt);
void aggiornaEnergia(uint32_t ora, float dt);
void aggiornaSalute();
void aggiornaLampeggio(uint32_t ora);
void aggiornaBuco(float dt);
void aggiornaColoreSalute(uint32_t ora);
const Bisogni& bisogniValori();
void bisogniImposta(const Bisogni& b);   // la usa memoria all'accensione
void bisogniSocialitaPiena();           // la usa Unisono alla fine (oggi bisogni.socialita = BISOGNO_MAX)
int  calcolaLivelloSalute(float salute);
int  bisogniLivello();                  // = livelloCorrente
uint16_t bisogniColore();               // = rgb((uint8_t)coloreStellaRGB[0], [1], [2]) come in aggiornaAspettoStella
float bisogniBuco();                    // = bucoCorrente
float bisogniLuminosita();              // = luminositaStella
bool bisogniVoceAttiva();
bool bisogniScossaRecente();
void stampaBisogni();                   // il pezzo "nutrimento ... tempo scossa %.1f s" della diagnostica, senza a capo
// memoria.h
bool caricaStato();          // come oggi, ma NON chiama più caricaCostellazione: ritorna "azzera" ((AZZERA_CON_RESET && resetPremuto) || toccoAvvio)
void salvaStato(uint32_t ora);
int      memoriaLeggiIntero(const char* chiave, int predefinito);
void     memoriaScriviIntero(const char* chiave, int valore);
uint32_t memoriaLeggiNaturale(const char* chiave, uint32_t predefinito);
void     memoriaScriviNaturale(const char* chiave, uint32_t valore);
void     memoriaCancella(const char* chiave);

COSA CAMBIA FUORI DAI DUE MODULI (dichiaralo)
- tamagotchi.ino setup: bool azzera = caricaStato(); caricaCostellazione(azzera);  (stesso ordine di oggi).
- logica_costellazione.ino: memoria.getInt/putInt/getUInt/putUInt/remove -> le funzioni memoria*; bisogni.salute -> bisogniValori().salute.
- Tutte le letture di bisogni.x nei .ino rimasti (suoni, movimento, menu, disegno_menu, disegno_interfaccia, unisono, tamagotchi) -> bisogniValori().x; la scrittura in fineUnisono -> bisogniSocialitaPiena().
- logica_stato.ino aggiornaAspettoStella: colore, buco, luminosita dalle funzioni bisogni*.
- logica_ascolto.ino e logica_bisogni (lampeggio): voceAttiva -> bisogniVoceAttiva(); logica_movimento.ino: scossaRecente -> bisogniScossaRecente(); tamagotchi.ino diagnostica: stampaBisogni().

FILE DA LEGGERE: logica_bisogni.ino, logica_memoria.ino, logica_costellazione.ino, logica_stato.ino, logica_ascolto.ino, logica_movimento.ino, logica_suoni.ino, logica_menu.ino, disegno_menu.ino, disegno_interfaccia.ino, logica_unisono.ino, tamagotchi.ino, src/transizione/*, ARCHITETTURA.md. FILE DA CREARE: quelli di ARRIVO. FILE DA MODIFICARE: quelli elencati sopra e src/transizione/*. NON toccare: configurazioni, i moduli già in src/ salvo include.

DA CONTROLLARE SULLA BOARD A FINE RIORDINO (scrivilo in controlli_board.md): colore della salute, buco della fame e lampeggio della solitudine come prima; spegnendo e riaccendendo i valori restano; il pulsante reset li riporta ai valori dello script (se AZZERA_CON_RESET è true); il numero di stelle della costellazione resta dopo la riaccensione.
```

---

### Fase 6 — Effetti sulla stella: carezza, ascolto, festa, movimento

Modello: **claude-opus-5-5**, effort **high**. Prerequisiti: fase 5 unita su `main`.

```text
Contesto: riordino della cartella tamagotchi/ (sketch Arduino per M5Stack CoreS3, stelle Sirio e Vega) senza cambiare il comportamento. Fase 6 di 12 (fasi 0-11). Criterio guida: struttura ottimizzata per Claude (moduli profondi con interfaccia piccola, dati interni privati), niente over-engineering. Questa fase porta in src/ gli "effetti" che cambiano l'aspetto della stella: carezza, ascolto, festa e movimento. Diventa il modello per ogni effetto futuro: aggiornaX(...) che calcola, applicaX(AspettoStella&) che ritocca l'aspetto ricevuto (niente più scritture sulla globale aspetto dentro l'effetto).

REGOLE COMUNI
- Prima di tutto: setup e allineamento git come da CLAUDE.md. Poi crea il branch indicato sotto da main aggiornato. Mai commit su main.
- Leggi CLAUDE.md, .claude/rules/codice.md e tamagotchi/ARCHITETTURA.md (prevale su questo prompt per i nomi reali di file e funzioni già spostati).
- Refactoring puro: stesso comportamento, stessi numeri, stesse costanti (anche *_TIPO e SEGNO_ASSE_*), stessi messaggi sul monitor seriale salvo dove il prompt dice altro. Non rinominare né cambiare valori di configurazione, non riformattare codice che non sposti, non toccare i commenti delle funzioni.
- Prima sposta, poi modifica: commit 1 = spostamento meccanico (git mv dove possibile, solo include/dichiarazioni per compilare); commit successivi = cambi di interfaccia. Commit piccoli con messaggio in italiano.
- Moduli: src/<modulo>/<modulo>.h (interfaccia pubblica, poche funzioni) + <modulo>.cpp. Dati interni = variabili static nel .cpp (se il modulo ha più .cpp: <modulo>_interno.h con extern, incluso solo nella sua cartella). In ogni .cpp: prima <Arduino.h> o <M5CoreS3.h> o <M5GFX.h>, poi "../../config.h" e "../../colori.h", poi gli header dei moduli. Nessuna libreria nuova. Non affidarti ai prototipi automatici dell'IDE né all'ordine alfabetico: ogni funzione usata fuori dal suo file è dichiarata in un header. Togli dai file di src/transizione/ (dati.h, dati.cpp, tipi.h, prototipi.h) ciò che passa nei moduli; aggiungi a prototipi.h solo le funzioni ancora in .ino che un .cpp deve chiamare.
- Nomi delle funzioni pubbliche: verbo+Cosa (aggiornaX, disegnaX, avviaX, applicaX) oppure, per leggere un valore, <modulo><Cosa>(). Se un nome collide con una variabile interna, rinomina la variabile interna.
- In testa a ogni file nuovo o spostato: commento di 2-3 righe per Claude (può essere tecnico): cosa fa, cosa espone, chi lo usa.
- LEGGI -> AGGIORNA -> DISEGNA: solo sensori (e radio) parla con l'hardware; la logica non disegna; il disegno non legge i sensori.
- Non toccare archivio/, riferimenti/, docs/, .claude/settings.json.
- Compila entrambe le stelle con arduino-cli (procedura in .claude/rules/codice.md; Vega su una copia temporanea fuori dalla repository con personaggio.h cambiato). Correggi finché compilano.
- Memoria: partenza (prima del riordino) Sirio flash 1.178.639 B e RAM 57.952 B; Vega flash 1.178.347 B e RAM 57.952 B. Riporta le misure di questa fase con la differenza dalla partenza e dalla fase precedente (C:\Users\Chiara\Documents\ClaudeCode_Interaction\prova_confronto\misure.md: aggiungi una riga). Se la flash cresce di oltre 10 KB o la RAM di oltre 1 KB rispetto alla partenza, fermati e spiegami.
- Banco di prova sul PC (lo esegui tu: Chiara non carica niente sulla board): segui C:\Users\Chiara\Documents\ClaudeCode_Interaction\prova_confronto\ISTRUZIONI.md, esegui il banco per Sirio e per Vega e confronta con risultati\fase0_sirio.txt e fase0_vega.txt: le righe FIRMA e l'uscita devono essere identiche. Se il banco non compila perché usi una funzione M5Stack che l'hardware finto non conosce, aggiungila al finto (mai cambiare il copione) e dichiaralo. Se una firma è diversa, trova il primo fotogramma diverso e la causa, e correggi prima di proseguire. Riporta l'esito a Chiara.
- Aggiorna tamagotchi/ARCHITETTURA.md per quello che questa fase cambia (mappa, interfacce, ricette; scrivi la ricetta "nuovo effetto sulla stella" con questo schema).
- Chiara prova sulla board solo dopo la fase 11: i punti "da controllare sulla board" di questa fase aggiungili a C:\Users\Chiara\Documents\ClaudeCode_Interaction\prova_confronto\controlli_board.md (non chiederli ora), e nella descrizione della proposta di modifica scrivi che è controllata col banco di prova sul PC e non ancora sulla board.
- Fine fase, come da CLAUDE.md: spiegazione semplice, tabella delle costanti spostate (con il nuovo file; "nessuna" se non ne sposti), cosa controllare sulla board, file nuovi e modificati. Poi chiedimi se mandare su GitHub; solo dopo il mio ok usa la skill pubblica (proposta di modifica (pull request) verso main).

BRANCH: modifica/riordino-6-effetti

PARTENZA: logica_carezza.ino, logica_ascolto.ino, logica_movimento.ino in radice; le loro globali (carezzando, tempoContinuoS, tempoCrescitaS, scalaCarezza, carezzaVel*, carezzaPrec*, ultimaCarezzaMs, tremolio*, ascolto, staticaEnergia, attivita, orbitaX/Y, movimentoX/Y, energiaPrecedente, festa*, profondita) in src/transizione/dati.h.
ARRIVO:
  src/carezza/carezza.h + .cpp       riconoscimento carezza, crescita (CRESCITA_TIPO), tremolio
  src/ascolto/ascolto.h + .cpp       reazione alla voce (ASCOLTO_TIPO)
  src/festa/festa.h + .cpp           festa dell'energia al 100% (FESTA_TIPO): percorsi, durata, suono della festa
  src/movimento/movimento.h + .cpp   attività, orbite (ORBITA_TIPO), profondità, somma orbita + festa
  i tre .ino non ci sono più.

INTERFACCE
// carezza.h
void aggiornaCarezza(uint32_t ora, float dt, float centroX, float centroY, float raggioStella);
   // centroX = LARGHEZZA / 2 + orientamentoDragX() + movimentoSpostamentoX() (stessa espressione di oggi), raggioStella = aspetto.raggio
bool  carezzaInCorso();          // = carezzando
float carezzaSecondiContinui();  // = tempoContinuoS
float carezzaScala();            // = scalaCarezza.valore
float carezzaTremolioX();  float carezzaTremolioY();
void  stampaCarezza();           // "carezza %d   tempo continuo %.1f s   grandezza %.2f", senza a capo
// ascolto.h
void aggiornaAscolto(float dt);
void applicaAscolto(AspettoStella& a);
void stampaAscolto();            // "ascolto %.2f", senza a capo
// festa.h
void  aggiornaFesta(uint32_t ora);
bool  festaInCorso();            // = festaAttiva
bool  festaSuonoInCorso();       // = festaNotaCorrente >= 0
float festaSpostamentoX();  float festaSpostamentoY();
void  stampaFesta();             // "festa %d", senza a capo
// movimento.h
void  aggiornaAttivita(float dt);
void  aggiornaMovimento(uint32_t ora);
void  applicaMovimento(AspettoStella& a);
float movimentoSpostamentoX();  float movimentoSpostamentoY();   // = movimentoX/Y
void  stampaMovimento();         // "statica %d   attivita %.2f", senza a capo

ORDINE (critico): logica_stato.ino aggiornaStato() deve chiamare gli aggiornamenti esattamente nello stesso ordine di oggi; cambia solo la forma delle chiamate (applicaMovimento(aspetto), applicaAscolto(aspetto), aggiornaCarezza(...) con i parametri). Calcola i parametri di aggiornaCarezza subito prima della chiamata, come oggi li calcolava la funzione stessa. Anche logica_animazione_costellazione.ino chiama applicaMovimento(aspetto).

COSA CAMBIA FUORI DAI MODULI (dichiaralo): letture di festaAttiva (bisogni.cpp, logica_costellazione.ino, logica_unisono.ino) -> festaInCorso(); festaNotaCorrente (logica_stato, logica_suoni) -> festaSuonoInCorso(); tempoContinuoS e carezzando (bisogni.cpp, logica_suoni, logica_menu) -> carezzaSecondiContinui()/carezzaInCorso(); scalaCarezza e tremolio (logica_stato) -> carezza*(); tamagotchi.ino diagnostica: stampaCarezza(); stampaAscolto(); stampaMovimento(); stampaFesta(); nello stesso ordine dei campi di oggi. sliderInUso (letto dalla carezza) resta per ora in src/transizione/dati.h.

FILE DA LEGGERE: i tre .ino, logica_stato.ino, logica_animazione_costellazione.ino, logica_costellazione.ino, logica_unisono.ino, logica_suoni.ino, logica_menu.ino, src/bisogni/*, src/orientamento/orientamento.h, src/base/base.h, tamagotchi.ino, src/transizione/*, ARCHITETTURA.md. FILE DA CREARE: quelli di ARRIVO. FILE DA MODIFICARE: quelli elencati sopra e src/transizione/*. NON toccare: configurazioni.

DA CONTROLLARE SULLA BOARD A FINE RIORDINO (scrivilo in controlli_board.md): carezza (cresce a tratti su Sirio, di continuo su Vega, trema, battito), voce (pallino su Sirio, raggi su Vega), orbita (8 su Sirio, casuale su Vega), energia bassa = ferma al centro, festa scuotendo fino al 100% (salti sul bordo su Sirio, rimbalzi su Vega) con il suo suono.
```

---

### Fase 7 — Suoni e menu

Modello: **claude-sonnet-5-5**, effort **medium**. Prerequisiti: fase 6 unita su `main`.

```text
Contesto: riordino della cartella tamagotchi/ (sketch Arduino per M5Stack CoreS3, stelle Sirio e Vega) senza cambiare il comportamento. Fase 7 di 12 (fasi 0-11). Criterio guida: struttura ottimizzata per Claude (moduli profondi con interfaccia piccola, dati interni privati), niente over-engineering. Questa fase porta in src/ i suoni della stella e il menu delle impostazioni (logica e disegno nello stesso modulo), e toglie il codice morto dello slider e dei valori in alto a sinistra (approvato da Chiara).

REGOLE COMUNI
- Prima di tutto: setup e allineamento git come da CLAUDE.md. Poi crea il branch indicato sotto da main aggiornato. Mai commit su main.
- Leggi CLAUDE.md, .claude/rules/codice.md e tamagotchi/ARCHITETTURA.md (prevale su questo prompt per i nomi reali di file e funzioni già spostati).
- Refactoring puro: stesso comportamento, stessi numeri, stesse costanti (anche *_TIPO e SEGNO_ASSE_*), stessi messaggi sul monitor seriale salvo dove il prompt dice altro. Non rinominare né cambiare valori di configurazione, non riformattare codice che non sposti, non toccare i commenti delle funzioni.
- Prima sposta, poi modifica: commit 1 = spostamento meccanico (git mv dove possibile, solo include/dichiarazioni per compilare); commit successivi = cambi di interfaccia. Commit piccoli con messaggio in italiano.
- Moduli: src/<modulo>/<modulo>.h (interfaccia pubblica, poche funzioni) + <modulo>.cpp. Dati interni = variabili static nel .cpp (se il modulo ha più .cpp: <modulo>_interno.h con extern, incluso solo nella sua cartella). In ogni .cpp: prima <Arduino.h> o <M5CoreS3.h> o <M5GFX.h>, poi "../../config.h" e "../../colori.h", poi gli header dei moduli. Nessuna libreria nuova. Non affidarti ai prototipi automatici dell'IDE né all'ordine alfabetico: ogni funzione usata fuori dal suo file è dichiarata in un header. Togli dai file di src/transizione/ (dati.h, dati.cpp, tipi.h, prototipi.h) ciò che passa nei moduli; aggiungi a prototipi.h solo le funzioni ancora in .ino che un .cpp deve chiamare.
- Nomi delle funzioni pubbliche: verbo+Cosa (aggiornaX, disegnaX, avviaX, applicaX) oppure, per leggere un valore, <modulo><Cosa>(). Se un nome collide con una variabile interna, rinomina la variabile interna.
- In testa a ogni file nuovo o spostato: commento di 2-3 righe per Claude (può essere tecnico): cosa fa, cosa espone, chi lo usa.
- LEGGI -> AGGIORNA -> DISEGNA: solo sensori (e radio) parla con l'hardware; la logica non disegna; il disegno non legge i sensori.
- Non toccare archivio/, riferimenti/, docs/, .claude/settings.json.
- Compila entrambe le stelle con arduino-cli (procedura in .claude/rules/codice.md; Vega su una copia temporanea fuori dalla repository con personaggio.h cambiato). Correggi finché compilano.
- Memoria: partenza (prima del riordino) Sirio flash 1.178.639 B e RAM 57.952 B; Vega flash 1.178.347 B e RAM 57.952 B. Riporta le misure di questa fase con la differenza dalla partenza e dalla fase precedente (C:\Users\Chiara\Documents\ClaudeCode_Interaction\prova_confronto\misure.md: aggiungi una riga). Se la flash cresce di oltre 10 KB o la RAM di oltre 1 KB rispetto alla partenza, fermati e spiegami.
- Banco di prova sul PC (lo esegui tu: Chiara non carica niente sulla board): segui C:\Users\Chiara\Documents\ClaudeCode_Interaction\prova_confronto\ISTRUZIONI.md, esegui il banco per Sirio e per Vega e confronta con risultati\fase0_sirio.txt e fase0_vega.txt: le righe FIRMA e l'uscita devono essere identiche. Se il banco non compila perché usi una funzione M5Stack che l'hardware finto non conosce, aggiungila al finto (mai cambiare il copione) e dichiaralo. Se una firma è diversa, trova il primo fotogramma diverso e la causa, e correggi prima di proseguire. Riporta l'esito a Chiara.
- Aggiorna tamagotchi/ARCHITETTURA.md per quello che questa fase cambia (mappa, interfacce, ricette "nuovo suono" e "nuovo parametro nel menu").
- Chiara prova sulla board solo dopo la fase 11: i punti "da controllare sulla board" di questa fase aggiungili a C:\Users\Chiara\Documents\ClaudeCode_Interaction\prova_confronto\controlli_board.md (non chiederli ora), e nella descrizione della proposta di modifica scrivi che è controllata col banco di prova sul PC e non ancora sulla board.
- Fine fase, come da CLAUDE.md: spiegazione semplice, tabella delle costanti spostate o tolte (con il nuovo file), cosa controllare sulla board, file nuovi, modificati e cancellati. Poi chiedimi se mandare su GitHub; solo dopo il mio ok usa la skill pubblica (proposta di modifica (pull request) verso main).

BRANCH: modifica/riordino-7-suoni-menu

PARTENZA: logica_suoni.ino, logica_menu.ino, disegno_menu.ino, disegno_interfaccia.ino in radice; globali dei suoni (suonoNotaCorrente, suonoProssimaNotaMs, prossimoRichiamoMs, nutrimentoSottoSoglia, pieno*, nutrimentoPrecedente, battitoAttivo, prossimoBattitoMs), del menu (menuAperto, menuApertura, volumeLivello, menuTastoAcceso, menuTastoAccesoMs), volumeCorrente e sliderInUso in src/transizione/dati.h; TastoMenu in src/transizione/tipi.h.
ARRIVO:
  src/suoni/suoni.h + .cpp   richiamo del nutrimento, melodia del pieno, battito della carezza
  src/menu/menu.h + .cpp     logica e disegno del menu (sezioni "logica" e "disegno" nello stesso file; TastoMenu privato)
  i quattro .ino non ci sono più.

INTERFACCE
// suoni.h
void aggiornaSuonoNutrimento(uint32_t ora);
void aggiornaMelodiaPieno(uint32_t ora);
void aggiornaSuonoCarezza(uint32_t ora);
bool suoniMelodiaInCorso();     // = suonoNotaCorrente >= 0 || pienoNotaCorrente >= 0
// menu.h
void aggiornaMenu(uint32_t ora, float dt);
void disegnaMenu(M5Canvas& c, int x0);
int  menuPosizioneX();          // = (int)((1.0f - menuApertura.valore) * LARGHEZZA), oggi calcolato in schermataMenu
bool menuAperto();              // rinomina la variabile interna (es. aperto)
void chiudiMenuSubito();
int  menuVolume();              // = volumeCorrente (setup lo passa a impostaVolume: all'accensione vale il livello iniziale, come oggi)

CODICE MORTO DA TOGLIERE (commit separato, "togli codice mai usato"): aggiornaSlider(), disegnaSlider(), disegnaValori(), disegnaRigaValore(), la variabile sliderInUso (sempre falsa: togli anche "!sliderInUso" nella carezza e "|| sliderInUso" in logica_stato.ino), le costanti SLIDER_* (config_suoni.h), VALORI_* (config_bisogni.h), VOLUME_SUONO (config_sirio.h e config_vega.h), GRIGIO_SLIDER in colori.h; aggiorna i commenti che li citano (es. "VOLUME_SUONO è il volume di partenza"). Prima di cancellare, verifica con grep che nulla li usi. Dichiara l'elenco a Chiara.

COSA CAMBIA FUORI DAI MODULI (dichiaralo): logica_stato.ino: sensoriPausaMicrofono(suoniMelodiaInCorso() || festaSuonoInCorso()); battito: la condizione "nessun altro suono" usa suoniMelodiaInCorso() e festaSuonoInCorso() con lo stesso significato; schermate.ino schermataMenu usa menuPosizioneX(); logica_unisono.ino usa menuAperto(); logica_animazione_costellazione.ino usa chiudiMenuSubito() da menu.h; tamagotchi.ino setup: impostaVolume(menuVolume()). Il menu continua a scrivere sensi.toccato/sensi.premuto = false (sensi è pubblico in sensori.h) e a leggere/scrivere schermataCorrente e costellazioneStelle tramite i file di transizione; impostaStelleCostellazione (ancora in .ino) va in src/transizione/prototipi.h.

FILE DA LEGGERE: i quattro .ino, logica_stato.ino, schermate.ino, logica_unisono.ino, logica_animazione_costellazione.ino, logica_costellazione.ino, src/carezza/*, src/festa/festa.h, src/sensori/sensori.h, config_suoni.h, config_menu.h, config_bisogni.h, config_sirio.h, config_vega.h, colori.h, tamagotchi.ino, src/transizione/*, ARCHITETTURA.md. FILE DA CREARE: quelli di ARRIVO. FILE DA MODIFICARE: quelli elencati sopra. NON toccare: le altre configurazioni.

DA CONTROLLARE SULLA BOARD A FINE RIORDINO (scrivilo in controlli_board.md): richiamo della fame, melodia del nutrimento pieno, battito durante la carezza; menu: swipe verso sinistra apre, verso destra chiude con l'elastico; volume + e - con nota di prova; stelle + e -; parametri in basso aggiornati.
```

---

### Fase 8 — Costellazione e animazione

Modello: **claude-opus-5-5**, effort **high**. Prerequisiti: fase 7 unita su `main`.

```text
Contesto: riordino della cartella tamagotchi/ (sketch Arduino per M5Stack CoreS3, stelle Sirio e Vega) senza cambiare il comportamento. Fase 8 di 12 (fasi 0-11). Criterio guida: struttura ottimizzata per Claude (moduli profondi con interfaccia piccola, dati interni privati), niente over-engineering. Questa fase porta in src/ la costellazione (logica, disegno, salvataggio) e l'animazione di 10 secondi della nuova stella, che oggi interrompe la vita normale e ritocca l'aspetto della stella principale.

REGOLE COMUNI
- Prima di tutto: setup e allineamento git come da CLAUDE.md. Poi crea il branch indicato sotto da main aggiornato. Mai commit su main.
- Leggi CLAUDE.md, .claude/rules/codice.md e tamagotchi/ARCHITETTURA.md (prevale su questo prompt per i nomi reali di file e funzioni già spostati).
- Refactoring puro: stesso comportamento, stessi numeri, stesse costanti (anche *_TIPO e SEGNO_ASSE_*), stessi messaggi sul monitor seriale salvo dove il prompt dice altro. Non rinominare né cambiare valori di configurazione, non riformattare codice che non sposti, non toccare i commenti delle funzioni.
- Prima sposta, poi modifica: commit 1 = spostamento meccanico (git mv dove possibile, solo include/dichiarazioni per compilare); commit successivi = cambi di interfaccia. Commit piccoli con messaggio in italiano.
- Moduli: src/<modulo>/<modulo>.h (interfaccia pubblica, poche funzioni) + <modulo>.cpp. Dati interni = variabili static nel .cpp (se il modulo ha più .cpp: <modulo>_interno.h con extern, incluso solo nella sua cartella). In ogni .cpp: prima <Arduino.h> o <M5CoreS3.h> o <M5GFX.h>, poi "../../config.h" e "../../colori.h", poi gli header dei moduli. Nessuna libreria nuova. Non affidarti ai prototipi automatici dell'IDE né all'ordine alfabetico: ogni funzione usata fuori dal suo file è dichiarata in un header. Togli dai file di src/transizione/ (dati.h, dati.cpp, tipi.h, prototipi.h) ciò che passa nei moduli; aggiungi a prototipi.h solo le funzioni ancora in .ino che un .cpp deve chiamare.
- Nomi delle funzioni pubbliche: verbo+Cosa (aggiornaX, disegnaX, avviaX, applicaX) oppure, per leggere un valore, <modulo><Cosa>(). Se un nome collide con una variabile interna, rinomina la variabile interna.
- In testa a ogni file nuovo o spostato: commento di 2-3 righe per Claude (può essere tecnico): cosa fa, cosa espone, chi lo usa.
- LEGGI -> AGGIORNA -> DISEGNA: solo sensori (e radio) parla con l'hardware; la logica non disegna; il disegno non legge i sensori.
- Non toccare archivio/, riferimenti/, docs/, .claude/settings.json.
- Compila entrambe le stelle con arduino-cli (procedura in .claude/rules/codice.md; Vega su una copia temporanea fuori dalla repository con personaggio.h cambiato). Correggi finché compilano.
- Memoria: partenza (prima del riordino) Sirio flash 1.178.639 B e RAM 57.952 B; Vega flash 1.178.347 B e RAM 57.952 B. Riporta le misure di questa fase con la differenza dalla partenza e dalla fase precedente (C:\Users\Chiara\Documents\ClaudeCode_Interaction\prova_confronto\misure.md: aggiungi una riga). Se la flash cresce di oltre 10 KB o la RAM di oltre 1 KB rispetto alla partenza, fermati e spiegami.
- Banco di prova sul PC (lo esegui tu: Chiara non carica niente sulla board): segui C:\Users\Chiara\Documents\ClaudeCode_Interaction\prova_confronto\ISTRUZIONI.md, esegui il banco per Sirio e per Vega e confronta con risultati\fase0_sirio.txt e fase0_vega.txt: le righe FIRMA e l'uscita devono essere identiche. Se il banco non compila perché usi una funzione M5Stack che l'hardware finto non conosce, aggiungila al finto (mai cambiare il copione) e dichiaralo. Se una firma è diversa, trova il primo fotogramma diverso e la causa, e correggi prima di proseguire. Riporta l'esito a Chiara. (Il copione del banco fa arrivare una stella della costellazione verso i 5 secondi, grazie alla costante di prova COSTELLAZIONE_SALUTE_SOGLIA = 40: è il controllo principale di questa fase.)
- Aggiorna tamagotchi/ARCHITETTURA.md per quello che questa fase cambia (mappa, interfacce, ricette).
- Chiara prova sulla board solo dopo la fase 11: i punti "da controllare sulla board" di questa fase aggiungili a C:\Users\Chiara\Documents\ClaudeCode_Interaction\prova_confronto\controlli_board.md (non chiederli ora), e nella descrizione della proposta di modifica scrivi che è controllata col banco di prova sul PC e non ancora sulla board.
- Fine fase, come da CLAUDE.md: spiegazione semplice, tabella delle costanti spostate (con il nuovo file; "nessuna" se non ne sposti), cosa controllare sulla board, file nuovi e modificati. Poi chiedimi se mandare su GitHub; solo dopo il mio ok usa la skill pubblica (proposta di modifica (pull request) verso main).

BRANCH: modifica/riordino-8-costellazione

PARTENZA: logica_costellazione.ino, logica_animazione_costellazione.ino, disegno_costellazione.ino in radice; costellazione* e anim* e aspettoPiccola in src/transizione/dati.h; schermataAnimazioneCostellazione() in schermate.ino.
ARRIVO:
  src/costellazione/costellazione.h            interfaccia
  src/costellazione/costellazione.cpp          logica (carica, tenuta, aggiunta, menu, cerchio, aspetto delle piccole) + disegno delle stelle piccole e dei tratti
  src/costellazione/animazione.cpp             i 10 secondi dell'animazione: logica + disegno (fondo, puntini neri, tratto)
  src/costellazione/costellazione_interno.h    i dati che i due .cpp si passano (extern) e posizioneStellaPiccola()
  i tre .ino non ci sono più; schermataAnimazioneCostellazione esce da schermate.ino.

INTERFACCE
void caricaCostellazione(bool azzera);
void aggiornaCostellazione(uint32_t ora, float dt, int centroX, int centroY);
   // centroX/Y = LARGHEZZA / 2 + (int)(orientamentoDragX() + aspetto.spostamentoX) (e Y): quelli che oggi iniziaAnimazioneCostellazione calcola; il chiamante li calcola subito prima della chiamata
void aggiornaCerchioCostellazione(uint32_t ora, float dt);
void applicaCostellazione(const AspettoStella& principale);     // calcola l'aspetto delle stelle piccole (oggi copia la globale aspetto)
void disegnaCostellazione(M5Canvas& c, int cx, int cy);         // usa l'aspetto interno delle piccole
int  costellazioneNumeroStelle();
void impostaStelleCostellazione(int n);
int  minutiAllaProssimaStella(uint32_t ora);
void stampaCostellazione();                                     // "costellazione %d/%d   salute al 100%% da %.1f s   prossima stella fra %d min", senza a capo
bool animazioneCostellazioneFinita(uint32_t ora);               // = t >= ANIM_COST_DURATA_S
void fineAnimazioneCostellazione();
void aggiornaAnimazioneCostellazione(uint32_t ora, AspettoStella& principale);   // la parte dopo applicaMovimento: bianco, puntini, tratto, cielo, scala e lampeggio della principale, applicaCostellazione
void disegnaAnimazioneCostellazione(M5Canvas& c, int cx, int cy, const AspettoStella& principale);   // oggi schermataAnimazioneCostellazione

ORDINE (critico): in logica_stato.ino il ramo dell'animazione diventa:
  if (animazioneCostellazioneFinita(ora)) { fineAnimazioneCostellazione(); return; }
  aggiornaOrientamento(dt); aggiornaRespiroCielo(ora); aggiornaColoreSalute(ora); aggiornaAspettoStella(ora); applicaMovimento(aspetto);
  aggiornaAnimazioneCostellazione(ora, aspetto); return;
cioè esattamente le stesse operazioni nello stesso ordine di oggi. cieloFrazione si imposta con cieloImpostaFrazione(). iniziaAnimazione continua a chiudere il menu e a cambiare schermataCorrente (ancora nei file di transizione).

COSA CAMBIA FUORI (dichiaralo): logica_stato.ino (i due rami), schermate.ino (ANIMAZIONE chiama disegnaAnimazioneCostellazione con il centro calcolato come oggi; HOME chiama disegnaCostellazione(c, cx, cy)), menu.cpp (costellazioneStelle -> costellazioneNumeroStelle(); impostaStelleCostellazione da costellazione.h, non più in prototipi.h), tamagotchi.ino (stampaCostellazione()).

FILE DA LEGGERE: i tre .ino, logica_stato.ino, schermate.ino, src/menu/*, src/memoria/memoria.h, src/cielo/cielo.h, src/stella/stella.h, src/movimento/movimento.h, src/festa/festa.h, src/bisogni/bisogni.h, src/base/base.h, tamagotchi.ino, src/transizione/*, ARCHITETTURA.md. FILE DA CREARE: quelli di ARRIVO. FILE DA MODIFICARE: quelli elencati sopra. NON toccare: configurazioni.

DA CONTROLLARE SULLA BOARD A FINE RIORDINO (scrivilo in controlli_board.md): con COSTELLAZIONE_PAUSA_S abbassato per prova (es. 30) e salute al 100% per 5 s: animazione completa di 10 s (bianco, puntini, tratto, cielo che ritorna, stella che lampeggia con la nuova); il cerchio delle stelle piccole gira e sparisce durante la festa; le stelle + e - del menu; dopo la riaccensione il numero di stelle resta. Rimetti poi COSTELLAZIONE_PAUSA_S al valore di prima.
```

---

### Fase 9 — Unisono, galassia e orchestra

Modello: **claude-opus-5-5**, effort **high**. Prerequisiti: fase 8 unita su `main`.

```text
Contesto: riordino della cartella tamagotchi/ (sketch Arduino per M5Stack CoreS3, stelle Sirio e Vega) senza cambiare il comportamento. Fase 9 di 12 (fasi 0-11). Criterio guida: struttura ottimizzata per Claude (moduli profondi con interfaccia piccola, dati interni privati), niente over-engineering. Questa fase porta in src/ tutto Unisono: fasi (incontro, attesa, galassia, fine), stelle finte di prova, galassia a spirale col braccio di luce, orchestra a tempo col direttore.

REGOLE COMUNI
- Prima di tutto: setup e allineamento git come da CLAUDE.md. Poi crea il branch indicato sotto da main aggiornato. Mai commit su main.
- Leggi CLAUDE.md, .claude/rules/codice.md e tamagotchi/ARCHITETTURA.md (prevale su questo prompt per i nomi reali di file e funzioni già spostati).
- Refactoring puro: stesso comportamento, stessi numeri, stesse costanti (anche *_TIPO e SEGNO_ASSE_*), stessi messaggi sul monitor seriale salvo dove il prompt dice altro. Non rinominare né cambiare valori di configurazione, non riformattare codice che non sposti, non toccare i commenti delle funzioni.
- Prima sposta, poi modifica: commit 1 = spostamento meccanico (git mv dove possibile, solo include/dichiarazioni per compilare); commit successivi = cambi di interfaccia. Commit piccoli con messaggio in italiano.
- Moduli: src/<modulo>/<modulo>.h (interfaccia pubblica, poche funzioni) + <modulo>.cpp. Dati interni = variabili static nel .cpp (se il modulo ha più .cpp: <modulo>_interno.h con extern, incluso solo nella sua cartella). In ogni .cpp: prima <Arduino.h> o <M5CoreS3.h> o <M5GFX.h>, poi "../../config.h" e "../../colori.h", poi gli header dei moduli. Nessuna libreria nuova. Non affidarti ai prototipi automatici dell'IDE né all'ordine alfabetico: ogni funzione usata fuori dal suo file è dichiarata in un header. Togli dai file di src/transizione/ (dati.h, dati.cpp, tipi.h, prototipi.h) ciò che passa nei moduli; aggiungi a prototipi.h solo le funzioni ancora in .ino che un .cpp deve chiamare.
- Nomi delle funzioni pubbliche: verbo+Cosa (aggiornaX, disegnaX, avviaX, applicaX) oppure, per leggere un valore, <modulo><Cosa>(). Se un nome collide con una variabile interna, rinomina la variabile interna.
- In testa a ogni file nuovo o spostato: commento di 2-3 righe per Claude (può essere tecnico): cosa fa, cosa espone, chi lo usa.
- LEGGI -> AGGIORNA -> DISEGNA: solo sensori (e radio) parla con l'hardware; la logica non disegna; il disegno non legge i sensori.
- Non toccare archivio/, riferimenti/, docs/, .claude/settings.json.
- Compila entrambe le stelle con arduino-cli (procedura in .claude/rules/codice.md; Vega su una copia temporanea fuori dalla repository con personaggio.h cambiato). Correggi finché compilano.
- Memoria: partenza (prima del riordino) Sirio flash 1.178.639 B e RAM 57.952 B; Vega flash 1.178.347 B e RAM 57.952 B. Riporta le misure di questa fase con la differenza dalla partenza e dalla fase precedente (C:\Users\Chiara\Documents\ClaudeCode_Interaction\prova_confronto\misure.md: aggiungi una riga). Se la flash cresce di oltre 10 KB o la RAM di oltre 1 KB rispetto alla partenza, fermati e spiegami.
- Banco di prova sul PC (lo esegui tu: Chiara non carica niente sulla board): segui C:\Users\Chiara\Documents\ClaudeCode_Interaction\prova_confronto\ISTRUZIONI.md, esegui il banco per Sirio e per Vega e confronta con risultati\fase0_sirio.txt e fase0_vega.txt: le righe FIRMA e l'uscita devono essere identiche. Se il banco non compila perché usi una funzione M5Stack che l'hardware finto non conosce, aggiungila al finto (mai cambiare il copione) e dichiaralo. Se una firma è diversa, trova il primo fotogramma diverso e la causa, e correggi prima di proseguire. Riporta l'esito a Chiara. (Il copione del banco fa arrivare via radio una Vega finta da 66 secondi in poi, quindi contiene la galassia di Unisono: è il controllo principale di questa fase.)
- Aggiorna tamagotchi/ARCHITETTURA.md per quello che questa fase cambia (mappa, interfacce, ricette).
- Chiara prova sulla board solo dopo la fase 11: i punti "da controllare sulla board" di questa fase aggiungili a C:\Users\Chiara\Documents\ClaudeCode_Interaction\prova_confronto\controlli_board.md (non chiederli ora), e nella descrizione della proposta di modifica scrivi che è controllata col banco di prova sul PC e non ancora sulla board.
- Fine fase, come da CLAUDE.md: spiegazione semplice, tabella delle costanti spostate (con il nuovo file; "nessuna" se non ne sposti), cosa controllare sulla board, file nuovi e modificati. Poi chiedimi se mandare su GitHub; solo dopo il mio ok usa la skill pubblica (proposta di modifica (pull request) verso main).

BRANCH: modifica/riordino-9-unisono

PARTENZA: logica_unisono.ino, logica_orchestra.ino, disegno_galassia.ino in radice; unisono*, galassia*, aspettiGalassia, aspettoUnisono, luce*, bracciVisibili, orchestra*, differenzaDirettoreMs, sonoDirettore in src/transizione/dati.h; StellaGalassia e FaseUnisono in src/transizione/tipi.h; schermataUnisono() in schermate.ino.
ARRIVO:
  src/unisono/unisono.h          interfaccia
  src/unisono/unisono.cpp        disponibilità, incontro, attesa, stelle vere e finte, fine, chiamata alla radio, stampa
  src/unisono/galassia.cpp       posizioni sui bracci, braccio di luce, aspetti delle stelle, disegno della galassia
  src/unisono/orchestra.cpp      direttore, tempo comune, ritmi, volumi dei canali
  src/unisono/unisono_interno.h  StellaGalassia, FaseUnisono e i dati condivisi dai tre .cpp (extern)
  i tre .ino non ci sono più.

INTERFACCE
void aggiornaRadioUnisono(uint32_t ora, uint16_t colore);   // chiama aggiornaRadio(ora, colore, stellaDisponibile(ora), unisonoFase == UNISONO_ATTESA): sostituisce la chiamata nel loop
void controllaIncontroUnisono(uint32_t ora);
void aggiornaUnisono(uint32_t ora, float dt, const AspettoStella& principale);   // la parte dopo aggiornaAspettoStella: angolo, fasi, galassia, luce, orchestra
void disegnaGalassia(M5Canvas& c);
void stampaUnisono();

ORDINE (critico): in logica_stato.ino il ramo di Unisono diventa:
  aggiornaOrientamento(dt); aggiornaRespiroCielo(ora); aggiornaColoreSalute(ora); aggiornaAspettoStella(ora); aggiornaUnisono(ora, dt, aspetto); return;
(oggi aggiornaUnisono fa queste quattro chiamate per prima cosa: spostale fuori senza cambiarne l'ordine; attenzione al return interno dopo fineUnisono). In calcolaGalassia l'espressione con dragX.valore + aspetto.spostamentoX resta identica (orientamentoDragX() + principale.spostamentoX).
Il loop di tamagotchi.ino chiama aggiornaRadioUnisono(ora, aspetto.colore) al posto di aggiornaRadio(...).

COSA CAMBIA FUORI (dichiaralo): logica_stato.ino (ramo Unisono e controllaIncontroUnisono da unisono.h), schermate.ino (UNISONO: fillScreen + disegnaCielo + disegnaGalassia come oggi), tamagotchi.ino (radio, stampa). Unisono continua a leggere/scrivere schermataCorrente tramite i file di transizione (li sistema la fase 10).

FILE DA LEGGERE: i tre .ino, logica_stato.ino, schermate.ino, tamagotchi.ino, src/radio/*, src/sensori/sensori.h, src/bisogni/bisogni.h, src/menu/menu.h, src/festa/festa.h, src/orientamento/orientamento.h, src/stella/stella.h, src/base/base.h, config_unisono.h, config_sirio.h, config_vega.h, src/transizione/*, ARCHITETTURA.md. FILE DA CREARE: quelli di ARRIVO. FILE DA MODIFICARE: quelli elencati sopra. NON toccare: configurazioni.

DA CONTROLLARE SULLA BOARD A FINE RIORDINO (scrivilo in controlli_board.md): con due board (Sirio e Vega) vicine e in salute: si trovano, attesa di 10 s, galassia con i bracci e il braccio di luce, orchestra a tempo su entrambe, alla fine socialità al 100% e pausa. Con una sola board si può provare mettendo UNISONO_STELLE_FINTE = 1 (poi rimetterlo a 0).
```

---

### Fase 10 — Stato, schermate, diagnostica; via i file di transizione

Modello: **claude-opus-5-5**, effort **xhigh**. Prerequisiti: fase 9 unita su `main`.

```text
Contesto: riordino della cartella tamagotchi/ (sketch Arduino per M5Stack CoreS3, stelle Sirio e Vega) senza cambiare il comportamento. Fase 10 di 12 (fasi 0-11). Criterio guida: struttura ottimizzata per Claude (moduli profondi con interfaccia piccola, dati interni privati), niente over-engineering. Questa fase porta in src/ il cuore del programma (l'ordine degli aggiornamenti e l'aspetto della stella), le schermate e la diagnostica, e cancella i file di transizione: alla fine in radice resta un solo .ino.

REGOLE COMUNI
- Prima di tutto: setup e allineamento git come da CLAUDE.md. Poi crea il branch indicato sotto da main aggiornato. Mai commit su main.
- Leggi CLAUDE.md, .claude/rules/codice.md e tamagotchi/ARCHITETTURA.md (prevale su questo prompt per i nomi reali di file e funzioni già spostati).
- Refactoring puro: stesso comportamento, stessi numeri, stesse costanti (anche *_TIPO e SEGNO_ASSE_*), stessi messaggi sul monitor seriale salvo dove il prompt dice altro. Non rinominare né cambiare valori di configurazione, non riformattare codice che non sposti, non toccare i commenti delle funzioni.
- Prima sposta, poi modifica: commit 1 = spostamento meccanico (git mv dove possibile, solo include/dichiarazioni per compilare); commit successivi = cambi di interfaccia. Commit piccoli con messaggio in italiano.
- Moduli: src/<modulo>/<modulo>.h (interfaccia pubblica, poche funzioni) + <modulo>.cpp. Dati interni = variabili static nel .cpp (se il modulo ha più .cpp: <modulo>_interno.h con extern, incluso solo nella sua cartella). In ogni .cpp: prima <Arduino.h> o <M5CoreS3.h> o <M5GFX.h>, poi "../../config.h" e "../../colori.h", poi gli header dei moduli. Nessuna libreria nuova. Non affidarti ai prototipi automatici dell'IDE né all'ordine alfabetico: ogni funzione usata fuori dal suo file è dichiarata in un header.
- Nomi delle funzioni pubbliche: verbo+Cosa (aggiornaX, disegnaX, avviaX, applicaX) oppure, per leggere un valore, <modulo><Cosa>(). Se un nome collide con una variabile interna, rinomina la variabile interna.
- In testa a ogni file nuovo o spostato: commento di 2-3 righe per Claude (può essere tecnico): cosa fa, cosa espone, chi lo usa.
- LEGGI -> AGGIORNA -> DISEGNA: solo sensori (e radio) parla con l'hardware; la logica non disegna; il disegno non legge i sensori.
- Non toccare archivio/, riferimenti/, docs/, .claude/settings.json.
- Compila entrambe le stelle con arduino-cli (procedura in .claude/rules/codice.md; Vega su una copia temporanea fuori dalla repository con personaggio.h cambiato). Correggi finché compilano.
- Memoria: partenza (prima del riordino) Sirio flash 1.178.639 B e RAM 57.952 B; Vega flash 1.178.347 B e RAM 57.952 B. Riporta le misure di questa fase con la differenza dalla partenza e dalla fase precedente (C:\Users\Chiara\Documents\ClaudeCode_Interaction\prova_confronto\misure.md: aggiungi una riga). Se la flash cresce di oltre 10 KB o la RAM di oltre 1 KB rispetto alla partenza, fermati e spiegami.
- Banco di prova sul PC (lo esegui tu: Chiara non carica niente sulla board): segui C:\Users\Chiara\Documents\ClaudeCode_Interaction\prova_confronto\ISTRUZIONI.md, esegui il banco per Sirio e per Vega e confronta con i riferimenti indicati in ISTRUZIONI.md: le firme e l'uscita devono essere identiche. Qui sparisce l'ultimo .ino oltre a tamagotchi.ino: se lo script del banco dava per scontato che ci fossero altri .ino o la cartella src/transizione, sistemalo (mai il copione) e dichiaralo. Se una firma è diversa, trova il primo fotogramma diverso e la causa, e correggi prima di proseguire.
- Aggiorna tamagotchi/ARCHITETTURA.md per quello che questa fase cambia (mappa completa, interfacce, ricette "nuovo stato", "nuova schermata", "nuovo effetto").
- Chiara prova sulla board solo dopo la fase 11: i punti "da controllare sulla board" di questa fase aggiungili a C:\Users\Chiara\Documents\ClaudeCode_Interaction\prova_confronto\controlli_board.md (non chiederli ora), e nella descrizione della proposta di modifica scrivi che è controllata col banco di prova sul PC e non ancora sulla board.
- Fine fase, come da CLAUDE.md: spiegazione semplice, tabella delle costanti spostate (con il nuovo file; "nessuna" se non ne sposti), cosa controllare sulla board, file nuovi, modificati e cancellati. Poi chiedimi se mandare su GitHub; solo dopo il mio ok usa la skill pubblica (proposta di modifica (pull request) verso main).

BRANCH: modifica/riordino-10-stato-schermate

PARTENZA: in radice tamagotchi.ino, logica_stato.ino, schermate.ino; in src/transizione/ quello che resta (schermataCorrente, aspetto, ultimoAggiornamento, enum Schermata, eventuali prototipi); la diagnostica scritta dentro loop().
ARRIVO:
  tamagotchi/tamagotchi.ino    solo include, M5Canvas tela, setup() e loop() (vedi sotto)
  src/stato/stato.h + .cpp     aspetto della stella e ordine degli aggiornamenti della vita normale (da logica_stato.ino)
  src/schermate/schermate.h + .cpp   enum Schermata, schermata corrente, tempo fra fotogrammi, un aggiornamento e un disegno per schermata (da schermate.ino e dai rami di aggiornaStato)
  src/diagnostica/diagnostica.h + .cpp   conta i fotogrammi e una volta al secondo stampa le righe chiamando le stampa*() dei moduli
  logica_stato.ino, schermate.ino e src/transizione/ non ci sono più.

INTERFACCE
// stato.h
void aggiornaVitaStella(uint32_t ora, float dt);   // il ramo "normale" di aggiornaStato() di oggi, stesso ordine, compresa la pausa del microfono alla fine
void aggiornaAspettoStella(uint32_t ora);
AspettoStella& statoAspetto();                     // le schermate speciali (animazione) lo ritoccano: scrivilo nel commento
void statoCentroStella(int& x, int& y);            // LARGHEZZA / 2 + (int)(orientamentoDragX() + aspetto.spostamentoX), idem Y
// schermate.h
enum Schermata { HOME, ANIMAZIONE_COSTELLAZIONE, MENU, UNISONO };
Schermata schermataAttuale();
void vaiASchermata(Schermata s);
void avviaSchermate(uint32_t ora);   // = ultimoAggiornamento = millis() del setup
void aggiornaSchermata();            // dt con tetto 0.1 s come oggi, poi switch: ANIMAZIONE -> ramo animazione, UNISONO -> ramo unisono, altrimenti aggiornaVitaStella
void disegnaSchermata(M5Canvas& c);  // le quattro schermate di schermate.ino (schermataHome privata, riusata dal menu)
// diagnostica.h
void aggiornaDiagnostica();          // fotogrammi++ e, ogni INTERVALLO_STAMPA_MS, le stesse righe di oggi nello stesso ordine
loop() di arrivo: CoreS3.update(); leggiSensori(); aggiornaRadioUnisono(millis(), statoAspetto().colore); aggiornaSchermata(); disegnaSchermata(tela); tela.pushSprite(0, 0); aggiornaDiagnostica(); delay(1);
(conserva l'ordine esatto di oggi fra lettura del tempo, radio, aggiornamento e disegno; se il codice di oggi differisce da questo schema, vince il codice di oggi.)

COSA CAMBIA FUORI (dichiaralo): tutti i lettori di schermataCorrente -> schermataAttuale(); tutti gli scrittori (menu, costellazione/animazione, unisono) -> vaiASchermata(); chi legge aspetto -> statoAspetto() o un parametro. Cancella src/transizione/ solo quando è vuota; verifica con grep che nessun file la includa. Controlla che in radice resti un solo .ino.

FILE DA LEGGERE: tamagotchi.ino, logica_stato.ino, schermate.ino, src/transizione/*, tutti gli header di src/, i .cpp che usano schermataCorrente o aspetto (grep), ARCHITETTURA.md. FILE DA CREARE: quelli di ARRIVO. FILE DA MODIFICARE: quelli elencati sopra. DA CANCELLARE: logica_stato.ino, schermate.ino, src/transizione/. NON toccare: configurazioni.

DA CONTROLLARE SULLA BOARD A FINE RIORDINO (scrivilo in controlli_board.md): tutto come prima, in particolare: menu che entra ed esce con la stella dietro, animazione della costellazione, Unisono, righe al secondo sul monitor seriale uguali a quelle della fase 9.
```

---

### Fase 11 — Chiusura: documentazione, confronto finale, pulizia

Modello: **claude-sonnet-5-5**, effort **high**. Prerequisiti: fase 10 unita su `main`.

```text
Contesto: riordino della cartella tamagotchi/ (sketch Arduino per M5Stack CoreS3, stelle Sirio e Vega) senza cambiare il comportamento. Fase 11 di 12 (ultima, fasi 0-11). Criterio guida: struttura ottimizzata per Claude che modifica il codice (moduli profondi, modifiche locali, poco contesto da leggere), niente over-engineering. Il codice è già riordinato: questa fase sistema la documentazione per Claude, fa il confronto finale e cancella la prova temporanea. Non cambia codice.

Prima di tutto: setup e allineamento git come da CLAUDE.md; branch doc/riordino-11-chiusura da main aggiornato. Mai commit su main. Non toccare archivio/, riferimenti/, docs/, .claude/settings.json.

Leggi: CLAUDE.md, .claude/rules/codice.md, .claude/rules/progetto.md, tamagotchi/ARCHITETTURA.md, tutti gli header di tamagotchi/src/ e tamagotchi/tamagotchi.ino, tamagotchi/config*.h (solo le intestazioni), C:\Users\Chiara\Documents\ClaudeCode_Interaction\prova_confronto\misure.md.

1. tamagotchi/ARCHITETTURA.md, definitivo e di una pagina: regole dei moduli (src/<modulo>/<modulo>.h + .cpp, dati static, <modulo>_interno.h, ordine degli include, nomi delle funzioni), mappa (tabella modulo | file | espone | usato da; deve corrispondere agli header reali: verificalo), il giro del loop, dove stanno le costanti (quale config_*.h per tema), e le RICETTE con i file esatti da toccare: nuovo stato dell'automa, nuovo sensore, nuova schermata, nuovo effetto sulla stella, nuovo suono, nuovo parametro nel menu, nuova costante tarabile, comportamento diverso fra Sirio e Vega (*_TIPO). Togli la sezione "stato del riordino".
2. .claude/rules/codice.md, solo dove cambia: sostituisci la struttura vecchia (dati.h, logica_*.ino, schermate.ino, switch nel loop) con un rimando breve ad ARCHITETTURA.md e le regole essenziali; togli la riga "Riordino in corso"; le regole Arduino IDE (ordine alfabetico, struct prima della prima funzione) valgono ora solo per tamagotchi.ino: dillo in una riga; "Ogni modulo ha in testa un commento ... cosa legge, cosa scrive" -> "cosa fa, cosa espone, chi lo usa (per Claude, può essere tecnico)"; la regola dei banner "// ===== N. TITOLO =====" con le sezioni del file unico va tolta o sostituita con quella dei moduli; "una schermata = ..." -> rimando alla ricetta. Mantieni: commenti delle funzioni e delle configurazioni in italiano semplice, tutto il resto dello stile.
3. CLAUDE.md, solo dove cambia: "Aggiungere una funzionalità = nuovo modulo in tamagotchi/src/ + poche righe di collegamento (vedi tamagotchi/ARCHITETTURA.md)". .claude/rules/progetto.md: la riga di tamagotchi/ nella tabella dei file.
4. Confronto finale: ripeti la simulazione delle 5 richieste (nuovo stato, nuovo sensore, nuova schermata, nuovo effetto, nuovo parametro nel menu) contando i file da toccare oggi, e confrontala con quella di partenza: nuovo stato 4-6 file; nuovo sensore 5; nuova schermata 2 nuovi + 6; nuovo effetto 4-6; nuovo parametro nel menu 6. Ricompila Sirio e Vega e confronta la memoria con la partenza (Sirio flash 1.178.639 B, RAM 57.952 B; Vega flash 1.178.347 B, RAM 57.952 B) e con le righe di misure.md. Esegui per l'ultima volta il banco di prova sul PC (C:\Users\Chiara\Documents\ClaudeCode_Interaction\prova_confronto\ISTRUZIONI.md) per Sirio e per Vega: le firme devono essere identiche ai riferimenti.
5. Prova finale sulla board (l'unica di tutto il riordino): leggi prova_confronto\controlli_board.md e scrivimi una lista breve, in italiano semplice, delle cose da guardare (per Sirio e per Vega; per Unisono servono le due board accese vicine). Chiedimi di caricare lo sketch normale tamagotchi/ con Arduino IDE prima su Sirio (personaggio.h come in main) e poi su Vega, e aspetta che ti dica com'è andata. Se qualcosa è diverso da prima: chiedimi cosa mi aspettavo, cosa succede invece e cosa ho fatto; cerca la fase colpevole guardando quale fase ha toccato quel modulo (git log -- <file>) e proponi la correzione minima prima di farla. Non passare alla pulizia finché la prova sulla board non è andata bene.
6. Pulizia: verifica con grep che nella repository non ci sia codice di prova (tempoProva, eseguiProvaConfronto, PROVA). Poi chiedimi se cancellare la cartella C:\Users\Chiara\Documents\ClaudeCode_Interaction\prova_confronto (è fuori dalla repository; dopo non si potrà più rifare la prova); cancellala solo dopo il mio sì. Ricordami che il file PIANO_REFACTORING.md nella radice della repository non va mandato su GitHub e si può cancellare.

Fine: spiegazione semplice di com'è fatto ora il progetto (3-8 righe), dove si cambiano i numeri (tabella: tema -> file config_*.h), le due tabelle di confronto (richieste e memoria), l'esito della prova sulla board. Poi chiedimi se mandare su GitHub; solo dopo il mio ok usa la skill pubblica (proposta di modifica (pull request) verso main).
```
