// =====================================================================
//  LOGICA SIRIO — stato proprio di Sirio: con salute alta, ogni SIRIO_ATTESA_MIN_S-SIRIO_ATTESA_MAX_S secondi e da solo,
//  Sirio fa una di due animazioni, scelta a caso:
//  - "si guarda intorno": esce dallo schermo, sbuca dall'alto, esce, sbuca da un angolo, rientra dal basso e torna al suo posto,
//    con un movimento elastico (molle), mentre i puntini del cielo spariscono. Se si scuote, viene sballottato e torna al posto.
//  - "illumina lo schermo": starnuto, lampeggio con un alone piccolo, quasi spento, poi un alone grande di luce sfumata, starnuto e fine.
//    Se la si accarezza fa piccoli suoni bassi e l'alone si allarga fino a SIRIO_ALONE_CAREZZA_SCHERMO.
//  Durante l'animazione: niente Unisono (la chiamata aspetta la fine), bisogni fermi, niente crescita/tremolio/battito
//  della carezza e niente pallino della voce. Si sceglie con STATO_PROPRIO_TIPO.
//  Legge bisogni, carezza, scossa, voce, orbita; scrive le sue variabili qui sotto, "aspetto" e l'alone (aloneSirio*, in dati.h).
// =====================================================================

// Variabili di questo modulo (le usa solo questo file)
bool sirioAttiva = false;            // è in corso un'animazione
AnimazioneSirio sirioQuale = SIRIO_GUARDA;  // quale animazione è in corso
int sirioLuceFase = -1;              // "illumina lo schermo": a quale fase si è (-1 = nessuna)
float sirioLuceTempoFase = 0;        // "illumina lo schermo": secondi passati dall'inizio della fase
int sirioNotaCorrente = -1;          // starnuto: quale nota sta suonando (-1 = nessuna)
uint32_t sirioProssimaNotaMs = 0;    // starnuto: quando suonare la nota successiva
bool sirioCarezza = false;           // "illumina lo schermo": in questo fotogramma la si sta accarezzando
bool sirioCarezzaVista = false;      // "illumina lo schermo": è stata accarezzata almeno una volta (l'alone resta grande fino alla fine)
float sirioAloneAllargato = 0;       // quanto l'alone si è allargato per la carezza (0 = niente, 1 = fino a SIRIO_ALONE_CAREZZA_SCHERMO)
uint32_t sirioUltimoSuonoCarezzaMs = 0;   // quando ha suonato l'ultimo piccolo suono della carezza
int sirioNotaCarezza = 0;            // quale nota della carezza tocca adesso
uint32_t prossimaSirioMs = 0;        // a che ora può partire la prossima animazione
uint32_t sirioInizioMs = 0;          // quando è partita l'animazione
int sirioTappa = -1;                 // a quale tappa del percorso si è (-1 = nessuna)
float sirioVerso = 1;                // da che lato esce la prima volta: 1 = destra, -1 = sinistra
float sirioAngoloX = 1, sirioAngoloY = 1;   // da quale angolo sbuca: x 1 = destra, -1 = sinistra; y 1 = in basso, -1 = in alto
float sirioMetaX = 0, sirioMetaY = 0;       // dove la stella vuole andare adesso, in px dal centro
Molla sirioX = {0, 0}, sirioY = {0, 0};     // dove la stella è adesso, in px dal centro (insegue la meta con elasticità)
bool sirioSballottata = false;       // si è scosso il dispositivo: il percorso è finito, ora si torna al posto
uint32_t sirioUltimaSpintaMs = 0;    // quando la scossa ha dato l'ultima spinta
Bisogni sirioBisogni;                // i bisogni com'erano all'inizio dell'animazione (restano fermi lì)

// Le altre parti del programma chiedono qui se Sirio è nel mezzo di un'animazione (Unisono e costellazione aspettano)
bool sirioOccupato() {
  return sirioAttiva;
}

