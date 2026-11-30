// =====================================================================
//  DISEGNO ORBITA SOLISTA — nell'assolo di Unisono (logica_unisono_solista.ino): un cerchio sottile di puntini
//  attorno alla stella che suona. A ogni nota (luceMia) si allarga e si illumina, poi torna piano com'era.
//  Compare insieme ai bracci della galassia (bracciVisibili) e gira piano con lei (unisonoAngolo). Non legge i sensori.
// =====================================================================

void disegnaOrbitaSolista(M5Canvas& c) {
  if (bracciVisibili < 0.02f) return;
  float r = SOLISTA_ORBITA_RAGGIO_PX * (1.0f + SOLISTA_ORBITA_PULSAZIONE * luceMia);
  float luce = (SOLISTA_ORBITA_LUCE + (1.0f - SOLISTA_ORBITA_LUCE) * luceMia) * bracciVisibili;
  int quanti = max(8, (int)(2 * PI * r / SOLISTA_ORBITA_PASSO_PX));
  uint16_t colore = scurisciColore(BIANCO, luce);
  for (int i = 0; i < quanti; i++) {
    float a = unisonoAngolo + 2 * PI * i / quanti;
    c.fillCircle(unisonoCentroX + (int)(r * cosf(a)), unisonoCentroY + (int)(r * sinf(a)), SOLISTA_ORBITA_PUNTINO_PX, colore);
  }
}
