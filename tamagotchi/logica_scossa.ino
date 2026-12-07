// =====================================================================
//  LOGICA SCOSSA — risposta visiva mentre si scuote il dispositivo. Si sceglie con SCOSSA_TIPO.
//  SCOSSA_RIMBALZA (Vega): parte al primo scossone e rimbalza fra il lato inclinato in basso e quello opposto;
//  SCOSSA_PARABOLE (Sirio): lanci ampi e lenti, come con poca gravità, spostandosi da un lato all'altro.
//  Quando si smette torna al centro in modo elastico. L'energia la fa salire logica_bisogni.ino.
//  Legge sensi (scossa, giuX/Y), scossaRecente, festa, Vega, Sirio, malata; scrive le variabili qui sotto e "aspetto".
// =====================================================================

Molla scossaX = {0, 0}, scossaY = {0, 0};   // dove la scossa ha portato la stella (px dal centro) e a che velocità va
float scossaGiuX = 0, scossaGiuY = 1;       // gravità sul piano dello schermo, senza i colpi della scossa (in g)
float scossaAsseX = 0, scossaAsseY = 1;     // direzione "in basso" sullo schermo (lunga 1)
float scossaForza = 0;                      // forza recente della scossa, in g
float scossaVerso = 1;                      // Vega: 1 = va verso il lato basso, -1 = opposto. Sirio: da che lato si sta spostando
float scossaMix = 0;                        // 0 = movimento normale, 1 = comanda la scossa
bool scossaInRimbalzo = false;              // sta rimbalzando
uint32_t scossaLampoMs = 0;                 // quando ha toccato il bordo l'ultima volta (0 = mai)

// Capisce da che parte è "in basso". La media lenta toglie i colpi della scossa e lascia l'inclinazione;
// col dispositivo quasi piatto sul tavolo resta l'ultima direzione buona.
void aggiornaInclinazioneScossa(float dt) {
  float k = min(dt / SCOSSA_INCLINAZIONE_FILTRO_S, 1.0f);
  scossaGiuX += (sensi.giuX - scossaGiuX) * k;
  scossaGiuY += (sensi.giuY - scossaGiuY) * k;
  float l = sqrtf(scossaGiuX * scossaGiuX + scossaGiuY * scossaGiuY);
  if (l < SCOSSA_INCLINAZIONE_MINIMA_G) return;
  scossaAsseX = scossaGiuX / l;
  scossaAsseY = scossaGiuY / l;
}

// Un urto abbastanza veloce fa partire il lampo (una stella appoggiata al bordo non lampeggia di continuo)
void segnaLampoScossa(float velocitaUrto) {
  if (velocitaUrto > SCOSSA_LAMPO_VELOCITA_MIN_PX_S) scossaLampoMs = millis();
}

// La stella non esce dallo schermo: sul bordo la velocità si ribalta e, se stava andando lì, cambia verso
void rimbalzaSulBordo(Molla& m, float limite, float asse) {
  if (fabsf(m.valore) <= limite) return;
  float lato = m.valore > 0 ? 1.0f : -1.0f;
  m.valore = lato * limite;
  if (scossaInRimbalzo) segnaLampoScossa(m.velocita * lato);
  m.velocita = -lato * fabsf(m.velocita);
  if (asse * scossaVerso * lato > 0) scossaVerso = -scossaVerso;
}

// Un passo del rimbalzo: più si scuote forte più va veloce; scendendo verso il lato basso va più veloce che risalendo
void muoviRimbalzoScossa(float dt) {
  float quanto = constrain((scossaForza - ENERGIA_SCOSSA_SOGLIA_G) / (SCOSSA_FORZA_PIENA_G - ENERGIA_SCOSSA_SOGLIA_G), 0.0f, 1.0f);
  float velocita = VEGA_SCOSSA_VELOCITA_MIN_PX_S + (VEGA_SCOSSA_VELOCITA_MAX_PX_S - VEGA_SCOSSA_VELOCITA_MIN_PX_S) * quanto;
  velocita *= 1.0f + VEGA_SCOSSA_PESO_GRAVITA * scossaVerso;
  if (malataVisibile()) velocita *= SCOSSA_MALATA_FORZA;

  // quanto è fuori dalla linea del rimbalzo (che passa per il centro): la si richiama piano lì sopra
  float lungo = scossaX.valore * scossaAsseX + scossaY.valore * scossaAsseY;
  float fuoriX = scossaX.valore - lungo * scossaAsseX;
  float fuoriY = scossaY.valore - lungo * scossaAsseY;
  float k = min(VEGA_SCOSSA_SVOLTA * dt, 1.0f);
  scossaX.velocita += (scossaAsseX * scossaVerso * velocita - fuoriX * VEGA_SCOSSA_RICHIAMO - scossaX.velocita) * k;
  scossaY.velocita += (scossaAsseY * scossaVerso * velocita - fuoriY * VEGA_SCOSSA_RICHIAMO - scossaY.velocita) * k;
  scossaX.valore += scossaX.velocita * dt;
  scossaY.valore += scossaY.velocita * dt;
}