// Mentre Sirio "si guarda intorno" i puntini del cielo spariscono pian piano (se ne disegnano sempre meno, a caso)
// e alla fine ritornano allo stesso modo. Usa cieloFrazione, la stessa del ritorno del cielo dopo la costellazione.
void aggiornaCieloSirio(float dt) {
  bool nascondi = sirioAttiva && sirioQuale == SIRIO_GUARDA;
  if (!nascondi && cieloFrazione >= 1.0f) return;   // niente da fare: il cielo è tutto acceso
  float passo = SIRIO_CIELO_SPARIZIONE_S > 0 ? dt / SIRIO_CIELO_SPARIZIONE_S : 1.0f;
  cieloFrazione += nascondi ? -passo : passo;
  if (cieloFrazione < 0) cieloFrazione = 0;
  if (cieloFrazione > 1) cieloFrazione = 1;
}

// Sceglie a caso fra quanti secondi parte la prossima animazione (fra SIRIO_ATTESA_MIN_S e SIRIO_ATTESA_MAX_S)
void programmaProssimaSirio(uint32_t ora) {
  float attesaS = SIRIO_ATTESA_MIN_S + casuale01() * (SIRIO_ATTESA_MAX_S - SIRIO_ATTESA_MIN_S);
  prossimaSirioMs = ora + (uint32_t)(attesaS * 1000);
}

// L'animazione non parte mentre succede già qualcos'altro: festa, stella ferma per poca energia, carezza, scossa,
// voce, malattia, menu aperto, o la stella non è ancora tornata alla sua grandezza normale. Una volta partita, va fino in fondo.
bool sirioLibera() {
  return !festaAttiva && !staticaEnergia && !carezzando && !scossaRecente && !voceAttiva && !malataVisibile()
         && !menuAperto && schermataCorrente == HOME
         && fabsf(scalaCarezza.valore - 1) < SIRIO_PARTENZA_TOLLERANZA && ascolto < SIRIO_PARTENZA_TOLLERANZA;
}

// Dove si mette la stella quando è fuori dallo schermo: oltre il bordo di tutto il suo alone, più un margine
float sirioFuoriX() { return LARGHEZZA / 2.0f + STELLA_RAGGIO * STELLA_SCALA * STELLA_ALONE + SIRIO_FUORI_MARGINE_PX; }
float sirioFuoriY() { return ALTEZZA / 2.0f + STELLA_RAGGIO * STELLA_SCALA * STELLA_ALONE + SIRIO_FUORI_MARGINE_PX; }

// Quanto sta oltre il bordo il centro della stella quando "sbuca": ne entra solo la parte SIRIO_SBIRCIA_FRAZIONE
float sirioSbircia(float frazione) {
  float r = STELLA_RAGGIO * STELLA_SCALA;
  return r - frazione * 2 * r;
}

// Inizio di una tappa: decide la meta e, per le tappe che partono da fuori, sposta la stella (che non si vede) al punto di partenza
void iniziaTappaSirio(int tappa) {
  sirioTappa = tappa;
  float sbirciaAngolo = sirioSbircia(SIRIO_SBIRCIA_ANGOLO_FRAZIONE) * 0.7071f;   // in diagonale: si divide fra x e y
  switch (tappa) {
    case 0:   // esce da un lato
      sirioMetaX = sirioVerso * sirioFuoriX(); sirioMetaY = 0;
      break;
    case 1:   // sbuca dall'alto, senza entrare del tutto
      sirioX = {0, 0}; sirioY = {-sirioFuoriY(), 0};
      sirioMetaX = 0; sirioMetaY = -(ALTEZZA / 2.0f + sirioSbircia(SIRIO_SBIRCIA_FRAZIONE));
      break;
    case 2:   // esce di nuovo verso l'alto
      sirioMetaX = 0; sirioMetaY = -sirioFuoriY();
      break;
    case 3:   // sbuca da un angolo, senza entrare del tutto
      sirioX = {sirioAngoloX * sirioFuoriX(), 0}; sirioY = {sirioAngoloY * sirioFuoriY(), 0};
      sirioMetaX = sirioAngoloX * (LARGHEZZA / 2.0f + sbirciaAngolo);
      sirioMetaY = sirioAngoloY * (ALTEZZA / 2.0f + sbirciaAngolo);
      break;
    case 4:   // esce di nuovo dall'angolo
      sirioMetaX = sirioAngoloX * sirioFuoriX(); sirioMetaY = sirioAngoloY * sirioFuoriY();
      break;
    case 5:   // rientra dal basso e torna al suo posto (la meta segue l'orbita, vedi aggiornaGuardaSirio)
      sirioX = {0, 0}; sirioY = {sirioFuoriY(), 0};
      break;
  }
}

