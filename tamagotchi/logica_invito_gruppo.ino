// =====================================================================
//  LOGICA INVITO GRUPPO — la scritta in basso dell'Unisono di gruppo e il tocco che fa rientrare.
//  UNISONO COMUNE: non c'è più un invito da accettare: chi sente una sessione entra da sola (lo fa unisono_comune.h,
//  da qualsiasi stato e schermata). Qui resta: la scritta per chi ha invitato ed è ancora sola, e il rientro esplicito
//  (regola 10) per chi è uscita col doppio tocco: un tocco breve sulla stella, finché il gruppo si sente ancora.
//  Legge la posizione della stella e lo stato del gruppo; chiama rientraNelGruppo (radio_gruppo.ino).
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

// La scritta in basso, se c'è (senza accenti): l'invito mandato in attesa delle altre, oppure come rientrare
const char* scrittaInvitoGruppo() {
  if (schermataCorrente != HOME) return nullptr;
  if (gruppoFase == GRUPPO_INVITO) return "invito mandato";
  if (unisono::puoRientrare()) return "tocca la stella per rientrare";
  return nullptr;
}

// Ogni fotogramma sulla schermata della stella. UNISONO COMUNE (regola 10): chi è uscita non rientra da sola;
// rientra con un tocco breve sulla stella (o col tasto "invito" del menu di sinistra, o col comando "rientra")
void aggiornaInvitoGruppo() {
  if (schermataCorrente != HOME || !sensi.cliccato || !unisono::puoRientrare()) return;
  if (!toccoSullaStella(sensi.toccoX, sensi.toccoY)) return;
  if (rientraNelGruppo()) Serial.println("gruppo: rientro con un tocco sulla stella");
}
