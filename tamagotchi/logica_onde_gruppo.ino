// =====================================================================
//  LOGICA ONDE GRUPPO — Unisono di gruppo: quando una stella suona la sua nota pulsa una volta (una molla che la
//  gonfia e la sgonfia, con un piccolo rimbalzo) e lancia un'onda: un cerchio di puntini nel suo colore che si allarga
//  e svanisce. Quando l'onda passa sopra un'altra stella, quella si illumina appena. Vale anche per la propria stella
//  al centro. Al posto dell'effetto di prima (la stella che suona si ingrandiva e diventava bianca).
//  I puntini delle creature di altre specie si accendono come prima e lanciano un'onda bianca.
//  La fanno partire logica_melodia_frigia.ino (pulsaMiaGruppo) e logica_unisono_gruppo.ino (pulsaStellaGruppo);
//  legge galassia, galassiaX/Y, unisonoCentroX/Y; scrive onda* (in dati.h), aspettoUnisono e aspettiGalassia.
// =====================================================================

// Variabili di questo modulo (le usa solo questo file)
Molla pulsazioneMia = {0, 0};                  // quanto è gonfia in più la propria stella (0 = normale, 0.3 = 30% più grande)
Molla pulsazione[UNISONO_MAX_STELLE];          // lo stesso, per ogni stella della galassia
float toccoMia = 0;                            // quanto è illuminata la propria stella da un'onda (0 = normale)
float tocco[UNISONO_MAX_STELLE];               // lo stesso, per ogni stella della galassia
bool ondaViva[GRUPPO_ONDA_MAX];                // l'onda c'è ancora
uint32_t ondaInizioMs[GRUPPO_ONDA_MAX];        // quando è partita
int ondaChi[GRUPPO_ONDA_MAX];                  // chi l'ha lanciata (numero nella galassia; -1 = la propria stella): lei non si illumina
uint16_t ondaToccate[GRUPPO_ONDA_MAX];         // quali stelle ha già toccato (un bit per stella; il bit UNISONO_MAX_STELLE è la propria)

// Inizio del gruppo: niente onde, nessuna stella gonfia o illuminata
void iniziaOndeGruppo() {
  pulsazioneMia = {0, 0};
  toccoMia = 0;
  for (int i = 0; i < UNISONO_MAX_STELLE; i++) {
    pulsazione[i] = {0, 0};
    tocco[i] = 0;
  }
  for (int k = 0; k < GRUPPO_ONDA_MAX; k++) {
    ondaViva[k] = false;
    ondaLuce[k] = 0;
  }
}

// Una nuova onda da (x, y); se ce ne sono già troppe prende il posto della più vecchia
void lanciaOndaGruppo(float x, float y, uint16_t colore, int chi) {
  int scelta = 0;
  for (int k = 0; k < GRUPPO_ONDA_MAX; k++) {
    if (!ondaViva[k]) { scelta = k; break; }
    if ((int32_t)(ondaInizioMs[k] - ondaInizioMs[scelta]) < 0) scelta = k;   // la più vecchia
  }
  ondaViva[scelta] = true;
  ondaInizioMs[scelta] = millis();
  ondaChi[scelta] = chi;
  ondaToccate[scelta] = 0;
  ondaX[scelta] = x;
  ondaY[scelta] = y;
  ondaRaggio[scelta] = 0;
  ondaLuce[scelta] = GRUPPO_ONDA_LUCE;
  ondaColore[scelta] = colore;
}

// La spinta che fa gonfiare una stella: la molla poi la riporta normale
float spintaPulsazioneGruppo() {
  return GRUPPO_PULSA_FORZA * 2 * PI * GRUPPO_PULSA_FREQUENZA;
}

// Suona la propria stella: pulsa e lancia l'onda dal centro
void pulsaMiaGruppo() {
  pulsazioneMia.velocita += spintaPulsazioneGruppo();
  lanciaOndaGruppo(unisonoCentroX, unisonoCentroY, aspetto.colore, -1);
}

// Suona la stella numero i della galassia: pulsa (i puntini delle altre creature no: si accendono) e lancia l'onda
void pulsaStellaGruppo(int i) {
  if (i < 0 || i >= numeroGalassia) return;
  if (!galassia[i].puntino) pulsazione[i].velocita += spintaPulsazioneGruppo();
  lanciaOndaGruppo(galassiaX[i], galassiaY[i], galassia[i].puntino ? BIANCO : galassia[i].colore, i);
}

