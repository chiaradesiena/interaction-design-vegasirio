// =====================================================================
//  CONFIGURAZIONE — UNISONO: radio, galassia, bracci, braccio di luce, orchestra, Trioon
//  Numeri da tarare, uguali per Sirio e Vega (quelli diversi stanno in config_sirio.h e config_vega.h).
// =====================================================================
#pragma once

// Unisono — radio (ESP-NOW): le stelle si chiamano e capiscono chi è vicino
const float UNISONO_CHIAMATA_S = 20;             // ogni quanti secondi la stella manda la sua richiesta di unisono (più basso = si trovano prima)
const uint32_t UNISONO_VERIFICA_MS = 1000;       // quando sente una stella vicina, si chiamano più spesso: ogni tanti ms (più basso = si confermano prima)
const int   UNISONO_RSSI_SOGLIA = -60;           // forza minima del segnale per dire "vicina" (-40 = attaccati, -90 = lontanissimi; più vicino a 0 = bisogna stare più vicini)
const int   UNISONO_CONFERME = 3;                // quanti messaggi forti di fila servono per dire "vicina" (più alto = più sicuro ma più lento)
const float UNISONO_SILENZIO_MAX_S = 45;         // se una stella tace per tanti secondi, la si considera andata via (deve restare più alto di UNISONO_CHIAMATA_S)
const float UNISONO_ATTESA_S = 10;               // dopo l'incontro si aspetta tanto, in secondi, per vedere se arrivano altre stelle
const float UNISONO_SALUTE_MINIMA = 20;          // la stella è "in salute" (disponibile per Unisono) da questa salute in su (0-100)
const int   UNISONO_MAX_STELLE = 8;              // quante stelle vicine si possono ricordare insieme
const uint8_t UNISONO_CANALE_RADIO = 1;          // canale radio: deve essere uguale su tutti i dispositivi (1-13)
const uint8_t UNISONO_VERSIONE_MESSAGGIO = 3;    // non va tarato: cambia solo se cambia la forma del messaggio (3 = dice anche se la stella è esplosa; le due board devono avere lo stesso numero)

// Unisono — lo stato: attesa di UNISONO_ATTESA_S, galassia per UNISONO_DURATA_S, poi socialità al 100% e pausa
const float UNISONO_DURATA_S = 34;               // secondi di animazione della galassia (dopo l'attesa); Trioon dura circa 32,7 s e deve starci dentro (insieme a ORCHESTRA_FINE_PRIMA_S)
const float UNISONO_PAUSA_DOPO_S = 300;          // secondi dopo la fine di Unisono prima di poterci rientrare (300 = 5 minuti; per le prove si può abbassare, es. 30)
const float UNISONO_ARRIVO_S = 1.5;              // secondi che una stella impiega ad arrivare dal bordo al suo posto (e a ripartire alla fine)
const float UNISONO_GRANDEZZA_PROPRIA = 0.5;     // grandezza della propria stella al centro, rispetto al normale (0.5 = metà)
const float UNISONO_GRANDEZZA_ALTRE = 0.3;       // grandezza delle altre stelle, rispetto a STELLA_RAGGIO (0.3 = 30%)
const int   UNISONO_PASSO_GRIGLIA = 4;           // px fra i puntini delle altre stelle (più basso = più dettaglio)
const int   UNISONO_PASSO_MINIMO = 4;            // px: la propria stella, rimpicciolendo, rende i puntini più fitti fino a qui
const float UNISONO_DISTANZA_ARRIVO_PX = 230;    // da quanto lontano arrivano (fuori dallo schermo), scivolando lungo il braccio, in px
const float UNISONO_GIRO_S = 30;                 // secondi per un giro completo della galassia (più alto = più lento; negativo = al contrario)
const float UNISONO_VELOCITA_POSTO = 2;          // quanto in fretta le stelle si spostano per fare spazio a una nuova (più alto = più rapido)

