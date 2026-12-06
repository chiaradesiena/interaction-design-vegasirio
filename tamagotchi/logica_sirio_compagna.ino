// =====================================================================
//  LOGICA SIRIO COMPAGNA — terza animazione dello stato proprio di Sirio: "Sirio e la sua compagna".
//  Sirio è una stella doppia: intorno le gira Sirio B, una nana bianca piccolissima, scoperta perché Sirio "ondeggiava".
//  4 parti (durate in SIRIO_COMPAGNA_DURATE_S):
//  0 Sirio comincia a ondeggiare: il puntino c'è già e la tira, ma non si vede ancora;
//  1 il puntino si stacca da dietro il bordo di Sirio e si accende, con una nota alta;
//  2 il puntino fa SIRIO_COMPAGNA_GIRI giri su un'orbita ovale (più veloce vicino, più lento lontano) e alla fine
//    passa dietro Sirio e si spegne, con la stessa nota più bassa; Sirio ondeggia sempre dalla parte opposta al puntino;
//  3 Sirio smette di ondeggiare e torna dolcemente al suo posto.
//  L'orbita è vista un po' di traverso: nella metà bassa il puntino passa davanti alla stella, in quella alta dietro.
//  Voce: finché si parla il puntino gira SIRIO_COMPAGNA_VOCE_VELOCITA volte più veloce e a ogni giro completo fa "tin";
//  la durata resta la stessa (verso la fine il puntino si regola per arrivare dietro Sirio in tempo).
//  La carezza e la scossa non la fermano (logica_sirio.ino le spegne durante tutte le animazioni).
//  La fa partire logica_sirio.ino (iniziaSirio); legge l'orologio e voceAttiva; scrive compagnaSirio* (in dati.h),
//  "aspetto" e suona con suona().
// =====================================================================

// Variabili di questo modulo (le usa solo questo file)
float compagnaOndeggio = 0;          // quanto ondeggia Sirio adesso (0 = ferma al suo posto, 1 = SIRIO_COMPAGNA_ONDEGGIO_PX pieni)
float compagnaGiro = 0;              // a che punto dei giri è il puntino (0 = dietro Sirio al distacco; 2*PI = un giro in più)
int   compagnaGiriInteri = 0;        // quanti giri interi ha già fatto (per il "tin")
float compagnaVelocitaVoce = 1;      // quanto va più veloce per la voce adesso (1 = normale; cambia piano, senza scatti)
float compagnaMeta = -1;             // negli ultimi secondi: dove deve arrivare il puntino alla fine dei giri (-1 = non ancora deciso)
bool  compagnaMetaConVoce = false;   // la meta è stata decisa mentre si parlava (se cambia, si ricalcola)
bool  compagnaDistaccoSuonato = false;   // la nota del distacco è già suonata
bool  compagnaRientroSuonato = false;    // la nota del rientro è già suonata

// Durata di tutta l'animazione, in secondi (somma delle parti)
float durataCompagnaSirio() {
  float durata = 0;
  for (int i = 0; i < SIRIO_COMPAGNA_PARTI; i++) durata += SIRIO_COMPAGNA_DURATE_S[i];
  return durata;
}

// Velocità media del puntino senza voce, in giri (angoli) al secondo: i giri stanno giusti fra distacco e sparizione
float velocitaCompagnaSirio() {
  float tempoGiri = SIRIO_COMPAGNA_DURATE_S[1] + SIRIO_COMPAGNA_DURATE_S[2];
  return tempoGiri > 0 ? 2 * PI * SIRIO_COMPAGNA_GIRI / tempoGiri : 0;
}

void iniziaCompagnaSirio() {
  compagnaOndeggio = 0;
  compagnaSirioLuce = 0;
  compagnaSirioX = 0;
  compagnaSirioY = 0;
  compagnaGiro = -velocitaCompagnaSirio() * SIRIO_COMPAGNA_DURATE_S[0];   // arriva dietro Sirio proprio al distacco
  compagnaGiriInteri = (int)floorf(compagnaGiro / (2 * PI));
  compagnaVelocitaVoce = 1;
  compagnaMeta = -1;
  compagnaDistaccoSuonato = false;
  compagnaRientroSuonato = false;
}

// Posizione del puntino sull'orbita, come per i pianeti veri (Keplero): "giro" dice a che punto del giro si è
// contando il tempo (0 = punto più lontano, dietro Sirio; 2*PI = un giro intero). Sirio sta in uno dei due fuochi
// dell'ovale, così il puntino corre quando le è vicino e rallenta quando è lontano.
void posizioneCompagnaSirio(float giro) {
  const float e = SIRIO_COMPAGNA_ECCENTRICITA;
  float m = fmodf(giro, 2 * PI) + PI;              // per Keplero lo 0 è il punto più vicino: spostiamo di mezzo giro
  float a = m;                                     // angolo sull'ovale: si trova per tentativi, ogni passo più preciso
  for (int i = 0; i < 6; i++) a -= (a - e * sinf(a) - m) / (1 - e * cosf(a));
  float verso = SIRIO_COMPAGNA_ORBITA_PX * (cosf(a) - e);                 // > 0 = verso di noi (davanti), < 0 = lontano (dietro)
  float lato = SIRIO_COMPAGNA_ORBITA_PX * sqrtf(1 - e * e) * sinf(a);     // destra / sinistra
  compagnaSirioX = sirioVerso * lato;              // gira a volte in un senso, a volte nell'altro
  compagnaSirioY = verso * SIRIO_COMPAGNA_INCLINAZIONE;   // vista di traverso: davanti scende, dietro sale
  compagnaSirioDietro = verso < 0;
}

