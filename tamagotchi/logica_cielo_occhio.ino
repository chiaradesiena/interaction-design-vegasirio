// =====================================================================
//  LOGICA CIELO OCCHIO — cosa succede allo sfondo durante l'occhio dell'universo (logica_occhio_universo.ino):
//  scosse di terremoto sempre più forti, i puntini si staccano e cadono finché ne resta OCCHIO_CIELO_RESTANO,
//  poi quelli rimasti si spengono e compare un filo sinuoso, che si spezza poco prima della fine.
//  Dopo la fine i puntini si riaccendono uno alla volta in OCCHIO_CIELO_RITORNO_S secondi.
//  Legge l'orologio e "cielo"; scrive cieloOcchio* e filoOcchio* (in dati.h). Non disegna: lo fanno
//  disegnaCielo (disegno_cielo.ino) e disegnaFiloOcchio (disegno_filo_occhio.ino).
// =====================================================================

// Variabili di questo modulo (le usa solo questo file)
uint32_t cieloOcchioInizioMs = 0;               // quando è cominciata l'animazione
uint32_t cieloOcchioPrimaMs = 0;                // l'ora del fotogramma prima
float cieloOcchioCadeS[PUNTI_SULLA_SFERA];      // a che secondo si stacca ogni puntino (negativo = non cade)
float cieloOcchioRitardo[PUNTI_SULLA_SFERA];    // quando si riaccende ogni puntino (0 = per primo, 1 = per ultimo)
float scossaCieloForza = 0;                     // forza del colpo in corso: 1 appena arriva, poi si smorza
float scossaCieloX = 1, scossaCieloY = 0;       // direzione del colpo in corso
float scossaCieloProssimaS = 0;                 // a che secondo arriva il prossimo colpo

// Durata di tutta l'animazione dell'occhio, in secondi
float durataOcchio() {
  return OCCHIO_MUTAZIONE_S + OCCHIO_TENUTA_S + OCCHIO_RITORNO_S;
}

// Quanto ci mette un puntino a uscire dallo schermo, anche se parte dal bordo alto
float durataCadutaCielo() {
  return sqrtf(2 * (ALTEZZA + 90) / OCCHIO_CADUTA_GRAVITA_PX);
}

// Sceglie quali puntini di un gruppo cadono e quando: mescola l'elenco, i primi cadono (pochi all'inizio, poi sempre
// più fitti), gli altri restano. L'ultimo parte in tempo per essere fuori dallo schermo a OCCHIO_CADUTA_FINE_S
void scegliCadute(int* elenco, int numero) {
  for (int i = numero - 1; i > 0; i--) {
    int j = min((int)(casuale01() * (i + 1)), i);
    int tmp = elenco[i]; elenco[i] = elenco[j]; elenco[j] = tmp;
  }
  int cadono = numero - (int)(numero * OCCHIO_CIELO_RESTANO + 0.5f);
  float ultimaS = max(OCCHIO_CADUTA_FINE_S - durataCadutaCielo(), OCCHIO_CADUTA_INIZIO_S);
  for (int i = 0; i < numero; i++) {
    float quando = powf((i + 1) / (float)max(cadono, 1), OCCHIO_CADUTA_CRESCENDO);
    cieloOcchioCadeS[elenco[i]] = i < cadono ? OCCHIO_CADUTA_INIZIO_S + (ultimaS - OCCHIO_CADUTA_INIZIO_S) * quando : -1;
  }
}

// Comincia l'occhio: i puntini che si vedono adesso e quelli fuori dallo schermo si scelgono a parte,
// così sullo schermo ne resta davvero la parte voluta
void iniziaCieloOcchio(uint32_t ora) {
  static int visibili[PUNTI_SULLA_SFERA], nascosti[PUNTI_SULLA_SFERA];
  int nVisibili = 0, nNascosti = 0;
  for (int i = 0; i < PUNTI_SULLA_SFERA; i++) {
    int x, y;
    bool dentro = proietta(orientamento, cielo[i], x, y) && x >= 0 && x < LARGHEZZA && y >= 0 && y < ALTEZZA;
    if (dentro) visibili[nVisibili++] = i;
    else nascosti[nNascosti++] = i;
    cieloOcchioX[i] = cieloOcchioY[i] = cieloOcchioScia[i] = 0;
    cieloOcchioLuce[i] = 1;
    cieloOcchioRitardo[i] = casuale01();
  }
  scegliCadute(visibili, nVisibili);
  scegliCadute(nascosti, nNascosti);
  cieloOcchioAttivo = true;
  cieloOcchioInizioMs = cieloOcchioPrimaMs = ora;
  scossaCieloForza = 0;
  scossaCieloProssimaS = 0;
  filoOcchioLungo = filoOcchioRottura = 0;
}

// Quanto trema il cielo al secondo t (0-1): cresce fino alla fine della caduta, poi si calma e si ferma col buio
float ampiezzaTerremoto(float t) {
  if (t < OCCHIO_CADUTA_FINE_S) return t / OCCHIO_CADUTA_FINE_S;
  return constrain((OCCHIO_BUIO_INIZIO_S - t) / max(OCCHIO_BUIO_INIZIO_S - OCCHIO_CADUTA_FINE_S, 0.1f), 0.0f, 1.0f);
}

