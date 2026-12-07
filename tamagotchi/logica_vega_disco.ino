// =====================================================================
//  LOGICA VEGA DISCO — terza animazione dello stato proprio di Vega: "Il disco di polvere".
//  Vega è circondata da un disco di polvere (scoperto nel 1983): intorno a lei si forma un anello inclinato, gira e si disperde.
//  Silenziosa. 3 parti (durate in VEGA_DISCO_DURATE_S): 0 formazione, 1 rotazione, 2 dispersione.
//  Vega scivola al centro in VEGA_DISCO_CENTRO_S, resta ferma e calma, alla fine torna dov'era.
//  L'anello (fase 2): la polvere arriva a spirale da lontano e si posa sull'anello, che gira; alla fine si allarga e svanisce.
//  I puntini sono più fitti e luminosi a metà dell'anello, radi ai bordi (halftone). Li disegna disegno_vega_disco.ino.
//  Scossa (fase 2b): la polvere si sparpaglia e l'anello smette di girare; smesso di scuotere, una molla la riporta al suo posto.
//  Durante l'animazione: Unisono aspetta la fine (vegaOccupato), nutrimento ed energia restano fermi, la socialità
//  non scende ma sale parlando; carezza e voce non la fermano e non cambiano Vega (logica_vega_polare.ino).
//  La fa partire logica_vega.ino (iniziaVega); legge l'orologio e i bisogni; scrive "aspetto", vegaBisogni e disco* (in dati.h).
// =====================================================================

// Variabili di questo modulo (le usa solo questo file)
float discoCentro = 0;               // quanto Vega è al centro (0 = dove la porta il suo movimento, 1 = ferma al centro)
float discoAngolo = 0;               // quanto ha girato l'anello dall'inizio, in radianti
float discoRaggioProprio[VEGA_DISCO_MAX];    // distanza di ogni puntino da Vega quando è sull'anello, in px
float discoAngoloProprio[VEGA_DISCO_MAX];    // dove sta ogni puntino sull'anello all'inizio, in radianti
float discoPartenza[VEGA_DISCO_MAX];         // da che distanza arriva ogni puntino, in px
float discoNascita[VEGA_DISCO_MAX];          // quando parte ogni puntino, come frazione della formazione (0 = subito)
float discoLucePropria[VEGA_DISCO_MAX];      // luce di ogni puntino quando è sull'anello
float discoAllargaProprio[VEGA_DISCO_MAX];   // di quanto si allarga ogni puntino nella dispersione
Molla discoSpostX[VEGA_DISCO_MAX], discoSpostY[VEGA_DISCO_MAX];   // scossa: quanto ogni puntino è spinto fuori dal suo posto, in px
float discoDisordine = 0;                    // scossa: quanto è sparpagliata la polvere (0 = in ordine, 1 = del tutto: l'anello non gira)
uint32_t discoUltimaSpintaMs = 0;            // quando la scossa ha dato l'ultima spinta alla polvere

// Scossa: finché si scuote, ogni VEGA_DISCO_SCOSSA_OGNI_MS ogni puntino riceve una spinta in una direzione a caso.
// Una molla lo riporta al suo posto sull'anello. "Disordine" dice quanto è sparpagliata (1 = del tutto: l'anello smette di girare)
void aggiornaScossaDisco(uint32_t ora, float dt) {
  if (scossaRecente && ora - discoUltimaSpintaMs >= VEGA_DISCO_SCOSSA_OGNI_MS) {
    discoUltimaSpintaMs = ora;
    for (int i = 0; i < discoNumero; i++) {
      float angolo = casuale01() * 2 * PI;
      float forza = VEGA_DISCO_SPARPAGLIA_FORZA_PX_S * (0.5f + 0.5f * casuale01());
      discoSpostX[i].velocita += cosf(angolo) * forza;
      discoSpostY[i].velocita += sinf(angolo) * forza;
    }
  }
  float frequenza = VEGA_DISCO_SPARPAGLIA_DURATA_S > 0 ? 1.0f / VEGA_DISCO_SPARPAGLIA_DURATA_S : 10.0f;
  float somma = 0;
  for (int i = 0; i < discoNumero; i++) {
    aggiornaMolla(discoSpostX[i], 0, frequenza, VEGA_DISCO_SPARPAGLIA_SMORZAMENTO, dt);
    aggiornaMolla(discoSpostY[i], 0, frequenza, VEGA_DISCO_SPARPAGLIA_SMORZAMENTO, dt);
    somma += sqrtf(discoSpostX[i].valore * discoSpostX[i].valore + discoSpostY[i].valore * discoSpostY[i].valore);
  }
  float media = discoNumero > 0 ? somma / discoNumero : 0;
  float voluto = scossaRecente ? 1.0f : min(media / VEGA_DISCO_SPARPAGLIA_FERMO_PX, 1.0f);   // finché è lontana dal suo posto resta disordine
  discoDisordine += (voluto - discoDisordine) * min(dt / VEGA_DISCO_DISORDINE_S, 1.0f);
}