// Quanto più grande disegnare una stella che pulsa (mai meno della metà né più del doppio)
float fattorePulsazioneGruppo(const Molla& m) {
  float f = 1 + m.valore;
  if (f < 0.5f) f = 0.5f;
  if (f > 2.0f) f = 2.0f;
  return f;
}

// L'onda k ha toccato la stella "chi" (-1 = la propria): si illumina, tanto più quanto l'onda è ancora accesa
void toccaStellaGruppo(int k, int chi) {
  float quanto = GRUPPO_ONDA_LUCE > 0 ? GRUPPO_TOCCO_LUCE * ondaLuce[k] / GRUPPO_ONDA_LUCE : 0;
  if (chi < 0) { toccoMia = max(toccoMia, quanto); return; }
  tocco[chi] = max(tocco[chi], quanto);
  if (galassia[chi].puntino) galassia[chi].luce = max(galassia[chi].luce, quanto);   // il puntino di un'altra creatura si accende un po'
}

// Ogni fotogramma, dopo le orbite: onde che si allargano, stelle toccate, molle; poi ritocca l'aspetto delle stelle
void applicaOndeGruppo(uint32_t ora, float dt) {
  // Le onde si allargano e si spengono; quando passano sopra una stella la illuminano (una volta sola per onda)
  for (int k = 0; k < GRUPPO_ONDA_MAX; k++) {
    if (!ondaViva[k]) continue;
    int32_t passati = (int32_t)(ora - ondaInizioMs[k]);   // con segno: l'onda può essere nata un attimo dopo "ora" (stesso fotogramma)
    float t = passati > 0 ? passati / 1000.0f : 0;        // prima veniva un numero enorme e l'onda spariva subito
    if (t >= GRUPPO_ONDA_DURATA_S) { ondaViva[k] = false; ondaLuce[k] = 0; continue; }
    ondaRaggio[k] = GRUPPO_ONDA_VELOCITA_PX_S * t;
    ondaLuce[k] = GRUPPO_ONDA_LUCE * (1 - t / GRUPPO_ONDA_DURATA_S);
    for (int j = -1; j < numeroGalassia; j++) {
      if (j == ondaChi[k]) continue;
      int bit = j < 0 ? UNISONO_MAX_STELLE : j;
      if (ondaToccate[k] & (1 << bit)) continue;
      float dx = (j < 0 ? unisonoCentroX : galassiaX[j]) - ondaX[k];
      float dy = (j < 0 ? unisonoCentroY : galassiaY[j]) - ondaY[k];
      if (ondaRaggio[k] * ondaRaggio[k] < dx * dx + dy * dy) continue;   // non ci è ancora arrivata
      ondaToccate[k] |= (1 << bit);
      toccaStellaGruppo(k, j);
    }
  }
  // Le stelle toccate tornano piano normali; le molle della pulsazione le riportano alla loro grandezza
  float spegni = GRUPPO_TOCCO_SPEGNIMENTO_S > 0 ? dt / GRUPPO_TOCCO_SPEGNIMENTO_S : 1;
  toccoMia = max(toccoMia - spegni, 0.0f);
  aggiornaMolla(pulsazioneMia, 0, GRUPPO_PULSA_FREQUENZA, GRUPPO_PULSA_SMORZAMENTO, dt);
  aspettoUnisono.raggio *= fattorePulsazioneGruppo(pulsazioneMia);
  aspettoUnisono.colore = schiarisciColore(aspettoUnisono.colore, toccoMia);
  for (int i = 0; i < numeroGalassia; i++) {
    tocco[i] = max(tocco[i] - spegni, 0.0f);
    aggiornaMolla(pulsazione[i], 0, GRUPPO_PULSA_FREQUENZA, GRUPPO_PULSA_SMORZAMENTO, dt);
    if (galassia[i].puntino) continue;           // il puntino si disegna con la sua luce (disegno_puntino_test.ino)
    aspettiGalassia[i].raggio *= fattorePulsazioneGruppo(pulsazione[i]);
    aspettiGalassia[i].colore = schiarisciColore(galassia[i].colore, tocco[i]);
  }
}