void iniziaSirio(uint32_t ora) {
  sirioAttiva = true;
  sirioInizioMs = ora;
  sirioSballottata = false;
  sirioBisogni = bisogni;                          // da qui i bisogni restano fermi
  sirioX = {aspetto.spostamentoX, 0};              // si parte da dove la stella è adesso (anche se sta facendo l'8)
  sirioY = {aspetto.spostamentoY, 0};
  sirioVerso = casuale01() < 0.5f ? -1.0f : 1.0f;
  sirioAngoloX = casuale01() < 0.5f ? -1.0f : 1.0f;
  sirioAngoloY = casuale01() < 0.5f ? -1.0f : 1.0f;
  sirioQuale = casuale01() < SIRIO_PROBABILITA_GUARDA ? SIRIO_GUARDA : SIRIO_ILLUMINA;
  if (sirioQuale == SIRIO_GUARDA) {
    iniziaTappaSirio(0);
    Serial.println("sirio: inizio, si guarda intorno");
  } else {
    sirioLuceFase = -1;
    sirioCarezzaVista = false;
    sirioAloneAllargato = 0;
    sirioNotaCarezza = 0;
    Serial.println("sirio: inizio, illumina lo schermo");
  }
}

void fineSirio(uint32_t ora) {
  sirioAttiva = false;
  sirioTappa = -1;
  sirioLuceFase = -1;
  aloneSirioLuce = 0;
  aloneSirioRaggio = 0;
  programmaProssimaSirio(ora);
  Serial.println("sirio: fine");
}

// La stella è ferma al suo posto (dove la mette l'orbita), quindi l'animazione può finire senza scatti
bool sirioAlPosto() {
  float dx = sirioX.valore - movimentoX, dy = sirioY.valore - movimentoY;
  return fabsf(dx) < SIRIO_FINE_TOLLERANZA_PX && fabsf(dy) < SIRIO_FINE_TOLLERANZA_PX
         && fabsf(sirioX.velocita) < SIRIO_FINE_TOLLERANZA_PX * 10 && fabsf(sirioY.velocita) < SIRIO_FINE_TOLLERANZA_PX * 10;
}

