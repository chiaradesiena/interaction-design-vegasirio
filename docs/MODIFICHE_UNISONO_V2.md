# Stella (tamagotchi, Sirio e Vega) — passaggio all'unisono comune v2

Data: 14 dicembre 2026. Origine: copia di `tamagotchi/` messa a punto fuori da git e poi portata in questa repository.
Regole e API del protocollo: nel documento del protocollo comune (fuori da questa repository). Mappa dei moduli: `tamagotchi/ARCHITETTURA.md` (aggiornata).

**Stato: compila senza errori per Sirio e per Vega, non è stato provato sulla board.**

## File

| File | Cosa è successo |
| --- | --- |
| `radio_testsincronia.ino` | **eliminato** (era il ponte verso il TestSincronia v1) |
| `radio_gruppo.ino` | riscritto, da 27 KB a circa 11 KB: strato sottile sopra `unisono_comune.h` |
| `tamagotchi.ino`, `radio.ino`, `tipi.h`, `dati.h`, `config_unisono.h` | modificati |
| `logica_unisono_gruppo.ino`, `logica_invito_gruppo.ino`, `logica_melodia_frigia.ino`, `logica_base_gruppo.ino`, `logica_glitch_gruppo.ino`, `logica_stato.ino`, `logica_gioco.ino`, `schermate.ino`, `disegno_menu_sinistra.ino` | modificati |
| `logica_uscita_gruppo.ino`, `logica_menu_sinistra.ino`, `disegno_invito_gruppo.ino`, `disegno_puntino_test.ino`, `disegno_galassia.ino`, `logica_unisono.ino`, `logica_onde_gruppo.ino`, `logica_orbite_gruppo.ino` | solo commenti |
| `ARCHITETTURA.md` | aggiornata |
| `unisono_comune.h` | nuovo: copia identica dell'originale, **non si modifica** |

L'include del file comune sta in un solo punto: in cima a `tamagotchi.ino`, dopo `dati.h`, con `#define UNISONO_SPECIE UNISONO_SPECIE_STELLA` (9, provvisorio, in `config_unisono.h`). I punti toccati sono marcati `UNISONO COMUNE`. `personaggio.h` è rimasto su Vega.

## Cosa cambia nel comportamento

1. **Niente stretta di mano.** Il tasto "invito" (o il comando `proponi`) apre subito la sessione. Spariscono l'invito da accettare, la raccolta, il minimo di 3 board e la scadenza dopo 30 s.
2. **Fase "ancora sola".** `GRUPPO_RACCOLTA` è diventata `GRUPPO_INVITO`, solo visiva: la sessione è già aperta e la stella mostra "invito mandato". Passa a galassia e musica appena entra un'altra creatura, o se è entrata nella sessione di un'altra. Da sola chiama per tutti i 60 s.
3. **Ingresso automatico da qualsiasi stato e schermata**: malata, esplosa, menu, gioco, animazione della costellazione, occhio dell'universo, Unisono di coppia. `gruppoPuoEntrare` non esiste più.
4. **Ritorno allo stato di prima.** I bisogni restano fermi durante il gruppo. Socialità al 100% solo se la sessione arriva alla durata, non dopo un'uscita personale né per chi è rimasta sola.
5. **Uscita personale**: doppio tocco sulla stella. La stella non manda mai un FINE.
6. **Rientro esplicito**, con tre gesti: tocco breve sulla stella (compare "tocca la stella per rientrare"), tasto "invito" del menu di sinistra, comando seriale `rientra`.
7. **Condizioni solo per proporre** (`gruppoPuoProporre`): non esplosa, non in Unisono di coppia, non in gioco, non nel riposo, Sirio e Vega libere.
8. **Tempo musicale dal file comune.** Melodia, glitch, base, clic di prova e partenza della galassia usano l'orologio comune. Chi entra a metà prende melodia e base dal punto giusto. Non c'è più l'attesa di 3 s prima della prima nota.
9. **Altre specie come puntini.** Chi ha una specie diversa da 9 è disegnato come le vecchie board "test". Le loro note della melodia le suona la stella con l'id più basso.
10. **Radio.** `unisono::inizia()` accende Wi-Fi, canale ed ESP-NOW. La callback unica `riceviMessaggioUnisono` passa a `unisono::ricevi` i pacchetti con magic `0xC7EA` e tiene quelli dell'Unisono di coppia Sirio–Vega, che iniziano con "UNIS" e quindi non si confondono.

## Aspetto della stella nell'annuncio comune

Le altre stelle leggono l'aspetto con `unisono::suAnnuncio`. La codifica è scritta in testa a `scriviAnnuncioStella` in `radio_gruppo.ino`:

| Campo | Contenuto |
| --- | --- |
| `stato` | 0 normale, 1 malata, 2 esplosa |
| `bisogni[0..1]` | colore RGB565 |
| `bisogni[2]` | vita × 100 |
| `bisogni[3]` | affilatura × 10 |
| `bisogni[4]` | salute 0–100 |
| `generazione` | numero di punte |
| `flag` bit 1 | Sirio |

## Costanti

