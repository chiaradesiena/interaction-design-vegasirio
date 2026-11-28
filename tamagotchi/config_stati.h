// =====================================================================
//  CONFIGURAZIONE — COMPORTAMENTI E STATI DELLA STELLA: ascolto, movimento, festa, stato proprio, malata
//  Numeri da tarare, uguali per Sirio e Vega (quelli diversi stanno in config_sirio.h e config_vega.h).
// =====================================================================
#pragma once

// Feedback di ascolto: si sceglie con ASCOLTO_TIPO in config_sirio.h / config_vega.h
// ASCOLTO_PALLINO (nato per Sirio): mentre qualcuno parla la stella diventa un pallino fatto di puntini (halftone)
const float SIRIO_ASCOLTO_RAGGIO_PX = 30;       // raggio del pallino durante l'ascolto, in px (più alto = pallino più grande; 64 = grande quanto la stella)
// ASCOLTO_RAGGI (nato per Vega): mentre qualcuno parla il nucleo resta uguale e i raggi si allungano fino ai bordi dello schermo
const float VEGA_ASCOLTO_RAGGIO_PX = 200;       // lunghezza dei raggi durante l'ascolto, in px (200 = arrivano agli angoli dello schermo; 120 = solo ai lati corti; più alto = vanno oltre)
const float VEGA_ASCOLTO_RAGGIO_RAGGI_PX = 140;  // come sopra, ma per la versione a raggi (swipe): lunghezza dei raggi durante l'ascolto, in px (120 = si fermano al bordo sopra e sotto; più alto = vanno oltre)
const float ASCOLTO_VELOCITA_SALITA = 6;        // quanto in fretta la stella diventa pallino quando inizia la voce (più alto = più rapido, 6 = circa mezzo secondo)
const float ASCOLTO_VELOCITA_DISCESA = 2.5;     // quanto in fretta torna normale quando la voce finisce (più basso = ritorno più lento)

// Movimento attivo: si sceglie con ORBITA_TIPO in config_sirio.h / config_vega.h
// ORBITA_OTTO (nata per Sirio): orbita a 8 senza profondità
const float SIRIO_ORBITA_AMPIEZZA_X_PX = 60;   // larghezza dell'8, in px (più alto = 8 più largo)
const float SIRIO_ORBITA_AMPIEZZA_Y_PX = 30;   // altezza dell'8, in px
const float SIRIO_ORBITA_PERIODO_S = 12;       // secondi per disegnare un 8 completo (più alto = più lenta)
// ORBITA_CASUALE (nata per Vega): orbite casuali con profondità; la stella si rimpicciolisce quando si allontana e si ingrandisce quando si avvicina
const float VEGA_ORBITA_AMPIEZZA_X_PX = 50;    // quanto si sposta a destra e sinistra, in px (più alto = orbita più larga)
const float VEGA_ORBITA_AMPIEZZA_Y_PX = 35;    // quanto si sposta in alto e in basso, in px
const float VEGA_ORBITA_PERIODO_X_S = 13;      // secondi per un giro orizzontale (più alto = più lenta)
const float VEGA_ORBITA_PERIODO_Y_S = 17;      // secondi per un giro verticale (periodi diversi = percorso che non si ripete)
const float VEGA_ORBITA_PERIODO_Z_S = 11;      // secondi per un'andata e ritorno in profondità
const float VEGA_PROFONDITA = 0.25;            // quanto cambia la grandezza (0.25 = da 75% a 125%; 0 = nessuna profondità)
const float ORBITA_SECONDA_ONDA_PESO = 0.25;   // quanto conta la seconda oscillazione che rende l'orbita irregolare (0 = orbita regolare, 0.5 = molto irregolare)
const float ORBITA_SECONDA_ONDA_RAPPORTO = 0.618;   // durata della seconda oscillazione rispetto alla prima (non vicino a 1: si confonderebbe)
const float ORBITA_SECONDA_ONDA_FASE = 1.7;    // sfasamento della seconda oscillazione (radianti)
const float ORBITA_FASI[3] = { 0.0, 2.1, 4.2 };   // sfasamento di x, y e profondità, perché non vadano in sincrono

