// =====================================================================
//  DISEGNO PERCORSO — i punti del gioco di Vega (ciuffi di puntini), i tratti fra loro e, per la prova del tocco,
//  il margine di ogni punto e il dito. Legge percorso* (in dati.h, li scrive logica_percorso.ino).
// =====================================================================

// Un tratto fatto di puntini da un punto all'altro; luce 0 = invisibile, 1 = colore pieno
void disegnaTrattoPercorso(M5Canvas& c, int i, float luce) {
  float dx = percorsoX[i] - percorsoX[i - 1], dy = percorsoY[i] - percorsoY[i - 1];
  int n = (int)(sqrtf(dx * dx + dy * dy) / PERCORSO_PASSO_PUNTINI_PX);
  uint16_t colore = mescolaColori(NERO, percorsoColore, luce);
  for (int k = 1; k < n; k++)
    c.fillCircle(percorsoX[i - 1] + (int)(dx * k / n), percorsoY[i - 1] + (int)(dy * k / n), 2, colore);
}

void disegnaPercorso(M5Canvas& c) {
  for (int i = 1; i < percorsoNumero; i++) {
    float luce = i < percorsoFatti ? 1.0f : percorsoScia[i];   // tratto gia rifatto, oppure scia di Vega che svanisce
    if (luce > 0.01f) disegnaTrattoPercorso(c, i, luce);
  }
  for (int i = 0; i < percorsoNumero; i++) {
    uint16_t colore = i < percorsoFatti ? percorsoColore : BIANCO;
    c.fillCircle(percorsoX[i], percorsoY[i], PERCORSO_PUNTO_PX, colore);
    for (int k = 0; k < 8; k++)                      // corona di puntini intorno
      c.fillCircle(percorsoX[i] + (int)(cosf(k * PI / 4) * PERCORSO_PUNTO_PX * 2),
                   percorsoY[i] + (int)(sinf(k * PI / 4) * PERCORSO_PUNTO_PX * 2), 1, colore);
    if (PERCORSO_PROVA_TOCCO) c.drawCircle(percorsoX[i], percorsoY[i], (int)PERCORSO_TOLLERANZA_PX, percorsoColore);
  }
  if (PERCORSO_PROVA_TOCCO && percorsoDito) c.drawCircle(percorsoDitoX, percorsoDitoY, 12, BIANCO);
}
