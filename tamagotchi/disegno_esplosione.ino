// =====================================================================
//  DISEGNO ESPLOSIONE — l'onda bianca che parte dal centro quando sparisce l'ultimo raggio:
//  un cerchio bianco che si allarga, con il bordo che sfuma verso lo sfondo. Legge esplosioneOndaPx
//  e coloreFondo (li calcola logica_esplosione.ino). Il bianco pieno dopo l'onda lo fa coloreFondo.
// =====================================================================

// Cerchi uno dentro l'altro, dal più esterno (quasi colore dello sfondo) al più interno (bianco pieno)
void disegnaOndaEsplosione(M5Canvas& c) {
  if (esplosioneOndaPx <= 0) return;
  int cx = LARGHEZZA / 2, cy = ALTEZZA / 2;
  int anelli = ESPLOSIONE_BIANCO_PASSO_PX > 0 ? (int)(ESPLOSIONE_BIANCO_BORDO_PX / ESPLOSIONE_BIANCO_PASSO_PX) : 0;
  for (int k = 1; k <= anelli; k++) {
    float r = esplosioneOndaPx - ESPLOSIONE_BIANCO_BORDO_PX * k / anelli;
    if (r <= 0) return;
    c.fillCircle(cx, cy, (int)(r + 0.5f), mescolaColori(coloreFondo, BIANCO, k / (float)anelli));
  }
  if (anelli == 0) c.fillCircle(cx, cy, (int)(esplosioneOndaPx + 0.5f), BIANCO);   // bordo netto
}

// TEMPORANEO, solo per le prove (logica_prova_esplosione.ino): un cerchio sottile al centro, da toccare per far rinascere la stella
void disegnaPulsanteProva(M5Canvas& c) {
  if (!pulsanteProvaVisibile()) return;
  c.drawCircle(LARGHEZZA / 2, ALTEZZA / 2, (int)ESPLOSIONE_PULSANTE_RAGGIO_PX, scurisciColore(BIANCO, ESPLOSIONE_PULSANTE_LUCE));
}
