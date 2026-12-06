// =====================================================================
//  CONFIGURAZIONE — BISOGNI: nutrimento, socialità, microfono, carezza e crescita, memoria, energia
//  Numeri da tarare, uguali per Sirio e Vega (quelli diversi stanno in config_sirio.h e config_vega.h).
// =====================================================================
#pragma once

// Bisogni e salute: ogni bisogno va da 100 (soddisfatto) a 0 (per niente); la salute è la media dei 4
const float BISOGNO_MAX = 100;                  // valore di un bisogno completamente soddisfatto
const float NUTRIMENTO_DECADIMENTO = 1;         // quanti punti percentuali perde il nutrimento a ogni intervallo
const float NUTRIMENTO_INTERVALLO_S = 15;       // ogni quanti secondi perde quei punti (1 punto ogni 15 s = da 100 a 0 in 1500 s, con MOLTIPLICATORE_TEMPO 0.5 circa 50 minuti)
// MOLTIPLICATORE_TEMPO (velocità dei bisogni) è in config_sirio.h e config_vega.h: ogni stella ha il suo
const float SALUTE_SOGLIE[4] = { 80, 60, 40, 20 };   // salute da qui in su: 80 = livello bianco, 60 = azzurro, 40 = giallo, 20 = arancione; sotto 20 = rosso
const float SALUTE_DURATA_COLORE_MS = 1000;     // durata della sfumatura quando cambia il colore (0 = cambio netto)

// Socialità: scende col tempo, risale quando qualcuno parla vicino; sotto la soglia la stella lampeggia (acceso/spento netto)
const float SOCIALITA_DECADIMENTO = 1;          // quanti punti percentuali perde la socialità a ogni intervallo
const float SOCIALITA_SOGLIA_LAMPEGGIO = 50;    // sotto questo valore la stella lampeggia (0-100)
const float SOCIALITA_AUMENTO_PUNTI_S = 5;      // quanti punti di socialità si guadagnano al secondo finché qualcuno parla
const uint32_t SOCIALITA_TENUTA_VOCE_MS = 400;  // la voce conta ancora per tanto, in ms, dopo l'ultimo momento forte (tiene unite le pause fra le parole)
const uint32_t MIC_ATTESA_DOPO_SUONO_MS = 300;  // dopo un suono si aspetta tanto, in ms, prima di riaccendere il microfono (altoparlante e microfono non lavorano insieme)
const size_t   MIC_CAMPIONI = 256;              // quanti campioni ha ogni misura del microfono (256 a 16000 Hz = 16 ms)
const uint32_t MIC_FREQUENZA_HZ = 16000;        // frequenza di campionamento del microfono

