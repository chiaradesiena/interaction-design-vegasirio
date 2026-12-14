// =====================================================================
//  CONFIGURAZIONE — MENU: menu delle impostazioni, pagina della batteria, volume
//  Numeri da tarare, uguali per Sirio e Vega (quelli diversi stanno in config_sirio.h e config_vega.h).
// =====================================================================
#pragma once

// Menu delle impostazioni: si apre con uno swipe verso destra, si chiude con uno swipe verso sinistra
const int   MENU_SWIPE_MIN_PX = 80;             // px che il dito deve percorrere perché lo swipe conti (più alto = serve uno swipe più lungo)
const float MENU_SWIPE_ORIZZONTALE = 1.5;       // lo swipe deve essere tante volte più orizzontale che verticale (più alto = deve essere più dritto)
const float MENU_IGNORA_DOPO_CAREZZA_S = 0.5;   // se si stava accarezzando la stella da più di tanti secondi, lo swipe non apre il menu
const uint32_t MENU_DURATA_MS = 350;            // durata dell'entrata e dell'uscita delle pagine, in ms (più alto = più lento); parte veloce e rallenta piano (easy-out), senza rimbalzo
const int   MENU_PASSO_GRIGLIA = 16;            // px fra i puntini di fondo del menu (più basso = griglia più fitta)
const int   MENU_RAGGIO_PUNTINI = 1;            // grandezza dei puntini di fondo, in px
const int   MENU_TASTO_MENO_X = 40;             // px dal bordo sinistro, centro del tasto -
const int   MENU_TASTO_PIU_X  = 280;            // px dal bordo sinistro, centro del tasto +
const int   MENU_TASTO_RAGGIO_PX = 16;          // grandezza del cerchio dei tasti, in px
const int   MENU_TASTO_AREA_PX = 30;            // zona sensibile attorno al centro del tasto, in px (più alto = più facile da toccare)
const int   MENU_SEGNO_PX = 7;                  // metà della lunghezza del segno + e -, in px
const uint32_t MENU_LAMPO_TASTO_MS = 150;       // per quanti ms il tasto toccato resta illuminato
const int   MENU_ETICHETTA_SOPRA_PX = 26;       // px fra il nome della riga (es. "volume") e la riga
const int   MENU_PASSO_LIVELLI_PX = 18;         // px fra un puntino del livello e l'altro
const int   MENU_LIVELLO_RAGGIO_MIN_PX = 2;     // grandezza del primo puntino (il più piccolo), in px
const int   MENU_LIVELLO_RAGGIO_MAX_PX = 5;     // grandezza dell'ultimo puntino (il più grande), in px
const int   MENU_VOLUME_Y = 50;                 // px dal bordo alto, altezza della riga del volume
const int   MENU_STELLE_Y = 115;                // px dal bordo alto, altezza della riga delle stelle della costellazione
const int   MENU_PARAMETRI_Y = 165;             // px dal bordo alto, altezza della prima riga dei parametri (salute, nutrimento)
const int   MENU_PARAMETRI_INTERLINEA_PX = 25;  // px fra una riga dei parametri e l'altra (la terza riga è l'umore, al centro)
const int   MENU_PARAMETRI_COLONNA_SINISTRA_X = 90;   // px dal bordo sinistro, centro della colonna di sinistra (salute, socialita)
const int   MENU_PARAMETRI_COLONNA_DESTRA_X = 230;    // px dal bordo sinistro, centro della colonna di destra (nutrimento, energia)
const float MENU_PARAMETRI_DIMENSIONE_TESTO = 1;      // grandezza del testo dei parametri (1 = piccolo, 2 = doppio: allora allarga le colonne)

