// =====================================================================
//  CONFIGURAZIONE — GIOCO: richiesta di gioco, entrata e uscita.
//  Numeri da tarare, uguali per Sirio e Vega (RICHIESTA_RAGGI_ALLUNGAMENTO sta in config_sirio.h e config_vega.h).
// =====================================================================
#pragma once

// Richiesta di gioco: con salute alta (STATO_PROPRIO_SOGLIA_SALUTE) la stella, ogni tanto, si avvicina e aspetta un tocco
const float RICHIESTA_ATTESA_MIN_S = 30;      // secondi minimi prima della richiesta (per le prove 30; in uso normale per esempio 300)
const float RICHIESTA_ATTESA_MAX_S = 60;      // secondi massimi prima della richiesta (per le prove 60; in uso normale per esempio 600)
const float RICHIESTA_DURATA_S = 60;          // quanto aspetta il tocco prima di rinunciare, in secondi
const float RICHIESTA_NUCLEO_PX = 160;        // larghezza del cerchio centrale quando è vicina, in px (160 = metà schermo; più alto = sembra più vicina)
const float RICHIESTA_AVVICINA = 1.5;         // quanto in fretta si avvicina e si allontana (più alto = più rapida)
const float RICHIESTA_RESPIRO = 0.04;         // quanto "respira" mentre aspetta (0 = ferma, 0.04 = 4%)

// Invito a toccare: cerchi di puntini bianchi nel cerchio centrale mentre chiede di giocare (disegno_invito_gioco.ino)
const int   RICHIESTA_ANELLI_NUMERO = 3;           // quanti cerchi uno dentro l'altro
const float RICHIESTA_ANELLI_ESTERNO = 0.85;       // grandezza del cerchio piu grande rispetto al cerchio centrale (0-1)
const float RICHIESTA_ANELLI_PERIODO_S = 1.6;      // secondi per un giro di luce dall'esterno al centro (piu basso = piu insistente)
const float RICHIESTA_ANELLI_MOVIMENTO_PX = 9;     // di quanto ogni cerchio si stringe verso il centro e torna, in px (0 = fermi)
const float RICHIESTA_ANELLI_LUCE_MIN = 0.15;      // quanto restano bianchi quando non tocca a loro (0 = quasi spariscono, 1 = sempre bianchi)
const int   RICHIESTA_ANELLI_PASSO_PX = 7;         // distanza fra un puntino e l'altro sul cerchio, in px (piu basso = cerchio piu pieno)
const int   RICHIESTA_ANELLI_PUNTINO_PX = 2;       // raggio di ogni puntino, in px

// Gioco
const float GIOCO_PREMIO_SOCIALITA = 20;       // punti di socialita guadagnati vincendo un gioco (0-100; 0 = nessun premio)
const float GIOCO_INATTIVITA_S = 30;          // senza tocchi per tanti secondi il gioco si chiude

// Nascondino (Sirio, logica_nascondino.ino)
const float NASCONDINO_SCIVOLA_S = 2.0;          // secondi per uscire dallo schermo
const float NASCONDINO_USCITA_PX = 320;          // quanto lontano scivola, in px (deve uscire del tutto)
const float NASCONDINO_OPACITA = 0.10;           // quanto si vede mentre è nascosta (0.10 = 10%; più alto = più facile)
const float NASCONDINO_ANGOLO_MIN_GRADI = 70;    // il nascondiglio è almeno a tanti gradi di lato (più alto = più difficile)
const float NASCONDINO_ANGOLO_MAX_GRADI = 150;   // e al massimo a tanti (180 = proprio alle spalle)
const float NASCONDINO_ALTEZZA_GRADI = 25;       // quanto può stare più in alto o in basso
const float NASCONDINO_TOLLERANZA_GRADI = 14;    // quanto può essere lontana dal centro per contare (più alto = più facile)
const float NASCONDINO_TENUTA_S = 3.0;           // secondi di fila da tenerla al centro
const float NASCONDINO_SCATTO_GRADI_S = 60;      // girando più veloce di così il conto riparte (più basso = serve più calma)
const float NASCONDINO_MOVIMENTO_GRADI_S = 8;    // girando più veloce di così si sta giocando (per la chiusura da inattività)
const bool  NASCONDINO_ALONE_INDIZIO = false;    // true = un alone indica dove si nasconde (più facile); false = nessun indizio
const float NASCONDINO_ALONE_MIN_PX = 40;        // alone quando è lontanissima, in px
const float NASCONDINO_ALONE_MAX_PX = 100;       // alone quando è inquadrata
const float NASCONDINO_ALONE_TROVATA_PX = 140;   // alone alla fine dei secondi di tenuta
const float NASCONDINO_ALONE_LUCE_MIN = 0.3;     // luce dell'alone quando è lontanissima (0-1)
const float NASCONDINO_FESTA_S = 2.5;            // secondi in cui resta dopo essere stata trovata, poi il gioco finisce
const int   NASCONDINO_NUMERO_NOTE = 3;          // note suonate quando la si trova
const float NASCONDINO_NOTE_HZ[NASCONDINO_NUMERO_NOTE] = { 880, 1175, 1568 };
const uint16_t NASCONDINO_NOTA_MS = 180;         // durata di ogni nota

// Percorso (Vega, logica_percorso.ino)
const bool  PERCORSO_PROVA_TOCCO = true;       // PROVA: mostra il margine di ogni punto e il dito (false = gioco pulito)
const float PERCORSO_TOLLERANZA_PX = 30;       // quanto vicino al punto deve passare il dito (più alto = più facile; non oltre 36)
const int   PERCORSO_GIRI = 3;                 // quanti giri (se cambia, cambiare anche l'elenco qui sotto)
const int   PERCORSO_PUNTI[PERCORSO_GIRI] = { 3, 4, 5 };   // punti di ogni giro (al massimo PERCORSO_MAX_PUNTI)
const int   PERCORSO_MAX_PUNTI = 5;
const int   PERCORSO_MARGINE_PX = 40;          // distanza dei punti più esterni dal bordo
const float PERCORSO_PASSO_S = 0.7;            // secondi per ogni punto mentre Vega lo mostra (più basso = più difficile)
const float PERCORSO_SCATTO = 0.5;             // parte di quel tempo passata a muoversi (più basso = scatti più secchi)
const float PERCORSO_SCIA_S = 1.0;             // secondi in cui la scia svanisce
const float PERCORSO_PAUSA_S = 1.2;            // pausa prima di mostrare e dopo un giro riuscito
const float PERCORSO_GIRAVOLTA_S = 1.0;        // durata della giravolta quando si sbaglia
const float PERCORSO_FESTA_S = 2.5;            // durata della festa finale
const float PERCORSO_RAGGIO_VEGA_PX = 28;      // grandezza di Vega mentre gioca
const int   PERCORSO_PUNTO_PX = 6;             // raggio del nucleo di ogni punto
const int   PERCORSO_PASSO_PUNTINI_PX = 10;    // distanza fra i puntini dei tratti
const float PERCORSO_NOTE_HZ[PERCORSO_MAX_PUNTI] = { 784, 880, 988, 1175, 1319 };   // una nota per ogni punto giusto
const float PERCORSO_NOTA_ERRORE_HZ = 220;
const uint16_t PERCORSO_NOTA_MS = 150;
