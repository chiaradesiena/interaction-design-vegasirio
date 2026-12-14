// =====================================================================
//  DATI — tutte le variabili globali (lo stato della stella fra un fotogramma e l'altro).
//  Stanno qui, e non sparse nei moduli, perché Arduino IDE unisce i .ino in ordine
//  alfabetico: così ogni modulo le trova già dichiarate.
// =====================================================================
#pragma once

Schermata schermataCorrente = HOME;

// Canvas (o "sprite"): immagine in memoria su cui si disegna tutto,
// poi la si copia sullo schermo in un colpo solo per evitare sfarfallio
M5Canvas tela(&CoreS3.Display);

PuntoCielo cielo[PUNTI_SULLA_SFERA];
Sensi sensi;

// Orientamento: tabella 3x3 (matrice) che dice come è girato il dispositivo
// rispetto al cielo. All'accensione = nessuna rotazione.
float orientamento[3][3] = { {1, 0, 0}, {0, 1, 0}, {0, 0, 1} };
float orientamentoPrecedente[3][3];   // quello del fotogramma prima, per il motion blur

// Velocità di rotazione "elastica" del cielo, una molla per asse
Molla elasticoX = {0, 0}, elasticoY = {0, 0}, elasticoZ = {0, 0};

// Spostamento della stella dal centro (drag), in px
Molla dragX = {0, 0}, dragY = {0, 0};

AspettoStella aspetto;
const StileStella stileStella = STILE_RAGGI;      // come si disegna la stella: sempre a raggi (lo swipe verticale per cambiarla non c'è più)

// Bisogni (per ora scendono nutrimento, socialità ed energia) e colore della stella legato alla salute
Bisogni bisogni = { NUTRIMENTO_INIZIALE, SOCIALITA_INIZIALE, ENERGIA_INIZIALE, BISOGNO_MAX, BISOGNO_MAX };
int livelloCorrente = 0;                         // 0 = bianco ... 4 = rosso
float coloreStellaRGB[3] = {255, 255, 255};      // colore di questo fotogramma (rosso, verde, blu)
float coloreDa[3]        = {255, 255, 255};      // colore da cui è partita l'ultima sfumatura
uint32_t cambioColoreMs = 0;                     // quando è iniziata l'ultima sfumatura

// Carezza
bool carezzando = false;                         // in questo fotogramma il dito sta accarezzando la stella
float tempoContinuoS = 0;                        // secondi di carezza continua (riparte da zero dopo una pausa)
float tempoCrescitaS = 0;                        // secondi di carezza che guidano la grandezza della stella
Molla scalaCarezza = {1, 0};                     // grandezza dovuta alla carezza (1 = normale)
float carezzaVelX = 0, carezzaVelY = 0;          // velocità del dito in px al secondo
int carezzaPrecX = 0, carezzaPrecY = 0;          // posizione del dito nel fotogramma prima
bool carezzaPrecPremuto = false;
uint32_t ultimaCarezzaMs = 0;                    // quando c'è stata l'ultima carezza
float tremolioIntensita = 0;                     // 0 = la stella è ferma, 1 = trema al massimo
float tremolioX = 0, tremolioY = 0;              // spostamento di questo fotogramma, in px
float bucoCorrente = 0;                          // buco di questo fotogramma (frazione del raggio)

// Socialità e lampeggio
float luminositaStella = 1;                      // 1 = accesa, 0 = spenta (cambia a gradino quando lampeggia)
bool suonoInCorso = false;                       // c'è un suono in corso o si sta usando lo slider: il microfono aspetta
float ascolto = 0;                               // 0 = stella normale, 1 = feedback di ascolto al massimo (sale e scende piano)

// Memoria dei bisogni
Preferences memoria;                             // la memoria permanente
RTC_NOINIT_ATTR uint32_t firmaRiavvio;           // sopravvive a un reset ma non a uno spegnimento: serve a riconoscere il reset
Bisogni bisogniSalvati;                          // i valori scritti l'ultima volta in memoria
int livelloSalvato = 0;                          // livello di salute (colore) dell'ultimo salvataggio
uint32_t ultimoSalvataggioMs = 0;                // quando è stato fatto l'ultimo salvataggio

