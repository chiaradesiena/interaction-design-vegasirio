// =====================================================================
//  DISEGNO FILO OCCHIO — il filo bianco e sinuoso che attraversa il cielo buio verso la fine dell'occhio
//  dell'universo, dietro alla stella. Quando si spezza, i due pezzi si ritirano verso i bordi come un elastico.
//  Legge filoOcchio* (logica_cielo_occhio.ino) e coloreFondo; usa puntinoPunta (disegno_occhio_universo.ino).
// =====================================================================

// Altezza del filo alla colonna x: due onde lente che scorrono in versi opposti, così non si ripete mai uguale
float altezzaFilo(float x) {
  float lunga = sinf(2 * PI * (x / OCCHIO_FILO_ONDA_PX + filoOcchioTempo * OCCHIO_FILO_VELOCITA));
  float corta = sinf(2 * PI * (x / (OCCHIO_FILO_ONDA_PX * 0.43f) - filoOcchioTempo * OCCHIO_FILO_VELOCITA * 1.6f));
  return ALTEZZA / 2 + OCCHIO_FILO_AMPIEZZA_PX * (0.75f * lunga + 0.25f * corta);
}

// Frustata del pezzo spezzato: forte sulla punta libera, quasi niente lontano (distanza = px dalla punta)
float frustataFilo(float distanza) {
  float forza = OCCHIO_FILO_FRUSTATA_PX * (1 - filoOcchioRottura) * min(filoOcchioRottura * 8, 1.0f);
  return forza * expf(-distanza / 35) * sinf(distanza / 9 + filoOcchioRottura * 22);
}

// Un pezzo di filo fra due colonne. punta = la colonna dell'estremità libera (negativa = il filo è intero)
void pezzoFilo(M5Canvas& c, float da, float a, float punta) {
  for (int x = (int)ceilf(da); x <= (int)floorf(a); x++) {
    float y = altezzaFilo(x);
    float dopo = altezzaFilo(x + 1);
    if (punta >= 0) { y += frustataFilo(fabsf(x - punta)); dopo += frustataFilo(fabsf(x + 1 - punta)); }
    float pendenza = dopo - y;
    float coseno = 1 / sqrtf(1 + pendenza * pendenza);          // dove sale ripido la colonna è più alta: spessore sempre uguale
    float mezza = (OCCHIO_FILO_SPESSORE_PX / 2 + 0.5f) / coseno;
    for (int k = (int)ceilf(y - mezza); k <= (int)floorf(y + mezza); k++)
      puntinoPunta(c, x, k, min(OCCHIO_FILO_SPESSORE_PX / 2 + 0.5f - fabsf(k - y) * coseno, 1.0f), BIANCO);
  }
}

void disegnaFiloOcchio(M5Canvas& c) {
  if (!cieloOcchioAttivo || filoOcchioLungo <= 0 || filoOcchioRottura >= 1) return;
  if (filoOcchioRottura <= 0) { pezzoFilo(c, 0, filoOcchioLungo * (LARGHEZZA - 1), -1); return; }
  float resto = 1 - filoOcchioRottura;
  float ritiro = 1 - resto * resto;                              // scatta via veloce, poi rallenta
  float rottura = OCCHIO_FILO_ROTTURA_X * LARGHEZZA;
  float sinistra = rottura * (1 - ritiro), destra = rottura + (LARGHEZZA - rottura) * ritiro;
  pezzoFilo(c, 0, sinistra, sinistra);
  pezzoFilo(c, destra, LARGHEZZA - 1, destra);
}
