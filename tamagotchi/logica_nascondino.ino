// =====================================================================
//  LOGICA NASCONDINO — il gioco di Sirio: scivola fuori dallo schermo e si nasconde in un punto del cielo, quasi
//  trasparente. La si cerca girando il dispositivo (senza indizi, salvo NASCONDINO_ALONE_INDIZIO); tenuta al centro si lascia trovare.
//  Legge sensi (giroscopio), orientamento; scrive nascondino* (qui sotto), "aspetto" e l'alone (aloneSirio*, in dati.h).
// =====================================================================

FaseNascondino nascondinoFase = NASCONDINO_SCIVOLA;
uint32_t nascondinoFaseMs = 0;            // quando è cominciata la fase
float nascondinoDirezione[3];             // il punto del cielo dove sta (direzione lunga 1, come i punti del cielo)
float nascondinoLato = 1;                 // da che parte esce: 1 = destra, -1 = sinistra
float nascondinoSu = 0;                   // quanto in alto o in basso sta il nascondiglio, in radianti
float nascondinoTenutaS = 0;              // secondi di fila con Sirio al centro
float nascondinoDaX = 0, nascondinoDaY = 0;   // dove era sullo schermo quando è stata trovata
int nascondinoNota = -1;                  // prossima nota di "trovata" (-1 = nessuna)
uint32_t nascondinoNotaMs = 0;

// Sceglie il nascondiglio: di lato (o dietro) rispetto a dove si guarda adesso, un po' più in alto o in basso
void iniziaNascondino(uint32_t ora) {
  nascondinoLato = casuale01() < 0.5f ? -1.0f : 1.0f;
  float giro = (NASCONDINO_ANGOLO_MIN_GRADI + casuale01() * (NASCONDINO_ANGOLO_MAX_GRADI - NASCONDINO_ANGOLO_MIN_GRADI)) * GRADI_A_RADIANTI * nascondinoLato;
  nascondinoSu = (casuale01() * 2 - 1) * NASCONDINO_ALTEZZA_GRADI * GRADI_A_RADIANTI;
  float qui[3] = { sinf(giro) * cosf(nascondinoSu), sinf(nascondinoSu), -cosf(giro) * cosf(nascondinoSu) };   // rispetto allo schermo
  for (int j = 0; j < 3; j++)             // dallo schermo al cielo: così il punto resta fermo mentre si gira
    nascondinoDirezione[j] = orientamento[0][j] * qui[0] + orientamento[1][j] * qui[1] + orientamento[2][j] * qui[2];
  nascondinoFase = NASCONDINO_SCIVOLA;
  nascondinoFaseMs = ora;
  nascondinoTenutaS = 0;
  nascondinoNota = -1;
}

void fineNascondino() {
  aloneSirioLuce = 0;
  aloneSirioRaggio = 0;
  nascondinoNota = -1;
  suonoInCorso = false;
}

// Dove sta il nascondiglio rispetto allo schermo (x = destra, y = alto, z negativo = davanti)
void nascondinoRispettoSchermo(float& x, float& y, float& z) {
  const float* d = nascondinoDirezione;
  x = orientamento[0][0] * d[0] + orientamento[0][1] * d[1] + orientamento[0][2] * d[2];
  y = orientamento[1][0] * d[0] + orientamento[1][1] * d[1] + orientamento[1][2] * d[2];
  z = orientamento[2][0] * d[0] + orientamento[2][1] * d[1] + orientamento[2][2] * d[2];
}

// L'alone (solo con NASCONDINO_ALONE_INDIZIO) dice dove cercare e quanto si è vicini: sta su Sirio, o sul bordo dalla sua parte
void aloneNascondino(float x, float y, float z, float vicino, float tenuta) {
  float px = 0, py = 0;                   // dove sta, in px dal centro (y verso il basso)
  if (z < -0.05f) { px = CAMPO_VISIVO * x / -z; py = -CAMPO_VISIVO * y / -z; }
  else {                                  // alle spalle: il bordo dalla parte più corta da girare
    float l = sqrtf(x * x + y * y);
    if (l < 0.001f) { x = 1; y = 0; l = 1; }
    px = x / l * LARGHEZZA; py = -y / l * LARGHEZZA;
  }
  giocoAloneX = LARGHEZZA / 2 + (int)constrain(px, -LARGHEZZA / 2.0f, LARGHEZZA / 2.0f);
  giocoAloneY = ALTEZZA / 2 + (int)constrain(py, -ALTEZZA / 2.0f, ALTEZZA / 2.0f);
  aloneSirioColore = mescolaColori(aspetto.colore, BIANCO, SIRIO_ALONE_BIANCO);
  if (!NASCONDINO_ALONE_INDIZIO) { aloneSirioLuce = 0; aloneSirioRaggio = 0; return; }   // nessun indizio: la si trova solo vedendola
  aloneSirioRaggio = NASCONDINO_ALONE_MIN_PX + (NASCONDINO_ALONE_MAX_PX - NASCONDINO_ALONE_MIN_PX) * vicino
                     + (NASCONDINO_ALONE_TROVATA_PX - NASCONDINO_ALONE_MAX_PX) * tenuta;   // mentre la si tiene al centro cresce ancora
  aloneSirioLuce = NASCONDINO_ALONE_LUCE_MIN + (1.0f - NASCONDINO_ALONE_LUCE_MIN) * vicino;
}