// Pagina della batteria: si raggiunge con un altro swipe verso sinistra dal menu delle impostazioni
const uint32_t BATTERIA_INTERVALLO_MS = 2000;   // ogni quanti ms si legge la batteria (non serve cambiarlo)
const int   BATTERIA_SOGLIA_BASSA = 20;         // da questa percentuale in giù il riempimento diventa rosso
const int   BATTERIA_X = 74;                    // px dal bordo sinistro, lato sinistro della batteria
const int   BATTERIA_Y = 50;                    // px dal bordo alto, lato alto della batteria
const int   BATTERIA_LARGHEZZA_PX = 160;        // larghezza del corpo della batteria, in px
const int   BATTERIA_ALTEZZA_PX = 84;           // altezza della batteria, in px
const int   BATTERIA_BORDO_PX = 4;              // spessore del contorno, in px
const int   BATTERIA_MARGINE_PX = 5;            // spazio fra il contorno e il riempimento, in px
const int   BATTERIA_PUNTA_LARGHEZZA_PX = 12;   // sporgenza a destra della batteria (il "polo"), in px
const int   BATTERIA_PUNTA_ALTEZZA_PX = 34;     // altezza del polo, in px
const int   BATTERIA_SAETTA_PX = 30;            // grandezza della saetta mentre è in carica (mezza altezza), in px
const int   BATTERIA_PERCENTO_Y = 170;          // px dal bordo alto, altezza della percentuale scritta
const int   BATTERIA_PERCENTO_TESTO = 4;        // grandezza della percentuale (1 = piccolo, 4 = grande)
const int   BATTERIA_CARICA_Y = 212;            // px dal bordo alto, altezza della scritta "in carica"
const int   BATTERIA_CARICA_TESTO = 2;          // grandezza della scritta "in carica"
// Volume: 10 livelli; il livello 1 è muto, il 10 è il massimo (il livello di partenza è VOLUME_LIVELLO_INIZIALE in config_sirio.h / config_vega.h)
const int   VOLUME_NUMERO_LIVELLI = 10;
const uint8_t VOLUME_LIVELLI[VOLUME_NUMERO_LIVELLI] = { 0, 28, 57, 85, 113, 142, 170, 198, 227, 255 };   // volume dell'altoparlante per ogni livello (0-255)
const float VOLUME_NOTA_PROVA_HZ = 880;         // nota di prova a ogni tocco di + o - (più alto = più acuta)
const uint16_t VOLUME_NOTA_PROVA_MS = 120;      // durata della nota di prova, in ms

// Menu di sinistra (Unisono di gruppo): si apre con uno swipe verso destra, si chiude con uno verso sinistra.
// Swipe, velocità, elasticità, puntini di fondo e lampo del tasto sono gli stessi del menu delle impostazioni (MENU_* qui sopra)
const int   MENU_INVITO_TITOLO_Y = 30;          // px dal bordo alto, altezza della scritta "unisono di gruppo"
const int   MENU_INVITO_X = 160;                // px dal bordo sinistro, centro del tasto "invito"
const int   MENU_INVITO_Y = 95;                 // px dal bordo alto, centro del tasto "invito" (più alto = il tasto sale e lascia più spazio all'interruttore sotto)
const int   MENU_INVITO_RAGGIO_PX = 42;         // grandezza del cerchio del tasto, in px
const int   MENU_INVITO_AREA_PX = 55;           // zona sensibile attorno al centro del tasto, in px (più alto = più facile da toccare)
const int   MENU_INVITO_ANELLO_PX = 8;          // px fra il tasto e il cerchio che compare quando l'invito è partito
const int   MENU_INVITO_TESTO = 2;              // grandezza della scritta "invito" (1 = piccola, 2 = doppia)
const int   MENU_INVITO_STATO_Y = 152;          // px dal bordo alto, altezza della riga sotto il tasto (es. "stelle 2 di 3")
// Interruttore "unisono di coppia" (sotto il tasto invito)
const int   MENU_COPPIA_TESTO_Y = 182;          // px dal bordo alto, altezza della scritta "unisono di coppia"
const int   MENU_COPPIA_Y = 208;                // px dal bordo alto, centro dell'interruttore
const int   MENU_COPPIA_LARGHEZZA_PX = 56;      // larghezza dell'interruttore, in px (più alto = più lungo)
const int   MENU_COPPIA_ALTEZZA_PX = 24;        // altezza dell'interruttore, in px (la pallina è un po' più piccola)
const int   MENU_COPPIA_MARGINE_TOCCO_PX = 14;  // px in più attorno all'interruttore dove il tocco conta (più alto = più facile da prendere)

// Pagina giorno/notte: fra il menu delle impostazioni e la batteria (swipe verso sinistra dal menu). Serve per le prove
const int   ORARIO_TITOLO_Y = 30;               // px dal bordo alto, altezza della scritta "giorno e notte"
const int   ORARIO_TASTO_X = 160;               // px dal bordo sinistro, centro del tasto
const int   ORARIO_TASTO_Y = 105;               // px dal bordo alto, centro del tasto
const int   ORARIO_TASTO_RAGGIO_PX = 42;        // grandezza del cerchio del tasto, in px
const int   ORARIO_TASTO_AREA_PX = 55;          // zona sensibile attorno al centro del tasto, in px (più alto = più facile da toccare)
const int   ORARIO_TESTO = 2;                   // grandezza della scritta nel tasto (1 = piccola, 2 = doppia)
const int   ORARIO_STATO_Y = 185;               // px dal bordo alto, altezza della riga con l'ora
const int   ORARIO_INTERLINEA_PX = 18;          // px fra la riga con l'ora e "tocca per cambiare"