// Unisono — i bracci della spirale: righe di puntini grigi che partono dalla propria stella e si avvolgono.
// Le altre stelle stanno sui bracci, a turno (la prima sul primo braccio, la seconda sul secondo, ...)
const int   UNISONO_BRACCI = 2;                  // quanti bracci ha la spirale
const float UNISONO_RAGGIO_INTERNO_PX = 28;      // dove iniziano i bracci, in px dal centro
const float UNISONO_RAGGIO_STELLE_MAX_PX = 110;  // la stella più lontana su un braccio sta a tanti px dal centro
const float UNISONO_RAGGIO_BRACCI_PX = 170;      // fin dove si disegnano i bracci, in px dal centro (oltre 160 escono dallo schermo)
const float UNISONO_AVVOLGIMENTO = 2.5;          // quanto si avvolge un braccio fra RAGGIO_INTERNO e RAGGIO_STELLE_MAX, in radianti (più alto = spirale più stretta; negativo = al contrario)
const float UNISONO_BRACCIO_PASSO_PX = 6;        // px fra un puntino e l'altro del braccio (più basso = braccio più pieno, ma più lento da disegnare)
const float UNISONO_BRACCIO_LUCE = 0.55;         // luminosità dei puntini vicino al centro (0-1); verso l'esterno si spengono piano

// Unisono — il braccio di luce: una riga di luce che gira dal centro e, passando, illumina le stelle
const bool  UNISONO_LUCE_ACCENDE_STELLE = false; // true = anche il braccio di luce, passando, illumina le stelle; false = le stelle si illuminano solo quando suonano
const float UNISONO_LUCE_LUNGHEZZA_PX = 160;     // quanto è lungo, in px dal centro
const float UNISONO_LUCE_PASSO_PX = 5;           // px fra un puntino e l'altro della luce
const int   UNISONO_LUCE_SCIA = 6;               // quante righe più deboli lascia dietro di sé (0 = nessuna scia)
const float UNISONO_LUCE_SCIA_GRADI = 4;         // gradi fra una riga della scia e la successiva (più alto = scia più larga)
const float UNISONO_LUCE_FORZA = 0.8;            // luminosità della riga principale (0-1)
const float UNISONO_LUCE_SPEGNIMENTO_S = 0.8;    // secondi in cui una stella illuminata torna normale (più alto = resta accesa di più)
const float UNISONO_LUCE_CRESCITA = 0.5;         // quanto cresce una stella illuminata (0.5 = 50% più grande)
const float UNISONO_LUCE_BIANCO = 0.6;           // quanto diventa bianca una stella illuminata (0 = resta del suo colore, 1 = bianca)

// Unisono — l'altoparlante durante l'orchestra
const int   ORCHESTRA_CANALE_MIO = 0;            // non va tarato: canale dell'altoparlante (0-7) per la propria voce
const uint8_t ORCHESTRA_VOLUME_MIO = 255;        // volume della propria voce (0-255), rispetto al volume scelto nel menu

// Unisono — l'orchestra: tutte le stelle vanno a tempo con un "direttore" (la stella con l'indirizzo radio più basso).
// Ogni dispositivo suona solo la voce della propria stella (l'altoparlante fa una nota alla volta): l'orchestra nasce nella stanza
const int   ORCHESTRA_PASSI = 32;                // non va tarato: caselle di un ritmo (i ritmi in config_sirio.h / config_vega.h sono lunghi così)
const uint32_t ORCHESTRA_PASSO_MS = 125;         // durata di una casella del ritmo, in ms (125 x 32 = una battuta di 4 s = un giro del braccio di luce; più alto = musica più lenta)
const float ORCHESTRA_FINE_PRIMA_S = 1;          // l'orchestra smette tanti secondi prima della fine della galassia, mentre le stelle ripartono

// Unisono — Trioon (con MUSICA_TIPO = MUSICA_TRIOON): ogni stella suona la sua parte (vega_song.h / sirio_song.h) dall'inizio della galassia,
// con i volumi scritti nei file (uguali per le due stelle) e il timbro TRIOON_ONDA di config_sirio.h / config_vega.h
// Unisono — assolo (logica_unisono_solista.ino): quando l'altra stella è esplosa, la stella viva suona da sola,
// anche la parte dell'altra, e al posto dei bracci c'è un'orbita che pulsa a ogni nota
const float SOLISTA_ORBITA_RAGGIO_PX = 75;       // raggio dell'orbita, in px dal centro (oltre 120 esce dallo schermo in alto e in basso)
const float SOLISTA_ORBITA_PULSAZIONE = 0.15;    // quanto si allarga a ogni nota (0.15 = 15% più grande; 0 = non si muove)
const float SOLISTA_ORBITA_LUCE = 0.35;          // luce dei puntini fra una nota e l'altra (0-1); a ogni nota arrivano al bianco
const float SOLISTA_ORBITA_PASSO_PX = 6;         // px fra un puntino e l'altro (più basso = orbita più piena)
const int   SOLISTA_ORBITA_PUNTINO_PX = 1;       // raggio di ogni puntino in px (0 = un pixel, 1 = largo 3 px)
const float SOLISTA_VOLUME_ALTRA = 1.0;          // volume della parte dell'altra stella rispetto alla propria (0-1; più basso = si sente di più la propria)
const int   TRIOON_CANALE_GLITCH = 7;            // non va tarato: nei file del brano il canale 7 sono i "glitch" (colpi brevi); con questi le stelle non si illuminano