// Carezza: tocco continuo con il dito che si muove a destra e a sinistra sulla stella = la si sta nutrendo
const float CAREZZA_DURATA_MIN_S = 1;           // secondi di carezza continua prima che il nutrimento cominci a salire
const float NUTRIMENTO_AUMENTO_PUNTI_S = 8;     // quanti punti di nutrimento al secondo si guadagnano accarezzando
const float CAREZZA_VELOCITA_MIN_PX_S = 10;     // velocità orizzontale minima del dito per contare come carezza (più alto = serve strusciare più in fretta)
const uint16_t CAREZZA_PAUSA_TOLLERATA_MS = 500;   // se la carezza si ferma o il dito si stacca per più di così, i 2 secondi ripartono da zero
const uint16_t CAREZZA_RITORNO_ATTESA_MS = 2000;   // dopo l'ultima carezza la stella resta ingrandita per tanto, poi torna normale
const float CAREZZA_AREA_STELLA = 1.5;          // zona sensibile: 1 = grandezza attuale della stella; più alto = più facile da toccare
const float CAREZZA_OCCUPAZIONE_MAX = 0.9;      // quanto dell'altezza dello schermo occupa al massimo la stella (0-1)
const float CAREZZA_RITORNO_FREQUENZA = 2.2;    // velocità con cui la stella cambia grandezza (più alto = più rapida)
const float TREMOLIO_AMPIEZZA_PX = 2.5;         // tremolio della stella mentre la si accarezza: spostamento massimo in px (0 = niente tremolio)
const float TREMOLIO_FREQUENZA_HZ = 7;          // quanto in fretta trema (più alto = più veloce)
const float TREMOLIO_VELOCITA_CAMBIO = 6;       // quanto in fretta il tremolio parte e si spegne (più alto = più rapido)
// Crescita durante la carezza: si sceglie con CRESCITA_TIPO in config_sirio.h / config_vega.h
// CRESCITA_TRATTI (nata per Sirio): la stella fa tre tratti: cresce, si riduce a metà strada, cresce ancora e poi resta
const int   SIRIO_NUMERO_TRATTI = 3;            // quanti tratti ha la sequenza (devono corrispondere agli elenchi qui sotto)
const float SIRIO_DURATE_S[SIRIO_NUMERO_TRATTI] = { 5, 3, 5 };          // durata di ogni tratto, in secondi
const float SIRIO_SCALA[SIRIO_NUMERO_TRATTI]    = { 1.6, 1.3, 1.7 };    // grandezza a fine tratto (1 = normale; 1.6 = +60%; 1.3 = metà strada fra 1.6 e normale)
// CRESCITA_CONTINUA (nata per Vega): più la carezza è continua, più la stella cresce
const float VEGA_DURATA_CRESCITA_S = 7;       // secondi di carezza continua per arrivare alla grandezza massima

// Memoria dei bisogni: salvataggio nella memoria permanente, così spegnendo e riaccendendo i valori restano
const bool  AZZERA_CON_RESET = true;            // true = il pulsante reset (freccia circolare) riporta i bisogni ai valori dello script; false = il reset li conserva
const bool  AZZERA_CON_TOCCO = false;           // true = col dito appoggiato allo schermo mentre la scheda parte i bisogni tornano ai valori dello script (ripiego se il reset non funziona)
const float SALVATAGGIO_INTERVALLO_S = 30;      // ogni quanti secondi si salva (più basso = si perde meno allo spegnimento, ma la memoria si consuma prima)
const float SALVATAGGIO_VARIAZIONE_MIN = 1;     // si salva solo se almeno un valore è cambiato di tanti punti
const float SALVATAGGIO_ATTESA_MIN_S = 5;       // quando cambia il colore della salute si salva subito, ma non più spesso di così
const uint32_t FIRMA_RIAVVIO = 0x57E11A01;      // numero-segnale lasciato in memoria: serve a riconoscere un reset (non va cambiato)

// Energia: scende col tempo come il nutrimento e sale scuotendo il dispositivo; con energia bassa la stella sta ferma
const float ENERGIA_INIZIALE = 50;              // energia all'accensione (0-100)
const float ENERGIA_DECADIMENTO = 1;            // quanti punti percentuali perde l'energia a ogni intervallo
const float ENERGIA_INTERVALLO_S = 15;          // ogni quanti secondi perde quei punti (come il nutrimento)
const float ENERGIA_SCOSSA_SOGLIA_G = 0.8;      // quanto forte si deve scuotere (g oltre la gravità normale); più alto = serve scuotere più forte
const float ENERGIA_SCOSSA_DURATA_MIN_S = 2;    // secondi di scuotimento continuo prima che l'energia cominci a salire
const uint16_t ENERGIA_SCOSSA_PAUSA_MS = 300;   // se non si scuote per più di così, i secondi ripartono da zero
const float ENERGIA_AUMENTO_PUNTI_S = 10;       // quanti punti di energia al secondo si guadagnano scuotendo
const float ENERGIA_SOGLIA_STATICA = 10;        // con energia pari o sotto questo valore la stella si ferma al centro (0-100)
const float ENERGIA_SOGLIA_USCITA_STATICA = 20; // per ripartire l'energia deve superare questo valore (più alto = resta ferma più a lungo)
const float ENERGIA_ATTIVITA_VELOCITA = 2;      // quanto in fretta la stella si ferma o riparte (più alto = più rapido)