// I colpi di terremoto: arrivano a intervalli irregolari, in una direzione a caso, e si smorzano in fretta
void aggiornaColpiCielo(float t, float dt) {
  scossaCieloForza *= expf(-dt / OCCHIO_SCOSSA_SMORZA_S);
  if (t < scossaCieloProssimaS) return;
  scossaCieloForza = 0.6f + 0.4f * casuale01();
  float angolo = casuale01() * 2 * PI;
  scossaCieloX = cosf(angolo);
  scossaCieloY = sinf(angolo);
  scossaCieloProssimaS = t + OCCHIO_SCOSSA_PAUSA_MIN_S + casuale01() * (OCCHIO_SCOSSA_PAUSA_MAX_S - OCCHIO_SCOSSA_PAUSA_MIN_S);
}

// Dove sta ogni puntino rispetto al suo posto: il colpo (tutti insieme), il suo tremito e, se si è staccato, la caduta
void muoviPuntiniOcchio(float t) {
  float forza = ampiezzaTerremoto(t) * OCCHIO_SCOSSA_PX * (OCCHIO_TREMITO + (1 - OCCHIO_TREMITO) * scossaCieloForza);
  float onda = sinf(2 * PI * OCCHIO_SCOSSA_HZ * t) * forza * 0.6f;
  float luce = constrain(1 - (t - OCCHIO_BUIO_INIZIO_S) / OCCHIO_BUIO_DURATA_S, 0.0f, 1.0f);
  for (int i = 0; i < PUNTI_SULLA_SFERA; i++) {
    float giro = 2 * PI * (OCCHIO_SCOSSA_HZ * 1.3f * t + cielo[i].fase * 7);   // ognuno trema per conto suo
    cieloOcchioX[i] = scossaCieloX * onda + cosf(giro) * forza * 0.4f;
    cieloOcchioY[i] = scossaCieloY * onda + sinf(giro * 1.17f) * forza * 0.4f;
    cieloOcchioScia[i] = 0;
    cieloOcchioLuce[i] = luce;
    float caduta = t - cieloOcchioCadeS[i];          // da quanti secondi sta cadendo
    if (cieloOcchioCadeS[i] < 0 || caduta <= 0) continue;
    cieloOcchioY[i] += OCCHIO_CADUTA_GRAVITA_PX * caduta * caduta / 2;
    cieloOcchioScia[i] = min(OCCHIO_CADUTA_GRAVITA_PX * caduta * OCCHIO_CADUTA_SCIA_S, OCCHIO_CADUTA_SCIA_MAX_PX);
    if (caduta >= durataCadutaCielo()) cieloOcchioLuce[i] = 0;   // è uscito: non si vede più
  }
}

// Il filo: attraversa lo schermo da sinistra a destra, ondeggia e, a OCCHIO_FILO_ROTTURA_PRIMA_S dalla fine, si spezza
void aggiornaFiloOcchio(float t) {
  float rotturaS = durataOcchio() - OCCHIO_FILO_ROTTURA_PRIMA_S;
  filoOcchioTempo = t;
  filoOcchioLungo = t < durataOcchio() ? occhioDolce((t - OCCHIO_BUIO_INIZIO_S) / OCCHIO_FILO_COMPARSA_S) : 0;
  filoOcchioRottura = constrain((t - rotturaS) / OCCHIO_FILO_ROTTURA_S, 0.0f, 1.0f);
}

// Dopo la fine: i puntini sono di nuovo tutti al loro posto e si riaccendono uno alla volta (t = secondi dalla fine)
void riaccendiCieloOcchio(float t) {
  float accensione = OCCHIO_CIELO_RITORNO_S * 0.3f;  // quanto ci mette ognuno ad accendersi
  for (int i = 0; i < PUNTI_SULLA_SFERA; i++) {
    cieloOcchioX[i] = cieloOcchioY[i] = cieloOcchioScia[i] = 0;
    cieloOcchioLuce[i] = constrain((t - cieloOcchioRitardo[i] * (OCCHIO_CIELO_RITORNO_S - accensione)) / accensione, 0.0f, 1.0f);
  }
  if (t >= OCCHIO_CIELO_RITORNO_S) cieloOcchioAttivo = false;   // tutto come prima
}

// Ogni fotogramma, in qualunque schermata: così il cielo torna anche se intanto comincia Unisono
void aggiornaCieloOcchio(uint32_t ora) {
  if (!cieloOcchioAttivo) return;
  float t = (ora - cieloOcchioInizioMs) / 1000.0f;
  float dt = (ora - cieloOcchioPrimaMs) / 1000.0f;
  cieloOcchioPrimaMs = ora;
  aggiornaFiloOcchio(t);
  if (t >= durataOcchio()) { riaccendiCieloOcchio(t - durataOcchio()); return; }
  aggiornaColpiCielo(t, dt);
  muoviPuntiniOcchio(t);
}