// Animazione "si guarda intorno": a ogni tappa cambia la meta, e la molla porta la stella verso la meta con un po' di rimbalzo
void aggiornaGuardaSirio(uint32_t ora, float dt) {
  float t = (ora - sirioInizioMs) / 1000.0f;
  if (scossaRecente && !sirioSballottata) {        // scossa: il percorso si interrompe, si torna al posto
    sirioSballottata = true;
    Serial.println("sirio: sballottato");
  }
  if (sirioSballottata) {
    // Finché si scuote, ogni SIRIO_SCOSSA_OGNI_MS la stella riceve una spinta in una direzione a caso
    if (scossaRecente && ora - sirioUltimaSpintaMs >= SIRIO_SCOSSA_OGNI_MS) {
      sirioUltimaSpintaMs = ora;
      float angolo = casuale01() * 2 * PI;
      float forza = SIRIO_SCOSSA_SPINTA_PX_S * (0.6f + 0.4f * casuale01());
      sirioX.velocita += cosf(angolo) * forza;
      sirioY.velocita += sinf(angolo) * forza;
    }
    sirioMetaX = movimentoX; sirioMetaY = movimentoY;
    if (!scossaRecente && sirioAlPosto()) { fineSirio(ora); return; }
  } else {
    // In quale tappa siamo, guardando l'orologio
    float inizioTappa = 0;
    int tappa = SIRIO_GUARDA_TAPPE - 1;
    for (int i = 0; i < SIRIO_GUARDA_TAPPE; i++) {
      if (t < inizioTappa + SIRIO_GUARDA_DURATE_S[i]) { tappa = i; break; }
      inizioTappa += SIRIO_GUARDA_DURATE_S[i];
    }
    if (tappa > sirioTappa) iniziaTappaSirio(tappa);
    if (sirioTappa == SIRIO_GUARDA_TAPPE - 1) {    // ultima tappa: torna al suo posto, che si muove con l'orbita
      sirioMetaX = movimentoX; sirioMetaY = movimentoY;
      float durata = 0;
      for (int i = 0; i < SIRIO_GUARDA_TAPPE; i++) durata += SIRIO_GUARDA_DURATE_S[i];
      if (t >= durata && (sirioAlPosto() || t >= durata + SIRIO_FINE_MAX_S)) { fineSirio(ora); return; }
    }
  }
  aggiornaMolla(sirioX, sirioMetaX, SIRIO_MOLLA_FREQUENZA, SIRIO_MOLLA_SMORZAMENTO, dt);
  aggiornaMolla(sirioY, sirioMetaY, SIRIO_MOLLA_FREQUENZA, SIRIO_MOLLA_SMORZAMENTO, dt);
}

// Ogni fotogramma: controlla se si è nello stato proprio e fa partire l'animazione quando è il momento
void aggiornaSirio(uint32_t ora, float dt) {
  if (STATO_PROPRIO_TIPO != PROPRIO_SIRIO) return;
  bool proprio = bisogni.salute >= STATO_PROPRIO_SOGLIA_SALUTE;
  if (proprio && !statoProprio) programmaProssimaSirio(ora);       // appena entrata nello stato proprio: parte l'attesa
  statoProprio = proprio;
  if (!sirioAttiva && statoProprio && (int32_t)(ora - prossimaSirioMs) >= 0 && sirioLibera()) iniziaSirio(ora);
  if (sirioAttiva && sirioQuale == SIRIO_GUARDA) aggiornaGuardaSirio(ora, dt);
  else if (sirioAttiva) aggiornaIlluminaSirio(ora, dt);
  aggiornaStarnutoSirio(ora);
  aggiornaCieloSirio(dt);
}

// Fa partire lo "starnuto": una nota bassa e poi una alta (le note sono in SIRIO_STARNUTO_*)
void iniziaStarnutoSirio(uint32_t ora) {
  sirioNotaCorrente = 0;
  sirioProssimaNotaMs = ora;
}

// Suona lo starnuto una nota alla volta guardando l'orologio, senza fermare il resto (come logica_suoni.ino)
void aggiornaStarnutoSirio(uint32_t ora) {
  if (sirioNotaCorrente < 0 || (int32_t)(ora - sirioProssimaNotaMs) < 0) return;
  if (SIRIO_STARNUTO_NOTE_HZ[sirioNotaCorrente] > 0)
    suona(SIRIO_STARNUTO_NOTE_HZ[sirioNotaCorrente], SIRIO_STARNUTO_DURATE_MS[sirioNotaCorrente]);
  sirioProssimaNotaMs = ora + SIRIO_STARNUTO_DURATE_MS[sirioNotaCorrente];
  sirioNotaCorrente++;
  if (sirioNotaCorrente >= SIRIO_STARNUTO_NUMERO_NOTE) sirioNotaCorrente = -1;   // finito
}

