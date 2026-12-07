// =====================================================================
//  LOGICA VEGA — stato proprio di Vega: con salute alta, ogni VEGA_ATTESA_MIN_S-VEGA_ATTESA_MAX_S secondi e da sola,
//  la stella gira veloce attorno all'asse verticale (come una moneta) e intanto scivola di lato: esce dallo schermo,
//  rientra dall'altra parte e torna al centro, lasciando una scia di puntini. Si sceglie con STATO_PROPRIO_TIPO.
//  Legge bisogni, festa, carezza, scossa e voce; scrive vegaGiro, vegaX, la scia (sciaX, sciaY...) e "aspetto".
// =====================================================================

// Sceglie a caso fra quanti secondi parte la prossima animazione (fra VEGA_ATTESA_MIN_S e VEGA_ATTESA_MAX_S)
void programmaProssimaVega(uint32_t ora) {
  float attesaS = VEGA_ATTESA_MIN_S + casuale01() * (VEGA_ATTESA_MAX_S - VEGA_ATTESA_MIN_S);
  prossimaVegaMs = ora + (uint32_t)(attesaS * 1000);
}

// L'animazione non parte mentre succede già qualcos'altro: festa, stella ferma per poca energia, carezza, scossa, voce o malattia.
// Una volta partita, invece, non si interrompe.
bool vegaLibera() {
  return !festaAttiva && !staticaEnergia && !carezzando && !scossaRecente && !voceAttiva && !malataVisibile() && giocoFase == GIOCO_NO   // mentre chiede di giocare niente animazioni
         && !occhioAttivo && !sondaAttiva;      // né durante l'occhio dell'universo o con una sonda in volo (logica_sonde.ino)
}

// Strada fatta (da 0 all'inizio a 1 alla fine) da qualcosa che prende velocità in "avvio" secondi,
// poi va a velocità costante e frena in "frenata" secondi (0 = si ferma di colpo). t e durata in secondi.
float stradaVega(float t, float durata, float avvio, float frenata) {
  if (t <= 0) return 0;
  if (t >= durata) return 1;
  float totale = durata - avvio / 2 - frenata / 2;             // strada intera, misurata in "secondi a velocità piena"
  float s;
  if (t < avvio) s = t * t / (2 * avvio);                      // prende velocità
  else if (t <= durata - frenata) s = avvio / 2 + (t - avvio);  // velocità costante
  else {                                                       // frena
    float f = t - (durata - frenata);
    s = avvio / 2 + (durata - frenata - avvio) + f - f * f / (2 * frenata);
  }
  return s / totale;
}

// Larghezza di un "giro" dello schermo: la stella deve uscire del tutto prima di rientrare dall'altra parte
float larghezzaGiroVega() {
  return LARGHEZZA + 2 * STELLA_RAGGIO * STELLA_SCALA * STELLA_ALONE;
}

// Riporta uno spostamento qualsiasi dentro lo schermo: chi esce da destra rientra da sinistra (e viceversa)
float riavvolgiVega(float x) {
  float w = larghezzaGiroVega();
  float r = fmodf(x + w / 2, w);
  if (r < 0) r += w;
  return r - w / 2;
}

void iniziaVega(uint32_t ora) {
  vegaAttiva = true;
  vegaInizioMs = ora;
  vegaStrada = 0;
  vegaQuale = casuale01() < VEGA_PROBABILITA_POLARE ? VEGA_POLARE : VEGA_TROTTOLA;   // seconda animazione: logica_vega_polare.ino
  if (casuale01() < VEGA_PROBABILITA_DISCO) vegaQuale = VEGA_DISCO;   // terza animazione: logica_vega_disco.ino
  if (vegaQuale == VEGA_DISCO) { iniziaDiscoVega(); Serial.println("vega: inizio, disco di polvere"); return; }
  if (vegaQuale == VEGA_POLARE) { iniziaPolareVega(); Serial.println("vega: inizio, futura stella polare"); return; }
  Serial.println("vega: inizio");
}

void fineVega(uint32_t ora) {
  vegaAttiva = false;
  vegaGiro = 0;
  vegaX = 0;
  vegaStrada = 0;
  vegaVelocita = 0;
  programmaProssimaVega(ora);
  Serial.println("vega: fine");
}

