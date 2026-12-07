// =====================================================================
//  CONFIGURAZIONE — SCHERMO E CIELO: schermo, punti del cielo, giroscopio, elasticità, drag della stella
//  Numeri da tarare, uguali per Sirio e Vega (quelli diversi stanno in config_sirio.h e config_vega.h).
// =====================================================================
#pragma once

const int LARGHEZZA = 320;
const int ALTEZZA   = 240;
const int LUMINOSITA_SCHERMO = 160;             // 0-255
const uint32_t INTERVALLO_STAMPA_MS = 1000;     // ogni quanto stampare gli FPS

// Cielo: i punti stanno su una sfera intorno al dispositivo, se ne vede solo una parte
const int   PUNTI_SULLA_SFERA = 215;            // 215 sulla sfera = circa 60 visibili sullo schermo
const float CAMPO_VISIVO      = 160.0;          // "zoom" in pixel: più alto = meno punti visibili e più grandi le distanze
const int   DIMENSIONE_MIN    = 1;              // px
const int   DIMENSIONE_MAX    = 3;              // px
const int   GRIGIO_MIN        = 85;            // luminosità dei punti più piccoli (0-255)
const uint32_t SEME_CIELO     = 12345;          // cambia questo numero per avere un altro cielo

// Rotazione col giroscopio
const float SENSIBILITA_ROTAZIONE = 1.0;        // 1 = il cielo gira quanto giri il dispositivo; 2 = il doppio
const float ZONA_MORTA_GRADI_S    = 1.5;        // rotazioni più lente di così vengono ignorate (toglie la deriva)
const int   CAMPIONI_CALIBRAZIONE = 100;        // letture all'accensione, a dispositivo fermo (circa 1 s)
// Se un movimento va al contrario, cambia il segno (1 oppure -1) dell'asse corrispondente
const float SEGNO_ASSE_X = 1;                   // inclinare avanti/indietro
const float SEGNO_ASSE_Y = 1;                   // girare a destra/sinistra
const float SEGNO_ASSE_Z = 1;                   // ruotare come un volante
// Inclinazione per il rimbalzo della scossa: metti -1 se la stella va verso il lato alto invece che verso quello basso
const float SEGNO_GRAVITA_X = 1;                // lato destro / sinistro
const float SEGNO_GRAVITA_Y = 1;                // lato alto / basso
const float MOLLA_PASSO_MAX_S = 0.01;           // le molle (cielo, drag, carezza) si calcolano a passi di al massimo tanti secondi: evita che "impazziscano" quando gli FPS sono bassi (non serve cambiarlo)

// Elasticità e motion blur del cielo
const float ELASTICO_CIELO_FREQUENZA   = 3.0;   // più alto = cielo più rigido, segue subito il movimento
const float ELASTICO_CIELO_SMORZAMENTO = 0.5;   // 1 = nessun rimbalzo; più basso = rimbalza di più
const bool  CIELO_RIMBALZO             = false; // false = se il giroscopio è fermo il cielo si ferma subito; true = va un po' oltre e torna indietro
const float MOTION_BLUR_LUCE           = 0.2;  // luminosità della scia rispetto al punto (0-1)

// Respiro delle stelle di sfondo (ognuna col suo ritmo)
const float RESPIRO_CIELO_AMPIEZZA     = 0.35;  // quanto si affievoliscono (0 = niente, 1 = spariscono)
const uint32_t RESPIRO_CIELO_MIN_MS    = 3000;  // respiro più veloce
const uint32_t RESPIRO_CIELO_MAX_MS    = 7000;  // respiro più lento

// Drag della stella: quando giri il dispositivo resta un po' indietro, poi torna al centro
const float DRAG_STELLA       = 0.08;           // quanto si sposta (più alto = più drag)
const float DRAG_MAX_PX       = 24;             // spostamento massimo dal centro, in px
const float DRAG_FREQUENZA    = 2.0;            // più alto = torna al centro più in fretta
const float DRAG_SMORZAMENTO  = 0.35;           // più basso = oscilla di più prima di fermarsi

// Conversioni fisse (non vanno tarate)
const float GRADI_A_RADIANTI = PI / 180.0;

// Stelle cadenti: solo di notte, ogni tanto una attraversa un pezzo di cielo in diagonale
const float STELLE_CADENTI_ATTESA_MIN_S = 20;   // secondi minimi fra una stella cadente e la prossima
const float STELLE_CADENTI_ATTESA_MAX_S = 60;   // secondi massimi (si sceglie a caso fra i due)
const float STELLE_CADENTI_DURATA_S = 1;        // quanto dura il viaggio, in secondi (più alto = più lenta)
const float STELLE_CADENTI_PERCORSO_PX = 140;   // quanta strada fa sullo schermo, in px
const float STELLE_CADENTI_ANGOLO_GRADI = 30;   // inclinazione verso il basso (0 = orizzontale, 90 = cade dritta)
const int   STELLE_CADENTI_SCIA_PX = 40;        // lunghezza della scia, in px
const int   STELLE_CADENTI_SCIA_PASSO_PX = 2;   // px fra i puntini della scia (1 = scia continua)
const int   STELLE_CADENTI_TESTA_PX = 1;        // grandezza della testa (raggio in px)
