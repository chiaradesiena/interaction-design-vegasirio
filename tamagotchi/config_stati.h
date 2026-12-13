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

// Risposta mentre si scuote (logica_scossa.ino): si sceglie con SCOSSA_TIPO. La forza minima è ENERGIA_SCOSSA_SOGLIA_G
const float SCOSSA_INCLINAZIONE_FILTRO_S = 0.5;   // secondi per accorgersi che il dispositivo è stato girato (più alto = più stabile ma più lento)
const float SCOSSA_INCLINAZIONE_MINIMA_G = 0.2;   // sotto questa inclinazione (quasi piatto) resta l'ultima direzione (0-1)
const float SCOSSA_FORZA_PIENA_G = 2.5;           // scossa che dà la velocità massima, in g (più basso = basta scuotere meno)
const float SCOSSA_FORZA_CALO_S = 0.5;            // quanto a lungo si "ricorda" un colpo forte, in secondi
const float SCOSSA_ENTRATA = 8;                   // quanto in fretta lascia l'orbita quando si scuote (più alto = più secco)
const float SCOSSA_USCITA = 2;                    // quanto in fretta riprende l'orbita dopo (più basso = più morbido)
const float SCOSSA_RITORNO_FREQUENZA = 1.2;       // molla che la riporta al centro (più alto = torna più in fretta)
const float SCOSSA_RITORNO_SMORZAMENTO = 0.45;    // quanto frena il ritorno (1 = senza oscillare, più basso = più elastico)
const float SCOSSA_MALATA_FORZA = 0.5;            // da malata la velocità si riduce così (0.5 = metà)
// SCOSSA_RIMBALZA (Vega)
const float VEGA_SCOSSA_VELOCITA_MIN_PX_S = 300;  // velocità con una scossa leggera, in px al secondo
const float VEGA_SCOSSA_VELOCITA_MAX_PX_S = 700;  // velocità con una scossa forte, in px al secondo
const float VEGA_SCOSSA_PESO_GRAVITA = 0.25;      // quanto è più veloce scendendo che risalendo (0 = uguale)
const float VEGA_SCOSSA_SVOLTA = 12;              // quanto in fretta cambia direzione quando si gira il dispositivo
const float VEGA_SCOSSA_RICHIAMO = 3;             // quanto resta sulla linea che passa per il centro (0 = va dove capita)
const float VEGA_SCOSSA_MARGINE_PX = 40;          // distanza del centro della stella dal bordo quando rimbalza, in px
// SCOSSA_PARABOLE (Sirio)
const float SIRIO_SCOSSA_GRAVITA_PX_S2 = 300;     // quanto "pesa" la stella (più basso = parabole più lente e lunari)
const float SIRIO_SCOSSA_ALTEZZA_MIN = 0.6;       // altezza dei lanci con una scossa leggera, in parte dello spazio disponibile (0-1)
const float SIRIO_SCOSSA_ALTEZZA_MAX = 0.95;      // altezza dei lanci con una scossa forte (0-1)
const float SIRIO_SCOSSA_LATERALE_PX_S = 90;      // quanto in fretta si sposta di lato, in px al secondo (più alto = parabole più larghe)
const float SIRIO_SCOSSA_SVOLTA = 3;              // quanto in fretta riprende lo spostamento di lato quando si gira il dispositivo
const float SIRIO_SCOSSA_MARGINE_PX = 40;         // distanza minima del centro della stella dal bordo, in px
const float SIRIO_SCOSSA_RITORNO_FREQUENZA = 0.7; // molla che riporta Sirio al centro, più lenta di quella di Vega
// Lampo quando tocca il bordo (tutte e due)
const uint16_t SCOSSA_LAMPO_MS = 150;             // durata del lampo, in ms
const float SCOSSA_LAMPO_FORZA = 0.6;             // quanto diventa bianca (0 = niente lampo, 1 = tutta bianca)
const float SCOSSA_LAMPO_VELOCITA_MIN_PX_S = 80;  // sotto questa velocità di urto non lampeggia, in px al secondo
// Scia di carica (tutte e due): compare quando l'energia comincia a salire (dopo ENERGIA_SCOSSA_DURATA_MIN_S)
const float SCOSSA_SCIA_CRESCITA_S = 4;           // secondi di scossa per arrivare alla lunghezza piena
const float SCOSSA_SCIA_SPARIZIONE_S = 0.8;       // secondi per sparire quando si smette
const float SCOSSA_SCIA_LUNGHEZZA_PX = 180;       // lunghezza piena della coda, in px
const float SCOSSA_SCIA_PASSO_PX = 12;            // distanza fra un puntino e l'altro, in px (più basso = coda più fitta)
const float SCOSSA_SCIA_PUNTINO_PX = 4;           // raggio dei puntini vicino alla stella, in px
const float SCOSSA_SCIA_LARGHEZZA = 0.3;          // distanza fra le tre file, in parte del raggio della stella
const float SCOSSA_SCIA_PARTENZA = 0.6;           // dove comincia la coda, in parte del raggio della stella
const int   SCOSSA_SCIA_POSIZIONI = 60;           // quante posizioni passate si ricordano (una per fotogramma)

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
const float VEGA_PROBABILITA_POLARE = 0.5;      // probabilità che tocchi "futura stella polare" invece della rotazione con scia (0.5 = metà e metà; 0 = mai; 1 = sempre)
// Animazione "Vega, futura stella polare" (logica_vega_polare.ino): Vega ferma al centro, il cielo le gira intorno. Silenziosa. 4 parti:
// 0 comparsa delle stelline, 1 rotazione (prende velocità in VEGA_POLARE_AVVIO_S), 2 rallentamento fino a fermarsi, 3 sparizione
const int   VEGA_POLARE_PARTI = 4;              // non va tarato: quante parti ha l'animazione
const float VEGA_POLARE_DURATE_S[VEGA_POLARE_PARTI] =   // durata di ogni parte, in secondi (somma = durata dell'animazione, ora 8 s)
  { 1.5, 3.5, 1.5, 1.5 };