// Quanto avanza il puntino in questo fotogramma. Normalmente: velocità media, per la voce se si parla.
// Negli ultimi SIRIO_COMPAGNA_ARRIVO_S secondi dei giri sceglie un punto d'arrivo "dietro Sirio" (un numero intero
// di giri) e regola la velocità per arrivarci proprio alla fine, così la durata resta sempre la stessa.
void avanzaCompagnaSirio(float t, float dt) {
  float t0 = SIRIO_COMPAGNA_DURATE_S[0];
  float fineGiri = t0 + SIRIO_COMPAGNA_DURATE_S[1] + SIRIO_COMPAGNA_DURATE_S[2];
  float velocita = velocitaCompagnaSirio();
  // Voce: conta solo quando il puntino si vede (dal distacco alla sparizione); la velocità cambia piano
  bool voce = voceAttiva && t >= t0 && t < fineGiri;
  float voluta = voce ? SIRIO_COMPAGNA_VOCE_VELOCITA : 1.0f;
  float k = SIRIO_COMPAGNA_VOCE_CAMBIO_S > 0 ? min(dt / SIRIO_COMPAGNA_VOCE_CAMBIO_S, 1.0f) : 1.0f;
  compagnaVelocitaVoce += (voluta - compagnaVelocitaVoce) * k;

  float rimasto = fineGiri - t;
  if (t >= t0 && rimasto > 0 && rimasto <= SIRIO_COMPAGNA_ARRIVO_S) {
    if (compagnaMeta < 0 || compagnaMetaConVoce != voce) {   // si decide (o si ridecide se la voce è cambiata) dove arrivare
      float stima = compagnaGiro + velocita * compagnaVelocitaVoce * rimasto;
      compagnaMeta = 2 * PI * roundf(stima / (2 * PI));
      if (compagnaMeta - compagnaGiro < 0.5f * velocita * rimasto) compagnaMeta += 2 * PI;   // mai troppo lento
      compagnaMetaConVoce = voce;
    }
    compagnaGiro += (compagnaMeta - compagnaGiro) / rimasto * dt;
  } else {
    compagnaGiro += velocita * compagnaVelocitaVoce * dt;
  }
}

// Suoni: nota alta al distacco, la stessa più bassa quando passa dietro Sirio alla fine, "tin" a ogni giro fatto parlando
void suoniCompagnaSirio(float t) {
  float t0 = SIRIO_COMPAGNA_DURATE_S[0];
  float fineGiri = t0 + SIRIO_COMPAGNA_DURATE_S[1] + SIRIO_COMPAGNA_DURATE_S[2];
  if (!compagnaDistaccoSuonato && t >= t0) {
    compagnaDistaccoSuonato = true;
    suona(SIRIO_COMPAGNA_DISTACCO_HZ, SIRIO_COMPAGNA_DISTACCO_MS);
  }
  if (!compagnaRientroSuonato && t >= fineGiri - SIRIO_COMPAGNA_SPARISCE_S) {
    compagnaRientroSuonato = true;
    suona(SIRIO_COMPAGNA_RIENTRO_HZ, SIRIO_COMPAGNA_RIENTRO_MS);
  }
  int giri = (int)floorf(compagnaGiro / (2 * PI));
  if (giri > compagnaGiriInteri) {                 // un giro completo (il puntino è passato dietro Sirio)
    compagnaGiriInteri = giri;
    // giri >= 1: il passaggio del distacco non conta; l'ultimo passaggio (la sparizione) ha già la sua nota
    if (voceAttiva && giri >= 1 && t < fineGiri - SIRIO_COMPAGNA_SPARISCE_S) suona(SIRIO_COMPAGNA_TIN_HZ, SIRIO_COMPAGNA_TIN_MS);
  }
}

// Ogni fotogramma durante l'animazione: dove è il puntino, quanto è acceso, quanto ondeggia Sirio, i suoni
void aggiornaCompagnaSirio(uint32_t ora, float dt) {
  float t = (ora - sirioInizioMs) / 1000.0f;
  if (t >= durataCompagnaSirio()) {                // finita
    compagnaSirioLuce = 0;
    compagnaOndeggio = 0;
    fineSirio(ora);
    return;
  }
  float t0 = SIRIO_COMPAGNA_DURATE_S[0], t1 = SIRIO_COMPAGNA_DURATE_S[1], t3 = SIRIO_COMPAGNA_DURATE_S[3];
  float fineGiri = t0 + t1 + SIRIO_COMPAGNA_DURATE_S[2];
  // Il puntino fa i suoi giri fra l'inizio della parte 1 (distacco) e la fine della parte 2 (sparizione):
  // parte e arriva nel punto più lontano, dietro Sirio. Prima e dopo continua a girare (non si vede), per l'ondeggiamento.
  avanzaCompagnaSirio(t, dt);
  posizioneCompagnaSirio(compagnaGiro);
  suoniCompagnaSirio(t);

  // Luce del puntino: si accende mentre si stacca, si spegne mentre passa dietro Sirio alla fine dei giri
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
