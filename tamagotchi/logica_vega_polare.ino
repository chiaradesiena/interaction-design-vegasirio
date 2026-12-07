// =====================================================================
//  LOGICA VEGA POLARE — seconda animazione dello stato proprio di Vega: "Vega, futura stella polare".
//  Fra circa 12.000 anni Vega sarà la stella polare: per una volta lei sta ferma ed è il cielo a girarle intorno.
//  Silenziosa. 4 parti (durate in VEGA_POLARE_DURATE_S):
//  0 comparsa: Vega scivola al centro e resta ferma e calma; intorno compaiono piano piano le stelline;
//  1 rotazione: le stelline girano tutte insieme intorno a Vega (prende velocità piano) e lasciano archi di luce
//    che si allungano, come nelle foto del cielo a lunga esposizione;
//  2 rallentamento: la rotazione frena dolcemente fino a fermarsi;
//  3 sparizione: archi e stelline sfumano nel nero e Vega torna dov'era.
//  Scossa: le stelline si sparpagliano (molle), gli archi si spezzano e la rotazione si ferma; smesso di scuotere
//  ognuna torna sulla sua orbita e la rotazione riprende. Vega resta ferma; la durata resta la stessa.
//  Durante l'animazione: Unisono aspetta la fine (vegaOccupato), nutrimento ed energia restano fermi, la socialità
//  non scende ma sale parlando; carezza e voce non la fermano e non cambiano Vega.
//  La fa partire logica_vega.ino (iniziaVega); legge l'orologio, bisogni, scossa, movimentoX/Y; scrive polare* (in dati.h),
//  "aspetto" e i bisogni (li tiene fermi).
// =====================================================================

// Variabili di questo modulo (le usa solo questo file)
float polareVelocita = 0;            // velocità di rotazione adesso, in radianti al secondo
float polareCentro = 0;              // quanto Vega è al centro (0 = dove la porta il suo movimento, 1 = ferma al centro)
float polareNascita[VEGA_POLARE_MAX];   // quando compare ogni stellina, come frazione della parte 0 (0 = subito)
float polareLucePropria[VEGA_POLARE_MAX];  // luce di ogni stellina quando è accesa del tutto (fra minima e massima)
float polareStradaArco = 0;          // quanto ha girato il cielo dall'ultima volta che gli archi si sono spezzati, in radianti
uint32_t polareUltimaSpintaMs = 0;   // quando la scossa ha dato l'ultima spinta alle stelline

// Le altre parti del programma chiedono qui se Vega è nel mezzo di "stella polare" o "disco di polvere" (Unisono aspetta la fine)
bool vegaOccupato() {
  return (vegaAttiva && (vegaQuale == VEGA_POLARE || vegaQuale == VEGA_DISCO)) || occhioAttivo;   // anche l'occhio dell'universo (logica_occhio_universo.ino)
}

// Durata di tutta l'animazione, in secondi (somma delle parti)
float durataPolareVega() {
  float durata = 0;
  for (int i = 0; i < VEGA_POLARE_PARTI; i++) durata += VEGA_POLARE_DURATE_S[i];
  return durata;
}

// Numero a caso fra a e b
float casualeFra(float a, float b) {
  return a + casuale01() * (b - a);
}

// Inizio: sceglie dove sta ogni stellina, quanto è grande e quanto brilla, e quando compare
void iniziaPolareVega() {
  polareNumero = min(VEGA_POLARE_STELLINE, VEGA_POLARE_MAX);
  for (int i = 0; i < polareNumero; i++) {
    // distanza scelta "per superficie": le stelline si spargono uniformi, senza ammucchiarsi vicino a Vega
    float d2 = casualeFra(VEGA_POLARE_DISTANZA_MIN_PX * VEGA_POLARE_DISTANZA_MIN_PX, VEGA_POLARE_DISTANZA_MAX_PX * VEGA_POLARE_DISTANZA_MAX_PX);
    polareRaggio[i] = sqrtf(d2);
    polareAngoloIniziale[i] = casuale01() * 2 * PI;
    polareGrandezza[i] = casualeFra(VEGA_POLARE_GRANDEZZA_MIN_PX, VEGA_POLARE_GRANDEZZA_MAX_PX);
    polareLucePropria[i] = casualeFra(VEGA_POLARE_LUCE_MIN, VEGA_POLARE_LUCE_MAX);
    polareNascita[i] = casuale01() * (1 - VEGA_POLARE_COMPARSA_STELLINA);
    polareLuce[i] = 0;
  }
  polareAngolo = 0;
  polareVelocita = 0;
  polareArco = 0;
  polareCentro = 0;
  iniziaScossaPolareVega();
  vegaBisogni = bisogni;                           // da qui nutrimento ed energia restano fermi
}

