// =====================================================================
//  CONFIGURAZIONE — COSTELLAZIONE: nuova stella con la salute al 100%, cerchio, disegno, animazione, orologio
//  Numeri da tarare, uguali per Sirio e Vega (quelli diversi stanno in config_sirio.h e config_vega.h).
// =====================================================================
#pragma once

// Costellazione: con la salute al 100% per un po' si aggiunge una stella (le stelle sono in config_sirio.h / config_vega.h)
const float COSTELLAZIONE_SALUTE_SOGLIA = 99.5;  // salute da raggiungere (99.5 = la scritta in alto mostra già "100%")
const float COSTELLAZIONE_TENUTA_S = 5;          // secondi in cui la salute deve restare lì
const uint32_t COSTELLAZIONE_PAUSA_S = 3600;   // secondi minimi fra una stella e la prossima (3600 = 1 ora; per le prove si può abbassare, es. 30)
const bool  COSTELLAZIONE_AZZERA_CON_RESET = true;   // true = il reset (come per i bisogni) riporta la costellazione alla sola stella principale
const uint32_t OROLOGIO_INTERVALLO_MS = 1000;    // ogni quanto leggere l'orologio della board (non serve cambiarlo)
const int   OROLOGIO_ANNO_PARTENZA = 2026;       // se l'orologio della board non è mai stato regolato, riparte dal 1° gennaio di quest'anno (non serve l'ora vera)
const bool  OROLOGIO_REGOLA_DAL_COMPUTER = true; // true = all'accensione, se l'orologio è indietro, prende l'ora del computer che ha caricato lo sketch (serve per giorno e notte); false = non lo tocca
// Le stelle piccole stanno su un cerchio che gira attorno alla stella principale, alla stessa distanza fra loro,
// unite da tratti sottili: la prima alla principale, ognuna alla precedente; a costellazione completa il cerchio si chiude
const float COSTELLAZIONE_GRANDEZZA = 0.2;       // grandezza delle stelle piccole rispetto alla principale (0.2 = 20%)
const int   COSTELLAZIONE_PASSO_GRIGLIA = 3;     // px fra i puntini delle stelle piccole (più basso = più dettaglio; la principale usa 8)
const float COSTELLAZIONE_RAGGIO_CERCHIO_PX = 95;   // distanza delle stelle piccole dal centro della principale, in px
const float COSTELLAZIONE_GIRO_S = 60;           // secondi per un giro completo del cerchio (più alto = più lento; negativo = gira al contrario)
const float COSTELLAZIONE_LUCE_TRATTO = 0.6;     // luminosità dei tratti rispetto al colore della stella (0-1)
// Costellazione disegnata (COSTELLAZIONE_DISEGNATA = true, per ora Sirio): più stelle ci sono, più la scena rimpicciolisce
const float COSTELLAZIONE_SPAZIO_PX = 106;       // distanza massima dal centro della stella più lontana, in px (120 = bordo alto e basso; più basso = scena più piccola, con più margine)
const float COSTELLAZIONE_ZOOM_VELOCITA = 1.5;   // quanto in fretta la scena rimpicciolisce quando cambia il numero di stelle dal menu (più alto = più rapido)
// Stelle piccole a pallino (COSTELLAZIONE_PALLINI = true, per ora Sirio): un pallino pieno e intorno un anello fermo di puntini
const int   COSTELLAZIONE_PALLINO_PX = 5;        // raggio del pallino delle stelle più grandi (grandezza 1 in COSTELLAZIONE_GRANDEZZE), in px; le altre in proporzione
const float COSTELLAZIONE_ANELLO_PX = 10;        // distanza dell'anello dal centro, per le stelle più grandi, in px (le altre in proporzione; più alto = anello più largo)
const float COSTELLAZIONE_ANELLO_STACCO_MIN_PX = 3;  // spazio minimo fra il pallino e l'anello, in px (così sulle stelle piccole non si toccano)
const int   COSTELLAZIONE_ANELLO_PUNTINI = 12;   // quanti puntini ha l'anello delle stelle più grandi (le altre ne hanno meno, in proporzione; più alto = anello più pieno)
const int   COSTELLAZIONE_ANELLO_PUNTINO_PX = 1; // raggio dei puntini dell'anello, in px (0 = un solo pixel)
const float COSTELLAZIONE_ANELLO_LUCE = 0.7;     // luminosità dell'anello rispetto al pallino (0-1; più basso = più scuro)
// Animazione quando si aggiunge una stella (10 secondi). Ogni numero è il secondo in cui FINISCE quel passaggio
const float ANIM_COST_FINE_SCOMPARSA_S = 1;      // 0-1 s: la stella si rimpicciolisce e scompare
const float ANIM_COST_FINE_BIANCO_S = 2;         // 1-2 s: lo schermo diventa bianco
const float ANIM_COST_FINE_PUNTI_S = 3;          // 2-3 s: due puntini neri lampeggiano
const float ANIM_COST_FINE_TRATTO_S = 5;         // 3-5 s: fra i due puntini si disegna il tratto sottile
const float ANIM_COST_FINE_NERO_S = 6;           // 5-6 s: lo schermo torna nero
const float ANIM_COST_FINE_CIELO_S = 7;          // 6-7 s: ritornano le stelle di fondo, un punto alla volta
const float ANIM_COST_DURATA_S = 10;             // 7-10 s: ricompare la stella lampeggiando con la stella nuova; poi finisce
const uint32_t ANIM_COST_LAMPEGGIO_PUNTI_MS = 250;   // ogni quanti ms i puntini neri si accendono o si spengono (più basso = più veloce)
const uint32_t ANIM_COST_LAMPEGGIO_STELLA_MS = 500;  // ogni quanti ms la stella si accende o si spegne quando ricompare
const int   ANIM_COST_PUNTO_PX = 3;              // raggio dei puntini neri delle stelle piccole, in px
const int   ANIM_COST_PUNTO_PRINCIPALE_PX = 5;   // raggio del puntino nero della stella principale, in px (più grande: si riconosce)
const float COSTELLAZIONE_VELOCITA_SPARIZIONE = 3;   // quanto in fretta le stelle piccole spariscono e ricompaiono durante la festa (più alto = più rapido)