// Sirio tocca un bordo (nx, ny = da che parte sta il bordo). Dal "pavimento" (il lato in basso) riparte con un
// lancio verso l'alto, da un lato torna indietro, in alto smette di salire.
void toccaBordoParabole(float nx, float ny, float lancio, float laterale) {
  float latoX = -scossaAsseY, latoY = scossaAsseX;                          // direzione "di lato"
  float giu = scossaX.velocita * scossaAsseX + scossaY.velocita * scossaAsseY;
  float lato = scossaX.velocita * latoX + scossaY.velocita * latoY;
  float versoIlBasso = scossaAsseX * nx + scossaAsseY * ny;                 // 1 = è il pavimento, -1 = è il soffitto
  segnaLampoScossa(scossaX.velocita * nx + scossaY.velocita * ny);
  if (versoIlBasso > 0.6f) giu = -lancio;
  else if (versoIlBasso < -0.6f) giu = max(giu, 0.0f);
  else {
    scossaVerso = (latoX * nx + latoY * ny) > 0 ? -1.0f : 1.0f;
    lato = scossaVerso * laterale;
  }
  scossaX.velocita = giu * scossaAsseX + lato * latoX;
  scossaY.velocita = giu * scossaAsseY + lato * latoY;
}

// Un passo delle parabole: poca gravità verso il lato inclinato in basso e spostamento costante di lato.
// Più si scuote forte, più i lanci sono alti.
void muoviParaboleScossa(float dt) {
  float limiteX = LARGHEZZA / 2.0f - SIRIO_SCOSSA_MARGINE_PX;
  float limiteY = ALTEZZA / 2.0f - SIRIO_SCOSSA_MARGINE_PX;
  float quanto = constrain((scossaForza - ENERGIA_SCOSSA_SOGLIA_G) / (SCOSSA_FORZA_PIENA_G - ENERGIA_SCOSSA_SOGLIA_G), 0.0f, 1.0f);
  float spazio = 2.0f * (fabsf(scossaAsseX) * limiteX + fabsf(scossaAsseY) * limiteY);   // quanto c'è fra basso e alto
  float altezza = spazio * (SIRIO_SCOSSA_ALTEZZA_MIN + (SIRIO_SCOSSA_ALTEZZA_MAX - SIRIO_SCOSSA_ALTEZZA_MIN) * quanto);
  float laterale = SIRIO_SCOSSA_LATERALE_PX_S;
  if (malataVisibile()) { altezza *= SCOSSA_MALATA_FORZA; laterale *= SCOSSA_MALATA_FORZA; }
  float lancio = sqrtf(2.0f * SIRIO_SCOSSA_GRAVITA_PX_S2 * altezza);      // velocità che serve per salire fin lì

  float latoX = -scossaAsseY, latoY = scossaAsseX;
  if (!scossaInRimbalzo) {          // primo scossone: subito un lancio dal centro (mezza altezza), ogni volta dall'altro lato
    scossaVerso = -scossaVerso;
    scossaX.velocita = -scossaAsseX * lancio * 0.7f + latoX * scossaVerso * laterale;
    scossaY.velocita = -scossaAsseY * lancio * 0.7f + latoY * scossaVerso * laterale;
  }
  float lato = scossaX.velocita * latoX + scossaY.velocita * latoY;
  float correzione = (scossaVerso * laterale - lato) * min(SIRIO_SCOSSA_SVOLTA * dt, 1.0f);
  scossaX.velocita += scossaAsseX * SIRIO_SCOSSA_GRAVITA_PX_S2 * dt + latoX * correzione;
  scossaY.velocita += scossaAsseY * SIRIO_SCOSSA_GRAVITA_PX_S2 * dt + latoY * correzione;
  scossaX.valore += scossaX.velocita * dt;
  scossaY.valore += scossaY.velocita * dt;

  if (fabsf(scossaX.valore) > limiteX) {
    float n = scossaX.valore > 0 ? 1.0f : -1.0f;
    scossaX.valore = n * limiteX;
    toccaBordoParabole(n, 0, lancio, laterale);
  }
  if (fabsf(scossaY.valore) > limiteY) {
    float n = scossaY.valore > 0 ? 1.0f : -1.0f;
    scossaY.valore = n * limiteY;
    toccaBordoParabole(0, n, lancio, laterale);
  }
}

