// =====================================================================
//  DISEGNO SCIA VEGA — disegna i puntini della scia che Vega lascia mentre scivola (logica_vega.ino).
//  Legge sciaX, sciaY, sciaNatoMs, sciaColore; ogni puntino passa dal colore della stella al colore dello sfondo.
// =====================================================================

void disegnaSciaVega(M5Canvas& c) {
  if (STATO_PROPRIO_TIPO != PROPRIO_VEGA) return;
  uint32_t ora = millis();
  for (int i = 0; i < VEGA_SCIA_MAX; i++) {
    if (!sciaViva[i]) continue;
    float eta = (ora - sciaNatoMs[i]) / (float)VEGA_SCIA_DURATA_MS;   // 0 = appena nato, 1 = spento
    if (eta >= 1) continue;
    c.fillCircle((int)sciaX[i], (int)sciaY[i], VEGA_SCIA_PUNTINO_PX, mescolaColori(sciaColore[i], coloreFondo, eta));
  }
}
