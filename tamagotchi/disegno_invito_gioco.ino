// =====================================================================
//  DISEGNO INVITO GIOCO — mentre la stella chiede di giocare, nel suo cerchio centrale pulsano
//  dei cerchi di puntini che si accendono a turno verso il centro: invitano a toccare.
//  Legge giocoVicino e "aspetto". Disegna soltanto.
// =====================================================================

// Un cerchio fatto di puntini
void anelloDiPuntini(M5Canvas& c, int cx, int cy, float raggio, uint16_t colore) {
  int quanti = (int)(2 * PI * raggio / RICHIESTA_ANELLI_PASSO_PX);
  for (int i = 0; i < quanti; i++) {
    float angolo = i * 2 * PI / quanti;
    c.fillCircle(cx + (int)lroundf(raggio * cosf(angolo)), cy + (int)lroundf(raggio * sinf(angolo)), RICHIESTA_ANELLI_PUNTINO_PX, colore);
  }
}

// I cerchi compaiono insieme all'avvicinamento; quello acceso diventa bianco e si stringe verso il centro
void disegnaInvitoGioco(M5Canvas& c, int cx, int cy, const AspettoStella& a) {
  if (giocoVicino < 0.05f || a.luminosita <= 0) return;   // lontana, o spenta nel lampeggio
  float rCentro = a.raggio * a.vita * RAGGI_MIEI.nucleo;
  float giro = fmodf(millis() / 1000.0f / RICHIESTA_ANELLI_PERIODO_S, 1.0f);
  uint16_t coloreStella = coloreConOpacita(a);
  for (int i = 0; i < RICHIESTA_ANELLI_NUMERO; i++) {     // 0 = il cerchio esterno
    float onda = 0.5f + 0.5f * sinf(2 * PI * (giro - i / (float)RICHIESTA_ANELLI_NUMERO));
    float raggio = rCentro * RICHIESTA_ANELLI_ESTERNO * (RICHIESTA_ANELLI_NUMERO - i) / RICHIESTA_ANELLI_NUMERO - RICHIESTA_ANELLI_MOVIMENTO_PX * onda;
    float luce = RICHIESTA_ANELLI_LUCE_MIN + (1.0f - RICHIESTA_ANELLI_LUCE_MIN) * onda;
    if (raggio > 1) anelloDiPuntini(c, cx, cy, raggio, mescolaColori(coloreStella, BIANCO, luce * giocoVicino));
  }
}
