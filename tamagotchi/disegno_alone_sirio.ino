// =====================================================================
//  DISEGNO ALONE SIRIO — l'alone di luce di "Sirio illumina lo schermo" (logica_sirio.ino):
//  una luce morbida e continua (non a puntini) che parte forte dal centro della stella e sfuma nel nero.
//  Legge aloneSirioRaggio, aloneSirioLuce, aloneSirioColore e coloreFondo.
// =====================================================================

// Tanti cerchi pieni uno dentro l'altro, dal più grande (quasi del colore del fondo) al più piccolo (il più luminoso):
// insieme sembrano una sola luce sfumata. Si disegna sopra il cielo, così copre i punti dello sfondo, e sotto la stella.
void disegnaAloneSirio(M5Canvas& c, int cx, int cy) {
  if (STATO_PROPRIO_TIPO != PROPRIO_SIRIO || aloneSirioLuce <= 0 || aloneSirioRaggio < 1) return;
  for (int i = SIRIO_ALONE_ANELLI; i >= 1; i--) {
    float dalCentro = (i - 1) / (float)SIRIO_ALONE_ANELLI;          // 0 = al centro, quasi 1 = sul bordo
    float forza = aloneSirioLuce * SIRIO_ALONE_CENTRO * powf(1 - dalCentro, SIRIO_ALONE_MORBIDEZZA);
    int r = (int)(aloneSirioRaggio * i / SIRIO_ALONE_ANELLI);
    if (r < 1) continue;
    c.fillCircle(cx, cy, r, mescolaColori(coloreFondo, aloneSirioColore, forza));
  }
}
