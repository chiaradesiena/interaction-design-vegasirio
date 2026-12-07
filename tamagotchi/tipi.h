// =====================================================================
//  TIPI — tutte le struct ed enum stanno QUI, prima di ogni funzione.
//  Arduino IDE aggiunge da solo le dichiarazioni delle funzioni prima
//  della prima funzione del file: se una struct venisse dopo, darebbe
//  l'errore "does not name a type".
// =====================================================================
#pragma once

// Un punto del cielo: direzione 3D (x, y, z lunghi 1 in tutto), dimensione e colore
struct PuntoCielo {
  float x, y, z;
  uint8_t dimensione;
  uint8_t grigio;          // luminosità di base (0-255)
  float fase;              // a che punto del respiro parte (0-1)
  float periodoMs;         // durata del suo respiro
  uint16_t colore;         // colore di questo fotogramma (cambia col respiro)
  uint16_t coloreScia;     // colore più scuro per il motion blur
};

// Molla: un valore che insegue un obiettivo con un po' di elasticità
// (va oltre, torna indietro e si ferma). Serve per drag ed effetto elastico.
struct Molla {
  float valore;
  float velocita;
};

// Transizione: una pagina del menu che entra o esce in un tempo fisso, con curva easy-out (parte veloce, rallenta, nessun rimbalzo).
// valore va da 0 (fuori dallo schermo) a 1 (al suo posto)
struct Transizione {
  float valore;      // dove è adesso (0-1)
  float partenza;    // dove era quando ha cambiato direzione
  float tempo;       // secondi passati dall'ultimo cambio di direzione
  float obiettivo;   // dove sta andando (0 o 1)
};

// Tutto quello che i sensori dicono in questo fotogramma
struct Sensi {
  bool  imuOk;
  float giroX, giroY, giroZ;      // velocità di rotazione in gradi al secondo
  bool  toccato;                  // vero solo nel fotogramma in cui il dito appoggia lo schermo
  int   toccoX, toccoY;           // dove (in px) ha toccato
  bool  premuto;                  // vero finché il dito resta appoggiato allo schermo
  bool  cliccato;                 // vero solo nel fotogramma in cui il dito si stacca dopo un tocco breve, senza scorrere
  bool  swipe;                   // vero solo nel fotogramma in cui finisce uno swipe (dito che scorre veloce e si stacca)
  int   swipeDX, swipeDY;         // strada fatta dal dito nello swipe, in px (DX positivo = verso destra)
  float volumeVoce;               // volume sentito dal microfono, da 0 (silenzio) a 1 (fortissimo)
  float scossa;                   // quanto si sta scuotendo il dispositivo, in g oltre la gravità normale (0 = fermo)
  float giuX, giuY;               // gravità sul piano dello schermo, in g (X positivo = destra, Y positivo = basso); durante una scossa contiene anche i colpi
  bool  orologioOk;               // l'orologio della board (RTC) risponde
  uint32_t orologioS;             // ora dell'orologio, in secondi dal 1° gennaio 2000 (va avanti anche da spento)
  int   batteriaPercento;         // carica della batteria, da 0 a 100
  bool  inCarica;                 // vero = il cavo è collegato e la batteria si sta caricando
  bool  luceOk;                   // il sensore di luce (LTR553) è acceso
  uint16_t luce;                  // luce ambiente, numero grezzo del sensore (circa 0 = buio pesto, 65535 = il massimo)
};

// Aspetto della stella: la logica (sezione 5) cambia questi numeri,
// il disegno (sezione 7) li usa. Gli stati futuri cambieranno solo questi.
struct AspettoStella {
  uint16_t colore;
  float raggio;          // px
  int   numeroPunte;
  float vita;            // larghezza fra le punte
  float affilatura;
  float rotazione;       // gradi
  float spostamentoX, spostamentoY;   // px, piccolo spostamento dal centro (tremolio)
  float buco;            // frazione del raggio lasciata vuota al centro (0 = nessun buco)
  float luminosita;      // 1 = stella accesa, 0 = spenta (serve al lampeggio)
  int   passoGriglia;    // px fra un puntino e l'altro (0 = STELLA_PASSO_GRIGLIA; le stelle piccole della costellazione ne usano uno più fitto)
  float giroVerticale;   // gradi di giro attorno all'asse verticale, come una moneta che gira (0 = di fronte, 90 = di taglio; Vega, stato proprio)
  float opacita = 1;     // 1 = piena, più bassa = trasparente: si vede il cielo attraverso (umore, logica_umore.ino)
};

