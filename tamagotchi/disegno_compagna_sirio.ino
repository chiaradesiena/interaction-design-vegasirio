// =====================================================================
//  DISEGNO COMPAGNA SIRIO — il puntino bianco di "Sirio e la sua compagna" (logica_sirio_compagna.ino):
//  un puntino bianco pieno, molto luminoso, con un alone sottile che sfuma nel fondo.
//  Si chiama due volte: prima della stella (quando il puntino è dietro) e dopo (quando è davanti).
//  Legge compagnaSirioX/Y, compagnaSirioLuce, compagnaSirioDietro, costellazioneZoom e coloreFondo.
// =====================================================================

// cx, cy = centro di Sirio sullo schermo; dietro = true se si sta disegnando prima della stella
void disegnaCompagnaSirio(M5Canvas& c, int cx, int cy, bool dietro) {
  if (STATO_PROPRIO_TIPO != PROPRIO_SIRIO || compagnaSirioLuce <= 0 || compagnaSirioDietro != dietro) return;
  float zoom = costellazioneZoom > 0 ? costellazioneZoom : 1.0f;   // se la scena è rimpicciolita, anche l'orbita
  int x = cx + (int)(compagnaSirioX * zoom);
  int y = cy + (int)(compagnaSirioY * zoom);
  float raggio = STELLA_RAGGIO * STELLA_SCALA * SIRIO_COMPAGNA_GRANDEZZA * zoom;
  float raggioAlone = raggio * SIRIO_COMPAGNA_ALONE;
  // Alone: cerchi dal più grande (quasi del colore del fondo) al più piccolo (più chiaro)
  for (int i = SIRIO_COMPAGNA_ALONE_ANELLI; i >= 1; i--) {
    float k = i / (float)SIRIO_COMPAGNA_ALONE_ANELLI;              // 1 = bordo dell'alone, vicino a 0 = bordo del puntino
    int r = (int)(raggio + (raggioAlone - raggio) * k);
    float forza = compagnaSirioLuce * SIRIO_COMPAGNA_ALONE_LUCE * (1 - k);
    c.fillCircle(x, y, r, mescolaColori(coloreFondo, BIANCO, forza));
  }
  // Il puntino vero e proprio
  if (raggio >= 1) c.fillCircle(x, y, (int)raggio, mescolaColori(coloreFondo, BIANCO, compagnaSirioLuce));
}