// Energia, movimento e festa
uint32_t ultimaScossaMs = 0;                     // quando il dispositivo è stato scosso l'ultima volta
bool scossaRecente = false;                      // si sta scuotendo (o si è appena smesso)
float tempoScossaS = 0;                          // secondi di scuotimento continuo (ripartono da zero dopo una pausa)
bool staticaEnergia = false;                     // energia bassa: la stella sta ferma al centro
float attivita = 1;                              // 1 = la stella si muove, 0 = ferma (cambia piano)
float orbitaX = 0, orbitaY = 0;                  // spostamento dovuto all'orbita, in px
float movimentoX = 0, movimentoY = 0;            // spostamento totale dal centro (orbita + festa), in px
float energiaPrecedente = ENERGIA_INIZIALE;      // energia del fotogramma prima
bool festaAttiva = false;                        // è in corso la festa dell'energia al 100%
bool festaPronta = true;                         // la festa può partire quando l'energia arriva al 100%
uint32_t festaInizioMs = 0;                      // quando è partita la festa
float festaX = 0, festaY = 0;                    // spostamento dovuto al percorso della festa, in px
int festaNotaCorrente = -1;                      // -1 = suono fermo, altrimenti numero della prossima nota
uint32_t festaProssimaNotaMs = 0;                // a che ora deve partire la prossima nota
float profondita = 0;                            // variazione di grandezza dovuta alla profondità (0 = nessuna)

// Costellazione
int costellazioneStelle = 1;                     // quante stelle ha la costellazione (1 = solo la stella principale)
uint32_t costellazioneUltimaS = 0;               // ora dell'orologio quando si è aggiunta l'ultima stella (0 = mai)
uint32_t costellazioneUltimaMs = 0;              // stessa cosa in millis(), se l'orologio non risponde
bool costellazioneInQuestaAccensione = false;    // si è aggiunta una stella da quando la board è accesa
float costellazioneTenutaS = 0;                  // secondi di fila con la salute al 100%
float costellazioneAngolo = 0;                   // radianti, a che punto del giro è il cerchio delle stelle piccole
float costellazioneVisibile = 1;                 // 1 = stelle piccole visibili, 0 = nascoste (durante la festa e lo stato proprio)
AspettoStella aspettoPiccola;                    // aspetto delle stelle piccole (lo calcola la logica, lo usa il disegno)
int costellazioneStelleMostrate = 1;             // quante stelle si disegnano (durante l'animazione la nuova arriva solo alla fine)
float costellazioneZoom = -1;                  // grandezza della scena della costellazione, Sirio compreso (1 = normale; -1 = non ancora calcolata)
float animZoomInizio = 1;                        // grandezza della scena quando è partita l'animazione della stella nuova
// Animazione della nuova stella
uint32_t animInizioMs = 0;                       // quando è partita
float animBianco = 0;                            // 0 = schermo nero, 1 = bianco
bool animPuntiAccesi = false;                    // si vedono i puntini neri (le stelle della costellazione)
bool animNuovoAcceso = true;                     // il puntino della stella nuova è acceso (lampeggia)
float animTratto = 0;                            // quanto del tratto fra i puntini è disegnato (0-1)
bool animCielo = true;                           // si disegna il cielo
bool animStelle = true;                          // si disegnano le stelle
int animCentroX = 0, animCentroY = 0;            // dove sta la stella principale durante l'animazione, in px
float cieloFrazione = 1;                         // quanti punti del cielo si disegnano (1 = tutti; serve quando il cielo ritorna)
// Stato proprio
bool statoProprio = false;                       // salute alta: si è nello stato proprio

// Sensori
uint32_t ultimaLetturaOrologioMs = 0;            // quando si è letto l'orologio l'ultima volta
bool orologioAvvisato = false;                   // già scritto sul Monitor seriale che l'orologio non c'è
bool orologioControllato = false;                // già confrontato l'orologio con l'ora del computer (si fa una volta sola)
// Il giroscopio da fermo non segna mai zero esatto: questo errore (offset)
// si misura all'accensione e poi si sottrae
float offsetX = 0, offsetY = 0, offsetZ = 0;