// Quasi trasparente: il suo colore si confonde con quello che ha dietro (l'alone o il cielo nero)
void rendiTrasparenteNascondino(float opacita) {
  uint16_t dietro = mescolaColori(NERO, aloneSirioColore, aloneSirioLuce * SIRIO_ALONE_CENTRO);
  aspetto.colore = mescolaColori(dietro, aspetto.colore, opacita);
}

// Fase 1: dal centro scivola fuori dallo schermo e intanto sbiadisce
void scivolaNascondino(uint32_t ora) {
  float t = (ora - nascondinoFaseMs) / 1000.0f / NASCONDINO_SCIVOLA_S;
  if (t >= 1) { nascondinoFase = NASCONDINO_CERCA; nascondinoFaseMs = ora; t = 1; }
  float s = partenzaArrivoDolci(t);
  aspetto.spostamentoX = nascondinoLato * NASCONDINO_USCITA_PX * s;
  aspetto.spostamentoY = -sinf(nascondinoSu) * NASCONDINO_USCITA_PX * s;
  aloneSirioLuce = 0;
  rendiTrasparenteNascondino(1.0f - (1.0f - NASCONDINO_OPACITA) * s);
}

// Fase 2: si cerca. Al centro e senza scatti il conto sale; fuori dal centro o con uno scatto riparte da zero
void cercaNascondino(uint32_t ora, float dt) {
  float x, y, z;
  nascondinoRispettoSchermo(x, y, z);
  float angolo = acosf(constrain(-z, -1.0f, 1.0f)) / GRADI_A_RADIANTI;      // quanto è lontana dal centro, in gradi
  float giro = sqrtf(sensi.giroX * sensi.giroX + sensi.giroY * sensi.giroY + sensi.giroZ * sensi.giroZ);
  if (giro > NASCONDINO_MOVIMENTO_GRADI_S) giocoUltimaAttivitaMs = ora;    // cercarla conta come fare qualcosa
  bool inquadrata = angolo <= NASCONDINO_TOLLERANZA_GRADI && giro <= NASCONDINO_SCATTO_GRADI_S;
  nascondinoTenutaS = inquadrata ? nascondinoTenutaS + dt : 0;
  if (inquadrata) giocoUltimaAttivitaMs = ora;

  aloneNascondino(x, y, z, 1.0f - angolo / 180.0f, min(nascondinoTenutaS / NASCONDINO_TENUTA_S, 1.0f));
  float px = z < -0.05f ? CAMPO_VISIVO * x / -z : 9999;
  float py = z < -0.05f ? -CAMPO_VISIVO * y / -z : 9999;
  if (fabsf(px) > LARGHEZZA || fabsf(py) > LARGHEZZA) { aspetto.luminosita = 0; return; }   // lontana: non si disegna
  aspetto.spostamentoX = px;
  aspetto.spostamentoY = py;
  rendiTrasparenteNascondino(NASCONDINO_OPACITA);
  if (nascondinoTenutaS >= NASCONDINO_TENUTA_S) {
    nascondinoFase = NASCONDINO_TROVATA;
    nascondinoFaseMs = ora;
    nascondinoDaX = px; nascondinoDaY = py;
    nascondinoNota = 0;
    nascondinoNotaMs = ora;
    Serial.println("nascondino: trovata");
    premiaGioco();                                   // logica_gioco.ino
  }
}

// Fase 3: trovata. Torna piena, va al centro, suona; poi il gioco finisce
void trovataNascondino(uint32_t ora) {
  float t = (ora - nascondinoFaseMs) / 1000.0f;
  if (t >= NASCONDINO_FESTA_S) { fineGioco(ora); return; }
  float s = partenzaArrivoDolci(min(t, 1.0f));                // in un secondo è di nuovo piena e al centro
  aspetto.spostamentoX = nascondinoDaX * (1.0f - s);
  aspetto.spostamentoY = nascondinoDaY * (1.0f - s);
  giocoAloneX = LARGHEZZA / 2 + (int)aspetto.spostamentoX;
  giocoAloneY = ALTEZZA / 2 + (int)aspetto.spostamentoY;
  aloneSirioRaggio = NASCONDINO_ALONE_TROVATA_PX;
  aloneSirioLuce = 1.0f - t / NASCONDINO_FESTA_S;
  rendiTrasparenteNascondino(NASCONDINO_OPACITA + (1.0f - NASCONDINO_OPACITA) * s);
  giocoUltimaAttivitaMs = ora;
}

// Le note di "trovata", una dopo l'altra senza fermare il resto
void suonoNascondino(uint32_t ora) {
  if (nascondinoNota >= 0 && (int32_t)(ora - nascondinoNotaMs) >= 0) {
    if (nascondinoNota >= NASCONDINO_NUMERO_NOTE) nascondinoNota = -1;
    else {
      suona(NASCONDINO_NOTE_HZ[nascondinoNota++], NASCONDINO_NOTA_MS);
      nascondinoNotaMs = ora + NASCONDINO_NOTA_MS;
    }
  }
  suonoInCorso = nascondinoNota >= 0;     // il microfono aspetta la fine
}

void aggiornaNascondino(uint32_t ora, float dt) {
  aspetto.luminosita = 1;
  switch (nascondinoFase) {
    case NASCONDINO_SCIVOLA: scivolaNascondino(ora);   break;
    case NASCONDINO_CERCA:   cercaNascondino(ora, dt); break;
    case NASCONDINO_TROVATA: trovataNascondino(ora);   break;
  }
  if (giocoFase == GIOCO_IN_CORSO) suonoNascondino(ora);   // se il gioco è appena finito, niente
}