const float VEGA_POLARE_SVANISCE_S = 0.5;       // secondi in cui stelline e archi svaniscono all'inizio della sparizione (più basso = spariscono più in fretta; al massimo la durata della parte 3, in cui Vega torna dov'era)
const float VEGA_POLARE_AVVIO_S = 1.0;          // secondi in cui la rotazione prende velocità all'inizio della parte 1 (più alto = parte più piano)
const float VEGA_POLARE_COMPARSA_STELLINA = 0.4;   // quanto ci mette ogni stellina ad accendersi, come parte della comparsa (0.4 = 40%; le stelline partono in momenti diversi)
const int   VEGA_POLARE_MAX = 40;               // non va tarato: quante stelline possono esserci al massimo
const int   VEGA_POLARE_STELLINE = 25;          // quante stelline compaiono (al massimo VEGA_POLARE_MAX)
const float VEGA_POLARE_GRANDEZZA_MIN_PX = 1;   // raggio della stellina più piccola, in px
const float VEGA_POLARE_GRANDEZZA_MAX_PX = 2.5; // raggio della stellina più grande, in px
const float VEGA_POLARE_LUCE_MIN = 0.35;        // luce della stellina più tenue (0 = invisibile, 1 = bianco pieno)
const float VEGA_POLARE_LUCE_MAX = 0.9;         // luce della stellina più brillante
const float VEGA_POLARE_DISTANZA_MIN_PX = 80;   // distanza minima da Vega, in px (Vega è larga circa 64 px di raggio: sotto si nascondono dietro di lei)
const float VEGA_POLARE_DISTANZA_MAX_PX = 200;  // distanza massima da Vega, in px (200 = fino agli angoli dello schermo)
const float VEGA_POLARE_VELOCITA_GRADI_S = 40;  // velocità di rotazione, in gradi al secondo (più alto = gira più veloce e gli archi si allungano prima)
const float VEGA_POLARE_VERSO = 1;              // 1 = gira in senso antiorario (come il cielo vero intorno al polo nord), -1 = orario
const float VEGA_POLARE_ARCO_GRADI = 100;       // lunghezza massima degli archi, in gradi di cerchio (più alto = archi più lunghi; 360 = cerchio intero)
const float VEGA_POLARE_ARCO_LUCE = 0.7;        // luce dell'arco vicino alla stellina, rispetto alla stellina (più basso = archi più tenui)
const float VEGA_POLARE_ARCO_SFUMATURA = 1.5;   // come sfuma verso la coda (1 = in modo uniforme; più alto = la luce resta vicino alla stellina)
const float VEGA_POLARE_ARCO_SPESSORE_PX = 1.5; // spessore degli archi, in px (più alto = archi più grossi)
// Scossa durante "futura stella polare": le stelline si sparpagliano, gli archi si spezzano, poi tutto torna in ordine
const uint32_t VEGA_POLARE_SCOSSA_OGNI_MS = 120;     // finché si scuote, ogni tanti ms le stelline ricevono una spinta (più basso = più agitate)
const float VEGA_POLARE_SPARPAGLIA_FORZA_PX_S = 250; // forza di ogni spinta, in px al secondo (più alto = si sparpagliano più lontano)
const float VEGA_POLARE_SPARPAGLIA_DURATA_S = 1.2;   // circa quanti secondi ci mettono a tornare sulla loro orbita (più alto = ritorno più lento e morbido)
const float VEGA_POLARE_SPARPAGLIA_SMORZAMENTO = 0.7;  // come arrivano sull'orbita (1 = senza rimbalzo, più basso = oscillano un po' prima di fermarsi)
const float VEGA_POLARE_SPARPAGLIA_FERMO_PX = 6;     // la rotazione riprende del tutto quando le stelline sono, in media, a meno di tanti px dalla loro orbita
const float VEGA_POLARE_DISORDINE_S = 0.15;          // non va tarato: secondi in cui archi e rotazione reagiscono alla scossa
const float VEGA_POLARE_ARCO_PEZZO_PX = 10;     // non va tarato: lunghezza di ogni pezzetto di linea dell'arco, in px (più basso = più curvo ma più lento)
const int   VEGA_POLARE_ARCO_PEZZI_MAX = 20;    // non va tarato: pezzetti al massimo per ogni arco
const float VEGA_LARGHEZZA_MIN = 0.06;        // non va tarato: vista di taglio la stella resta una linea sottile invece di sparire
// Animazione "Il disco di polvere" (logica_vega_disco.ino): Vega ferma al centro, intorno si forma un anello di polvere. Silenziosa. 3 parti:
// 0 formazione dell'anello (intanto Vega scivola al centro), 1 rotazione, 2 dispersione (alla fine Vega torna dov'era)
const float VEGA_PROBABILITA_DISCO = 0.333;     // probabilità che tocchi "il disco di polvere" (0.333 = una volta su tre; 0 = mai; 1 = sempre). Le altre volte si sceglie fra trottola e stella polare con VEGA_PROBABILITA_POLARE
const int   VEGA_DISCO_PARTI = 3;               // non va tarato: quante parti ha l'animazione
const float VEGA_DISCO_DURATE_S[VEGA_DISCO_PARTI] =   // durata di ogni parte, in secondi (somma = durata dell'animazione, ora 8 s)
  { 2.5, 3.5, 2.0 };
