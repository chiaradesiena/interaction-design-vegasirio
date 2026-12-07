// =====================================================================
//  LOGICA VEGA DISCO — terza animazione dello stato proprio di Vega: "Il disco di polvere".
//  Vega è circondata da un disco di polvere (scoperto nel 1983): intorno a lei si forma un anello inclinato, gira e si disperde.
//  Silenziosa. 3 parti (durate in VEGA_DISCO_DURATE_S): 0 formazione, 1 rotazione, 2 dispersione.
//  Per ora (fase 1) c'è solo Vega: scivola al centro in VEGA_DISCO_CENTRO_S, resta ferma e calma, alla fine torna dov'era.
//  Durante l'animazione: Unisono aspetta la fine (vegaOccupato), nutrimento ed energia restano fermi, la socialità
//  non scende ma sale parlando; carezza e voce non la fermano e non cambiano Vega (logica_vega_polare.ino).
//  La fa partire logica_vega.ino (iniziaVega); legge l'orologio e i bisogni; scrive "aspetto" e vegaBisogni (in dati.h).
// =====================================================================

// Variabili di questo modulo (le usa solo questo file)
float discoCentro = 0;               // quanto Vega è al centro (0 = dove la porta il suo movimento, 1 = ferma al centro)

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
}

// Ogni fotogramma durante l'animazione: per ora porta Vega al centro e alla fine la riporta dov'era
void aggiornaDiscoVega(uint32_t ora, float dt) {
  float t = (ora - vegaInizioMs) / 1000.0f;
  float durata = durataDiscoVega();
  if (t >= durata) {                               // finita
    discoCentro = 0;
    fineVega(ora);
    return;
  }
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
