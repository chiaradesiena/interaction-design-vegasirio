// =====================================================================
//  CONFIGURAZIONE — STELLA: forma halftone, pulsazione, versioni con lo swipe, raggi, buco al centro
//  Numeri da tarare, uguali per Sirio e Vega (quelli diversi stanno in config_sirio.h e config_vega.h).
// =====================================================================
#pragma once

// Stella (soggetto) — resa "halftone": fatta di puntini su una griglia
const float STELLA_RAGGIO         = 64;         // px, dal centro alla fine di una punta
const float STELLA_VITA           = 0.3;       // larghezza fra le punte (0 = punte sottilissime, 1 = cerchio)
const int   STELLA_PASSO_GRIGLIA  = 8;          // px fra un puntino e l'altro
const float STELLA_ALONE          = 1.3;        // alone di puntini minuscoli fino a 1.3 volte il raggio (1 = niente alone)
const float STELLA_FORZA_ALONE    = 0.1;      // quanto è visibile l'alone (0-1)
const float PULSAZIONE_AMPIEZZA   = 0.10;       // la stella cresce e cala del 6%
const uint32_t PULSAZIONE_PERIODO_MS = 3500;    // durata di un respiro di luce completo
const float STELLA_ROTAZIONE_GRADI_S = 0.5;       // rotazione lenta della stella su sé stessa (0 = ferma)

// Versioni della stella, si cambiano con lo swipe: puntini di sempre -> puntini fitti (solo con STILE_FITTO_ATTIVO) -> raggi di puntini.
// Swipe verso l'alto = versione successiva, verso il basso = precedente.
// Puntini fitti: la stessa stella halftone, ma con più puntini e più piccoli.
const int   STILE_SWIPE_MIN_PX = 60;            // px che il dito deve percorrere in verticale perché lo swipe conti (più alto = serve uno swipe più lungo)
const float STILE_SWIPE_VERTICALE = 1.5;        // lo swipe deve essere tante volte più verticale che orizzontale (più alto = deve essere più dritto)
const int   FITTO_PASSO_GRIGLIA = 4;            // px fra un puntino e l'altro nella versione fitta (il puntino più grande è largo quanto il passo: più basso = più puntini e più piccoli; quella di sempre usa STELLA_PASSO_GRIGLIA = 8)

// Stella a raggi di puntini (la terza versione, disegno_raggi.ino): nucleo di puntini e raggi fatti di colonne di puntini.
// Il carattere dei raggi di ogni stella (numero, addensamento, giro, lunghezza, nucleo) è qui sotto in RAGGI_SIRIO e RAGGI_VEGA:
// servono tutti e due perché in Unisono si disegna anche l'altra stella coi suoi raggi (la si riconosce dal nome).
// In ordine: numero di raggi (massimo 128) | quanto si raccolgono verso le punte (0 = tutti alla stessa distanza; 1 = moltissimo)
//   | giro in gradi al secondo (positivo = antiorario, negativo = orario, 0 = fermi) | lunghezza rispetto al raggio della stella (più alto = più lunghi)
//   | nucleo rispetto al centro della stella a puntini (più alto = più grande)
const CarattereRaggi RAGGI_SIRIO = { 21, 0.55,   4, 0.70, 1.2 };   // Sirio: pochi raggi corti, raccolti verso le 4 punte, girano piano in senso antiorario, nucleo grande
const CarattereRaggi RAGGI_VEGA  = { 96, 0.3,  -12, 1.0,  1.0 };   // Vega: tanti raggi, cerchio pieno, girano veloci in senso orario
const int   RAGGI_PASSO_PX = 4;                 // px fra un puntino e l'altro lungo il raggio e fra le colonne (più basso = puntini più fitti)
const int   RAGGI_PUNTINO_PX = 1;               // raggio di ogni puntino in px (1 = puntino largo 3 px; 0 = un pixel)
const int   RAGGI_COLONNE_MAX = 3;              // un raggio può avere da 1 a tante colonne di puntini affiancate (1 = tutti sottili)
const float RAGGI_VARIAZIONE = 0.2;             // quanto i raggi hanno lunghezze diverse (0 = tutti uguali, 0.5 = alcuni lunghi la metà)
const float RAGGI_RESPIRO_AMPIEZZA = 0.08;      // quanto i raggi si allungano e si accorciano (0 = fermi)
const uint32_t RAGGI_RESPIRO_PERIODO_MS = 3000; // durata media di un respiro dei raggi, in ms (più alto = più lento)
const float RAGGI_VUOTI = 0.12;                 // parte dei puntini dei raggi che manca, per un effetto più irregolare (0 = raggi pieni, 0.3 = molti vuoti)
const uint32_t RAGGI_SEME = 202;                // cambia questo numero per avere raggi con altre lunghezze e altri vuoti

// Buco al centro della stella: più il nutrimento è basso, più è grande (lascia vedere il cielo dietro)
const float BUCO_SOGLIE[5] = { 91, 80, 60, 40, 20 };               // nutrimento da cui in su: 91 = nessun buco, 80 = livello 1, 60 = 2, 40 = 3, 20 = 4; sotto 20 = livello 5
const float BUCO_RAGGIO[6] = { 0, 0.15, 0.25, 0.35, 0.45, 0.55 };  // grandezza del buco per livello, come frazione del raggio della stella (0.55 = più della metà)
const float BUCO_VELOCITA  = 3;                 // quanto in fretta il buco cambia grandezza (più alto = più rapido, 3 = circa 1 secondo)