// I bisogni della stella e la sua salute, tutti da 100 (al massimo) a 0 (per niente)
struct Bisogni {
  float nutrimento;
  float socialita;
  float energia;
  float umore;
  float salute;          // media dei 4 bisogni
};

// Messaggio radio di Unisono: ogni stella lo manda a tutti quelli vicini (broadcast).
// "packed" = i campi stanno attaccati, senza spazi vuoti, così ogni dispositivo lo legge uguale.
struct __attribute__((packed)) MessaggioUnisono {
  char firma[4];         // "UNIS": serve a riconoscere i messaggi delle nostre stelle
  uint8_t versione;      // cambia se un giorno cambia la forma del messaggio
  char nome[10];         // nome della stella ("Sirio", "Vega", ...)
  uint16_t colore;       // colore della stella adesso (RGB565)
  uint8_t punte;         // numero di punte
  float vita;            // larghezza fra le punte (come STELLA_VITA)
  float affilatura;      // come STELLA_AFFILATURA
  uint8_t disponibile;   // 1 = è in salute e può entrare in Unisono
  uint32_t contatore;    // quanti messaggi ha mandato (serve a riconoscere un riavvio)
  uint32_t accesaDaMs;   // da quanti ms è accesa: il suo orologio, per andare a tempo col "direttore"
  char ritmo[32];        // il suo ritmo di 0 e 1 (lungo ORCHESTRA_PASSI = 32), così le altre la illuminano a tempo
  uint32_t attesaDaMs;   // quando (sul suo orologio) è iniziata la sua attesa di Unisono (0 = non è in Unisono): serve a partire insieme
  uint8_t esplosa;       // 1 = la stella è esplosa e aspetta l'invito per rinascere (logica_esplosione.ino)
};

// Una stella vicina sentita dalla radio
struct StellaVicina {
  uint8_t mac[6];        // indirizzo della sua radio (come una targa)
  char nome[10];
  uint16_t colore;
  uint8_t punte;
  float vita, affilatura;
  bool disponibile;
  int rssi;             // forza dell'ultimo segnale (-40 = attaccati, -90 = lontanissimi)
  int conferme;          // messaggi forti di fila (sopra UNISONO_RSSI_SOGLIA)
  uint32_t ultimoMs;     // quando è arrivato l'ultimo messaggio (millis)
  uint32_t confermataMs; // quando ha raggiunto UNISONO_CONFERME (0 = non ancora)
  int32_t differenzaMs;  // quanto il suo orologio è avanti rispetto al nostro, in ms
  char ritmo[32];        // il suo ritmo di 0 e 1
  uint32_t attesaDaMs;   // quando (sul suo orologio) è iniziata la sua attesa di Unisono (0 = non è in Unisono)
  bool esplosa;          // è esplosa: con lei Unisono diventa l'assolo (logica_unisono_solista.ino)
};

// Una stella della galassia di Unisono (sentita dalla radio)
struct StellaGalassia {
  uint8_t mac[6];        // indirizzo della sua radio
  char nome[10];
  uint16_t colore;
  uint8_t punte;
  float vita, affilatura;
  uint32_t arrivoMs;     // quando si è aggiunta alla galassia
  float posto;           // dove sta adesso lungo il suo braccio (0 = inizio, 1 = la stella più lontana); si sposta piano quando ne arriva un'altra
  float luce;            // 1 = appena illuminata (suona, o ci passa il braccio di luce), 0 = normale
  char ritmo[32];        // il suo ritmo di 0 e 1
  bool esplosa;          // è esplosa: non si disegna e la propria stella suona da sola (logica_unisono_solista.ino)
  bool puntino;          // è una board con TestSincronia (Unisono di gruppo): si disegna come un puntino luminoso
};

// A che punto è Unisono
enum FaseUnisono { UNISONO_NO,           // vita normale: la stella chiama e aspetta di incontrarne un'altra
                   UNISONO_ATTESA,       // incontrata una stella: per UNISONO_ATTESA_S si aspetta se ne arrivano altre
                   UNISONO_ANIMAZIONE }; // la galassia, per UNISONO_DURATA_S

// A che punto è l'esplosione (logica_esplosione.ino)
enum FaseEsplosione { ESPLOSIONE_NO,            // vita normale (o il minuto di attesa a salute 0)
                      ESPLOSIONE_LAMPI,         // tutti i raggi si accendono e si spengono a caso, veloci
                      ESPLOSIONE_SPEGNIMENTO,   // i raggi spariscono 2-3 alla volta
                      ESPLOSIONE_LAMPO_BIANCO,  // l'onda bianca dal centro, il bianco fermo e il ritorno dello sfondo
                      ESPLOSIONE_SPARITA,       // la stella non c'è più: resta solo lo sfondo, aspetta l'invito di Unisono
                      ESPLOSIONE_RINASCITA };   // dopo Unisono: prima il nucleo, poi i raggi

