// =====================================================================
//  LOGICA PERCORSO — il gioco di Vega: scatta fra alcuni punti lasciando una scia che svanisce; poi si rifà il
//  percorso col dito, nello stesso ordine (strisciando o toccando). Tre giri di 3, 4 e 5 punti; se si sbaglia fa una
//  giravolta e lo rimostra. Legge sensi (tocco); scrive percorso* (in dati.h per il disegno) e "aspetto".
// =====================================================================

FasePercorso percorsoFase = PERCORSO_PREPARA;
uint32_t percorsoFaseMs = 0;          // quando è cominciata la fase
int percorsoGiro = 0;                 // quale dei tre giri (0, 1, 2)
float percorsoVegaX = 0, percorsoVegaY = 0;   // dove sta Vega, in px sullo schermo
int percorsoNota = -1;                // prossima nota della festa finale (-1 = nessuna)
uint32_t percorsoNotaMs = 0;

void cambiaFasePercorso(FasePercorso fase, uint32_t ora) {
  percorsoFase = fase;
  percorsoFaseMs = ora;
}

// Vero se andando dritti da un punto al successivo non si passa sopra un altro punto (sarebbe un errore ingiusto)
bool percorsoPulito() {
  for (int i = 1; i < percorsoNumero; i++) {
    float ax = percorsoX[i - 1], ay = percorsoY[i - 1], dx = percorsoX[i] - ax, dy = percorsoY[i] - ay;
    for (int j = 0; j < percorsoNumero; j++) {
      if (j == i || j == i - 1) continue;
      float t = constrain(((percorsoX[j] - ax) * dx + (percorsoY[j] - ay) * dy) / (dx * dx + dy * dy), 0.0f, 1.0f);
      float lx = percorsoX[j] - (ax + t * dx), ly = percorsoY[j] - (ay + t * dy);
      if (lx * lx + ly * ly <= PERCORSO_TOLLERANZA_PX * PERCORSO_TOLLERANZA_PX) return false;
    }
  }
  return true;
}

// Sceglie i punti fra i posti di una griglia 4 x 3: così sono sempre ben distanziati per il dito
void creaPercorso() {
  percorsoNumero = PERCORSO_PUNTI[percorsoGiro];
  for (int prova = 0; prova < 200; prova++) {
    bool preso[12] = { false };
    for (int i = 0; i < percorsoNumero; i++) {
      int posto;
      do { posto = (int)(casuale01() * 12) % 12; } while (preso[posto]);
      preso[posto] = true;
      percorsoX[i] = PERCORSO_MARGINE_PX + (posto % 4) * (LARGHEZZA - 2 * PERCORSO_MARGINE_PX) / 3;
      percorsoY[i] = PERCORSO_MARGINE_PX + (posto / 4) * (ALTEZZA - 2 * PERCORSO_MARGINE_PX) / 2;
    }
    if (percorsoPulito()) return;
  }
}

void iniziaPercorso(uint32_t ora) {
  percorsoGiro = 0;
  percorsoNumero = 0;
  percorsoFatti = 0;
  percorsoNota = -1;
  percorsoDito = false;
  percorsoVegaX = LARGHEZZA / 2; percorsoVegaY = ALTEZZA / 2;
  cambiaFasePercorso(PERCORSO_PREPARA, ora);
}

void finePercorso() {
  percorsoNumero = 0;
  percorsoNota = -1;
  percorsoDito = false;
  suonoInCorso = false;
}

// Prima di mostrare: Vega torna piccola e si crea il percorso del giro
void preparaPercorso(uint32_t ora, float t) {
  percorsoVegaX = LARGHEZZA / 2; percorsoVegaY = ALTEZZA / 2;
  if (t < PERCORSO_PAUSA_S) return;
  creaPercorso();
  percorsoFatti = 0;
  for (int i = 0; i < PERCORSO_MAX_PUNTI; i++) percorsoScia[i] = 0;
  cambiaFasePercorso(PERCORSO_MOSTRA, ora);
}

// Vega scatta di punto in punto; il tratto appena fatto si accende e poi svanisce
void mostraPercorso(uint32_t ora, float t) {
  int tratto = (int)(t / PERCORSO_PASSO_S);          // quale punto sta raggiungendo
  if (tratto >= percorsoNumero) {
    if (t >= percorsoNumero * PERCORSO_PASSO_S + PERCORSO_SCIA_S) cambiaFasePercorso(PERCORSO_TOCCA, ora);
    percorsoVegaX = -999;                            // sparisce: ora tocca a chi gioca
    return;
  }
  float s = partenzaArrivoDolci(min((t - tratto * PERCORSO_PASSO_S) / (PERCORSO_PASSO_S * PERCORSO_SCATTO), 1.0f));
  float daX = tratto == 0 ? LARGHEZZA / 2 : percorsoX[tratto - 1];
  float daY = tratto == 0 ? ALTEZZA / 2 : percorsoY[tratto - 1];
  percorsoVegaX = daX + (percorsoX[tratto] - daX) * s;
  percorsoVegaY = daY + (percorsoY[tratto] - daY) * s;
  if (tratto > 0 && s >= 0.99f) percorsoScia[tratto] = 1;   // la scia compare quando arriva
}

