// =====================================================================
//  LOGICA SONDE — easter egg di Vega (SONDE_ATTIVE): con la costellazione completa, ogni SONDE_ATTESA_MIN_S-_MAX_S
//  secondi la stella lancia una sonda, un puntino blu che parte dal suo centro e vola fuori dallo schermo in una
//  direzione a caso. Ogni sonda ha SONDE_PROBABILITA_OCCHIO di trovare l'occhio dell'universo: quando esce dallo
//  schermo parte l'animazione segreta (logica_occhio_universo.ino). Solo nella schermata principale, con Vega libera.
//  Legge costellazioneStelle, schermata, stati della stella; scrive sonda* (in dati.h).
// =====================================================================

// Variabili di questo modulo (le usa solo questo file)
uint32_t prossimaSondaMs = 0;   // a che ora parte la prossima sonda (0 = da programmare)
bool sondaTrovera = false;      // la sonda in volo troverà l'occhio (estratto al lancio)

// Sceglie a caso fra quanti secondi parte la prossima sonda
void programmaProssimaSonda(uint32_t ora) {
  float attesaS = SONDE_ATTESA_MIN_S + casuale01() * (SONDE_ATTESA_MAX_S - SONDE_ATTESA_MIN_S);
  prossimaSondaMs = ora + (uint32_t)(attesaS * 1000);
  if (prossimaSondaMs == 0) prossimaSondaMs = 1;     // 0 vuol dire "da programmare"
}

// Le sonde partono solo nella schermata principale, quando la stella non sta facendo altro
bool sondaPuoPartire() {
  return schermataCorrente == HOME && !vegaAttiva && !occhioAttivo && !festaAttiva && !malataVisibile()
         && !esplosioneInCorso() && giocoFase == GIOCO_NO;
}

// Lancio: parte dal centro della stella, verso una direzione a caso; si decide subito se troverà l'occhio
void lanciaSonda() {
  float angolo = casuale01() * 2 * PI;
  sondaX = LARGHEZZA / 2 + dragX.valore + aspetto.spostamentoX;
  sondaY = ALTEZZA / 2 + dragY.valore + aspetto.spostamentoY;
  sondaDX = cosf(angolo);
  sondaDY = sinf(angolo);
  sondaAttiva = true;
  sondaTrovera = casuale01() < SONDE_PROBABILITA_OCCHIO;
  Serial.println("sonda: lanciata");
}

// La sonda è uscita dallo schermo (con un po' di margine, così la scia sparisce del tutto)
bool sondaFuori() {
  float m = SONDE_MARGINE_PX;
  return sondaX < -m || sondaX > LARGHEZZA + m || sondaY < -m || sondaY > ALTEZZA + m;
}

// Ogni fotogramma: muove la sonda in volo; quando esce, se l'ha trovato, parte l'occhio. Poi lancia la prossima.
void aggiornaSonde(uint32_t ora, float dt) {
  if (!SONDE_ATTIVE) return;
  if (sondaAttiva) {
    sondaX += sondaDX * SONDE_VELOCITA_PX_S * dt;
    sondaY += sondaDY * SONDE_VELOCITA_PX_S * dt;
    if (sondaFuori()) {
      sondaAttiva = false;
      Serial.println(sondaTrovera ? "sonda: trovato l'occhio dell'universo" : "sonda: persa");
      if (sondaTrovera) iniziaOcchioUniverso(ora);
      prossimaSondaMs = 0;
    }
  }
  bool completa = costellazioneStelle >= COSTELLAZIONE_NUMERO_STELLE;
  if (!completa || occhioAttivo) { prossimaSondaMs = 0; return; }   // l'attesa riparte da quando si può di nuovo
  if (prossimaSondaMs == 0) programmaProssimaSonda(ora);
  if (!sondaAttiva && (int32_t)(ora - prossimaSondaMs) >= 0 && sondaPuoPartire()) lanciaSonda();
}