int16_t bufferMic[MIC_CAMPIONI];         // ultima misura del microfono
bool micAttivo = false;                  // vero = il canale audio è in mano al microfono
bool micHaDati = false;                  // una misura è stata richiesta e va letta
uint32_t fineSuonoMs = 0;                // a che ora finisce l'ultimo suono
float volumeVoceLetto = 0;               // ultimo volume misurato (0-1)

// Socialità
uint32_t ultimaVoceMs = 0;               // quando il microfono ha sentito l'ultima volta un suono sopra la soglia
bool voceAttiva = false;                 // qualcuno sta parlando (o ha appena smesso)

// Volume
int volumeCorrente = VOLUME_LIVELLI[VOLUME_LIVELLO_INIZIALE - 1];   // volume dell'altoparlante adesso (0-255)

// Menu delle impostazioni
bool menuAperto = false;                  // vero = il menu deve stare sullo schermo (dopo lo swipe verso destra)
Transizione menuApertura = {0, 0};              // 0 = menu fuori dallo schermo, 1 = menu al suo posto (easy-out)
int volumeLivello = VOLUME_LIVELLO_INIZIALE;   // livello del volume scelto nel menu (1 = muto ... VOLUME_NUMERO_LIVELLI = massimo)
TastoMenu menuTastoAcceso = TASTO_NESSUNO;     // il tasto appena toccato, che si illumina per un attimo
uint32_t menuTastoAccesoMs = 0;                // quando è stato toccato
// Pagina della batteria (dopo il menu)
bool batteriaAperta = false;                   // vero = la pagina della batteria deve stare sullo schermo (sopra il menu)
Transizione batteriaApertura = {0, 0};               // 0 = pagina fuori dallo schermo, 1 = pagina al suo posto (easy-out)
// Pagina giorno/notte (fra il menu e la batteria, logica_menu.ino)
bool orarioAperto = false;                     // vero = la pagina giorno/notte deve stare sullo schermo (sopra il menu)
Transizione orarioApertura = {0, 0};                 // 0 = pagina fuori dallo schermo, 1 = pagina al suo posto (easy-out)
ModalitaOrario modalitaOrario = ORARIO_AUTOMATICO;   // giorno e notte dall'orologio, oppure forzati per le prove (non si salva: alla riaccensione torna automatico)
uint32_t orarioTastoMs = 0;                    // quando è stato toccato il tasto della pagina (0 = non è illuminato)
uint32_t ultimaLetturaLuceMs = 0;               // quando si è letto il sensore di luce l'ultima volta
uint32_t ultimaLetturaBatteriaMs = 0;          // quando si è letta la batteria l'ultima volta
// Menu di sinistra (Unisono di gruppo, logica_menu_sinistra.ino)
bool menuSinistraAperto = false;               // vero = il menu di sinistra deve stare sullo schermo (dopo lo swipe verso destra)
Transizione menuSinistraApertura = {0, 0};           // 0 = menu fuori dallo schermo, 1 = menu al suo posto (easy-out)
uint32_t menuSinistraTastoMs = 0;              // quando è stato toccato il tasto "invito" (0 = non è illuminato)
bool unisonoCoppiaAttiva = true;               // interruttore "unisono di coppia" del menu di sinistra: falso = la stella non entra in Unisono a due (si salva in memoria)
Transizione coppiaSwitch = {1, 1, 0, 1};             // dove sta la pallina dell'interruttore: 0 = spento (a sinistra), 1 = acceso (a destra)

// Suoni
int suonoNotaCorrente = -1;               // -1 = fermo, altrimenti numero della prossima nota
uint32_t suonoProssimaNotaMs = 0;         // a che ora deve partire la prossima nota
uint32_t prossimoRichiamoMs = 0;          // a che ora deve ripartire il richiamo
bool nutrimentoSottoSoglia = false;       // il nutrimento è alla soglia o sotto?
int pienoNotaCorrente = -1;               // -1 = ferma, altrimenti numero della prossima nota
uint32_t pienoProssimaNotaMs = 0;         // a che ora deve partire la prossima nota
float nutrimentoPrecedente = NUTRIMENTO_INIZIALE;   // nutrimento del fotogramma prima
bool pienoPronto = true;                  // può suonare quando il nutrimento arriva al 100%
bool battitoAttivo = false;               // la carezza è in corso e il battito sta andando
uint32_t prossimoBattitoMs = 0;           // a che ora suona il prossimo battito