// Unisono di gruppo — orbite (logica_orbite_gruppo.ino): niente bracci; ogni stella piccola gira intorno alla propria
// su un'ellisse sua, un po' inclinata. Le orbite più vicine al centro girano più veloci (come i pianeti)
const float GRUPPO_ORBITA_RAGGIO_MIN_PX = 75;    // larghezza (metà) dell'orbita più vicina al centro, in px
const float GRUPPO_ORBITA_RAGGIO_MAX_PX = 140;   // larghezza (metà) dell'orbita più lontana, in px (oltre 140 le stelle toccano il bordo dello schermo)
const float GRUPPO_ORBITA_SCHIACCIAMENTO = 0.65; // altezza delle orbite rispetto alla larghezza (1 = cerchi; più basso = ellissi più schiacciate, che stanno meglio nello schermo)
const float GRUPPO_ORBITA_INCLINAZIONE_GRADI = 20;   // ogni orbita è storta a caso fra -tanti e +tanti gradi (0 = tutte orizzontali)
const float GRUPPO_ORBITA_VELOCITA_MIN_GRADI_S = 8;  // velocità dell'orbita più lontana, in gradi al secondo (più alto = più veloce)
const float GRUPPO_ORBITA_VELOCITA_MAX_GRADI_S = 25; // velocità dell'orbita più vicina, in gradi al secondo
const float GRUPPO_ORBITA_VERSO = 1;             // 1 = girano in senso antiorario, -1 = orario

// Unisono di gruppo — quando una stella suona (logica_onde_gruppo.ino): pulsa una volta, come una molla, e lancia
// un'onda: un cerchio di puntini nel suo colore che si allarga e svanisce; le stelle che l'onda tocca si illuminano appena.
// Vale anche per la propria stella al centro; nel gruppo le stelle non si ingrandiscono più né diventano bianche.
const float GRUPPO_PULSA_FORZA = 0.5;            // quanto si gonfia la stella che suona (0.5 = circa 30% più grande; 0 = non pulsa)
const float GRUPPO_PULSA_FREQUENZA = 3;          // rapidità del battito, in oscillazioni al secondo (più alto = battito più rapido e secco)
const float GRUPPO_PULSA_SMORZAMENTO = 0.35;     // come si ferma (1 = senza rimbalzo, più basso = si gonfia e sgonfia più volte)
const float GRUPPO_ONDA_VELOCITA_PX_S = 120;     // quanto in fretta si allarga l'onda, in px al secondo
const float GRUPPO_ONDA_DURATA_S = 1.5;          // dopo quanti secondi l'onda è svanita del tutto (con la velocità decide fin dove arriva: 120 x 1.5 = 180 px)
const float GRUPPO_ONDA_LUCE = 0.8;              // luce dei puntini quando l'onda parte (0 = invisibile, 1 = colore pieno); poi si spegne piano
const float GRUPPO_ONDA_PASSO_PX = 8;            // px fra un puntino e l'altro dell'onda (più basso = cerchio più pieno, ma più lento da disegnare)
const int   GRUPPO_ONDA_PUNTINO_PX = 1;          // raggio di ogni puntino dell'onda, in px (0 = un pixel, 1 = largo 3 px)
const float GRUPPO_TOCCO_LUCE = 0.35;            // quanto diventa chiara una stella quando l'onda la tocca (0 = niente, 1 = bianca)
const float GRUPPO_TOCCO_SPEGNIMENTO_S = 0.5;    // secondi in cui la stella toccata torna normale
const int   GRUPPO_ONDA_MAX = 8;                 // non va tarato: quante onde possono esserci insieme (se sono troppe, la più vecchia sparisce)
const int   GRUPPO_ONDA_PUNTINI_MAX = 140;       // non va tarato: puntini al massimo per ogni onda