// Animazione "illumina lo schermo": guarda l'orologio, capisce in quale fase si è e, all'inizio della prima
// e dell'ultima fase, fa partire lo starnuto. Cosa si vede in ogni fase lo decide applicaIlluminaSirio.
void aggiornaIlluminaSirio(uint32_t ora, float dt) {
  float t = (ora - sirioInizioMs) / 1000.0f;
  float inizioFase = 0;
  int fase = -1;
  for (int i = 0; i < SIRIO_LUCE_FASI; i++) {
    if (t < inizioFase + SIRIO_LUCE_DURATE_S[i]) { fase = i; break; }
    inizioFase += SIRIO_LUCE_DURATE_S[i];
  }
  if (fase < 0) { fineSirio(ora); return; }        // passate tutte le fasi: finita
  if (fase != sirioLuceFase && (fase == 0 || fase == SIRIO_LUCE_FASI - 1)) iniziaStarnutoSirio(ora);
  sirioLuceFase = fase;
  sirioLuceTempoFase = t - inizioFase;
  aggiornaCarezzaIlluminaSirio(ora, dt);
}

// Carezza durante "illumina lo schermo": piccoli suoni bassi finché la si accarezza, e l'alone si allarga
// fino a SIRIO_ALONE_CAREZZA_SCHERMO; dopo la prima carezza resta così fino alla fine dell'animazione.
void aggiornaCarezzaIlluminaSirio(uint32_t ora, float dt) {
  if (sirioCarezza) sirioCarezzaVista = true;
  if (sirioCarezzaVista && SIRIO_ALONE_CAREZZA_CRESCITA_S > 0) sirioAloneAllargato += dt / SIRIO_ALONE_CAREZZA_CRESCITA_S;
  else if (sirioCarezzaVista) sirioAloneAllargato = 1;
  if (sirioAloneAllargato > 1) sirioAloneAllargato = 1;
  if (!sirioCarezza || sirioNotaCorrente >= 0) return;            // niente suoni sopra lo starnuto
  if (ora - sirioUltimoSuonoCarezzaMs < SIRIO_CAREZZA_SUONO_OGNI_MS) return;
  sirioUltimoSuonoCarezzaMs = ora;
  suona(SIRIO_CAREZZA_NOTE_HZ[sirioNotaCarezza], SIRIO_CAREZZA_DURATA_MS);
  sirioNotaCarezza = (sirioNotaCarezza + 1) % SIRIO_CAREZZA_NUMERO_NOTE;
}

// Raggio dell'alone grande: il cerchio copre la parte "frazione" dello schermo (0.6 = 60% della sua superficie)
float raggioAloneSirio(float frazione) {
  return sqrtf(frazione * LARGHEZZA * ALTEZZA / PI);
}

