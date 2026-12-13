// =====================================================================
//  DISEGNO STELLE CADENTI — la testa bianca e la scia di puntini che si spegne dietro di lei.
//  Si disegna sopra il cielo e sotto la stella. Legge stellaCadente* (logica_stelle_cadenti.ino) e coloreFondo.
// =====================================================================

void disegnaStellaCadente(M5Canvas& c) {
  if (cieloOcchioAttivo) return;                     // durante l'occhio dell'universo cade già tutto il cielo
  if (!stellaCadenteAttiva || stellaCadenteLuce <= 0) return;
  for (int s = STELLE_CADENTI_SCIA_PX; s > 0; s -= STELLE_CADENTI_SCIA_PASSO_PX) {   // dalla coda verso la testa
    float luce = stellaCadenteLuce * (1.0f - s / (float)STELLE_CADENTI_SCIA_PX);
    int x = (int)(stellaCadenteX - stellaCadenteDX * s), y = (int)(stellaCadenteY - stellaCadenteDY * s);
    c.drawPixel(x, y, mescolaColori(coloreFondo, BIANCO, luce));
  }
  c.fillCircle((int)stellaCadenteX, (int)stellaCadenteY, STELLE_CADENTI_TESTA_PX, mescolaColori(coloreFondo, BIANCO, stellaCadenteLuce));
}
