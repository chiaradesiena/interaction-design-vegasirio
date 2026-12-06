// =====================================================================
//  LOGICA SIRIO COMPAGNA — terza animazione dello stato proprio di Sirio: "Sirio e la sua compagna".
//  Sirio è una stella doppia: intorno le gira Sirio B, una nana bianca piccolissima, scoperta perché Sirio "ondeggiava".
//  4 parti (durate in SIRIO_COMPAGNA_DURATE_S):
//  0 Sirio comincia a ondeggiare: il puntino c'è già e la tira, ma non si vede ancora;
//  1 il puntino si stacca da dietro il bordo di Sirio e si accende;
//  2 il puntino fa SIRIO_COMPAGNA_GIRI giri su un'orbita ovale (più veloce vicino, più lento lontano) e alla fine
//    passa dietro Sirio e si spegne; Sirio ondeggia sempre dalla parte opposta al puntino;
//  3 Sirio smette di ondeggiare e torna dolcemente al suo posto.
//  L'orbita è vista un po' di traverso: nella metà bassa il puntino passa davanti alla stella, in quella alta dietro.
//  La carezza e la scossa non la fermano (logica_sirio.ino le spegne durante tutte le animazioni).
//  La fa partire logica_sirio.ino (iniziaSirio); legge l'orologio; scrive compagnaSirio* (in dati.h) e "aspetto".
// =====================================================================

// Variabili di questo modulo (le usa solo questo file)
float compagnaOndeggio = 0;          // quanto ondeggia Sirio adesso (0 = ferma al suo posto, 1 = SIRIO_COMPAGNA_ONDEGGIO_PX pieni)

// Durata di tutta l'animazione, in secondi (somma delle parti)
float durataCompagnaSirio() {
  float durata = 0;
  for (int i = 0; i < SIRIO_COMPAGNA_PARTI; i++) durata += SIRIO_COMPAGNA_DURATE_S[i];
  return durata;
}

void iniziaCompagnaSirio() {
  compagnaOndeggio = 0;
  compagnaSirioLuce = 0;
  compagnaSirioX = 0;
  compagnaSirioY = 0;
}

// Posizione del puntino sull'orbita, come per i pianeti veri (Keplero): "giro" dice a che punto del giro si è
// contando il tempo (0 = punto più lontano, dietro Sirio; 2*PI = un giro intero). Sirio sta in uno dei due fuochi
// dell'ovale, così il puntino corre quando le è vicino e rallenta quando è lontano.
void posizioneCompagnaSirio(float giro) {
  const float e = SIRIO_COMPAGNA_ECCENTRICITA;
  float m = giro + PI;                             // per Keplero lo 0 è il punto più vicino: spostiamo di mezzo giro
  float a = m;                                     // angolo sull'ovale: si trova per tentativi, ogni passo più preciso
  for (int i = 0; i < 6; i++) a -= (a - e * sinf(a) - m) / (1 - e * cosf(a));
  float verso = SIRIO_COMPAGNA_ORBITA_PX * (cosf(a) - e);                 // > 0 = verso di noi (davanti), < 0 = lontano (dietro)
  float lato = SIRIO_COMPAGNA_ORBITA_PX * sqrtf(1 - e * e) * sinf(a);     // destra / sinistra
  compagnaSirioX = sirioVerso * lato;              // gira a volte in un senso, a volte nell'altro
  compagnaSirioY = verso * SIRIO_COMPAGNA_INCLINAZIONE;   // vista di traverso: davanti scende, dietro sale
  compagnaSirioDietro = verso < 0;
}

// Ogni fotogramma durante l'animazione: dove è il puntino, quanto è acceso, quanto ondeggia Sirio
void aggiornaCompagnaSirio(uint32_t ora, float dt) {
  float t = (ora - sirioInizioMs) / 1000.0f;
  if (t >= durataCompagnaSirio()) {                // finita
    compagnaSirioLuce = 0;
    compagnaOndeggio = 0;
    fineSirio(ora);
    return;
  }
  float t0 = SIRIO_COMPAGNA_DURATE_S[0], t1 = SIRIO_COMPAGNA_DURATE_S[1], t2 = SIRIO_COMPAGNA_DURATE_S[2], t3 = SIRIO_COMPAGNA_DURATE_S[3];
  // Il puntino fa i suoi giri fra l'inizio della parte 1 (distacco) e la fine della parte 2 (sparizione):
  // parte e arriva nel punto più lontano, dietro Sirio. Prima e dopo continua a girare (non si vede), per l'ondeggiamento.
  float velocita = 2 * PI * SIRIO_COMPAGNA_GIRI / (t1 + t2);   // giro al secondo, in media
  posizioneCompagnaSirio((t - t0) * velocita);

  // Luce del puntino: si accende mentre si stacca, si spegne mentre passa dietro Sirio alla fine dei giri
  float fineGiri = t0 + t1 + t2;
  if (t < t0) compagnaSirioLuce = 0;
  else if (t < t0 + t1) compagnaSirioLuce = partenzaArrivoDolci(t1 > 0 ? (t - t0) / t1 : 1);
  else if (t < fineGiri) compagnaSirioLuce = SIRIO_COMPAGNA_SPARISCE_S > 0 ? partenzaArrivoDolci(min((fineGiri - t) / SIRIO_COMPAGNA_SPARISCE_S, 1.0f)) : 1;
  else compagnaSirioLuce = 0;

  // Ondeggiamento: cresce piano nella parte 0, resta pieno durante i giri, si spegne piano nella parte 3
  if (t < t0) compagnaOndeggio = partenzaArrivoDolci(t0 > 0 ? t / t0 : 1);
  else if (t < fineGiri) compagnaOndeggio = 1;
  else compagnaOndeggio = 1 - partenzaArrivoDolci(t3 > 0 ? (t - fineGiri) / t3 : 1);
}

// Sirio si sposta dalla parte opposta al puntino, poco: come se si tenessero per mano girando
void applicaCompagnaSirio() {
  float lontanoMax = SIRIO_COMPAGNA_ORBITA_PX * (1 + SIRIO_COMPAGNA_ECCENTRICITA);   // distanza massima del puntino
  if (lontanoMax <= 0) return;
  aspetto.spostamentoX -= compagnaSirioX / lontanoMax * SIRIO_COMPAGNA_ONDEGGIO_PX * compagnaOndeggio;
  aspetto.spostamentoY -= compagnaSirioY / lontanoMax * SIRIO_COMPAGNA_ONDEGGIO_PX * compagnaOndeggio;
  aspetto.luminosita = 1;                          // anche se è solitaria, durante l'animazione non fa il lampeggio della solitudine
}