// Inizio dell'anello: sceglie per ogni puntino il posto sull'anello, da dove arriva, quando parte, quanto è grande e quanto brilla
void iniziaPolvereDisco() {
  discoNumero = min(VEGA_DISCO_PUNTINI, VEGA_DISCO_MAX);
  for (int i = 0; i < discoNumero; i++) {
    float scarto = casuale01() - casuale01();      // da -1 a 1, più spesso vicino a 0: puntini fitti a metà dell'anello, radi ai bordi
    discoRaggioProprio[i] = VEGA_DISCO_RAGGIO_PX + scarto * VEGA_DISCO_SPESSORE_PX / 2;
    discoAngoloProprio[i] = casuale01() * 2 * PI;
    discoPartenza[i] = casualeFra(VEGA_DISCO_PARTENZA_MIN_PX, VEGA_DISCO_PARTENZA_MAX_PX);
    discoNascita[i] = casuale01() * (1 - VEGA_DISCO_ARRIVO);
    discoLucePropria[i] = VEGA_DISCO_LUCE_MAX - (VEGA_DISCO_LUCE_MAX - VEGA_DISCO_LUCE_MIN) * fabsf(scarto);   // più luminosi a metà
    discoGrandezza[i] = casualeFra(VEGA_DISCO_GRANDEZZA_MIN_PX, VEGA_DISCO_GRANDEZZA_MAX_PX);
    discoAllargaProprio[i] = VEGA_DISCO_ALLARGA * casualeFra(1 - VEGA_DISCO_ALLARGA_VARIA, 1 + VEGA_DISCO_ALLARGA_VARIA);
    discoLuce[i] = 0;
    discoSpostX[i] = {0, 0};                       // scossa: tutti al loro posto
    discoSpostY[i] = {0, 0};
  }
  discoAngolo = 0;
  discoDisordine = 0;
}