const float VEGA_DISCO_CENTRO_S = 1.0;          // secondi in cui Vega scivola al centro all'inizio e torna dov'era alla fine (più alto = più lenta e morbida)
// L'anello di polvere (fase 2): puntini nel colore di Vega su un'ellisse inclinata; la metà alta passa dietro Vega, quella bassa davanti
const int   VEGA_DISCO_MAX = 200;               // non va tarato: quanti puntini possono esserci al massimo
const int   VEGA_DISCO_PUNTINI = 120;           // quanti puntini di polvere (al massimo VEGA_DISCO_MAX; più alto = anello più pieno)
const float VEGA_DISCO_RAGGIO_PX = 100;         // distanza del centro dell'anello da Vega, in px (Vega è larga circa 64 px di raggio)
const float VEGA_DISCO_SPESSORE_PX = 40;        // larghezza dell'anello, in px (i puntini sono fitti a metà e radi verso i bordi)
const float VEGA_DISCO_SCHIACCIAMENTO = 0.3;    // quanto è schiacciato l'anello (1 = cerchio visto dall'alto, più basso = visto più di taglio)
const float VEGA_DISCO_INCLINAZIONE_GRADI = 20; // quanto è storto l'anello, in gradi (0 = orizzontale; negativo = storto dall'altra parte)
const float VEGA_DISCO_VELOCITA_GRADI_S = 30;   // velocità di rotazione dell'anello, in gradi al secondo (più alto = gira più veloce)
const float VEGA_DISCO_VERSO = 1;               // 1 = la metà davanti va verso destra, -1 = verso sinistra
const float VEGA_DISCO_GRANDEZZA_MIN_PX = 1;    // raggio del puntino più piccolo, in px
const float VEGA_DISCO_GRANDEZZA_MAX_PX = 2;    // raggio del puntino più grande, in px
const float VEGA_DISCO_LUCE_MIN = 0.3;          // luce dei puntini sul bordo dell'anello (0 = spenti, 1 = colore di Vega pieno)
const float VEGA_DISCO_LUCE_MAX = 0.9;          // luce dei puntini a metà dell'anello
const float VEGA_DISCO_PARTENZA_MIN_PX = 140;   // formazione: la polvere arriva da questa distanza da Vega...
const float VEGA_DISCO_PARTENZA_MAX_PX = 220;   // ...fino a questa, in px (220 = oltre gli angoli dello schermo)
const float VEGA_DISCO_VORTICE_GRADI = 120;     // formazione: quanto gira ogni puntino mentre arriva, in gradi (0 = arriva dritto, più alto = spirale più larga)
const float VEGA_DISCO_ARRIVO = 0.6;            // quanto ci mette ogni puntino ad arrivare, come parte della formazione (0.6 = 60%; i puntini partono in momenti diversi)
const float VEGA_DISCO_ALLARGA = 1.2;           // dispersione: di quanto si allarga l'anello mentre svanisce (1.2 = il raggio cresce del 120%)
const float VEGA_DISCO_ALLARGA_VARIA = 0.4;     // dispersione: quanto cambia l'allargamento da puntino a puntino (0 = tutti uguali, l'anello resta un anello; più alto = la polvere si sfrangia)
// Scossa durante "il disco di polvere" (fase 2b): la polvere si sparpaglia e l'anello smette di girare, poi tutto torna in ordine
const uint32_t VEGA_DISCO_SCOSSA_OGNI_MS = 120;      // finché si scuote, ogni tanti ms i puntini ricevono una spinta (più basso = più agitati)
const float VEGA_DISCO_SPARPAGLIA_FORZA_PX_S = 250;  // forza di ogni spinta, in px al secondo (più alto = la polvere schizza più lontano)
const float VEGA_DISCO_SPARPAGLIA_DURATA_S = 1.2;    // circa quanti secondi ci mette la polvere a tornare sull'anello (più alto = ritorno più lento e morbido)
const float VEGA_DISCO_SPARPAGLIA_SMORZAMENTO = 0.7; // come arriva sull'anello (1 = senza rimbalzo, più basso = oscilla un po' prima di fermarsi)
const float VEGA_DISCO_SPARPAGLIA_FERMO_PX = 6;      // l'anello riprende a girare del tutto quando i puntini sono, in media, a meno di tanti px dal loro posto
const float VEGA_DISCO_DISORDINE_S = 0.15;           // non va tarato: secondi in cui la rotazione reagisce alla scossa