// Cosa si vede in ogni fase di "illumina lo schermo": la stella resta al suo posto, cambiano luce, colore e alone.
// 0 starnuto (normale), 1 lampeggio con alone piccolo, 2 quasi spenta, 3 alone grande e brillante, 4 starnuto e l'alone si spegne
void applicaIlluminaSirio() {
  float t = sirioLuceTempoFase;
  uint16_t colorePieno = aspetto.colore;          // il colore della stella prima che la fase lo scurisca
  float raggioPiccolo = aspetto.raggio * SIRIO_ALONE_PICCOLO;
  aspetto.luminosita = 1;                          // anche se è solitaria, durante l'animazione non fa il lampeggio della solitudine
  aloneSirioColore = aspetto.colore;
  aloneSirioRaggio = raggioPiccolo;
  aloneSirioLuce = 0;
  switch (sirioLuceFase) {
    case 1: {                                      // lampeggia: stella e alone piccolo si accendono e si spengono insieme
      bool acceso = ((uint32_t)(t * 1000) % SIRIO_LAMPEGGIO_PERIODO_MS) < SIRIO_LAMPEGGIO_PERIODO_MS / 2;
      aspetto.luminosita = acceso ? 1 : 0;
      aloneSirioLuce = acceso ? 1 : 0;
      break;
    }
    case 2: {                                      // si "spegne": diventa scurissima ma resta visibile
      float k = SIRIO_SPEGNI_S > 0 ? t / SIRIO_SPEGNI_S : 1;
      if (k > 1) k = 1;
      aspetto.colore = scurisciColore(aspetto.colore, 1 - k * (1 - SIRIO_SPENTA_LUCE));
      break;
    }
    case 3: {                                      // si riaccende: l'alone si allarga dolcemente fino all'alone grande
      float k = SIRIO_ALONE_CRESCITA_S > 0 ? t / SIRIO_ALONE_CRESCITA_S : 1;
      if (k > 1) k = 1;
      aloneSirioRaggio = raggioPiccolo + (raggioAloneSirio(SIRIO_ALONE_GRANDE_SCHERMO) - raggioPiccolo) * partenzaArrivoDolci(k);
      aloneSirioColore = mescolaColori(aspetto.colore, BIANCO, SIRIO_ALONE_BIANCO);
      aloneSirioLuce = 1;
      break;
    }
    case 4: {                                      // secondo starnuto: l'alone grande sfuma nel nero e tutto torna normale
      float k = t / SIRIO_LUCE_DURATE_S[SIRIO_LUCE_FASI - 1];
      if (k > 1) k = 1;
      aloneSirioRaggio = raggioAloneSirio(SIRIO_ALONE_GRANDE_SCHERMO);
      aloneSirioColore = mescolaColori(aspetto.colore, BIANCO, SIRIO_ALONE_BIANCO);
      aloneSirioLuce = 1 - partenzaArrivoDolci(k);
      break;
    }
  }
  if (sirioAloneAllargato > 0) {                   // carezza: l'alone si allarga e resta acceso (nell'ultima fase sfuma comunque)
    float k = partenzaArrivoDolci(sirioAloneAllargato);
    aloneSirioRaggio += (raggioAloneSirio(SIRIO_ALONE_CAREZZA_SCHERMO) - aloneSirioRaggio) * k;
    aloneSirioColore = mescolaColori(colorePieno, BIANCO, SIRIO_ALONE_BIANCO);
    if (sirioLuceFase < SIRIO_LUCE_FASI - 1 && aloneSirioLuce < k) aloneSirioLuce = k;
  }
}

// Subito dopo la carezza: durante l'animazione la carezza non fa crescere né tremare la stella e non fa suonare il battito.
// Anche il pallino della voce resta spento. Finita l'animazione tutto riparte normale.
void fermaReazioniSirio() {
  sirioCarezza = sirioAttiva && sirioQuale == SIRIO_ILLUMINA && carezzando;   // la carezza di "illumina lo schermo" la usa solo Sirio
  if (!sirioAttiva) return;
  carezzando = false;
  tempoContinuoS = 0;
  tempoCrescitaS = 0;
  tremolioIntensita = 0;
  ascolto = 0;
}

// Subito dopo nutrimento, socialità ed energia: durante l'animazione restano dov'erano all'inizio
// (non salgono con carezza, voce o scossa e non scendono col tempo)
void bloccaBisogniSirio() {
  if (!sirioAttiva) return;
  bisogni.nutrimento = sirioBisogni.nutrimento;
  bisogni.socialita  = sirioBisogni.socialita;
  bisogni.energia    = sirioBisogni.energia;
}

// Applica l'animazione all'aspetto già calcolato: in "si guarda intorno" la stella sta dove la porta la molla;
// in tutte e due ha la sua grandezza normale (che respira) e la sua forma, senza crescita della carezza né pallino della voce
void applicaSirio() {
  if (!sirioAttiva) return;
  float fase = (millis() % PULSAZIONE_PERIODO_MS) / (float)PULSAZIONE_PERIODO_MS;
  aspetto.raggio = STELLA_RAGGIO * STELLA_SCALA * (1 + PULSAZIONE_AMPIEZZA * sinf(2 * PI * fase));
  aspetto.vita = STELLA_VITA;
  if (sirioQuale == SIRIO_ILLUMINA) { applicaIlluminaSirio(); return; }   // qui la stella resta al suo posto
  aspetto.spostamentoX = sirioX.valore;
  aspetto.spostamentoY = sirioY.valore;
}