// Festa quando l'energia arriva al 100% scuotendo: percorso, poi torna al centro, sta ferma, riparte. Si sceglie con FESTA_TIPO
const float FESTA_RIARMO_SOGLIA = 90;          // dopo la festa l'energia deve scendere sotto questo valore prima che possa ripartire (0-100)
const float FESTA_FERMO_S = 3;                 // secondi in cui la stella resta ferma al centro dopo il percorso
// FESTA_SALTI_BORDO (nata per Sirio): percorre il bordo con salti lenti
const int   SIRIO_FESTA_GIRI = 3;              // quanti giri del bordo, in senso orario
const int   SIRIO_FESTA_SALTI_PER_GIRO = 3;    // in quanti salti si fa un giro
const float SIRIO_FESTA_SALTO_S = 0.8;         // durata di un salto in secondi (più alto = più lento e più "lunare")
const float SIRIO_FESTA_ALTEZZA_SALTO_PX = 40; // quanto si stacca dal bordo verso l'interno a metà salto, in px (gravità lunare = salti alti e lenti)
const float SIRIO_FESTA_MARGINE_PX = 30;       // distanza del centro della stella dal bordo dello schermo, in px
const float SIRIO_FESTA_TRANSIZIONE_S = 0.6;   // secondi per andare dal centro al bordo, e dal bordo al centro
// FESTA_RIMBALZI (nata per Vega): rimbalza dal bordo alto a quello basso
const int   VEGA_FESTA_RIMBALZI = 5;           // quante volte tocca un bordo (alto, basso, alto, ...)
const float VEGA_FESTA_VELOCITA_PX_S = 600;    // velocità del percorso in px al secondo (più alto = più veloce)
const float VEGA_FESTA_MARGINE_PX = 30;        // distanza del centro della stella dal bordo quando "rimbalza", in px (più basso = più vicino al bordo)

// Stato proprio: con salute pari o sopra la soglia la stella, ogni tanto e da sola, fa una sua animazione. Si sceglie con STATO_PROPRIO_TIPO
const float STATO_PROPRIO_SOGLIA_SALUTE = 60;  // salute (0-100) da cui in su si è nello stato proprio (più basso = ci entra più facilmente)
// PROPRIO_VEGA (nato per Vega): gira veloce attorno all'asse verticale, come una moneta, e intanto scivola di lato,
// esce dallo schermo, rientra dall'altra parte e torna al centro, lasciando una scia di puntini. Non si interrompe.
const float VEGA_ATTESA_MIN_S = 10;           // l'animazione parte a caso fra questo numero di secondi...
const float VEGA_ATTESA_MAX_S = 15;           // ...e questo (contati da quando entra nello stato proprio o dalla fine dell'ultima)
const float VEGA_DURATA_S = 5;                // durata dell'animazione, in secondi
const float VEGA_AVVIO_S = 1;                 // secondi in cui prende velocità all'inizio (giro e scivolata); poi resta costante
const float VEGA_GIRO_GRADI_S = 360;          // velocità del giro, in gradi al secondo (360 = un giro al secondo; si arrotonda per finire di fronte)
const float VEGA_DERIVA_TRAVERSATE = 1;       // quante volte attraversa tutto lo schermo nei VEGA_DURATA_S secondi (più alto = scivola più veloce)
const float VEGA_DERIVA_VERSO = 1;            // 1 = scivola verso destra, -1 = verso sinistra
const float VEGA_DERIVA_FRENATA_S = 0.8;      // secondi in cui frena per fermarsi al centro alla fine (0 = si ferma di colpo)
// Scia: puntini che si staccano dal retro della stella, vanno avanti ancora un po' per inerzia e si spengono verso il nero
const uint32_t VEGA_SCIA_OGNI_MS = 40;        // ogni quanti ms si stacca un puntino (più basso = scia più fitta)
const uint32_t VEGA_SCIA_DURATA_MS = 900;     // quanto resta visibile ogni puntino, in ms (più alto = scia più lunga)
const float VEGA_SCIA_INERZIA = 0.25;         // velocità iniziale del puntino rispetto alla stella (0 = resta fermo dove nasce, 1 = la segue)
const float VEGA_SCIA_FRENO_S = 0.4;          // secondi in cui il puntino perde quasi tutta la spinta (più alto = scivola più a lungo)
const float VEGA_SCIA_PARTENZA = 0.5;         // dove nasce, dietro al centro, rispetto al raggio della stella (0 = al centro, 1 = sulla punta)
const float VEGA_SCIA_ALTEZZA = 0.35;         // quanto in alto/in basso può nascere, rispetto al raggio (più alto = scia più larga)
const int   VEGA_SCIA_PUNTINO_PX = 2;         // raggio dei puntini della scia, in px
const int   VEGA_SCIA_MAX = 48;               // non va tarato: quanti puntini possono esserci insieme
const float VEGA_LARGHEZZA_MIN = 0.06;        // non va tarato: vista di taglio la stella resta una linea sottile invece di sparire