// Ogni fotogramma: si muove finché si scuote, poi la molla riporta la stella al centro.
// Non reagisce durante la festa, le animazioni di Vega e Sirio e l'esplosione.
void aggiornaScossa(float dt) {
  if (SCOSSA_TIPO == SCOSSA_NESSUNA) return;
  aggiornaInclinazioneScossa(dt);
  scossaForza = max(sensi.scossa, scossaForza * expf(-dt / SCOSSA_FORZA_CALO_S));

  bool reagisce = scossaRecente && !festaAttiva && !vegaAttiva && !occhioAttivo && !sirioOccupato() && !esplosioneInCorso() && giocoFase != GIOCO_RICHIESTA;
  float k = min((reagisce ? SCOSSA_ENTRATA : SCOSSA_USCITA) * dt, 1.0f);
  scossaMix += ((reagisce ? 1.0f : 0.0f) - scossaMix) * k;
  bool parabole = SCOSSA_TIPO == SCOSSA_PARABOLE;

  if (reagisce && parabole) {
    muoviParaboleScossa(dt);
  } else if (reagisce) {
    if (!scossaInRimbalzo) scossaVerso = 1;        // al primo scossone parte verso il lato basso
    muoviRimbalzoScossa(dt);
  } else {
    float frequenza = parabole ? SIRIO_SCOSSA_RITORNO_FREQUENZA : SCOSSA_RITORNO_FREQUENZA;
    aggiornaMolla(scossaX, 0, frequenza, SCOSSA_RITORNO_SMORZAMENTO, dt);
    aggiornaMolla(scossaY, 0, frequenza, SCOSSA_RITORNO_SMORZAMENTO, dt);
  }
  scossaInRimbalzo = reagisce;
  if (reagisce && parabole) return;                // le parabole gestiscono i bordi da sole
  float margine = parabole ? SIRIO_SCOSSA_MARGINE_PX : VEGA_SCOSSA_MARGINE_PX;
  rimbalzaSulBordo(scossaX, LARGHEZZA / 2.0f - margine, scossaAsseX);
  rimbalzaSulBordo(scossaY, ALTEZZA / 2.0f - margine, scossaAsseY);
}

// Sposta la stella: mentre comanda la scossa, orbita e trascinamento si fanno da parte
void applicaScossa() {
  if (SCOSSA_TIPO == SCOSSA_NESSUNA || esplosioneInCorso()) return;
  aspetto.spostamentoX += scossaX.valore - (movimentoX + dragX.valore) * scossaMix;
  aspetto.spostamentoY += scossaY.valore - (movimentoY + dragY.valore) * scossaMix;
  uint32_t daLampo = millis() - scossaLampoMs;              // lampo: per un attimo schiarisce verso il bianco
  if (scossaLampoMs != 0 && daLampo < SCOSSA_LAMPO_MS)
    aspetto.colore = mescolaColori(aspetto.colore, BIANCO, SCOSSA_LAMPO_FORZA * (1.0f - daLampo / (float)SCOSSA_LAMPO_MS));
}

// Dopo tutto il resto: ricorda dove la stella è davvero e allunga la scia finché la scossa ricarica l'energia
void aggiornaSciaScossa(float dt) {
  if (SCOSSA_TIPO == SCOSSA_NESSUNA) return;
  sciaScossaTesta = (sciaScossaTesta + 1) % SCOSSA_SCIA_POSIZIONI;
  sciaScossaX[sciaScossaTesta] = LARGHEZZA / 2 + dragX.valore + aspetto.spostamentoX;
  sciaScossaY[sciaScossaTesta] = ALTEZZA / 2 + dragY.valore + aspetto.spostamentoY;
  if (sciaScossaNumero < SCOSSA_SCIA_POSIZIONI) sciaScossaNumero++;

  bool carica = scossaInRimbalzo && tempoScossaS >= ENERGIA_SCOSSA_DURATA_MIN_S;
  sciaScossaQuanto += carica ? dt / SCOSSA_SCIA_CRESCITA_S : -dt / SCOSSA_SCIA_SPARIZIONE_S;
  sciaScossaQuanto = esplosioneInCorso() ? 0.0f : constrain(sciaScossaQuanto, 0.0f, 1.0f);
  sciaScossaRaggio = aspetto.raggio;
  sciaScossaColore = aspetto.colore;
}
