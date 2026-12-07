// =====================================================================
//  DISEGNO VEGA DISCO — i puntini di polvere di "Il disco di polvere" (logica_vega_disco.ino).
//  Si chiama due volte: prima di Vega per la metà alta dell'anello (dietro), dopo Vega per la metà bassa (davanti),
//  così l'anello sembra girarle intorno in 3D. I puntini sono nel colore di Vega, sfumati nel fondo quando sono tenui.
//  Legge discoNumero, discoX/Y, discoGrandezza, discoLuce, discoDietro, aspetto.colore e coloreFondo.
// =====================================================================

// cx, cy = centro di Vega sullo schermo; dietro = true per la metà alta (prima di Vega), false per quella bassa (dopo Vega)
void disegnaVegaDisco(M5Canvas& c, int cx, int cy, bool dietro) {
  if (STATO_PROPRIO_TIPO != PROPRIO_VEGA || discoNumero <= 0) return;
  for (int i = 0; i < discoNumero; i++) {
    if (discoDietro[i] != dietro || discoLuce[i] <= 0) continue;
    int r = (int)(discoGrandezza[i] + 0.5f);
    if (r < 1) r = 1;
    c.fillCircle(cx + (int)discoX[i], cy + (int)discoY[i], r, mescolaColori(coloreFondo, aspetto.colore, discoLuce[i]));
  }
}