// Il dito: il punto giusto si accende (Vega ci salta sopra), uno sbagliato fa ricominciare
void toccaPercorso(uint32_t ora) {
  if (!sensi.premuto) return;
  for (int i = percorsoFatti; i < percorsoNumero; i++) {
    float dx = sensi.toccoX - percorsoX[i], dy = sensi.toccoY - percorsoY[i];
    if (dx * dx + dy * dy > PERCORSO_TOLLERANZA_PX * PERCORSO_TOLLERANZA_PX) continue;
    if (PERCORSO_PROVA_TOCCO) Serial.printf("percorso: punto %d, dito a %d px\n", i + 1, (int)sqrtf(dx * dx + dy * dy));
    if (i != percorsoFatti) {
      suona(PERCORSO_NOTA_ERRORE_HZ, PERCORSO_NOTA_MS);
      cambiaFasePercorso(PERCORSO_ERRORE, ora);
      return;
    }
    percorsoVegaX = percorsoX[i]; percorsoVegaY = percorsoY[i];
    suona(PERCORSO_NOTE_HZ[i], PERCORSO_NOTA_MS);
    percorsoFatti++;
    if (percorsoFatti == percorsoNumero) cambiaFasePercorso(PERCORSO_BRAVO, ora);
    return;
  }
}

// Errore: giravolta al centro, poi lo stesso percorso un'altra volta
void errorePercorso(uint32_t ora, float t) {
  percorsoVegaX = LARGHEZZA / 2; percorsoVegaY = ALTEZZA / 2;
  aspetto.giroVerticale = 360.0f * partenzaArrivoDolci(min(t / PERCORSO_GIRAVOLTA_S, 1.0f));
  if (t < PERCORSO_GIRAVOLTA_S) return;
  percorsoFatti = 0;
  for (int i = 0; i < PERCORSO_MAX_PUNTI; i++) percorsoScia[i] = 0;
  cambiaFasePercorso(PERCORSO_MOSTRA, ora);
}

// Giro riuscito: un momento per vederlo, poi il giro dopo o la festa
void bravoPercorso(uint32_t ora, float t) {
  if (t < PERCORSO_PAUSA_S) return;
  percorsoNumero = 0;
  percorsoGiro++;
  if (percorsoGiro < PERCORSO_GIRI) { cambiaFasePercorso(PERCORSO_PREPARA, ora); return; }
  percorsoNota = 0;
  percorsoNotaMs = ora;
  cambiaFasePercorso(PERCORSO_FINE, ora);
  Serial.println("percorso: riuscito");
  premiaGioco();                                     // logica_gioco.ino
}

// Fine: Vega al centro, grande, gira su se stessa e suona; poi il gioco si chiude
void festaPercorso(uint32_t ora, float t) {
  if (t >= PERCORSO_FESTA_S) { fineGioco(ora); return; }
  percorsoVegaX = LARGHEZZA / 2; percorsoVegaY = ALTEZZA / 2;
  aspetto.giroVerticale = 720.0f * partenzaArrivoDolci(t / PERCORSO_FESTA_S);
  if (percorsoNota >= 0 && (int32_t)(ora - percorsoNotaMs) >= 0) {
    suona(PERCORSO_NOTE_HZ[percorsoNota], PERCORSO_NOTA_MS);
    percorsoNotaMs = ora + PERCORSO_NOTA_MS;
    if (++percorsoNota >= PERCORSO_MAX_PUNTI) percorsoNota = -1;
  }
}

void aggiornaPercorso(uint32_t ora, float dt) {
  float t = (ora - percorsoFaseMs) / 1000.0f;
  for (int i = 0; i < PERCORSO_MAX_PUNTI; i++) percorsoScia[i] = max(percorsoScia[i] - dt / PERCORSO_SCIA_S, 0.0f);
  percorsoDito = sensi.premuto;
  percorsoDitoX = sensi.toccoX; percorsoDitoY = sensi.toccoY;
  percorsoColore = aspetto.colore;
  if (percorsoFase != PERCORSO_TOCCA) giocoUltimaAttivitaMs = ora;   // mentre fa Vega non conta come "non fare niente"

  switch (percorsoFase) {
    case PERCORSO_PREPARA: preparaPercorso(ora, t); break;
    case PERCORSO_MOSTRA:  mostraPercorso(ora, t);  break;
    case PERCORSO_TOCCA:   toccaPercorso(ora);      break;
    case PERCORSO_ERRORE:  errorePercorso(ora, t);  break;
    case PERCORSO_BRAVO:   bravoPercorso(ora, t);   break;
    case PERCORSO_FINE:    festaPercorso(ora, t);   break;
  }
  if (giocoFase != GIOCO_IN_CORSO) return;           // il gioco è appena finito

  // Vega diventa piccola (grande solo nella festa) e va dove dice il gioco; -999 = nascosta
  float piccola = 1.0f - giocoVicino;                // all'inizio rimpicciolisce da vicina a piccola senza scatti
  float raggio = percorsoFase == PERCORSO_FINE ? STELLA_RAGGIO * STELLA_SCALA : PERCORSO_RAGGIO_VEGA_PX;
  aspetto.raggio += (raggio - aspetto.raggio) * piccola;
  aspetto.luminosita = percorsoVegaX < -500 ? 0 : 1;
  aspetto.spostamentoX = percorsoVegaX - LARGHEZZA / 2;
  aspetto.spostamentoY = percorsoVegaY - ALTEZZA / 2;
  suonoInCorso = percorsoNota >= 0;
}