// Radio di Unisono
bool radioOk = false;                     // la radio ESP-NOW è partita
StellaVicina stelleVicine[UNISONO_MAX_STELLE];   // le stelle sentite dalla radio
int numeroStelleVicine = 0;               // quante ce ne sono nell'elenco
// Lucchetto: i messaggi arrivano "di nascosto" mentre gira il loop; il lucchetto evita
// che il loop legga l'elenco proprio mentre la radio lo sta scrivendo
portMUX_TYPE lucchettoVicine = portMUX_INITIALIZER_UNLOCKED;
uint32_t messaggiInviati = 0;             // quante richieste ha mandato la stella
uint32_t ultimoInvioMs = 0;               // quando ha mandato l'ultima richiesta
bool primoInvioFatto = false;             // la prima richiesta parte subito dopo l'accensione
uint8_t mioMac[6] = { 0, 0, 0, 0, 0, 0 }; // indirizzo della propria radio

// Orchestra di Unisono
int orchestraUltimoPasso = -1;            // l'ultimo passo del ritmo già suonato (-1 = nessuno)
int orchestraNotaMia = 0;                 // quale delle proprie note suona la prossima volta
float luceMia = 0;                        // 1 = la propria stella ha appena suonato, 0 = normale
int32_t differenzaDirettoreMs = 0;        // quanto l'orologio del direttore è avanti rispetto al nostro (0 = siamo noi il direttore)
bool sonoDirettore = true;                // vero = è questa stella a dare il tempo

// Trioon di Unisono
int trioonProssimaMia = 0;                // la prossima nota della propria parte da suonare
int trioonProssimaAltra = 0;              // la prossima nota dell'altra parte (non si suona: serve a illuminare le altre stelle)
uint32_t trioonInizioMs = 0;              // l'istante comune in cui il brano è partito (lo dà startSong)
bool trioonInCorso = false;               // vero = il brano sta suonando

// Unisono
FaseUnisono unisonoFase = UNISONO_NO;     // a che punto è Unisono
uint32_t unisonoInizioMs = 0;             // quando è iniziata l'attesa
uint32_t unisonoAnimazioneMs = 0;         // quando è iniziata l'animazione della galassia
uint32_t unisonoFineMs = 0;               // quando è finito l'ultimo Unisono (0 = mai, niente pausa)
bool unisonoInvitata = false;             // vero = la stella è esplosa e può entrare in Unisono anche senza salute e da malata (logica_esplosione.ino)
StellaGalassia galassia[UNISONO_MAX_STELLE];   // le altre stelle della galassia
int numeroGalassia = 0;                   // quante ce ne sono
float unisonoAngolo = 0;                  // radianti, a che punto del giro è la galassia
float luceAngolo = 0;                     // radianti, dove punta il braccio di luce
float bracciVisibili = 0;                 // 0 = bracci spenti, 1 = accesi (si accendono durante l'attesa)
float luceVisibile = 0;                   // 0 = braccio di luce spento, 1 = acceso (solo durante la galassia)
// Quello che si disegna (lo calcola la logica, lo usa il disegno)
AspettoStella aspettoUnisono;             // la stella di questo dispositivo, al centro
int unisonoCentroX = 0, unisonoCentroY = 0;   // dove sta, in px
// Unisono di gruppo: le onde lanciate dalle stelle che suonano (le scrive logica_onde_gruppo.ino, le disegna disegno_onde_gruppo.ino)
float ondaX[GRUPPO_ONDA_MAX], ondaY[GRUPPO_ONDA_MAX];   // centro di ogni onda: dove stava la stella quando ha suonato, in px
float ondaRaggio[GRUPPO_ONDA_MAX];        // quanto si è allargata ogni onda, in px
float ondaLuce[GRUPPO_ONDA_MAX];          // quanto è accesa ogni onda (0 = spenta o finita)
uint16_t ondaColore[GRUPPO_ONDA_MAX];     // colore della stella che l'ha lanciata
AspettoStella aspettiGalassia[UNISONO_MAX_STELLE];   // le altre stelle
int galassiaX[UNISONO_MAX_STELLE], galassiaY[UNISONO_MAX_STELLE];   // dove stanno, in px

