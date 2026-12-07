// =====================================================================
//  DISEGNO MENU ORARIO — la pagina giorno/notte: nera con la griglia di puntini del menu, il titolo,
//  un tasto rotondo con la scelta ("auto", "giorno", "notte") e sotto l'ora della board e se adesso è giorno o notte.
//  Legge orarioTastoMs, modalitaOrario, l'orologio (minutoDelGiorno, eGiorno); non legge i sensori.
// =====================================================================

// La pagina entra da destra sopra il menu: x0 è dove sta il suo bordo sinistro (da LARGHEZZA a 0)
void disegnaPaginaOrario(M5Canvas& c, int x0) {
  int destra = max(x0 + LARGHEZZA, LARGHEZZA);
  c.fillRect(x0, 0, destra - x0, ALTEZZA, NERO);
  for (int y = MENU_PASSO_GRIGLIA / 2; y < ALTEZZA; y += MENU_PASSO_GRIGLIA)
    for (int x = MENU_PASSO_GRIGLIA / 2; x < LARGHEZZA; x += MENU_PASSO_GRIGLIA)
      if (x0 + x < LARGHEZZA) c.fillCircle(x0 + x, y, MENU_RAGGIO_PUNTINI, GRIGIO_MENU);
  c.setTextDatum(middle_center);
  c.setTextColor(COLORE_VALORI);
  c.setTextSize(1);
  c.drawString("giorno e notte", x0 + LARGHEZZA / 2, ORARIO_TITOLO_Y);
  bool acceso = orarioTastoMs != 0;                               // appena toccato: pieno di bianco per un attimo
  int tx = x0 + ORARIO_TASTO_X;
  if (acceso) c.fillCircle(tx, ORARIO_TASTO_Y, ORARIO_TASTO_RAGGIO_PX, BIANCO);
  else { c.fillCircle(tx, ORARIO_TASTO_Y, ORARIO_TASTO_RAGGIO_PX, NERO); c.drawCircle(tx, ORARIO_TASTO_Y, ORARIO_TASTO_RAGGIO_PX, GRIGIO_BORDO_MENU); }
  c.setTextColor(acceso ? NERO : COLORE_VALORI);
  c.setTextSize(ORARIO_TESTO);
  c.drawString(nomeModalitaOrario(modalitaOrario), tx, ORARIO_TASTO_Y);
  char testo[40];
  int m = minutoDelGiorno();
  snprintf(testo, sizeof(testo), "ora %02d:%02d  -  adesso e %s", m / 60, m % 60, eGiorno() ? "giorno" : "notte");
  c.setTextColor(COLORE_VALORI);
  c.setTextSize(1);
  c.drawString(testo, x0 + LARGHEZZA / 2, ORARIO_STATO_Y);
  c.drawString("tocca per cambiare", x0 + LARGHEZZA / 2, ORARIO_STATO_Y + ORARIO_INTERLINEA_PX);
  if (x0 > 0) c.drawFastVLine(x0, 0, ALTEZZA, GRIGIO_BORDO_MENU);   // il bordo, mentre entra o esce
}
