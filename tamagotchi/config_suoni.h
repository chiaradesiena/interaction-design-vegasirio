// =====================================================================
//  CONFIGURAZIONE — SUONI: richiamo del nutrimento, battito della carezza, melodia del pieno, suono della festa
//  Numeri da tarare, uguali per Sirio e Vega (quelli diversi stanno in config_sirio.h e config_vega.h).
// =====================================================================
#pragma once

// Richiamo del nutrimento: quando il nutrimento arriva alla soglia suona (le note sono in config_sirio.h / config_vega.h)
const float NUTRIMENTO_SOGLIA_SUONO = 50;       // il richiamo parte quando il nutrimento scende a questo valore (0-100)
const float RICHIAMO_RIPETIZIONE_S  = 20;       // ogni quanti secondi si ripete finché il nutrimento resta sotto la soglia

// Battito durante la carezza
const float BATTITO_INTERVALLO_S = 1.5;         // durante la carezza, ogni quanti secondi suona un battito
const uint16_t BATTITO_DURATA_MS = 80;          // durata di ogni battito, in ms (più corto = più leggero)

// Melodia quando, accarezzandola, il nutrimento arriva al 100% (le note sono in config_sirio.h / config_vega.h)
const float PIENO_RIARMO_SOGLIA = 90;           // dopo la melodia il nutrimento deve scendere sotto questo valore prima che possa suonare di nuovo (0-100)
const uint16_t PIENO_PAUSA_MS = 20;             // silenzio fra una nota e l'altra, in ms

// Suono della festa (le note sono in config_sirio.h / config_vega.h)
const uint16_t FESTA_PAUSA_MS = 20;            // silenzio fra una nota e l'altra, in ms

// Suoni dell'esplosione (le note stanno in esplosione_sirio.h / esplosione_vega.h, li suona logica_suono_esplosione.ino)
const uint8_t ESPLOSIONE_SUONO_VOLUME = 255;    // volume generale (0-255) mentre suona l'esplosione; alla fine torna quello del menu (più basso = esplosione meno forte)
