// =====================================================================
//  DISEGNO SFUMATURA IRRADIARE — durante IRRADIARE una luce dal basso: al bordo basso dello schermo ha
//  tutta l'intensità, a metà schermo è sparita, nel colore di stato della stella (aspetto.colore).
//  Compare e sparisce insieme ai raggi (irradiareCrescita). Si disegna sopra il cielo e sotto la stella.
//  Legge irradiareCrescita (logica_irradiare.ino) e aspetto.colore; non legge i sensori.
// =====================================================================

void disegnaSfumaturaIrradiare(M5Canvas& c, const AspettoStella& a) {
  float k = irradiareCrescita * IRRADIARE_SFUMATURA_INTENSITA;
  if (k <= 0 || a.luminosita <= 0) return;
  const int yInizio = ALTEZZA / 2;                                   // da qui in giù, fino al bordo
  const int fascia = max(IRRADIARE_SFUMATURA_FASCIA_PX, 1);          // altezza di ogni striscia
  for (int y = yInizio; y < ALTEZZA; y += fascia) {
    int h = min(fascia, ALTEZZA - y);
    float centro = y + h / 2.0f;
    float forza = (centro - yInizio) / (float)(ALTEZZA - yInizio);   // 0 a metà schermo, 1 sul bordo basso
    forza = constrain(forza * k, 0.0f, 1.0f);
    uint8_t alfa = (uint8_t)(forza * 255.0f + 0.5f);
    if (alfa == 0) continue;
    c.fillRectAlpha(0, y, LARGHEZZA, h, alfa, a.colore);             // si mescola col cielo; sul bordo basso copre tutto
  }
}