// Ogni fotogramma: dove sta ogni puntino (t = secondi dall'inizio dell'animazione) e quanto è acceso
void aggiornaPolvereDisco(float t, float dt) {
  float t0 = VEGA_DISCO_DURATE_S[0], t2 = VEGA_DISCO_DURATE_S[2];
  float inizioDispersione = durataDiscoVega() - t2;
  discoAngolo += VEGA_DISCO_VELOCITA_GRADI_S * PI / 180.0f * dt * (1 - discoDisordine);   // l'anello gira sempre, anche mentre si forma; si ferma mentre la polvere è sparpagliata
  float vortice = VEGA_DISCO_VORTICE_GRADI * PI / 180.0f;
  float inclinazione = VEGA_DISCO_INCLINAZIONE_GRADI * PI / 180.0f;
  float cosI = cosf(inclinazione), sinI = sinf(inclinazione);
  // Dispersione: tutti insieme si allargano e svaniscono
  float via = 0;
  if (t >= inizioDispersione) via = t2 > 0 ? partenzaArrivoDolci(min((t - inizioDispersione) / t2, 1.0f)) : 1;
  for (int i = 0; i < discoNumero; i++) {
    // Formazione: ogni puntino parte al suo momento e arriva in VEGA_DISCO_ARRIVO della formazione
    float k = 1;
    if (t0 > 0 && VEGA_DISCO_ARRIVO > 0) k = (t / t0 - discoNascita[i]) / VEGA_DISCO_ARRIVO;
    if (k < 0) k = 0;
    if (k > 1) k = 1;
    float arrivo = partenzaArrivoDolci(k);         // 0 = ancora lontano, 1 = sull'anello
    float r = discoPartenza[i] + (discoRaggioProprio[i] - discoPartenza[i]) * arrivo;
    r *= 1 + discoAllargaProprio[i] * via;
    float a = -VEGA_DISCO_VERSO * (discoAngoloProprio[i] + discoAngolo - vortice * (1 - arrivo));   // arriva girando a spirale
    float schiaccia = 1 + (VEGA_DISCO_SCHIACCIAMENTO - 1) * arrivo;   // da lontano la polvere è una nuvola tonda, poi si appiattisce nel disco
    float x = r * cosf(a), y = r * sinf(a) * schiaccia;
    discoDietro[i] = y < 0;                        // metà alta dell'anello: dietro Vega
    discoX[i] = x * cosI - y * sinI;               // l'anello è storto di VEGA_DISCO_INCLINAZIONE_GRADI
    discoY[i] = x * sinI + y * cosI;
    discoX[i] += discoSpostX[i].valore;            // scossa: il puntino è spinto fuori dal suo posto
    discoY[i] += discoSpostY[i].valore;
    discoLuce[i] = discoLucePropria[i] * arrivo * (1 - via);
  }
}

// Durata di tutta l'animazione, in secondi (somma delle parti)
float durataDiscoVega() {
  float durata = 0;
  for (int i = 0; i < VEGA_DISCO_PARTI; i++) durata += VEGA_DISCO_DURATE_S[i];
  return durata;
}

// Inizio: Vega parte da dov'è; da qui nutrimento ed energia restano fermi (bloccaBisogniVega)
void iniziaDiscoVega() {
  discoCentro = 0;
  vegaBisogni = bisogni;
  iniziaPolvereDisco();                            // fase 2: l'anello di polvere
}

// Ogni fotogramma durante l'animazione: per ora porta Vega al centro e alla fine la riporta dov'era
void aggiornaDiscoVega(uint32_t ora, float dt) {
  float t = (ora - vegaInizioMs) / 1000.0f;
  float durata = durataDiscoVega();
  if (t >= durata) {                               // finita
    discoCentro = 0;
    discoNumero = 0;                               // l'anello sparisce
    fineVega(ora);
    return;
  }
  aggiornaScossaDisco(ora, dt);                    // fase 2b: la scossa sparpaglia la polvere
  aggiornaPolvereDisco(t, dt);                     // fase 2: l'anello di polvere
  float andata = VEGA_DISCO_CENTRO_S > 0 ? min(t / VEGA_DISCO_CENTRO_S, 1.0f) : 1;               // all'inizio scivola al centro
  float ritorno = VEGA_DISCO_CENTRO_S > 0 ? min((durata - t) / VEGA_DISCO_CENTRO_S, 1.0f) : 1;   // alla fine torna dov'era
  discoCentro = partenzaArrivoDolci(min(andata, ritorno));
}

// Vega ferma e calma: al centro, sempre della stessa grandezza e forma, sempre accesa e di fronte (come in "stella polare")
void applicaDiscoVega() {
  float c = discoCentro;
  aspetto.spostamentoX *= 1 - c;
  aspetto.spostamentoY *= 1 - c;
  aspetto.raggio += (STELLA_RAGGIO * STELLA_SCALA - aspetto.raggio) * c;   // niente pulsazione, profondità, crescita, ascolto
  aspetto.vita = STELLA_VITA;
  aspetto.giroVerticale = 0;
  aspetto.luminosita = 1;                          // anche se è solitaria, durante l'animazione non lampeggia
}