// Quanto va veloce la rotazione, da 0 (ferma) a 1 (velocità piena): parte e si ferma dolcemente
float spintaPolareVega(float t) {
  float t0 = VEGA_POLARE_DURATE_S[0], t1 = VEGA_POLARE_DURATE_S[1], t2 = VEGA_POLARE_DURATE_S[2];
  if (t < t0) return 0;
  if (t < t0 + t1) return VEGA_POLARE_AVVIO_S > 0 ? partenzaArrivoDolci(min((t - t0) / VEGA_POLARE_AVVIO_S, 1.0f)) : 1;
  if (t < t0 + t1 + t2) return t2 > 0 ? 1 - partenzaArrivoDolci((t - t0 - t1) / t2) : 0;
  return 0;
}

// Ogni fotogramma durante l'animazione: rotazione, archi, luce delle stelline, Vega al centro
void aggiornaPolareVega(uint32_t ora, float dt) {
  float t = (ora - vegaInizioMs) / 1000.0f;
  if (t >= durataPolareVega()) {                   // finita
    polareNumero = 0;
    fineVega(ora);
    return;
  }
  float t0 = VEGA_POLARE_DURATE_S[0], t3 = VEGA_POLARE_DURATE_S[3];
  float inizioSparizione = durataPolareVega() - t3;

  aggiornaScossaPolareVega(ora, dt);              // scossa: stelline sparpagliate, archi spezzati

  // Rotazione: tutte le stelline insieme, alla stessa velocità; si ferma mentre sono sparpagliate
  polareVelocita = VEGA_POLARE_VELOCITA_GRADI_S * PI / 180.0f * spintaPolareVega(t) * (1 - polareDisordine);
  polareAngolo += polareVelocita * dt;
  // Gli archi crescono con la strada fatta (da quando si sono spezzati l'ultima volta), fino alla lunghezza massima
  polareStradaArco += polareVelocita * dt;
  polareArco = min(polareStradaArco, (float)(VEGA_POLARE_ARCO_GRADI * PI / 180.0f));

  // Sparizione: tutto sfuma insieme nel nero
  float sparisce = t < inizioSparizione ? 1.0f : 1 - partenzaArrivoDolci(t3 > 0 ? (t - inizioSparizione) / t3 : 1);   // Vega torna dov'era
  // Le stelline e gli archi svaniscono più in fretta: nei primi VEGA_POLARE_SVANISCE_S secondi della sparizione
  float svanisce = sparisce;
  if (t >= inizioSparizione) svanisce = VEGA_POLARE_SVANISCE_S > 0 ? 1 - partenzaArrivoDolci(min((t - inizioSparizione) / VEGA_POLARE_SVANISCE_S, 1.0f)) : 0;
  for (int i = 0; i < polareNumero; i++) {
    // Comparsa: ogni stellina si accende al suo momento, in VEGA_POLARE_COMPARSA_STELLINA della parte 0
    float k = t0 > 0 ? (t / t0 - polareNascita[i]) / VEGA_POLARE_COMPARSA_STELLINA : 1;
    if (k < 0) k = 0;
    if (k > 1) k = 1;
    polareLuce[i] = polareLucePropria[i] * partenzaArrivoDolci(k) * svanisce;
  }

  // Vega scivola al centro durante la comparsa e torna dov'era durante la sparizione
  if (t < t0) polareCentro = partenzaArrivoDolci(t0 > 0 ? t / t0 : 1);
  else if (t < inizioSparizione) polareCentro = 1;
  else polareCentro = sparisce;
}