// Stato esplosione (logica_esplosione.ino)
FaseEsplosione faseEsplosione = ESPLOSIONE_NO;   // a che punto è l'esplosione
float esplosioneOndaPx = 0;                       // lampo bianco: fin dove arriva l'onda dal centro, in px (0 = nessuna onda)
// Unisono di gruppo (radio_gruppo.ino): lo leggono anche Unisono a due, menu e galassia
FaseGruppo gruppoFase = GRUPPO_LIBERO;    // a che punto è il gruppo per questa stella
bool gruppoSonoOrigine = false;           // vero = è questa stella a tenere l'orologio del gruppo
uint16_t gruppoSessione = 0;              // numero del gruppo (lo sceglie a caso chi invita)
double gruppoInizioMusicaMs = 0;          // quando parte (o è partita) la musica, nel proprio orologio, in ms con i decimali
uint32_t gruppoRiposoFinoMs = 0;          // fino a quando dura il riposo dopo la fine (millis)
bool gruppoAppenaFinito = false;          // vero per un giro di loop quando il gruppo finisce per la durata raggiunta

// Stato malata (logica_malata.ino)
bool malata = false;                      // la stella è malata (salute scesa sotto MALATA_SOGLIA_ENTRATA, non ancora tornata a MALATA_SOGLIA_USCITA)
float malataSfumatura = 0;                // 0 = aspetto normale, 1 = stella nera (sale quando si ammala, torna a 0 solo alla fine della guarigione)
float malataRosso = 0;                    // 0 = niente rosso, 1 = fondo e cielo rossi
float malataBianco = 0;                   // 0 = niente bianco, 1 = schermo tutto bianco (durante la guarigione)
float malataGuarigione = 0;               // 0 = appena ammalata (salute sotto MALATA_SOGLIA_ENTRATA), 1 = quasi guarita (salute vicina a MALATA_SOGLIA_USCITA)
bool malataInUscita = false;              // è in corso il passaggio rosso -> bianco -> cielo nero
uint32_t malataGuaritaMs = 0;             // quando è guarita (inizio del passaggio)
uint16_t coloreFondo = NERO;              // colore dello sfondo di questo fotogramma (nero, rosso se è malata, bianco mentre guarisce)
bool malataAccesa = true;                 // nel lampeggio affannoso: la stella è accesa
uint32_t malataProssimoLampoMs = 0;       // a che ora il lampeggio cambia (da acceso a spento o viceversa)
uint32_t statoCasualeMalata = MALATA_SEME;   // numeri "casuali" ripetibili per il ritmo dei lampi

// Stato proprio di Sirio: alone di luce di "illumina lo schermo" (lo scrive logica_sirio.ino, lo disegna disegno_alone_sirio.ino)
float aloneSirioRaggio = 0;               // raggio dell'alone, in px (dove la luce finisce di sfumare nel nero)
float aloneSirioLuce = 0;                 // quanto è acceso l'alone (0 = spento, 1 = al massimo)
uint16_t aloneSirioColore = 0;            // colore della luce al centro dell'alone
// Stato proprio di Sirio: il puntino di "Sirio e la sua compagna" (lo scrive logica_sirio_compagna.ino, lo disegna disegno_compagna_sirio.ino)
float compagnaSirioX = 0, compagnaSirioY = 0;   // dove è il puntino rispetto al centro di Sirio, in px
float compagnaSirioLuce = 0;              // quanto è acceso il puntino (0 = non si vede, 1 = al massimo)
bool compagnaSirioDietro = false;         // il puntino è dietro Sirio (si disegna prima della stella, che lo copre)