// PROPRIO_SIRIO (nato per Sirio): ogni tanto, da solo, Sirio fa un'animazione (logica_sirio.ino).
// Durante l'animazione: niente Unisono (la chiamata aspetta la fine), bisogni fermi, carezza e voce non cambiano la stella.
const float SIRIO_ATTESA_MIN_S = 10;          // l'animazione parte a caso fra questo numero di secondi...
const float SIRIO_ATTESA_MAX_S = 15;          // ...e questo (contati da quando entra nello stato proprio o dalla fine dell'ultima)
// Animazione "Sirio si guarda intorno": 6 tappe. 0 esce da un lato (a caso), 1 sbuca dall'alto, 2 esce in alto,
// 3 sbuca da un angolo (a caso), 4 esce dall'angolo, 5 rientra dal basso e torna al suo posto
const int   SIRIO_GUARDA_TAPPE = 6;           // non va tarato: quante tappe ha il percorso
const float SIRIO_GUARDA_DURATE_S[SIRIO_GUARDA_TAPPE] =   // durata di ogni tappa, in secondi (somma = durata dell'animazione, ora 5 s)
  { 0.8, 1.0, 0.6, 1.0, 0.6, 1.0 };
const float SIRIO_SBIRCIA_FRAZIONE = 0.4;     // quanta stella entra quando sbuca dall'alto (0.4 = 40% della sua larghezza; più alto = si vede di più; 0.5 = metà)
const float SIRIO_SBIRCIA_ANGOLO_FRAZIONE = 0.4;   // come sopra, quando sbuca dall'angolo
const float SIRIO_FUORI_MARGINE_PX = 30;      // quando esce, quanto va oltre il bordo dello schermo, in px (più alto = è sicuro che non si veda più)
const float SIRIO_MOLLA_FREQUENZA = 1.6;      // rigidità del movimento (più alto = più rapido e scattante, più basso = più lento e morbido)
const float SIRIO_MOLLA_SMORZAMENTO = 0.55;   // quanto rimbalza arrivando (1 = niente rimbalzo, più basso = più elastico e oscillante)
const float SIRIO_FINE_TOLLERANZA_PX = 3;     // quanto vicina al suo posto deve essere per finire l'animazione, in px (più alto = finisce prima ma con un piccolo scatto)
const float SIRIO_FINE_MAX_S = 2;             // secondi in più, al massimo, che si dà alla stella per fermarsi al suo posto dopo l'ultima tappa
// Scossa durante "si guarda intorno": il percorso si interrompe e la stella viene sballottata, poi torna al suo posto
const uint32_t SIRIO_SCOSSA_OGNI_MS = 120;    // ogni quanti ms la scossa dà una spinta (più basso = sballottata più spesso)
const float SIRIO_SCOSSA_SPINTA_PX_S = 500;   // forza di ogni spinta, in px al secondo (più alto = va più lontano dal centro)
const float SIRIO_PROBABILITA_COMPAGNA = 0.34;   // probabilità che tocchi "Sirio e la sua compagna" (0.34 = circa una volta su tre; 0 = mai; 1 = sempre)
const float SIRIO_PROBABILITA_GUARDA = 0.5;   // quando non tocca "la compagna": probabilità di "si guarda intorno" invece di "illumina lo schermo" (0.5 = metà e metà; 1 = sempre "si guarda intorno"; 0 = sempre "illumina")
// Animazione "Sirio illumina lo schermo": 5 fasi. 0 starnuto, 1 lampeggio con alone piccolo, 2 quasi spenta,
// 3 si riaccende con l'alone grande, 4 secondo starnuto e l'alone sfuma: torna com'era
const int   SIRIO_LUCE_FASI = 5;              // non va tarato: quante fasi ha l'animazione
const float SIRIO_LUCE_DURATE_S[SIRIO_LUCE_FASI] =   // durata di ogni fase, in secondi (somma = durata dell'animazione, ora 7 s)
  { 0.6, 1.6, 2.0, 2.2, 0.6 };
