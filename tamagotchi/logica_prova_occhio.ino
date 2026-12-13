// =====================================================================
//  LOGICA PROVA OCCHIO — TEMPORANEO, solo per le prove: il tasto "prova" in basso a destra nel menu delle
//  impostazioni chiude il menu e fa partire subito l'occhio dell'universo con la sua musica, senza aspettare
//  la costellazione completa e la sonda fortunata. Si accende con OCCHIO_PULSANTE_PROVA in config_vega.h / config_sirio.h.
//  Per toglierlo del tutto: cancellare questo file, le OCCHIO_PULSANTE_* e le due righe che lo chiamano
//  (logica_stato.ino e disegno_menu.ino).
//  Legge sensi (clic) e gli stati della stella; chiama iniziaOcchioUniverso (logica_occhio_universo.ino).
// =====================================================================

// L'occhio può partire solo se la stella non sta facendo altro (come per le sonde); se no il tasto è spento
bool provaOcchioPossibile() {
  return !vegaAttiva && !occhioAttivo && !festaAttiva && !malataVisibile() && !esplosioneInCorso()
         && giocoFase == GIOCO_NO && unisonoFase == UNISONO_NO && gruppoFase != GRUPPO_IN_CORSO;
}

// Ogni fotogramma: un clic sul tasto, con il menu davanti, fa partire l'occhio
void controllaProvaOcchio(uint32_t ora) {
  if (!OCCHIO_PULSANTE_PROVA || !menuAperto || orarioAperto || batteriaAperta || !sensi.cliccato) return;
  if (!dentroTasto(sensi.toccoX, sensi.toccoY, OCCHIO_PULSANTE_X, OCCHIO_PULSANTE_Y)) return;
  if (!provaOcchioPossibile()) { Serial.println("prova occhio: ora la stella sta facendo altro"); return; }
  Serial.println("prova occhio: pulsante premuto");
  menuAperto = false;                                // il menu scorre via e si vede la stella che si trasforma
  sondaAttiva = false;                               // una sonda già in volo non deve far ripartire l'occhio
  iniziaOcchioUniverso(ora);
}

// Il tasto nel pannello del menu (x0 = bordo sinistro del pannello): un cerchio con scritto "prova"
void disegnaTastoProvaOcchio(M5Canvas& c, int x0) {
  if (!OCCHIO_PULSANTE_PROVA) return;
  uint16_t colore = provaOcchioPossibile() ? COLORE_VALORI : GRIGIO_LIVELLO_SPENTO;
  int x = x0 + OCCHIO_PULSANTE_X;
  c.fillCircle(x, OCCHIO_PULSANTE_Y, OCCHIO_PULSANTE_RAGGIO_PX, NERO);
  c.drawCircle(x, OCCHIO_PULSANTE_Y, OCCHIO_PULSANTE_RAGGIO_PX, colore);
  c.setTextColor(colore);
  c.setTextSize(1);
  c.setTextDatum(middle_center);
  c.drawString("prova", x, OCCHIO_PULSANTE_Y);
}