// Stato proprio di Vega: giro come una trottola, scivolata e scia (logica_vega.ino)
uint32_t prossimaVegaMs = 0;              // a che ora può partire la prossima animazione
bool vegaAttiva = false;                  // è in corso l'animazione
uint32_t vegaInizioMs = 0;                // quando è partita
float vegaGiro = 0;                       // gradi di giro attorno all'asse verticale
float vegaX = 0;                          // spostamento orizzontale dal centro, in px (già "riavvolto" dentro lo schermo)
float vegaStrada = 0;                     // strada fatta in orizzontale, in px, senza riavvolgere (serve a sapere la velocità)
float vegaVelocita = 0;                   // velocità orizzontale della stella, in px al secondo
uint32_t vegaUltimaSciaMs = 0;            // quando si è staccato l'ultimo puntino della scia
float sciaX[VEGA_SCIA_MAX], sciaY[VEGA_SCIA_MAX];   // dove sta ogni puntino della scia, in px sullo schermo
float sciaVel[VEGA_SCIA_MAX];             // velocità orizzontale di ogni puntino, in px al secondo
uint32_t sciaNatoMs[VEGA_SCIA_MAX];       // quando è nato ogni puntino
bool sciaViva[VEGA_SCIA_MAX];             // il puntino c'è ancora
AnimazioneVega vegaQuale = VEGA_TROTTOLA; // quale animazione è in corso (la sceglie logica_vega.ino)
Bisogni vegaBisogni;                      // i bisogni com'erano all'inizio di "stella polare" o "disco di polvere" (li tiene fermi bloccaBisogniVega)
// Stato proprio di Vega: "Vega, futura stella polare" (lo scrive logica_vega_polare.ino, lo disegna disegno_vega_polare.ino)
int   polareNumero = 0;                   // quante stelline ci sono adesso (0 = animazione spenta)
float polareRaggio[VEGA_POLARE_MAX];      // distanza di ogni stellina da Vega, in px (raggio del suo cerchio)
float polareAngoloIniziale[VEGA_POLARE_MAX];   // dove sta ogni stellina sul suo cerchio all'inizio, in radianti
float polareGrandezza[VEGA_POLARE_MAX];   // raggio di ogni stellina, in px
float polareLuce[VEGA_POLARE_MAX];        // quanto è accesa adesso ogni stellina (0 = non si vede, 1 = bianca piena)
float polareAngolo = 0;                   // quanto ha girato il cielo dall'inizio, in radianti
float polareArco = 0;                     // lunghezza degli archi di luce, in radianti
Molla polareSpostX[VEGA_POLARE_MAX], polareSpostY[VEGA_POLARE_MAX];   // scossa: quanto ogni stellina è spinta fuori dalla sua orbita, in px
float polareDisordine = 0;                // scossa: quanto sono sparpagliate (0 = in ordine, 1 = del tutto: rotazione ferma, archi spenti)
uint16_t sciaColore[VEGA_SCIA_MAX];       // colore della stella quando è nato
// Stato proprio di Vega: "Il disco di polvere" (lo scrive logica_vega_disco.ino, lo disegna disegno_vega_disco.ino)
int   discoNumero = 0;                    // quanti puntini di polvere ci sono adesso (0 = animazione spenta)
float discoX[VEGA_DISCO_MAX], discoY[VEGA_DISCO_MAX];   // dove sta ogni puntino rispetto al centro di Vega, in px
float discoGrandezza[VEGA_DISCO_MAX];     // raggio di ogni puntino, in px
float discoLuce[VEGA_DISCO_MAX];          // quanto è acceso adesso ogni puntino (0 = non si vede, 1 = colore di Vega pieno)
bool  discoDietro[VEGA_DISCO_MAX];        // il puntino è nella metà alta dell'anello, dietro Vega
int sciaProssimo = 0;                     // quale posto usare per il prossimo puntino

// Tempo e disegno
uint32_t ultimoAggiornamento = 0;
// Numeri "casuali" ripetibili: con lo stesso seme esce sempre lo stesso cielo
uint32_t statoCasuale = SEME_CIELO;
int puntiVisibili = 0;   // quanti punti sono sullo schermo, per il Monitor seriale

