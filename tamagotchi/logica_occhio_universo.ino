// =====================================================================
//  LOGICA OCCHIO DELL'UNIVERSO — animazione segreta di Vega, la fa partire una sonda fortunata (logica_sonde.ino).
//  Con la sua musica (logica_musica_occhio.ino). 3 parti: mutazione (OCCHIO_MUTAZIONE_S: la stella diventa blu-viola, si stringe nel centro e
//  intanto crescono i raggi e il labirinto dell'occhio), tenuta (OCCHIO_TENUTA_S), ritorno (OCCHIO_RITORNO_S, al contrario).
//  Durante l'animazione: Unisono aspetta (vegaOccupato), carezza, voce e scossa non fanno niente, bisogni fermi,
//  stelline della costellazione nascoste, niente richiesta di gioco né IRRADIARE.
//  Legge l'orologio; scrive occhioAttivo, occhioForma, occhioRotazione (in dati.h) e "aspetto".
// =====================================================================

// Variabili di questo modulo (le usa solo questo file)
uint32_t occhioInizioMs = 0;    // quando è partita l'animazione

// Curva morbida: parte piano, accelera, arriva piano (0 → 0, 1 → 1)
float occhioDolce(float x) {
  x = constrain(x, 0.0f, 1.0f);
  return x * x * (3 - 2 * x);
}

void iniziaOcchioUniverso(uint32_t ora) {
  occhioAttivo = true;
  occhioInizioMs = ora;
  occhioForma = 0;
  vegaBisogni = bisogni;                             // da qui i bisogni restano fermi (bloccaBisogniVega)
  iniziaMusicaOcchio();                              // la musica parte con la trasformazione (logica_musica_occhio.ino)
  iniziaCieloOcchio(ora);                            // terremoto e caduta dei puntini del cielo (logica_cielo_occhio.ino)
  Serial.println("occhio dell'universo: inizio");
}

void fineOcchioUniverso() {
  occhioAttivo = false;
  occhioForma = 0;
  fineMusicaOcchio();
  Serial.println("occhio dell'universo: fine");
}

// Ogni fotogramma: a che punto è la mutazione (0 = stella normale, 1 = occhio intero)
void aggiornaOcchioUniverso(uint32_t ora, float dt) {
  if (!occhioAttivo) { occhioForma = 0; return; }
  float t = (ora - occhioInizioMs) / 1000.0f;
  float fineTenuta = OCCHIO_MUTAZIONE_S + OCCHIO_TENUTA_S;
  if (t >= fineTenuta + OCCHIO_RITORNO_S) { fineOcchioUniverso(); return; }
  aggiornaMusicaOcchio(t);                           // volume della musica: sale, poi sfuma
  if (t < OCCHIO_MUTAZIONE_S) occhioForma = occhioDolce(t / OCCHIO_MUTAZIONE_S);
  else if (t < fineTenuta) occhioForma = 1;
  else occhioForma = 1 - occhioDolce((t - fineTenuta) / OCCHIO_RITORNO_S);
  occhioRotazione = fmodf(occhioRotazione + OCCHIO_ROTAZIONE_GRADI_S * dt, 360);
}

// Ritocca l'aspetto: colore verso il blu-viola, piena (niente trasparenza né lampeggio), ferma al centro.
// La forma dell'occhio la disegna disegno_occhio_universo.ino.
void applicaOcchioUniverso() {
  if (occhioForma <= 0) return;
  float f = occhioForma;
  aspetto.colore = mescolaColori(aspetto.colore, OCCHIO_COLORE, f);
  aspetto.opacita += (1 - aspetto.opacita) * f;
  aspetto.luminosita = 1;
  aspetto.spostamentoX *= 1 - f;
  aspetto.spostamentoY *= 1 - f;
  aspetto.giroVerticale = 0;
}
