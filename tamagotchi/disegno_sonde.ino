// =====================================================================
//  DISEGNO SONDE — la sonda di Vega in volo: un puntino blu con una scia cortissima dietro, che si spegne verso il nero.
//  Si disegna in schermataHome prima della stella, così all'inizio esce da sotto di lei.
//  Legge sondaAttiva, sondaX/Y, sondaDX/DY (logica_sonde.ino).
// =====================================================================

void disegnaSonda(M5Canvas& c) {
  if (!sondaAttiva) return;
  for (int k = SONDE_SCIA_PUNTINI; k >= 1; k--) {    // dalla coda verso la testa: i puntini vicini alla sonda sopra
    float luce = 1.0f - (float)k / (SONDE_SCIA_PUNTINI + 1);
    int x = (int)(sondaX - sondaDX * SONDE_SCIA_DISTANZA_PX * k);
    int y = (int)(sondaY - sondaDY * SONDE_SCIA_DISTANZA_PX * k);
    c.fillCircle(x, y, SONDE_SCIA_PUNTINO_PX, scurisciColore(SONDE_COLORE, luce));
  }
  c.fillCircle((int)sondaX, (int)sondaY, SONDE_PUNTINO_PX, SONDE_COLORE);
}