const uint32_t SIRIO_LAMPEGGIO_PERIODO_MS = 250;   // un lampeggio completo (acceso + spento) nella fase 1, in ms (più basso = lampeggia più veloce)
const float SIRIO_ALONE_PICCOLO = 1.1;        // grandezza dell'alone piccolo rispetto alla stella (1.1 = 10% più grande)
const float SIRIO_SPEGNI_S = 0.3;             // secondi per passare dalla luce piena a quasi spenta (0 = di colpo)
const float SIRIO_SPENTA_LUCE = 0.12;         // quanta luce resta quando è "spenta" (0 = nera, sparisce; 1 = non si spegne; più basso = più scura)
const float SIRIO_ALONE_CRESCITA_S = 0.6;     // secondi in cui l'alone si allarga dal piccolo al grande quando si riaccende (più alto = più lento)
const float SIRIO_ALONE_GRANDE_SCHERMO = 0.6; // quanta parte dello schermo copre l'alone grande (0.6 = 60% della superficie, raggio circa 120 px)
const float SIRIO_ALONE_BIANCO = 0.4;         // quanto è più bianca dell'alone grande rispetto al colore della stella (0 = stesso colore, 1 = bianca)
const float SIRIO_ALONE_CENTRO = 0.85;        // luce dell'alone vicino alla stella (1 = colore pieno, più basso = alone più tenue)
const float SIRIO_ALONE_MORBIDEZZA = 1.6;     // come sfuma verso il bordo (1 = sfuma in modo uniforme; più alto = la luce resta vicino alla stella e il bordo è più morbido)
const int   SIRIO_ALONE_ANELLI = 32;          // in quanti cerchi è fatta la sfumatura (più alto = più liscia ma più lenta da disegnare)
// Starnuto (all'inizio e alla fine di "illumina lo schermo"): una nota bassa, una pausa brevissima e una alta, come "eeh... ciù!"
const int   SIRIO_STARNUTO_NUMERO_NOTE = 3;   // quante note ha lo starnuto (devono corrispondere agli elenchi qui sotto)
const float SIRIO_STARNUTO_NOTE_HZ[SIRIO_STARNUTO_NUMERO_NOTE] =      // altezza di ogni nota in Hz (0 = silenzio; più basso = più grave)
  { 146.83, 0, 587.33 };                      // re basso, pausa, re due ottave sopra
const uint16_t SIRIO_STARNUTO_DURATE_MS[SIRIO_STARNUTO_NUMERO_NOTE] = // durata di ogni nota in ms
  { 350, 60, 120 };
// Carezza durante "illumina lo schermo": piccoli suoni bassi e l'alone si allarga (poi resta così fino alla fine)
const float SIRIO_ALONE_CAREZZA_SCHERMO = 0.9;   // quanta parte dello schermo copre l'alone dopo la carezza (0.9 = 90% della superficie, raggio circa 148 px)
const float SIRIO_ALONE_CAREZZA_CRESCITA_S = 1.0; // secondi in cui l'alone si allarga dopo la carezza (più alto = più lento)
const uint32_t SIRIO_CAREZZA_SUONO_OGNI_MS = 300; // finché la si accarezza, un piccolo suono ogni tanti ms (più basso = più fitti)
const uint16_t SIRIO_CAREZZA_DURATA_MS = 90;     // durata di ogni piccolo suono, in ms
const int   SIRIO_CAREZZA_NUMERO_NOTE = 2;       // quante note si alternano (devono corrispondere all'elenco qui sotto)
const float SIRIO_CAREZZA_NOTE_HZ[SIRIO_CAREZZA_NUMERO_NOTE] =   // le note dei piccoli suoni, in Hz, suonate a turno (più basso = più grave)
  { 164.81, 146.83 };                         // mi e re bassi
// Animazione "Sirio e la sua compagna" (logica_sirio_compagna.ino): Sirio B, una nana bianca rotonda a puntini, le gira intorno. 4 parti:
// 0 Sirio ondeggia (il puntino non si vede ancora), 1 il puntino si stacca da dietro Sirio e si accende,
// 2 i giri (alla fine passa dietro Sirio e si spegne), 3 Sirio smette di ondeggiare e torna al suo posto
const int   SIRIO_COMPAGNA_PARTI = 4;           // non va tarato: quante parti ha l'animazione
const float SIRIO_COMPAGNA_DURATE_S[SIRIO_COMPAGNA_PARTI] =   // durata di ogni parte, in secondi (somma = durata dell'animazione, ora 8 s)
  { 1.5, 1.0, 4.5, 1.0 };
const int   SIRIO_COMPAGNA_GIRI = 2;            // quanti giri fa il puntino fra il distacco e la sparizione (più alto = gira più veloce)
const float SIRIO_COMPAGNA_GRANDEZZA = 0.15;    // raggio della nana bianca rispetto a quello di Sirio (0.15 = 15%, circa 12 px)
const int   SIRIO_COMPAGNA_PASSO_GRIGLIA = 3;   // px fra i puntini della nana bianca (più basso = puntini più fitti e piccoli; Sirio usa 8)
const float SIRIO_COMPAGNA_ORBITA_PX = 115;     // grandezza dell'orbita, in px (metà dell'asse lungo dell'ovale; più alto = il puntino va più lontano)
const float SIRIO_COMPAGNA_ECCENTRICITA = 0.4;  // quanto l'ovale è allungato e Sirio sta da una parte (0 = cerchio, velocità sempre uguale; più alto = molto più veloce vicino che lontano; sotto 0.8)
const float SIRIO_COMPAGNA_INCLINAZIONE = 0.3;  // quanto l'orbita è vista di traverso (1 = vista dall'alto, ovale pieno; più basso = ovale più schiacciato)
const float SIRIO_COMPAGNA_ONDEGGIO_PX = 6;     // quanto si sposta Sirio quando il puntino è più lontano, in px (più alto = ondeggia di più)
const float SIRIO_COMPAGNA_SPARISCE_S = 0.6;    // secondi in cui il puntino si spegne passando dietro Sirio alla fine (più alto = sparisce più piano)
// Voce durante "Sirio e la sua compagna" (senza suoni)
const float SIRIO_COMPAGNA_VOCE_VELOCITA = 2;       // finché si parla il puntino gira tante volte più veloce (1 = la voce non cambia niente)
const float SIRIO_COMPAGNA_VOCE_CAMBIO_S = 0.3;     // secondi per passare dalla velocità normale a quella della voce e ritorno (0 = di colpo)
const float SIRIO_COMPAGNA_ARRIVO_S = 1.5;          // negli ultimi tanti secondi dei giri il puntino si regola per arrivare dietro Sirio in tempo (più alto = correzione più dolce ma più lunga)
const float SIRIO_PARTENZA_TOLLERANZA = 0.02; // non va tarato: l'animazione parte solo se la stella è tornata (quasi) alla grandezza normale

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

