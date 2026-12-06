// =====================================================================
//  DISEGNO INDICATORE UMORE — scritta piccola in alto a sinistra nella schermata principale:
//  la percentuale dell'umore e la zona di luce come nello schema dei punteggi: ++ e + sale, - e -- scende.
//  Legge bisogni.umore e umoreTendenza (li calcola logica_umore.ino). Si spegne con UMORE_INDICATORE.
// =====================================================================

void disegnaIndicatoreUmore(M5Canvas& c) {
  if (!UMORE_INDICATORE) return;
  char testo[20];
  const char* segno = "";
  if (umoreTendenza >= 2) segno = " ++";
  else if (umoreTendenza == 1) segno = " +";
  else if (umoreTendenza == -1) segno = " -";
  else if (umoreTendenza <= -2) segno = " --";
  snprintf(testo, sizeof(testo), "umore %d%%%s", (int)(bisogni.umore + 0.5f), segno);
  c.setTextColor(COLORE_VALORI);
  c.setTextDatum(top_left);
  c.setTextSize(UMORE_INDICATORE_TESTO);
  c.drawString(testo, UMORE_INDICATORE_X, UMORE_INDICATORE_Y);
}
