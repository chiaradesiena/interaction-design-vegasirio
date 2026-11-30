// =====================================================================
//  LOGICA INVITO GRUPPO — la stella che riceve un invito all'Unisono di gruppo: in basso sullo schermo compare
//  "Accettare l'invito?" e un tocco sulla stella lo accetta (accettaInvitoGruppo, radio_gruppo.ino).
//  Legge sensi (tocco breve), la posizione della stella e lo stato del gruppo; scrive solo il gruppo (tramite radio_gruppo.ino).
// =====================================================================

// Dove sta adesso il centro della stella sullo schermo, in px (come in schermataHome)
int centroStellaX() { return LARGHEZZA / 2 + (int)(dragX.valore + aspetto.spostamentoX); }
int centroStellaY() { return ALTEZZA / 2 + (int)(dragY.valore + aspetto.spostamentoY); }

// Il dito ha toccato la stella? (un po' più larga della stella, perché sia facile da prendere)
bool toccoSullaStella(int x, int y) {
  float r = aspetto.raggio * INVITO_TOCCO_MARGINE;
  float dx = x - centroStellaX(), dy = y - centroStellaY();
  return dx * dx + dy * dy <= r * r;
}

// La scritta sotto la stella, se c'è: l'invito da accettare, oppure l'invito già accettato in attesa delle altre
const char* scrittaInvitoGruppo() {
  if (schermataCorrente != HOME) return nullptr;
  if (invitoGruppoInArrivo()) return "Accettare l'invito?";
  if (gruppoFase == GRUPPO_RACCOLTA && !gruppoSonoOrigine) return "invito accettato";
  return nullptr;
}

// Ogni fotogramma sulla schermata della stella: un tocco breve sulla stella, con un invito in arrivo, lo accetta
void aggiornaInvitoGruppo() {
  if (schermataCorrente != HOME || !sensi.cliccato) return;
  if (!invitoGruppoInArrivo() || !toccoSullaStella(sensi.toccoX, sensi.toccoY)) return;
  accettaInvitoGruppo();
}