// Stato ESPLOSIONE (in decadenza): se la salute resta a 0 per ESPLOSIONE_ATTESA_S la stella esplode (logica_esplosione.ino).
// Prima tutti i raggi lampeggiano a caso e veloci, poi spariscono pochi alla volta finché resta solo lo sfondo.
// Durante l'esplosione la stella si disegna sempre a raggi. Ogni quanto sparisce un gruppo: ESPLOSIONE_PASSO_SPEGNIMENTO_MS in config_sirio.h / config_vega.h
const float ESPLOSIONE_SALUTE_ZERO = 0.5;       // salute (0-100) sotto la quale conta come 0 (il Monitor seriale la mostra già come 0)
const float ESPLOSIONE_ATTESA_S = 60;           // quanti secondi deve restare a salute 0 prima di esplodere (più basso = esplode prima; per le prove anche 10)
const float ESPLOSIONE_ALLUNGAMENTO_VELOCITA = 1;   // quanto in fretta i raggi si allungano quando la salute arriva a 0 (più alto = più rapido, 1 = circa 3 secondi); quanto si allungano: ESPLOSIONE_RAGGI_ALLUNGAMENTO in config_sirio.h / config_vega.h
const uint32_t ESPLOSIONE_LAMPI_MS = 3000;      // quanto durano i lampi di tutti i raggi prima che comincino a sparire, in ms
const uint32_t ESPLOSIONE_ACCESO_MIN_MS = 40;   // nei lampi: acceso più breve di un raggio, in ms (più basso = più nervoso)
const uint32_t ESPLOSIONE_ACCESO_MAX_MS = 180;  // nei lampi: acceso più lungo, in ms
const uint32_t ESPLOSIONE_SPENTO_MIN_MS = 30;   // nei lampi: spento più breve, in ms
const uint32_t ESPLOSIONE_SPENTO_MAX_MS = 150;  // nei lampi: spento più lungo, in ms (più alto = la stella sembra più "bucata")
const int ESPLOSIONE_RAGGI_PER_VOLTA_MIN = 2;   // quanti raggi spariscono insieme, al minimo
const int ESPLOSIONE_RAGGI_PER_VOLTA_MAX = 3;   // quanti raggi spariscono insieme, al massimo
// Lampo bianco quando sparisce l'ultimo raggio: un'onda bianca dal centro copre lo schermo, il bianco resta, poi torna lo sfondo
const uint32_t ESPLOSIONE_ONDA_MS = 700;        // quanto ci mette l'onda bianca ad arrivare agli angoli, in ms (più basso = più improvvisa)
const float ESPLOSIONE_BIANCO_BORDO_PX = 60;    // larghezza del bordo sfumato dell'onda, in px (più alto = dissolvenza più morbida; 0 = bordo netto)
const float ESPLOSIONE_BIANCO_PASSO_PX = 6;     // ogni quanti px cambia la sfumatura del bordo (più basso = più liscia ma più lavoro per il disegno)
const uint32_t ESPLOSIONE_BIANCO_TENUTA_MS = 1000;   // quanto resta tutto bianco, in ms
const uint32_t ESPLOSIONE_BIANCO_RITORNO_MS = 500;   // durata del ritorno dal bianco allo sfondo di prima, in ms (0 = cambio netto)
// Rinascita: da esplosa la stella accetta l'invito di Unisono di una stella vicina; alla fine di Unisono si ricostruisce
const float ESPLOSIONE_RINASCITA_BISOGNI = 60;  // nutrimento, socialità, energia e umore (0-100) con cui rinasce (sotto MALATA_SOGLIA_ENTRATA si riammalerebbe subito)
const uint32_t ESPLOSIONE_RINASCITA_NUCLEO_MS = 2000;   // col pulsante di prova: quanto ci mette il nucleo a ricrescere prima che tornino i raggi, in ms
const float ESPLOSIONE_RINASCITA_NUCLEO_FRAZIONE = 0.25;  // in Unisono la rinascita dura quanto la musica dell'altra stella: il nucleo ne prende questa parte (0.25 = un quarto), i raggi il resto
// (i raggi tornano 2-3 alla volta, ogni ESPLOSIONE_PASSO_SPEGNIMENTO_MS come quando sono spariti)
const uint32_t ESPLOSIONE_SEME = 1312;
// TEMPORANEO, solo per le prove: pulsante al centro per far rinascere la stella esplosa (si accende in config_sirio.h / config_vega.h)
const float ESPLOSIONE_PULSANTE_RAGGIO_PX = 30; // grandezza del cerchio da toccare, in px (più alto = più facile da prendere)
const float ESPLOSIONE_PULSANTE_LUCE = 0.5;     // luce del cerchio disegnato (0 = invisibile, 1 = bianco pieno)          // cambia questo numero per avere un'altra sequenza di lampi e di raggi che spariscono

