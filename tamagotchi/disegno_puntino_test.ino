// =====================================================================
//  DISEGNO PUNTINO TEST — nella galassia dell'Unisono di gruppo una creatura di un'altra specie (UNISONO COMUNE: qualsiasi
//  specie diversa dalla stella, anche il TestSincronia) non ha una stella, perché non manda colore né forma:
//  è un puntino luminoso sulla sua orbita, che si accende e si gonfia quando suona la sua nota.
//  Legge galassiaX/Y e galassia[i].luce (logica_unisono.ino); non legge i sensori.
// =====================================================================

void disegnaPuntinoTest(M5Canvas& c, int i) {
  float luce = galassia[i].luce;
  int raggio = (int)(PUNTINO_TEST_RAGGIO_PX * (1.0f + PUNTINO_TEST_CRESCITA * luce) + 0.5f);
  float forza = PUNTINO_TEST_LUCE + (1.0f - PUNTINO_TEST_LUCE) * luce;
  c.fillCircle(galassiaX[i], galassiaY[i], raggio, scurisciColore(BIANCO, forza));
}
