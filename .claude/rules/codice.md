---
paths:
  - "**/*.ino"
  - "**/*.h"
---

# Codice: hardware, architettura, stile

## Hardware e toolchain

- Scheda **M5Stack CoreS3**, schermo 320×240, programmata da **Arduino IDE** (scheda "M5CoreS3", librerie M5CoreS3 + M5Unified + M5GFX). Monitor seriale a 115200 baud.

- **Partition Scheme (OBBLIGATORIO)**: in Arduino IDE, Strumenti → Partition Scheme → "16M Flash (3MB APP/9.9MB FATFS)". Con quella di default lo sketch non entra (la base sonora `base_gruppo.h` occupa circa 1 MB). Ricordalo a chi carica sulla board da un PC nuovo o riceve l'errore "sketch too big".

- Sensori/uscite disponibili: IMU (accelerometro, giroscopio, bussola), luce ambiente e prossimità (LTR553), microfoni stereo, touch, altoparlante, camera, batteria/RTC, Wi-Fi/BLE/**ESP-NOW** (la radio prevista per l'interazione fra più dispositivi), microSD.

- Non posso provare sulla board (lo fa Chiara: le dico cosa controllare), ma **devo compilare** prima di consegnare il codice, con l'`arduino-cli` che sta dentro Arduino IDE:

  - Windows: `%LOCALAPPDATA%\Programs\Arduino IDE\resources\app\lib\backend\resources\arduino-cli.exe`; macOS: `/Applications/Arduino IDE.app/Contents/Resources/app/lib/backend/resources/arduino-cli`.

  - Comando: `arduino-cli compile --fqbn m5stack:esp32:m5stack_cores3:PartitionScheme=app3M_fat9M_16MB --build-path <cartella fissa della stella> <cartella dello sketch>`.

  - Compila **tutte e due le stelle**: Vega su una copia della cartella con `personaggio.h` cambiato, senza toccare l'originale.

  - **Cartelle fisse (OBBLIGATORIO)**: usa sempre le stesse cartelle, fuori dalla repository e mai nella cartella temporanea della sessione. Così arduino-cli riusa le librerie già compilate anche nelle sessioni successive; con una cartella nuova o una copia di Vega in un posto diverso ricompila tutto da zero (molti minuti). Base: Windows `$LOCALAPPDATA/tamagotchi-build` (in Git Bash), macOS `$HOME/Library/Caches/tamagotchi-build`. Dentro: `sirio/` e `vega/` (compilazione), `copia-vega/tamagotchi/` (copia dello sketch per Vega). Non cancellare `sirio/` e `vega/`; la copia di Vega va rifatta ogni volta, ma sempre nello stesso posto. Comando da usare (bash, uguale su Windows e macOS; parti dalla cartella della repository):

```bash
case "$(uname -s)" in
  Darwin) CLI="/Applications/Arduino IDE.app/Contents/Resources/app/lib/backend/resources/arduino-cli"; B="$HOME/Library/Caches/tamagotchi-build" ;;
  *)      CLI="$LOCALAPPDATA/Programs/Arduino IDE/resources/app/lib/backend/resources/arduino-cli.exe"; B="$LOCALAPPDATA/tamagotchi-build" ;;
esac
mkdir -p "$B/sirio" "$B/vega" "$B/copia-vega"
rm -rf "$B/copia-vega/tamagotchi" && cp -R tamagotchi "$B/copia-vega/"
sed -i.bak 's|^ *#define PERSONAGGIO_SIRIO|// #define PERSONAGGIO_SIRIO|; s|^// #define PERSONAGGIO_VEGA|#define PERSONAGGIO_VEGA|' "$B/copia-vega/tamagotchi/personaggio.h" && rm "$B/copia-vega/tamagotchi/personaggio.h.bak"
echo "### SIRIO"; "$CLI" compile --fqbn m5stack:esp32:m5stack_cores3:PartitionScheme=app3M_fat9M_16MB --build-path "$B/sirio" tamagotchi 2>&1 | tail -4
echo "### VEGA";  "$CLI" compile --fqbn m5stack:esp32:m5stack_cores3:PartitionScheme=app3M_fat9M_16MB --build-path "$B/vega" "$B/copia-vega/tamagotchi" 2>&1 | tail -4
```

  - Controlla che `personaggio.h` della copia abbia davvero `#define PERSONAGGIO_VEGA` attivo (se nell'originale è già attivo Vega, inverti la sostituzione). Usa un timeout lungo (10 minuti): la prima volta su un PC nuovo è lenta, poi è veloce. Due sessioni non devono compilare nello stesso momento nelle stesse cartelle.

  - Se la compilazione fallisce, correggi prima di rispondere. Se `arduino-cli` o la scheda M5Stack non sono installati, dillo e scrivi codice che compili al primo colpo.

Attenzione: Arduino IDE vuole **una cartella per sketch, con lo stesso nome del `.ino` principale**, e compila insieme tutti i `.ino` della cartella. Due sketch indipendenti non possono convivere nella stessa cartella.

## Architettura (modulare, pensata per essere estesa da un LLM)

Stesso schema di `tamagotchi/`: ogni giro del `loop` è **LEGGI → AGGIORNA → DISEGNA**.

- Solo il modulo **sensori** parla con l'hardware. La **logica** lavora su dati (`Sensi`, statistiche, stato) e non disegna. Il **disegno** disegna ciò che riceve e non legge mai i sensori.

- La logica scrive in `AspettoStella` (colore, raggio, punte, vita, affilatura, rotazione, ecc.); il disegno lo legge. **Ogni nuovo stato dell'automa cambia solo questi numeri** (e al massimo aggiunge campi). È il punto di estensione principale.

- Una schermata = una funzione `schermataXxx(M5Canvas&)` + una voce nell'`enum Schermata` e nello `switch` del `loop`.

**Mappa dei file, dei moduli e ricette per le modifiche tipiche: `tamagotchi/ARCHITETTURA.md`. Leggila prima di cercare nel codice**, e aggiornala quando aggiungi, togli o rinomini un file o un punto di aggancio.

Dove mettere le variabili globali (regola per il codice nuovo; quelle già in `dati.h` restano dove sono):
- usata da **un solo modulo** → in testa al suo `.ino`, subito dopo il commento iniziale (Arduino IDE unisce i `.ino` in ordine alfabetico, quindi la vede solo quel file e quelli dopo: per un dato interno basta);
- usata da **più moduli** → in `dati.h`.
Lo stesso per le costanti: quelle di un tema vanno nel `config_<tema>.h` giusto (elenco in `ARCHITETTURA.md`), quelle diverse fra Sirio e Vega in `config_sirio.h` e `config_vega.h`.

Regole Arduino IDE da rispettare:

- I `.ino` della cartella sono uniti **in ordine alfabetico**; non dipendere dall'ordine: i tipi stanno in `.h` inclusi esplicitamente.

- Struct/enum **mai dopo** la prima funzione (altrimenti "does not name a type"), come spiegato in `tamagotchi/tipi.h`.

- `#include <SD.h>` va prima di `M5CoreS3.h` se si usa la SD.

- Ogni modulo ha in testa un commento di 2–4 righe: cosa fa, cosa legge, cosa scrive.

## Stile di programmazione (dedotto da `tamagotchi/`)

- **Tutto in italiano**: nomi di variabili, funzioni, costanti, struct, commenti, messaggi seriali (senza accenti nelle stringhe mostrate sullo schermo). Eccezioni: parole delle API (`M5Canvas`, `Serial`, `loop`…).

- Nomi: funzioni e variabili in `camelCase` descrittivo (`aggiornaMolla`, `leggiSensori`, `disegnaCielo`); tipi in `PascalCase` (`PuntoCielo`, `AspettoStella`); **costanti in `MAIUSCOLO_CON_UNDERSCORE`**, nome parlante e con unità o prefisso di tema (`DRAG_FREQUENZA`, `STELLA_RAGGIO`, `PULSAZIONE_PERIODO_MS`, `ZONA_MORTA_GRADI_S`). Colori come costanti (`ROSSO_STELLA`, `NERO`) tramite `rgb(r,g,b)` RGB565.

- Niente "numeri magici" nel codice: ogni valore da tarare è una `const` nella sezione CONFIGURAZIONE, con un **commento a destra** che dice cosa fa e cosa succede se sale/scende (es. `// più alto = ...`), con unità (`px`, `ms`, `gradi al secondo`) e intervallo `(0-255)`.

- Le costanti in config sono raggruppate per tema con una riga di intestazione-commento.

- Struct piccole e semplici (`Sensi`, `Molla`, `AspettoStella`) per passare dati fra moduli, passate per riferimento (`const T&` se sola lettura).

- Funzioni **corte, con un solo compito**, con un commento di una-due righe sopra che spiega il *perché* in linguaggio semplice (non il *come* riga per riga).

- Il file è diviso in sezioni numerate con banner `// ===== N. TITOLO =====`: tipi, configurazione, colori, dati, sensori, logica, disegno, schermate, setup/loop. Mantenere questo ordine e questa grafica.

- Tempo: si usa `millis()` e `dt` in secondi (con tetto 0.1 s), mai `delay()` lunghi nel loop (solo `delay(1)` a fine loop; `delay` ammesso solo in calibrazioni di setup).

- Disegno: tutto su un `M5Canvas tela` fuori schermo, poi un solo `pushSprite(0,0)` (niente sfarfallio). Fallback a 8 bit se manca memoria.

- Float espliciti (`1.0f`) nei calcoli dentro le funzioni; `constexpr`/`const` per le costanti; niente `#define` (tranne dove l'esploratore li usa per macro, e in `tamagotchi/personaggio.h` per scegliere la stella da caricare).

- Numeri casuali ripetibili (generatore con seme, `SEME_CIELO`): stesso seme = stesso risultato.

- Se un sensore non risponde, il codice **non si blocca**: valori a zero e prosegue (`imuOk`).

- Diagnostica: una riga al secondo sul Monitor seriale (FPS e valori chiave), intervallo in costante.

- Prestazioni: puntare ai ~30+ FPS; evitare allocazioni dinamiche (`String`, `new`) nel loop di disegno; array a dimensione fissa da costante.
