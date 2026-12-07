// =====================================================================
//  DISEGNO VEGA POLARE — le stelline e gli archi di luce di "Vega, futura stella polare" (logica_vega_polare.ino).
//  Gli archi sono linee morbide e continue (non a puntini) che seguono il cerchio di ogni stellina e sfumano
//  verso la coda. Si disegna sopra il cielo e sotto Vega.
//  Legge polareNumero, polareRaggio, polareAngoloIniziale, polareAngolo, polareArco,
//  polareGrandezza, polareLuce, polareSpostX/Y, polareDisordine e coloreFondo.
// =====================================================================

// Punto del cerchio di raggio r all'angolo a, intorno a (cx, cy). L'angolo cresce in senso antiorario se VEGA_POLARE_VERSO = 1
void puntoPolare(int cx, int cy, float r, float a, int& x, int& y) {
  x = cx + (int)(r * cosf(a));
  y = cy - (int)(r * sinf(a) * VEGA_POLARE_VERSO);
}

// L'arco dietro una stellina: tanti pezzetti di linea, dal più luminoso (vicino alla stellina) al più scuro (coda)
void disegnaArcoPolare(M5Canvas& c, int cx, int cy, int i) {
  if (polareArco <= 0 || polareLuce[i] <= 0) return;
  float r = polareRaggio[i];
  float testa = polareAngoloIniziale[i] + polareAngolo;
  int pezzi = (int)(r * polareArco / VEGA_POLARE_ARCO_PEZZO_PX) + 1;   // archi lunghi = più pezzi, così restano curvi
  if (pezzi > VEGA_POLARE_ARCO_PEZZI_MAX) pezzi = VEGA_POLARE_ARCO_PEZZI_MAX;
  float luceTesta = polareLuce[i] * VEGA_POLARE_ARCO_LUCE * (1 - polareDisordine);   // si accende e si spegne con la sua stellina; con la scossa si spegne
  int x0, y0;
  puntoPolare(cx, cy, r, testa, x0, y0);
  for (int p = 1; p <= pezzi; p++) {
    float k = p / (float)pezzi;                    // 0 = vicino alla stellina, 1 = fine della coda
    int x1, y1;
    puntoPolare(cx, cy, r, testa - polareArco * k, x1, y1);
    float luce = luceTesta * powf(1 - k + 0.5f / pezzi, VEGA_POLARE_ARCO_SFUMATURA);   // sfuma verso la coda
    c.drawWideLine(x0, y0, x1, y1, VEGA_POLARE_ARCO_SPESSORE_PX / 2, mescolaColori(coloreFondo, BIANCO, luce));
    x0 = x1; y0 = y1;
  }
}

// cx, cy = centro di Vega sullo schermo (il polo intorno a cui gira il cielo)
void disegnaVegaPolare(M5Canvas& c, int cx, int cy) {
  if (STATO_PROPRIO_TIPO != PROPRIO_VEGA || polareNumero <= 0) return;
  for (int i = 0; i < polareNumero; i++) disegnaArcoPolare(c, cx, cy, i);   // prima tutti gli archi, poi le stelline sopra
  for (int i = 0; i < polareNumero; i++) {
    if (polareLuce[i] <= 0) continue;
    int x, y;
    puntoPolare(cx, cy, polareRaggio[i], polareAngoloIniziale[i] + polareAngolo, x, y);
    x += (int)polareSpostX[i].valore;              // scossa: la stellina è spinta fuori dalla sua orbita
    y += (int)polareSpostY[i].valore;
    c.fillCircle(x, y, (int)(polareGrandezza[i] + 0.5f), mescolaColori(coloreFondo, BIANCO, polareLuce[i]));
  }
}