// Inizio: stelline tutte sulla loro orbita, niente disordine
void iniziaScossaPolareVega() {
  for (int i = 0; i < VEGA_POLARE_MAX; i++) {
    polareSpostX[i] = {0, 0};
    polareSpostY[i] = {0, 0};
  }
  polareDisordine = 0;
  polareStradaArco = 0;
}

// Scossa: finché si scuote, ogni VEGA_POLARE_SCOSSA_OGNI_MS ogni stellina riceve una spinta in una direzione a caso.
// Una molla la riporta sulla sua orbita. "Disordine" dice quanto sono sparpagliate (1 = del tutto: rotazione ferma, archi spenti)
void aggiornaScossaPolareVega(uint32_t ora, float dt) {
  if (scossaRecente && ora - polareUltimaSpintaMs >= VEGA_POLARE_SCOSSA_OGNI_MS) {
    polareUltimaSpintaMs = ora;
    for (int i = 0; i < polareNumero; i++) {
      float angolo = casuale01() * 2 * PI;
      float forza = VEGA_POLARE_SPARPAGLIA_FORZA_PX_S * (0.5f + 0.5f * casuale01());
      polareSpostX[i].velocita += cosf(angolo) * forza;
      polareSpostY[i].velocita += sinf(angolo) * forza;
    }
  }
  float frequenza = VEGA_POLARE_SPARPAGLIA_DURATA_S > 0 ? 1.0f / VEGA_POLARE_SPARPAGLIA_DURATA_S : 10.0f;
  float somma = 0;
  for (int i = 0; i < polareNumero; i++) {
    aggiornaMolla(polareSpostX[i], 0, frequenza, VEGA_POLARE_SPARPAGLIA_SMORZAMENTO, dt);
    aggiornaMolla(polareSpostY[i], 0, frequenza, VEGA_POLARE_SPARPAGLIA_SMORZAMENTO, dt);
    somma += sqrtf(polareSpostX[i].valore * polareSpostX[i].valore + polareSpostY[i].valore * polareSpostY[i].valore);
  }
  float media = polareNumero > 0 ? somma / polareNumero : 0;
  float voluto = scossaRecente ? 1.0f : min(media / VEGA_POLARE_SPARPAGLIA_FERMO_PX, 1.0f);   // finché sono lontane dall'orbita resta disordine
  polareDisordine += (voluto - polareDisordine) * min(dt / VEGA_POLARE_DISORDINE_S, 1.0f);
  if (polareDisordine > 0.95f) polareStradaArco = 0;   // gli archi si sono spezzati: ricresceranno da capo
}

// Vega ferma e calma: al centro, sempre della stessa grandezza e forma, sempre accesa e di fronte
void applicaPolareVega() {
  float c = polareCentro;
  aspetto.spostamentoX *= 1 - c;
  aspetto.spostamentoY *= 1 - c;
  aspetto.raggio += (STELLA_RAGGIO * STELLA_SCALA - aspetto.raggio) * c;   // niente pulsazione, profondità, crescita, ascolto
  aspetto.vita = STELLA_VITA;
  aspetto.giroVerticale = 0;
  aspetto.luminosita = 1;                          // anche se è solitaria, durante l'animazione non lampeggia
}

// Subito dopo la carezza: durante "stella polare" carezza e voce non cambiano Vega (né battito della carezza)
void fermaReazioniVega() {
  if (!vegaOccupato()) return;
  carezzando = false;
  tempoContinuoS = 0;
  tempoCrescitaS = 0;
  tremolioIntensita = 0;
  ascolto = 0;
}

// Subito dopo nutrimento, socialità ed energia: nutrimento ed energia restano dov'erano all'inizio;
// la socialità non scende col tempo, ma sale se qualcuno parla
void bloccaBisogniVega() {
  if (!vegaOccupato()) return;
  bisogni.nutrimento = vegaBisogni.nutrimento;
  bisogni.energia    = vegaBisogni.energia;
  if (bisogni.socialita > vegaBisogni.socialita) vegaBisogni.socialita = bisogni.socialita;   // è salita parlando
  bisogni.socialita  = vegaBisogni.socialita;
}