// Umore (logica_umore.ino scrive, disegno_indicatore_umore.ino legge)
int umoreTendenza = 0;   // segno dell'indicatore secondo la zona di luce: +2 = ++, +1 = +, -1 = -, -2 = --, 0 = nessun segno
// Notte (logica_brillare.ino, logica_irradiare.ino, logica_stelle_cadenti.ino scrivono; i disegni leggono)
bool brillare = false;          // stato BRILLARE: di notte, con l'umore basso, la stella ha bisogno di buio
bool irradiare = false;         // stato IRRADIARE: di notte, al buio, con l'umore alto la stella emette raggi
float irradiareCrescita = 0;    // quanto sono cresciuti i raggi di IRRADIARE (0 = spariti, 1 = interi)
bool stellaCadenteAttiva = false;            // c'è una stella cadente in viaggio sullo schermo
float stellaCadenteX = 0, stellaCadenteY = 0;     // dove è adesso la testa, in px
float stellaCadenteDX = 0, stellaCadenteDY = 0;   // direzione del viaggio (lunga 1)
float stellaCadenteLuce = 0;                 // luminosità della stella cadente (0-1): si accende e si spegne

// Scia di carica della scossa (logica_scossa.ino -> disegno_scia_scossa.ino)
float sciaScossaX[SCOSSA_SCIA_POSIZIONI], sciaScossaY[SCOSSA_SCIA_POSIZIONI];   // ultime posizioni della stella, in px sullo schermo
int sciaScossaTesta = 0, sciaScossaNumero = 0;   // dove è la posizione più recente e quante ce ne sono
float sciaScossaQuanto = 0;                      // lunghezza della scia (0 = niente, 1 = piena)
float sciaScossaRaggio = 0;                      // raggio della stella, in px
uint16_t sciaScossaColore = 0;                   // colore della stella

// Gioco (logica_gioco.ino)
int giocoAloneX = 0, giocoAloneY = 0;             // dove disegnare l'alone durante il gioco, in px
FaseGioco giocoFase = GIOCO_NO;                   // a che punto è il gioco
float giocoVicino = 0;                            // quanto la stella si è avvicinata per chiedere di giocare (0-1)

// Percorso di Vega (logica_percorso.ino -> disegno_percorso.ino)
int percorsoNumero = 0;                           // quanti punti ci sono (0 = nessuno)
int percorsoX[PERCORSO_MAX_PUNTI], percorsoY[PERCORSO_MAX_PUNTI];   // dove sono, nell'ordine da rifare
int percorsoFatti = 0;                            // quanti punti sono stati rifatti giusti
float percorsoScia[PERCORSO_MAX_PUNTI];           // luce della scia del tratto che arriva a ogni punto (0-1)
bool percorsoDito = false;                        // il dito è sullo schermo
int percorsoDitoX = 0, percorsoDitoY = 0;
uint16_t percorsoColore = 0;                      // colore della stella
// Easter egg: sonde (logica_sonde.ino -> disegno_sonde.ino) e occhio dell'universo (logica_occhio_universo.ino -> disegno_occhio_universo.ino)
bool sondaAttiva = false;                         // c'è una sonda in volo
float sondaX = 0, sondaY = 0;                     // dove è la sonda, in px sullo schermo
float sondaDX = 0, sondaDY = 0;                   // direzione del volo (lunga 1)
bool occhioAttivo = false;                        // è in corso l'animazione dell'occhio dell'universo
float occhioForma = 0;                            // quanto la stella è diventata occhio (0 = stella normale, 1 = occhio intero)
float occhioRotazione = 0;                        // quanto ha girato l'occhio, in gradi
// Il cielo durante l'occhio (logica_cielo_occhio.ino -> disegno_cielo.ino, disegno_filo_occhio.ino)
bool cieloOcchioAttivo = false;                   // il cielo trema, cade o si sta riaccendendo
float cieloOcchioX[PUNTI_SULLA_SFERA];            // di quanto è spostato ogni puntino dal suo posto, in px
float cieloOcchioY[PUNTI_SULLA_SFERA];
float cieloOcchioScia[PUNTI_SULLA_SFERA];         // lunghezza della scia di chi sta cadendo, in px (0 = niente)
float cieloOcchioLuce[PUNTI_SULLA_SFERA];         // luce di ogni puntino (0 = spento, 1 = come sempre)
float filoOcchioTempo = 0;                        // secondi dall'inizio dell'occhio: fa scorrere le onde del filo
float filoOcchioLungo = 0;                        // quanto schermo ha attraversato il filo (0 = non c'è, 1 = tutto)
float filoOcchioRottura = 0;                      // 0 = intero, poi i due pezzi si ritirano fino a 1 = spariti