// A che punto è l'animazione: quanto ha girato e quanta strada ha fatto.
// Il giro fa sempre un numero intero di giri, così alla fine la stella è di nuovo di fronte;
// la strada è un numero intero di traversate, così alla fine la stella è di nuovo al centro.
void calcolaFaseVega(uint32_t ora, float dt) {
  float t = (ora - vegaInizioMs) / 1000.0f;
  if (t >= VEGA_DURATA_S) { fineVega(ora); return; }
  float giri = roundf(VEGA_GIRO_GRADI_S * (VEGA_DURATA_S - VEGA_AVVIO_S / 2) / 360.0f);
  if (giri < 1) giri = 1;
  vegaGiro = 360.0f * giri * stradaVega(t, VEGA_DURATA_S, VEGA_AVVIO_S, 0);   // il giro non rallenta mai
  float strada = VEGA_DERIVA_VERSO * VEGA_DERIVA_TRAVERSATE * larghezzaGiroVega()
                 * stradaVega(t, VEGA_DURATA_S, VEGA_AVVIO_S, VEGA_DERIVA_FRENATA_S);
  if (dt > 0) vegaVelocita = (strada - vegaStrada) / dt;
  vegaStrada = strada;
  vegaX = riavvolgiVega(strada);
}

// Ogni fotogramma: controlla se si è nello stato proprio e fa partire l'animazione quando è il momento
void aggiornaVega(uint32_t ora, float dt) {
  if (STATO_PROPRIO_TIPO != PROPRIO_VEGA) return;
  bool proprio = bisogni.salute >= STATO_PROPRIO_SOGLIA_SALUTE;
  if (proprio && !statoProprio) programmaProssimaVega(ora);        // appena entrata nello stato proprio: parte l'attesa
  statoProprio = proprio;
  if (!vegaAttiva && statoProprio && (int32_t)(ora - prossimaVegaMs) >= 0 && vegaLibera()) iniziaVega(ora);
  if (vegaAttiva && vegaQuale == VEGA_POLARE) aggiornaPolareVega(ora, dt);   // logica_vega_polare.ino
  else if (vegaAttiva && vegaQuale == VEGA_DISCO) aggiornaDiscoVega(ora, dt);   // logica_vega_disco.ino
  else if (vegaAttiva) calcolaFaseVega(ora, dt);
}

// Applica l'animazione all'aspetto già calcolato: il giro attorno all'asse verticale e lo spostamento di lato
void applicaVega() {
  if (!vegaAttiva) return;
  if (vegaQuale == VEGA_POLARE) { applicaPolareVega(); return; }   // Vega ferma al centro (logica_vega_polare.ino)
  if (vegaQuale == VEGA_DISCO) { applicaDiscoVega(); return; }     // Vega ferma al centro (logica_vega_disco.ino)
  aspetto.giroVerticale = vegaGiro;
  aspetto.spostamentoX += vegaX;
}

// La scia: mentre la stella scivola, dal suo retro si stacca un puntino ogni VEGA_SCIA_OGNI_MS.
// Il puntino parte con un po' della velocità della stella, perde la spinta e si spegne in VEGA_SCIA_DURATA_MS.
void aggiornaSciaVega(uint32_t ora, float dt) {
  if (STATO_PROPRIO_TIPO != PROPRIO_VEGA) return;
  float freno = expf(-dt / VEGA_SCIA_FRENO_S);
  for (int i = 0; i < VEGA_SCIA_MAX; i++) {
    if (!sciaViva[i]) continue;
    if (ora - sciaNatoMs[i] >= VEGA_SCIA_DURATA_MS) { sciaViva[i] = false; continue; }
    sciaX[i] += sciaVel[i] * dt;
    sciaVel[i] *= freno;
  }
  if (!vegaAttiva || fabsf(vegaVelocita) < 1 || ora - vegaUltimaSciaMs < VEGA_SCIA_OGNI_MS) return;
  vegaUltimaSciaMs = ora;
  float verso = vegaVelocita > 0 ? 1.0f : -1.0f;
  int i = sciaProssimo;
  sciaProssimo = (sciaProssimo + 1) % VEGA_SCIA_MAX;
  sciaX[i] = LARGHEZZA / 2 + dragX.valore + aspetto.spostamentoX - verso * aspetto.raggio * VEGA_SCIA_PARTENZA;
  sciaY[i] = ALTEZZA / 2 + dragY.valore + aspetto.spostamentoY + (casuale01() * 2 - 1) * aspetto.raggio * VEGA_SCIA_ALTEZZA;
  sciaVel[i] = vegaVelocita * VEGA_SCIA_INERZIA;
  sciaNatoMs[i] = ora;
  sciaColore[i] = aspetto.colore;
  sciaViva[i] = true;
}