// Unisono di gruppo — radio (radio_gruppo.ino): l'orologio comune di riferimenti/TestSincronia
const int   GRUPPO_MINIMO = 3;                   // quante board servono (compresa chi invita, contando anche quelle con TestSincronia) perché il gruppo parta
const float GRUPPO_ATTESA_MAX_S = 30;            // secondi di raccolta: se intanto non si arriva a GRUPPO_MINIMO, l'invito scade
const float GRUPPO_DURATA_S = 64;                // secondi di musica del gruppo (64 = 3 giri interi della melodia a 90 bpm, così finisce a fine giro; la specifica dice 180)
const float GRUPPO_RIPOSO_S = 30;                // secondi dopo la fine in cui non si invita e non si accetta
const uint32_t GRUPPO_PARTENZA_MS = 3000;        // ms fra "siamo abbastanza" e la prima nota: tutti ricevono l'orologio prima che inizi
const uint32_t GRUPPO_RESIDUA_MIN_MS = 10000;    // ms: se al gruppo in corso ne mancano meno di tanti, non si entra più
const float GRUPPO_BPM = 90;                     // battiti al minuto della musica del gruppo
const int   GRUPPO_GRIGLIA = 4;                  // passi per battito (4 = sedicesimi; a 90 bpm un passo dura 167 ms)
const bool  GRUPPO_CLIC_PROVA = false;           // true = un clic a ogni battito (acuto sul primo della battuta): serve a sentire se le board vanno a tempo
const uint32_t GRUPPO_OGNI_ANNUNCIO_MS = 1000;   // ogni quanti ms una stella in gruppo dice "ci sono"
const uint32_t GRUPPO_OGNI_INVITO_MS = 1000;     // ogni quanti ms l'origine ripete l'invito durante la raccolta
const uint32_t GRUPPO_OGNI_SYNC_MS = 2000;       // ogni quanti ms l'origine manda l'orologio
const uint32_t GRUPPO_VIVA_MS = 3000;            // una stella che non si annuncia da tanti ms non conta più nel gruppo
const uint32_t GRUPPO_INVITO_VALIDO_MS = 3000;   // per quanti ms dopo l'ultimo invito sentito lo si può ancora accettare
const uint32_t GRUPPO_SILENZIO_ELEZIONE_MS = 6000;   // origine muta da tanti ms durante la musica: l'id più basso prende l'orologio
const int   GRUPPO_HOP_MAX = 2;                  // quante volte al massimo si inoltra l'orologio (arriva anche a chi non sente l'origine)
const uint32_t GRUPPO_RITARDO_INOLTRO_MIN_MS = 50, GRUPPO_RITARDO_INOLTRO_MAX_MS = 300;   // l'inoltro aspetta un tempo a caso fra questi due, così non si coprono
const float GRUPPO_CORREZIONE_MS_AL_S = 10;      // al massimo tanti ms di correzione dell'orologio per ogni secondo (più alto = si riallinea prima ma a scatti)
const float GRUPPO_SALTO_MS = 150;               // oltre questo errore l'orologio si corregge subito, in un colpo
const float GRUPPO_LATENZA_MS = 2;               // ms stimati che un pacchetto passa in aria (non serve cambiarlo)
const uint16_t GRUPPO_FIRMA = 0x5747;            // non va tarato: riconosce i pacchetti del gruppo (diversa da Test Sincronia, così non si mescolano)
const uint8_t GRUPPO_VERSIONE = 2;               // non va tarato: cambia solo se cambia la forma dei pacchetti (2 = annuncio con l'aspetto della stella)
const float GRUPPO_CLIC_HZ = 880;                // nota del clic di prova sui battiti (più alto = più acuto)
const float GRUPPO_CLIC_ACUTO_HZ = 1760;         // nota del clic sul primo battito della battuta
const uint32_t GRUPPO_CLIC_MS = 40;              // durata del clic di prova, in ms

