// =====================================================================
//  LOGICA USCITA GRUPPO — in qualsiasi momento una stella può lasciare l'Unisono di gruppo con due tocchi
//  veloci sulla stella: mentre aspetta le altre (schermata normale) o mentre suona (galassia).
//  UNISONO COMUNE (regola 6): è un'uscita personale (unisono::esci): niente FINE, le altre creature continuano.
//  Dopo, la stella non rientra da sola: serve un gesto (logica_invito_gruppo.ino).
//  Legge sensi (tocco breve) e la posizione della stella; chiama esciDalGruppo (radio_gruppo.ino).
// =====================================================================

uint32_t uscitaPrimoToccoMs = 0;      // quando c'è stato il primo dei due tocchi (0 = nessuno in attesa del secondo)

// Il dito ha toccato dentro il cerchio di centro (cx, cy) e raggio r?
bool toccoDentroCerchio(int x, int y, int cx, int cy, float r) {
  float dx = x - cx, dy = y - cy;
  return dx * dx + dy * dy <= r * r;
}

// Due tocchi brevi sulla stella entro GRUPPO_DOPPIO_TOCCO_MS. Conta solo i tocchi fatti quando si è già nel gruppo,
// così il tocco che fa rientrare non diventa il primo dei due
bool doppioToccoSullaStella(int cx, int cy, float raggio, uint32_t ora) {
  if (!sensi.cliccato || gruppoFase == GRUPPO_LIBERO) return false;
  if (!toccoDentroCerchio(sensi.toccoX, sensi.toccoY, cx, cy, raggio * INVITO_TOCCO_MARGINE)) { uscitaPrimoToccoMs = 0; return false; }
  if (uscitaPrimoToccoMs != 0 && ora - uscitaPrimoToccoMs <= GRUPPO_DOPPIO_TOCCO_MS) { uscitaPrimoToccoMs = 0; return true; }
  uscitaPrimoToccoMs = ora == 0 ? 1 : ora;
  return false;
}

// Nella schermata normale (si aspettano le altre stelle): due tocchi sulla stella, e si esce
void controllaUscitaGruppoHome(uint32_t ora) {
  if (schermataCorrente != HOME) return;
  if (doppioToccoSullaStella(centroStellaX(), centroStellaY(), aspetto.raggio, ora)) esciDalGruppo();
}

// Nella galassia: due tocchi sulla propria stella, al centro, e si esce (la galassia si chiude da sola)
void controllaUscitaGruppoGalassia(uint32_t ora) {
  if (doppioToccoSullaStella(unisonoCentroX, unisonoCentroY, aspettoUnisono.raggio, ora)) esciDalGruppo();
}
