// =====================================================================
//  LOGICA STELLE CADENTI — di notte, ogni tanto (fra STELLE_CADENTI_ATTESA_MIN_S e _MAX_S, a caso)
//  una stella cadente attraversa un pezzo di cielo in diagonale, accendendosi e spegnendosi.
//  Legge giorno/notte (logica_umore.ino); scrive stellaCadente* (le disegna disegno_stelle_cadenti.ino).
// =====================================================================

uint32_t prossimaStellaCadenteMs = 0;   // quando parte la prossima (0 = da decidere)
uint32_t partenzaStellaCadenteMs = 0;   // quando è partita quella in viaggio

// Sceglie a caso fra quanto partirà la prossima stella cadente
void programmaStellaCadente(uint32_t ora) {
  prossimaStellaCadenteMs = ora + (uint32_t)random(STELLE_CADENTI_ATTESA_MIN_S * 1000, STELLE_CADENTI_ATTESA_MAX_S * 1000 + 1);
}

// Fa partire una stella cadente: dalla parte alta del cielo, in diagonale verso il basso, a destra o a sinistra a caso
void partiStellaCadente(uint32_t ora) {
  stellaCadenteAttiva = true;
  partenzaStellaCadenteMs = ora;
  stellaCadenteX = random(LARGHEZZA / 10, LARGHEZZA * 9 / 10);
  stellaCadenteY = random(0, ALTEZZA * 4 / 10);
  float angolo = STELLE_CADENTI_ANGOLO_GRADI * PI / 180.0f;
  stellaCadenteDX = cosf(angolo) * (random(2) == 0 ? 1 : -1);
  stellaCadenteDY = sinf(angolo);
}

void aggiornaStelleCadenti(uint32_t ora, float dt) {
  if (eGiorno()) { stellaCadenteAttiva = false; prossimaStellaCadenteMs = 0; return; }   // di giorno niente stelle cadenti
  if (prossimaStellaCadenteMs == 0) programmaStellaCadente(ora);
  if (!stellaCadenteAttiva) {
    if ((int32_t)(ora - prossimaStellaCadenteMs) >= 0) partiStellaCadente(ora);
    return;
  }
  float t = (ora - partenzaStellaCadenteMs) / 1000.0f / STELLE_CADENTI_DURATA_S;   // 0 alla partenza, 1 all'arrivo
  if (t >= 1) { stellaCadenteAttiva = false; programmaStellaCadente(ora); return; }
  float velocita = STELLE_CADENTI_PERCORSO_PX / STELLE_CADENTI_DURATA_S;           // px al secondo
  stellaCadenteX += stellaCadenteDX * velocita * dt;
  stellaCadenteY += stellaCadenteDY * velocita * dt;
  stellaCadenteLuce = sinf(PI * t);                                                // si accende, poi si spegne
}