enum Schermata { HOME, ANIMAZIONE_COSTELLAZIONE, MENU, UNISONO, MENU_SINISTRA, UNISONO_GRUPPO, GIOCO };
enum ZonaLuce { LUCE_OMBRA, LUCE_PENOMBRA, LUCE_NATURALE, LUCE_PIENA };   // quanta luce sente il sensore, dalla meno alla più forte (logica_umore.ino)
enum ModalitaOrario { ORARIO_AUTOMATICO, ORARIO_GIORNO, ORARIO_NOTTE };   // giorno e notte: dall'orologio / sempre giorno / sempre notte (per le prove, dal menu)
enum TastoMenu { TASTO_NESSUNO, TASTO_VOLUME_MENO, TASTO_VOLUME_PIU, TASTO_STELLE_MENO, TASTO_STELLE_PIU };   // i tasti del menu delle impostazioni

// Comportamenti che si possono scegliere in config_sirio.h / config_vega.h (e scambiare fra le due stelle)
enum TipoAscolto  { ASCOLTO_PALLINO, ASCOLTO_RAGGI };        // voce: la stella diventa un pallino / i raggi si allungano fino ai bordi
enum TipoCrescita { CRESCITA_TRATTI, CRESCITA_CONTINUA };    // carezza: cresce a tratti / cresce di continuo
enum TipoOrbita   { ORBITA_OTTO, ORBITA_CASUALE };           // movimento: disegna un 8 / orbite casuali con profondità
enum TipoFesta    { FESTA_SALTI_BORDO, FESTA_RIMBALZI };     // energia al 100%: salti lungo il bordo / rimbalzi fra alto e basso
enum TipoScossa   { SCOSSA_NESSUNA, SCOSSA_RIMBALZA, SCOSSA_PARABOLE };   // mentre si scuote: niente / rimbalza (Vega) / parabole lente (Sirio), seguendo l'inclinazione (logica_scossa.ino)
enum TipoStatoProprio { PROPRIO_NESSUNO, PROPRIO_VEGA, PROPRIO_SIRIO };   // salute alta: nessuna animazione propria / gira come una trottola e scivola via (Vega) / si guarda intorno (Sirio)
enum AnimazioneSirio { SIRIO_GUARDA, SIRIO_ILLUMINA, SIRIO_COMPAGNA };   // stato proprio di Sirio: "si guarda intorno" / "illumina lo schermo" (logica_sirio.ino) / "Sirio e la sua compagna" (logica_sirio_compagna.ino)
enum AnimazioneVega { VEGA_TROTTOLA, VEGA_POLARE, VEGA_DISCO };   // stato proprio di Vega: gira come una trottola con la scia (logica_vega.ino) / "futura stella polare" (logica_vega_polare.ino) / "il disco di polvere" (logica_vega_disco.ino)
enum FaseGioco { GIOCO_NO, GIOCO_RICHIESTA, GIOCO_IN_CORSO };   // niente / la stella chiede di giocare / si gioca (logica_gioco.ino)
enum TipoGioco { GIOCO_NASCONDINO, GIOCO_PERCORSO };   // il gioco di Sirio (cercarla nel cielo) / di Vega (rifare il percorso)
enum FaseNascondino { NASCONDINO_SCIVOLA, NASCONDINO_CERCA, NASCONDINO_TROVATA };
enum FasePercorso { PERCORSO_PREPARA, PERCORSO_MOSTRA, PERCORSO_TOCCA, PERCORSO_ERRORE, PERCORSO_BRAVO, PERCORSO_FINE };
enum TipoMusica   { MUSICA_RITMO, MUSICA_TRIOON };           // Unisono: il vecchio ritmo di 0 e 1 / Trioon I (vega_song.h e sirio_song.h)

// Come si disegna la stella: a puntini (quella di sempre), a puntini fitti (più puntini, più piccoli) o a raggi di puntini. Ora la stella è sempre a raggi (stileStella in dati.h).
enum StileStella { STILE_PUNTINI, STILE_FITTO, STILE_RAGGI, STILI_NUMERO };   // STILI_NUMERO = quante versioni ci sono (va sempre per ultimo)