// Unisono di gruppo — ponte verso le board con TestSincronia (radio_testsincronia.ino): parlano un'altra "lingua" radio,
// e la stella che tiene l'orologio parla anche quella. Le board TestSincronia libere entrano da sole appena sentono l'orologio
const bool  PONTE_TEST_ACCESO = true;            // false = la stella non parla con le board TestSincronia (il gruppo è fatto solo di stelle)
const int   PONTE_BATTITI_PER_BATTUTA = 4;       // non va tarato: TestSincronia fa il lampo giallo ogni 4 battiti; la musica parte a battute intere, così i lampi cadono a tempo
const uint16_t PONTE_FIRMA = 0xC7EA;             // non va tarato: la firma dei pacchetti di TestSincronia (MAGIC nel suo codice)
const uint8_t PONTE_VERSIONE = 1;                // non va tarato: la versione del protocollo di TestSincronia
const uint8_t PONTE_SPECIE_STELLA = 1;           // non va tarato: le stelle si firmano "specie 1" (TestSincronia usa 0), così fra stelle non si scambiano per board TestSincronia
const uint8_t PONTE_TONICA = 60;                // non va tarato: nota di base scritta nell'orologio (60 = Do; TestSincronia la riceve ma non la usa)
const int   PUNTINO_TEST_RAGGIO_PX = 3;          // raggio del puntino di una board TestSincronia nella galassia, in px (più alto = puntino più grande)
const float PUNTINO_TEST_LUCE = 0.55;            // luminosità del puntino quando non suona (0-1; più basso = più spento)
const float PUNTINO_TEST_CRESCITA = 0.8;         // quanto si gonfia il puntino quando suona la sua nota (0 = non cambia, 1 = raggio doppio)

// Unisono di gruppo — invito sulla stella (logica_invito_gruppo.ino): in basso compare "Accettare l'invito?", un tocco sulla stella accetta
const float INVITO_TOCCO_MARGINE = 1.3;          // zona sensibile al tocco rispetto al raggio della stella (1 = solo la stella, più alto = più facile)
const int   INVITO_TESTO_Y = 222;                // px dal bordo alto, altezza della scritta (ferma in basso; lo schermo è alto 240)
const int   INVITO_TESTO_GRANDEZZA = 1;          // grandezza della scritta (1 = piccola, 2 = doppia)

// Unisono di gruppo — melodia (logica_melodia_frigia.ino): scala frigia di Do. Le note della melodia passano da una stella
// all'altra: ogni nota va a una board estratta a sorte, e la board che suona si illumina. Il tempo è GRUPPO_BPM.
// Melodia e ritmo del glitch: da "Aurora" di Alva Noto & Ryuichi Sakamoto (album "Insen", 2005).
const float SCALA_FRIGIA_HZ[7] = { 523.25, 554.37, 622.25, 698.46, 783.99, 830.61, 932.33 };   // Do, Re bemolle, Mi bemolle, Fa, Sol, La bemolle, Si bemolle (Hz, un'ottava sopra la centrale: si sente meglio sull'altoparlante)
// La melodia: un numero per nota, 0 = Do, 1 = Re bemolle ... 6 = Si bemolle, 7 = Do un'ottava sopra, 8 = Re bemolle sopra...; -1 = pausa.
// Ogni numero dura MELODIA_PASSI_PER_NOTA passi; finita la melodia si ricomincia. Si può riscrivere liberamente (anche più lunga).
// Un giro = 8 battute da 8 ottavi (21,3 s a 90 bpm); ogni nota ha la sua "eco" un quarto dopo, che rimbalza su un'altra board
const int8_t MELODIA_FRIGIA[] = {
   7, -1,  7, -1,  6, -1,  6, -1,     // Do . Do . Sib . Sib .
   5, -1,  5, -1, -1, -1, -1, -1,     // Lab . Lab . . . . .
   3, -1,  3, -1,  4, -1,  4, -1,     // Fa . Fa . Sol . Sol .
   7, -1,  7, -1,  2, -1,  2, -1,     // Do . Do . Mib . Mib .
   6, -1,  6, -1,  5, -1,  5, -1,     // Sib . Sib . Lab . Lab .
   7, -1,  7, -1, -1, -1, -1, -1,     // Do . Do . . . . .
   3, -1,  3, -1,  1, -1,  1, -1,     // Fa . Fa . Reb . Reb .
   2, -1,  2, -1,  5, -1,  5, -1 };   // Mib . Mib . Lab . Lab .
