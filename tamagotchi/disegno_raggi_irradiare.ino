// =====================================================================
//  DISEGNO RAGGI IRRADIARE — i raggi dello stato IRRADIARE: uno dietro ogni punta della stella,
//  larghi alla base e stretti in cima, fatti di puntini sulla stessa griglia della stella e del suo colore più tenue.
//  Ruotano con la stella. Si disegnano prima della stella, che li copre al centro.
//  Legge aspetto e irradiareCrescita (logica_irradiare.ino); non legge i sensori.
// =====================================================================

void disegnaRaggiIrradiare(M5Canvas& c, int cx, int cy, const AspettoStella& a) {
  float k = irradiareCrescita;
  if (k <= 0 || a.luminosita <= 0 || !isfinite(a.raggio) || a.raggio <= 0) return;
  const int passo = stileStella == STILE_FITTO ? FITTO_PASSO_GRIGLIA : STELLA_PASSO_GRIGLIA;   // stessa griglia della stella
  const float raggioMax = passo / 2.0f;
  const float settore = 2 * PI / a.numeroPunte;                   // angolo fra una punta e l'altra
  const float lunghezza = a.raggio * (1 + (IRRADIARE_LUNGHEZZA - 1) * k);   // crescendo i raggi escono da dietro la stella
  const float metaBase = IRRADIARE_LARGHEZZA * a.vita * a.raggio * sinf(PI / a.numeroPunte);   // metà della base: IRRADIARE_LARGHEZZA volte una punta
  const uint16_t colore = scurisciColore(coloreConOpacita(a), IRRADIARE_LUCE);
  const float lVista = larghezzaVista(a);                          // anche i raggi si stringono col giro di Vega
  int n = (int)(lunghezza / passo) + 1;
  for (int i = -n; i <= n; i++) {
    for (int j = -n; j <= n; j++) {
      float dx = i * passo / lVista, dy = j * passo;
      float r = sqrtf(dx * dx + dy * dy);
      if (r >= lunghezza || r < 1) continue;
      float angolo = atan2f(dy, dx) - a.rotazione * PI / 180.0f;
      float scarto = fmodf(angolo, settore);                       // angolo dalla punta più vicina, fra -mezzo settore e +mezzo settore
      if (scarto < 0) scarto += settore;
      if (scarto > settore / 2) scarto -= settore;
      float laterale = r * fabsf(sinf(scarto));                    // distanza dall'asse del raggio, in px
      float larghezza = metaBase * (1 - r / lunghezza);            // il raggio si stringe verso la cima
      if (laterale >= larghezza) continue;
      float rf = raggioMax * (1 - laterale / larghezza) * k;       // più vicino all'asse = puntino più grande
      if (rf < 0.25f) continue;
      c.fillCircle(cx + i * passo, cy - j * passo, (int)(rf + 0.5f), colore);
    }
  }
}