// Il carattere della versione a raggi di una stella (i numeri sono in config_stella.h: RAGGI_SIRIO, RAGGI_VEGA)
struct CarattereRaggi {
  int   numero;          // quanti raggi
  float addensamento;    // quanto si raccolgono verso le punte (0 = tutti alla stessa distanza)
  float giroGradiS;      // gradi al secondo intorno al nucleo (positivo = antiorario, negativo = orario)
  float lunghezza;       // lunghezza rispetto al raggio della stella
  float nucleo;          // grandezza del nucleo rispetto al centro della stella a puntini
};

// ---------------------------------------------------------------- Unisono di gruppo (radio_gruppo.ino)
// A che punto è l'unisono di gruppo per questa stella
enum FaseGruppo { GRUPPO_LIBERO,      // non è in nessun gruppo
                  GRUPPO_RACCOLTA,    // ha invitato o accettato: si aspetta che ci siano almeno GRUPPO_MINIMO stelle
                  GRUPPO_IN_CORSO };  // il gruppo suona, con l'orologio comune, fino alla fine della durata

// I pacchetti del gruppo (come in riferimenti/TestSincronia). "packed": i campi stanno attaccati, senza byte
// vuoti in mezzo, così la struct è esattamente il pacchetto che viaggia nella radio.
// L'intestazione è uguale per tutti: id e seq insieme riconoscono un pacchetto già visto (anche se inoltrato)
struct __attribute__((packed)) IntestazioneGruppo { uint16_t firma; uint8_t versione, tipo, id; uint16_t seq; };
// ANNUNCIO: "ci sono, sono in questo gruppo e ho questo aspetto" (ogni secondo, solo da chi è in un gruppo).
// L'aspetto serve a disegnare le altre stelle nella galassia; sirio = 1 per Sirio, 0 per Vega (serve ai raggi)
struct __attribute__((packed)) AnnuncioGruppo { IntestazioneGruppo h; uint16_t sessione; uint16_t colore; uint8_t punte, sirio; float vita, affilatura; };

// Come appare un'altra stella del gruppo (dall'ultimo annuncio)
struct AspettoGruppo { uint16_t colore; uint8_t punte; bool sirio; float vita, affilatura; bool test; };   // test = board con TestSincronia (niente aspetto: nella galassia è un puntino)
// INVITO: "sto raccogliendo un gruppo, chi vuole venire?" (ogni secondo, dall'origine, durante la raccolta)
struct __attribute__((packed)) InvitoGruppo { IntestazioneGruppo h; uint16_t sessione; uint8_t origine, stelle; };
// SYNC: l'orologio comune. trascorso = ms passati dall'inizio della musica nell'orologio di chi lo manda
// (negativo prima della partenza). hop = quante volte è stato inoltrato
struct __attribute__((packed)) SyncGruppo { IntestazioneGruppo h; uint16_t sessione; uint8_t origine, hop; int32_t trascorso; uint16_t durataS; };
// FINE: "il gruppo è finito" (motivo 1 = durata raggiunta, 2 = raccolta scaduta senza abbastanza stelle)
struct __attribute__((packed)) FineGruppo { IntestazioneGruppo h; uint16_t sessione; uint8_t motivo; };

// Un pacchetto arrivato, con l'istante d'arrivo in microsecondi e l'id di chi l'ha trasmesso
struct ArrivoGruppo { uint8_t dati[24]; int lunghezza; int64_t tempoUs; uint8_t da; };

// I pacchetti di riferimenti/TestSincronia (ponte, radio_testsincronia.ino): stessa forma byte per byte del suo codice,
// altrimenti le board con TestSincronia non li capirebbero. L'intestazione ha un byte in più (specie) rispetto a quella del gruppo
struct __attribute__((packed)) IntestazioneTest { uint16_t firma; uint8_t versione, tipo, specie, id; uint16_t seq; };
// ANNUNCIO (tipo 1): "ci sono, e sono in questa sessione" (sessione 0 = libera). Gli altri campi restano a zero
struct __attribute__((packed)) AnnuncioTest { IntestazioneTest h; uint8_t stato, bisogni[5], flag, generazione; uint16_t sessione; };
// SYNC (tipo 3): l'orologio. trascorso = ms dall'inizio della sessione (mai negativo); durata in secondi
struct __attribute__((packed)) SyncTest { IntestazioneTest h; uint16_t sessione; uint8_t origine, hop, bpm, griglia, scala, tonica; uint32_t trascorso; uint16_t durata; };
// FINE (tipo 5): la sessione è finita
struct __attribute__((packed)) FineTest { IntestazioneTest h; uint16_t sessione; uint8_t motivo, riservato; };
