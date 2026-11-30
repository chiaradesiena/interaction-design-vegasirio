// =====================================================================
//  LOGICA PROVA ESPLOSIONE — TEMPORANEO, solo per le prove: da esplosa (resta solo lo sfondo), un tocco
//  breve nel cerchio al centro dello schermo fa rinascere la stella come dopo Unisono (bisogni al 60%).
//  Si accende con ESPLOSIONE_PULSANTE_PROVA in config_sirio.h / config_vega.h. Per toglierlo del tutto:
//  cancellare questo file, disegnaPulsanteProva in disegno_esplosione.ino e le due righe che le chiamano.
//  Legge sensi (clic) e faseEsplosione; chiama rinasciDopoUnisono (logica_esplosione.ino).
// =====================================================================

// Vero quando il pulsante c'è: acceso in config, stella esplosa, schermata della stella senza menu
bool pulsanteProvaVisibile() {
  return ESPLOSIONE_PULSANTE_PROVA && faseEsplosione == ESPLOSIONE_SPARITA && schermataCorrente == HOME && !menuAperto;
}

// Ogni fotogramma: un clic dentro il cerchio fa rinascere la stella
void controllaPulsanteProva(uint32_t ora) {
  if (!pulsanteProvaVisibile() || !sensi.cliccato) return;
  float dx = sensi.toccoX - LARGHEZZA / 2, dy = sensi.toccoY - ALTEZZA / 2;
  if (dx * dx + dy * dy > ESPLOSIONE_PULSANTE_RAGGIO_PX * ESPLOSIONE_PULSANTE_RAGGIO_PX) return;
  Serial.println("prova: pulsante premuto");
  rinasciDopoUnisono(ora);
}
