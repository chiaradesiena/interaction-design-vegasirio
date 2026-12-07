// =====================================================================
//  DISEGNO SCIA SCOSSA — la scia di puntini dietro la stella mentre la scossa sta ricaricando l'energia.
//  Si allunga man mano. Legge sciaScossa* (in dati.h, li scrive logica_scossa.ino).
// =====================================================================

// Ripercorre all'indietro la strada fatta dalla stella e mette tre file di puntini, sempre più piccoli e spenti
void disegnaSciaScossa(M5Canvas& c) {
  if (sciaScossaQuanto <= 0.01f) return;
  float inizio = sciaScossaRaggio * SCOSSA_SCIA_PARTENZA;          // il primo pezzo sta sotto la stella
  float lunghezza = SCOSSA_SCIA_LUNGHEZZA_PX * sciaScossaQuanto;
  float percorsa = 0, prossimo = inizio;
  for (int i = 1; i < sciaScossaNumero; i++) {
    int a = (sciaScossaTesta - i + 1 + SCOSSA_SCIA_POSIZIONI) % SCOSSA_SCIA_POSIZIONI;   // posizione più recente
    int b = (sciaScossaTesta - i + SCOSSA_SCIA_POSIZIONI) % SCOSSA_SCIA_POSIZIONI;       // quella prima
    float dx = sciaScossaX[b] - sciaScossaX[a], dy = sciaScossaY[b] - sciaScossaY[a];
    float tratto = sqrtf(dx * dx + dy * dy);
    if (tratto < 0.5f) continue;
    while (prossimo <= percorsa + tratto) {
      float eta = (prossimo - inizio) / lunghezza;                 // 0 = vicino alla stella, 1 = fine della coda
      if (eta >= 1) return;
      float f = (prossimo - percorsa) / tratto;
      float largo = sciaScossaRaggio * SCOSSA_SCIA_LARGHEZZA * (1.0f - eta);
      int puntino = max(1, (int)roundf(SCOSSA_SCIA_PUNTINO_PX * (1.0f - eta)));
      uint16_t colore = mescolaColori(sciaScossaColore, coloreFondo, eta);
      for (int fila = -1; fila <= 1; fila++) {
        float x = sciaScossaX[a] + dx * f - dy / tratto * largo * fila;
        float y = sciaScossaY[a] + dy * f + dx / tratto * largo * fila;
        c.fillCircle((int)x, (int)y, puntino, colore);
      }
      prossimo += SCOSSA_SCIA_PASSO_PX;
    }
    percorsa += tratto;
  }
}
