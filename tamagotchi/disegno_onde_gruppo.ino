// =====================================================================
//  DISEGNO ONDE GRUPPO — Unisono di gruppo: le onde lanciate dalle stelle che suonano (logica_onde_gruppo.ino).
//  Ogni onda è un cerchio di puntini nel colore di chi l'ha lanciata, che sfuma nel nero mentre si allarga.
//  Si disegna sopra il cielo e sotto le stelle. Legge ondaX/Y, ondaRaggio, ondaLuce, ondaColore.
// =====================================================================

void disegnaOndeGruppo(M5Canvas& c) {
  if (schermataCorrente != UNISONO_GRUPPO) return;
  for (int k = 0; k < GRUPPO_ONDA_MAX; k++) {
    if (ondaLuce[k] <= 0.02f || ondaRaggio[k] < 1) continue;
    int puntini = (int)(2 * PI * ondaRaggio[k] / GRUPPO_ONDA_PASSO_PX);   // più grande il cerchio, più puntini
    if (puntini < 6) puntini = 6;
    if (puntini > GRUPPO_ONDA_PUNTINI_MAX) puntini = GRUPPO_ONDA_PUNTINI_MAX;
    uint16_t colore = mescolaColori(NERO, ondaColore[k], ondaLuce[k]);
    for (int p = 0; p < puntini; p++) {
      float a = 2 * PI * p / puntini;
      int x = (int)(ondaX[k] + ondaRaggio[k] * cosf(a));
      int y = (int)(ondaY[k] + ondaRaggio[k] * sinf(a));
      if (x < -2 || x > LARGHEZZA + 2 || y < -2 || y > ALTEZZA + 2) continue;   // fuori dallo schermo
      if (GRUPPO_ONDA_PUNTINO_PX <= 0) c.drawPixel(x, y, colore);
      else c.fillCircle(x, y, GRUPPO_ONDA_PUNTINO_PX, colore);
    }
  }
}