// Stato MALATA (in decadenza): sotto MALATA_SOGLIA_ENTRATA lo schermo diventa rosso e la stella nera lampeggia affannata;
// si guarisce solo quando la salute torna a MALATA_SOGLIA_USCITA (in mezzo resta malata anche se migliora). I colori sono in colori.h.
const float MALATA_SOGLIA_ENTRATA = 20;         // salute (0-100) sotto la quale si ammala (più alto = si ammala prima)
const float MALATA_SOGLIA_USCITA = 60;          // salute (0-100) da raggiungere per guarire (più alto = guarire è più lungo)
const uint32_t MALATA_ENTRATA_DURATA_MS = 2000; // durata della sfumatura dal nero al rosso quando si ammala, in ms (0 = cambio netto)
// Guarigione: quando la salute torna a MALATA_SOGLIA_USCITA lo schermo va dal rosso al bianco, resta bianco, poi torna al cielo nero
const uint32_t MALATA_USCITA_BIANCO_MS = 2500;  // durata della sfumatura dal rosso al bianco, in ms (più alto = più lenta)
const uint32_t MALATA_USCITA_TENUTA_MS = 1000;  // quanto resta tutto bianco, in ms (0 = riparte subito verso il nero)
const uint32_t MALATA_USCITA_NERO_MS = 3000;    // durata della sfumatura dal bianco al cielo nero, in ms; intanto la stella riprende il suo colore
// Lampeggio affannoso: ogni acceso e ogni spento dura un tempo a caso fra il minimo e il massimo, così il ritmo è irregolare
const uint32_t MALATA_ACCESO_MIN_MS = 80;       // acceso più breve, in ms (più basso = lampi più nervosi)
const uint32_t MALATA_ACCESO_MAX_MS = 450;      // acceso più lungo, in ms (più alto = a tratti resta accesa più a lungo)
const uint32_t MALATA_SPENTO_MIN_MS = 50;       // spento più breve, in ms
const uint32_t MALATA_SPENTO_MAX_MS = 280;      // spento più lungo, in ms (più alto = buio più lungo fra un lampo e l'altro)
const uint32_t MALATA_SEME = 777;               // cambia questo numero per avere un'altra sequenza di lampi
// Mentre guarisce (salute da MALATA_SOGLIA_ENTRATA a MALATA_SOGLIA_USCITA) il lampeggio diventa piano piano regolare e lento,
// fino a questi tempi quando è quasi guarita; intanto il rosso si attenua (i colori sono in colori.h)
const uint32_t MALATA_CALMO_ACCESO_MS = 1100;   // acceso quando è quasi guarita, in ms (più alto = lampeggio più calmo)
const uint32_t MALATA_CALMO_SPENTO_MS = 700;    // spento quando è quasi guarita, in ms
const float MALATA_GUARIGIONE_VELOCITA = 1;     // quanto in fretta lampeggio e rosso seguono la salute (più alto = più rapido, 1 = circa 2 secondi)