- **Tolte:** `UNISONO_CANALE_RADIO`, `GRUPPO_MINIMO`, `GRUPPO_ATTESA_MAX_S`, `GRUPPO_DURATA_S` (64), `GRUPPO_RIPOSO_S` (30), `GRUPPO_PARTENZA_MS`, `GRUPPO_RESIDUA_MIN_MS`, `GRUPPO_BPM`, `GRUPPO_GRIGLIA`, `GRUPPO_OGNI_ANNUNCIO_MS`, `GRUPPO_OGNI_INVITO_MS`, `GRUPPO_OGNI_SYNC_MS`, `GRUPPO_VIVA_MS`, `GRUPPO_INVITO_VALIDO_MS`, `GRUPPO_SILENZIO_ELEZIONE_MS`, `GRUPPO_HOP_MAX`, `GRUPPO_RITARDO_INOLTRO_*`, `GRUPPO_CORREZIONE_MS_AL_S`, `GRUPPO_SALTO_MS`, `GRUPPO_LATENZA_MS`, `GRUPPO_FIRMA`, `GRUPPO_VERSIONE`, tutte le `PONTE_*`.
- **Valgono quelle del file comune:** durata 60 s, riposo 10 s, soglia d'ingresso 2 s.
- **Cambiata:** `MELODIA_FINE_PRIMA_S` da 0.6 a 1.4. Con 60 s la sessione copre 2 giri e 6 battute della melodia, che così chiude a battuta intera sul Do. La base audio dura 64 s: sfuma negli ultimi 2 s e i suoi ultimi 4 s non si sentono.
- **Nuove (non da tarare):** `UNISONO_SPECIE_STELLA`, `ANNUNCIO_STATO_*`, `ANNUNCIO_FLAG_SIRIO`, `ANNUNCIO_VITA_PASSO`, `ANNUNCIO_AFFILATURA_PASSO`.
- **Rinominate:** `GRUPPO_RACCOLTA` → `GRUPPO_INVITO`; `AspettoGruppo.test` → `altraSpecie`.

## Comandi seriali dell'unisono

`proponi` (alias `invita`), `esci`, `rientra`, `gruppo` (stato: riga comune più la fase). `accetta` è tolto.

## Compilazione

Serve lo schema di partizione grande:

```
arduino-cli compile --fqbn m5stack:esp32:m5stack_cores3:PartitionScheme=app3M_fat9M_16MB "<cartella tamagotchi>"
```

| Stella | Programma | Variabili globali |
| --- | --- | --- |
| Vega | 2 300 967 byte (73%) | 90 440 byte (27%) |
| Sirio (copia con `personaggio.h` invertito) | 2 294 451 byte (72%) | 74 760 byte (22%) |

## Da controllare sulla board

1. All'avvio: `# unisono v2: id N, specie 9, ... esp-now ok`. Se compare `ID DOPPIO`, fissare l'id con `#define UNISONO_ID`.
2. Due stelle: "invito" su una. Lei mostra "invito mandato", l'altra entra da sola entro circa 2 s da qualsiasi schermata; poi galassia con base e melodia a tempo.
3. Ingresso con una stella malata, una esplosa (centro vuoto, muta), una in gioco, una nel menu, e durante un Unisono di coppia.
4. Ingresso a metà sessione: base e melodia allineate alle altre.
5. Fine a 60 s tutte insieme, melodia chiusa sul Do, socialità al 100%, "riposo 10 s" nel menu di sinistra.
6. Doppio tocco: esce solo lei. Poi il rientro con tocco sulla stella, col tasto "invito" e col comando `rientra`.
7. Con un'altra specie: la stella entra nella sua sessione, la vede come puntino e le sue note le suona una sola stella.
8. L'Unisono di coppia Sirio–Vega (avvicinandole) funziona come prima.

## Punti aperti (da confermare col gruppo)

- **Codice di specie 9**: provvisorio.
- **`bisogni[]` dell'annuncio** porta colore e forma, non i bisogni veri (solo `[4]` è la salute). Un'altra specie che li leggesse vedrebbe numeri senza senso.
- **Scala**: la melodia resta in Do frigio, mentre il file comune dichiara pentatonica maggiore di Do. Con altre specie può stridere.
- **Cosa si chiude all'ingresso**: l'Unisono di coppia in corso (parte la sua pausa di 5 minuti), il gioco (senza premio), l'animazione della costellazione e l'occhio dell'universo. Non riprendono dopo.
- **Stella esplosa**: entra e vede la galassia, ma resta invisibile e muta. Nel gruppo non rinasce.
- **Rientro con tocco breve sulla stella**: potrebbe scattare per sbaglio all'inizio di una carezza.
- **Elenco delle voci**: prima le stelle per id, poi le altre specie, al massimo 9 (8 nella galassia). In un'aula piena le creature oltre l'ottava non si vedono.
- **Chi esce resta disegnato** nella galassia fino alla fine (era già così).
- **Nessuna uscita per solitudine**: chi propone e resta sola chiama per 60 s, poi 10 s di riposo. Se tutte le altre escono, continua a suonare da sola.
- **Passaggio a un'altra sessione** (regola 12): galassia e musica ripartono da capo.
- **Repository**: queste modifiche sono state portate nella repository del gruppo; mancano ancora le prove sulla board.