// Stato IRRADIARE: di notte, al buio (zona ombra), con l'umore alto la stella emette raggi larghi dietro al corpo
const float IRRADIARE_SOGLIA_UMORE = 90;        // umore oltre il quale compaiono i raggi (0-100)
const float IRRADIARE_COMPARSA_S = 2;           // secondi per crescere del tutto o sparire (più alto = più lento; 0 = di colpo)
const float IRRADIARE_LUNGHEZZA = 1.6;          // lunghezza dei raggi rispetto al raggio della stella (1 = nascosti dietro la stella)
const float IRRADIARE_LARGHEZZA = 2;            // larghezza alla base rispetto a una punta della stella (2 = il doppio)
const float IRRADIARE_LUCE = 0.6;               // colore dei raggi rispetto a quello della stella (1 = uguale, più basso = più tenue)
const float IRRADIARE_SFUMATURA_INTENSITA = 1.0; // intensità della sfumatura dal basso sul bordo dello schermo (1 = 100%, colore pieno; più basso = più trasparente; a metà schermo è sempre 0)
const int   IRRADIARE_SFUMATURA_FASCIA_PX = 4;  // altezza di ogni striscia della sfumatura, in px (più basso = più morbida ma più lenta da disegnare)

// Easter egg (si accende con SONDE_ATTIVE in config_sirio.h / config_vega.h): con la costellazione completa la stella lancia
// sonde; ogni tanto una trova l'occhio dell'universo e parte l'animazione segreta, con la sua musica. I colori sono in colori.h.
// Sonde (logica_sonde.ino, disegno_sonde.ino)
const float SONDE_ATTESA_MIN_S = 25;            // una sonda parte a caso fra questo numero di secondi...
const float SONDE_ATTESA_MAX_S = 35;            // ...e questo (contati dalla sonda di prima o da quando la costellazione è completa)
const float SONDE_PROBABILITA_OCCHIO = 0.10;    // probabilità che una sonda trovi l'occhio (0.10 = 10%; 1 = sempre, utile per le prove)
const float SONDE_VELOCITA_PX_S = 80;           // velocità della sonda, in px al secondo (più alto = esce prima dallo schermo)
const int   SONDE_PUNTINO_PX = 2;               // raggio del puntino della sonda, in px
const int   SONDE_SCIA_PUNTINI = 3;             // quanti puntini ha la scia (più alto = scia più lunga)
const float SONDE_SCIA_DISTANZA_PX = 3;         // distanza fra i puntini della scia, in px (più alto = scia più lunga e rada)
const int   SONDE_SCIA_PUNTINO_PX = 1;          // raggio dei puntini della scia, in px
const float SONDE_MARGINE_PX = 15;              // non va tarato: quanto oltre il bordo dello schermo la sonda è "uscita", in px
// Occhio dell'universo (logica_occhio_universo.ino, disegno_occhio_universo.ino): la forma è in forma_occhio.h, ricavata da docs/eye_of the universe.png
const float OCCHIO_MUTAZIONE_S = 5;             // secondi in cui la stella diventa l'occhio
const float OCCHIO_TENUTA_S = 20;               // secondi in cui resta occhio
const float OCCHIO_RITORNO_S = 5;               // secondi in cui torna stella (al contrario della mutazione)
// Musica dell'occhio (logica_musica_occhio.ino): parte con la trasformazione; il file audio è musica_occhio_privata.h (non è su GitHub: senza, niente musica)
const uint8_t MUSICA_OCCHIO_VOLUME = 230;       // volume della musica (0-255), rispetto al volume scelto nel menu (più alto = più forte)
const float MUSICA_OCCHIO_ENTRATA_S = 1;        // secondi in cui la musica sale dal silenzio (più alto = entra più piano; deve essere più di 0)
const float MUSICA_OCCHIO_USCITA_S = 3;         // secondi in cui la musica sfuma alla fine (più alto = sfuma prima e più dolcemente; deve essere più di 0)
const int   MUSICA_OCCHIO_CANALE = 2;           // non va tarato: canale dell'altoparlante (0-7) per la musica
// TEMPORANEO: tasto "prova" nel menu delle impostazioni (si accende con OCCHIO_PULSANTE_PROVA in config_vega.h / config_sirio.h)
const int   OCCHIO_PULSANTE_X = 292;            // px dal bordo sinistro, centro del tasto
const int   OCCHIO_PULSANTE_Y = 218;            // px dal bordo alto, centro del tasto
const int   OCCHIO_PULSANTE_RAGGIO_PX = 18;     // grandezza del cerchio del tasto, in px
const float OCCHIO_RAGGIO_PX = 150;             // lunghezza della punta più lunga, in px: tutto l'occhio si misura su questo (più alto = occhio più grande; 160 = arriva al bordo)
const float OCCHIO_ROTAZIONE_GRADI_S = 3;       // l'occhio gira piano, in gradi al secondo (0 = fermo; negativo = al contrario)
const float OCCHIO_LABIRINTO_FINE = 0.5;        // a che punto della mutazione il labirinto è completo e cominciano a spuntare le punte (0.5 = a metà; più alto = labirinto più lento e punte più veloci; fra 0.1 e 0.9)
const float OCCHIO_RITARDO_MAX = 0.4;           // le punte crescono in momenti diversi (0 = tutte insieme; più alto = più sparse nel tempo; meno di 1)
const int   OCCHIO_SEME = 7;                    // cambia quali punte spuntano prima (stesso numero = stesso ordine)
const float OCCHIO_FONDO_NERO_PX = 55;          // fino a questa distanza dal centro i corridoi del labirinto sono neri e coprono il cielo (più alto = copre più cielo intorno)
// Il cielo durante l'occhio (logica_cielo_occhio.ino): i secondi si contano dall'inizio dell'animazione
const float OCCHIO_SCOSSA_PX = 9;               // quanto si spostano i puntini nelle scosse più forti, in px (più alto = terremoto più forte)
const float OCCHIO_SCOSSA_HZ = 9;               // quante volte al secondo tremano (più alto = tremito più nervoso)
const float OCCHIO_TREMITO = 0.15;              // tremito fra un colpo e l'altro, rispetto al colpo (0 = fermi, 1 = sempre al massimo)
const float OCCHIO_SCOSSA_PAUSA_MIN_S = 0.5;    // i colpi arrivano a caso fra questo numero di secondi...
const float OCCHIO_SCOSSA_PAUSA_MAX_S = 1.8;    // ...e questo (più bassi = colpi più fitti)
const float OCCHIO_SCOSSA_SMORZA_S = 0.35;      // in quanti secondi si smorza un colpo (più alto = scosse più lunghe)
const float OCCHIO_CIELO_RESTANO = 0.20;        // quanta parte dei puntini resta nel cielo dopo la caduta (0.20 = 20%)
const float OCCHIO_CADUTA_INIZIO_S = 5;         // a che secondo si stacca il primo puntino
const float OCCHIO_CADUTA_FINE_S = 20;          // a che secondo la caduta è finita e restano solo quelli
const float OCCHIO_CADUTA_CRESCENDO = 0.7;      // ritmo delle cadute (1 = regolare; più basso = poche all'inizio e fitte alla fine)
const float OCCHIO_CADUTA_GRAVITA_PX = 260;     // quanto accelerano cadendo, in px al secondo per secondo (più alto = cadono più in fretta)
const float OCCHIO_CADUTA_SCIA_S = 0.05;        // scia di chi cade: più alto = più lunga (0 = niente)
const float OCCHIO_CADUTA_SCIA_MAX_PX = 16;     // lunghezza massima della scia, in px
const float OCCHIO_BUIO_INIZIO_S = 25;          // a che secondo il cielo comincia a spegnersi e compare il filo
const float OCCHIO_BUIO_DURATA_S = 2;           // in quanti secondi si spengono i puntini rimasti
const float OCCHIO_CIELO_RITORNO_S = 3;         // dopo la fine, in quanti secondi il cielo torna come prima
// Il filo (disegno_filo_occhio.ino)
const float OCCHIO_FILO_COMPARSA_S = 1.5;       // in quanti secondi attraversa lo schermo
const float OCCHIO_FILO_ROTTURA_PRIMA_S = 2;    // si spezza a tanti secondi dalla fine dell'animazione
const float OCCHIO_FILO_ROTTURA_S = 1.2;        // in quanti secondi i due pezzi si ritirano (meno di OCCHIO_FILO_ROTTURA_PRIMA_S)
const float OCCHIO_FILO_ROTTURA_X = 0.74;       // dove si spezza (0 = bordo sinistro, 1 = bordo destro; vicino a 0.5 lo nasconde la stella)
const float OCCHIO_FILO_FRUSTATA_PX = 26;       // quanto sbandano le punte spezzate, in px (0 = si ritirano dritte)
const float OCCHIO_FILO_SPESSORE_PX = 1.6;      // spessore del filo, in px
const float OCCHIO_FILO_AMPIEZZA_PX = 34;       // quanto sale e scende il filo, in px (più alto = più sinuoso)
const float OCCHIO_FILO_ONDA_PX = 210;          // lunghezza di un'onda del filo, in px (più basso = più curve)
const float OCCHIO_FILO_VELOCITA = 0.25;        // quanto in fretta scorrono le onde, in onde al secondo (0 = filo fermo)