// Umore: giorno e notte (l'ora viene dall'orologio della board, regolato col computer: vedi OROLOGIO_REGOLA_DAL_COMPUTER)
const int   GIORNO_INIZIO_ORA = 7;              // il giorno comincia a quest'ora... (0-23)
const int   GIORNO_INIZIO_MINUTI = 0;           // ...e a questi minuti (0-59): 7:00
const int   GIORNO_FINE_ORA = 18;               // ultimo minuto del giorno: quest'ora... (0-23)
const int   GIORNO_FINE_MINUTI = 30;            // ...e questi minuti (0-59): 18:30 è ancora giorno, dalle 18:31 è notte
const bool  GIORNO_SENZA_OROLOGIO = true;       // se l'orologio della board non risponde: true = si fa finta che sia giorno, false = notte

// Umore: di giorno sale con la luce, di notte col buio; col tempo scende sempre (un po' più in fretta di giorno)
const uint32_t LUCE_INTERVALLO_MS = 200;        // ogni quanto leggere il sensore di luce, in ms (non serve cambiarlo)
const uint16_t LUCE_SOGLIA_PENOMBRA = 10;       // da qui in su è penombra; sotto è ombra (numero grezzo del sensore: guardalo sul Monitor seriale)
const uint16_t LUCE_SOGLIA_NATURALE = 300;      // da qui in su è luce naturale
const uint16_t LUCE_SOGLIA_PIENA = 5000;        // da qui in su è luce piena (sole, lampada vicina)
const float UMORE_DECADIMENTO = 1;              // quanti punti perde l'umore a ogni intervallo
const float UMORE_INTERVALLO_GIORNO_S = 12;     // di giorno perde quei punti ogni tanti secondi (più basso = scende più in fretta)
const float UMORE_INTERVALLO_NOTTE_S = 15;      // di notte perde quei punti ogni tanti secondi (più alto della riga sopra = di notte scende più piano)
// Punti di umore guadagnati al secondo in ogni zona di luce: { ombra, penombra, luce naturale, luce piena }
const float UMORE_AUMENTO_GIORNO[4] = { 0, 0, 2, 5 };   // di giorno la stella si ricarica con la luce
const float UMORE_AUMENTO_NOTTE[4]  = { 5, 2, 0, 0 };   // di notte la stella brilla al buio
// Quanto più in fretta scende l'umore in ogni zona (1 = normale, 2 = il doppio): { ombra, penombra, luce naturale, luce piena }
const float UMORE_PERDITA_GIORNO[4] = { 2, 1, 1, 1 };   // di giorno l'ombra (il "--") lo fa scendere il doppio
const float UMORE_PERDITA_NOTTE[4]  = { 1, 1, 1, 2 };   // di notte la luce piena (il "--") lo fa scendere il doppio

// Stato BRILLARE (di notte): la stella ha bisogno di buio per poter brillare
const float BRILLARE_SOGLIA_ENTRATA = 40;       // di notte, con umore sotto questo valore, la stella entra in BRILLARE (0-100)
const float BRILLARE_SOGLIA_USCITA = 80;        // ne esce quando l'umore supera questo valore (o quando arriva il giorno)
const float UMORE_OPACITA_MINIMA = 0.1;         // quanto si vede la stella con umore a 0 (0.1 = 10%; con umore 100 è al 100%). Più alto = sbiadisce meno
// Indicatore dell'umore in alto a sinistra (scritta piccola "umore 87% +"), utile per le prove
const bool  UMORE_INDICATORE = true;            // true = si vede nella schermata principale; false = nascosto
const int   UMORE_INDICATORE_X = 6;             // px dal bordo sinistro
const int   UMORE_INDICATORE_Y = 6;             // px dal bordo alto
const int   UMORE_INDICATORE_TESTO = 1;         // grandezza della scritta (1 = la più piccola, 2 = doppia)