const int   MELODIA_LUNGHEZZA = sizeof(MELODIA_FRIGIA) / sizeof(MELODIA_FRIGIA[0]);   // non va tarato: si conta da solo
const int   MELODIA_PASSI_PER_NOTA = 2;          // passi (sedicesimi) per ogni nota: 2 = ottavi, 4 = quarti (più alto = melodia più lenta)
const uint32_t MELODIA_NOTA_MS = 180;            // durata di ogni nota suonata, in ms (più basso = note più staccate, più silenzio fra l'una e l'altra)
const uint8_t MELODIA_VOLUME = 255;              // volume della melodia (0-255), rispetto al volume scelto nel menu
const float MELODIA_FINE_PRIMA_S = 0.6;          // melodia e glitch smettono tanti secondi prima della fine, mentre le stelle ripartono (fino a 0.6 l'ultima nota del giro si sente ancora)
const uint32_t GRUPPO_DOPPIO_TOCCO_MS = 400;     // due tocchi sulla stella entro tanti ms = uscire dall'Unisono di gruppo (più alto = più facile, ma anche per sbaglio)

// Unisono di coppia — uscita con due tocchi al centro dello schermo, durante la galassia (logica_uscita_coppia.ino)
const uint32_t USCITA_COPPIA_DOPPIO_TOCCO_MS = 400;   // due tocchi entro tanti ms = uscire dall'Unisono di coppia (più alto = più facile, ma anche per sbaglio)
const float USCITA_COPPIA_RAGGIO_PX = 60;             // raggio della zona al centro dello schermo che conta per il tocco, in px (più alto = zona più larga; lo schermo è 320x240)

// Unisono di gruppo — glitch di sottofondo (logica_glitch_gruppo.ino): click e impulsi brevi sempre accesi sotto la melodia,
// a botta e risposta: le Vega suonano i passi pari, le Sirio i dispari (una sola a turno se ce n'è più d'una);
// se nel gruppo c'è una sola stella suona lei tutti i passi. Le board TestSincronia non suonano glitch.
// Le altezze dei suoni sono diverse per Sirio e Vega (GLITCH_CLICK_HZ, GLITCH_IMPULSO_HZ in config_sirio.h / config_vega.h)
const bool  GLITCH_ACCESO = false;               // true = si sentono anche i click; false = spenti (il sottofondo è la base di base_gruppo.h)
const int   GLITCH_NIENTE = 0, GLITCH_CLICK = 1, GLITCH_IMPULSO = 2, GLITCH_CLICK_DEBOLE = 3;   // non va tarato: i codici usati nel ritmo qui sotto
const uint8_t GLITCH_RITMO[] = {                 // un codice per passo (sedicesimo); finito il ritmo si ricomincia. Si può riscrivere
  2, 1, 1, 0,  2, 1, 2, 0,  2, 0, 1, 0,  2, 0, 2, 0,     // battuta A
  1, 0, 1, 3,  1, 0, 1, 1,  2, 0, 2, 0,  2, 0, 1, 3 };   // battuta B
const int   GLITCH_LUNGHEZZA = sizeof(GLITCH_RITMO) / sizeof(GLITCH_RITMO[0]);   // non va tarato: si conta da solo
const int   GLITCH_CANALE = 7;                   // canale dell'altoparlante (0-7) solo per il glitch: così un click non interrompe la nota della melodia (canale 0)
const uint32_t GLITCH_CLICK_MS = 15;             // durata del click, in ms (più alto = click più "pieno")
const uint32_t GLITCH_IMPULSO_MS = 40;           // durata dell'impulso, in ms
const uint32_t GLITCH_CLICK_DEBOLE_MS = 10;      // durata del click debole, in ms
const uint8_t GLITCH_VOLUME = 100;               // volume del glitch (0-255; 100 = circa il 40% della melodia): più alto = sottofondo più presente
const float GLITCH_DEBOLE_FRAZIONE = 0.5;        // volume del click debole rispetto a GLITCH_VOLUME (0-1; 0.5 = metà)

// Unisono di gruppo — base sonora (logica_base_gruppo.ino): l'audio di base_gruppo.h, suonato da tutte le stelle insieme sotto la melodia
const uint8_t BASE_GRUPPO_VOLUME = 220;          // volume della base (0-255), rispetto al volume scelto nel menu (più alto = base più presente; la melodia è MELODIA_VOLUME)
const float BASE_GRUPPO_SFUMATURA_S = 2;         // negli ultimi secondi la base si abbassa piano fino al silenzio (più alto = sfuma prima e più dolcemente)
const int   BASE_GRUPPO_CANALE = 1;              // non va tarato: canale dell'altoparlante (0-7) solo per la base (0 = melodia, 7 = glitch)
const float BASE_GRUPPO_RIALLINEA_MS = 80;       // se l'orologio comune si sposta di tanti ms, la base riparte dal punto giusto (più basso = più precisa, ma può fare piccoli salti)
