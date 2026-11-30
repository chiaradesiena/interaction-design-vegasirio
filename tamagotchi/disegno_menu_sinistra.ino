// =====================================================================
//  DISEGNO MENU SINISTRA — il pannello dell'Unisono di gruppo: nero con la griglia di puntini del menu,
//  il tasto rotondo "invito" al centro e sotto una riga che dice a che punto è il gruppo.
//  Legge menuSinistraApertura, menuSinistraTastoMs, gruppoFase e il riposo; non legge i sensori.
// =====================================================================

// Il tasto: un cerchio con la scritta dentro. Appena toccato si riempie di bianco per un attimo;
// mentre si raccolgono le stelle ha un secondo cerchio più largo, per dire che l'invito è partito
void disegnaTastoInvito(M5Canvas& c, int x, int y, bool acceso) {
  if (acceso) c.fillCircle(x, y, MENU_INVITO_RAGGIO_PX, BIANCO);
  else { c.fillCircle(x, y, MENU_INVITO_RAGGIO_PX, NERO); c.drawCircle(x, y, MENU_INVITO_RAGGIO_PX, GRIGIO_BORDO_MENU); }
  if (gruppoFase != GRUPPO_LIBERO) c.drawCircle(x, y, MENU_INVITO_RAGGIO_PX + MENU_INVITO_ANELLO_PX, BIANCO);
  c.setTextColor(acceso ? NERO : COLORE_VALORI);
  c.setTextSize(MENU_INVITO_TESTO);
  c.setTextDatum(middle_center);
  c.drawString("invito", x, y);
}

// La riga sotto il tasto (senza accenti): cosa succede adesso
void disegnaStatoInvito(M5Canvas& c, int x, int y) {
  char testo[32];
  if (gruppoFase == GRUPPO_RACCOLTA) snprintf(testo, sizeof(testo), "stelle %d di %d", stelleNelGruppo(), GRUPPO_MINIMO);
  else if (gruppoFase == GRUPPO_IN_CORSO) snprintf(testo, sizeof(testo), "il gruppo suona");
  else if (gruppoInRiposo()) snprintf(testo, sizeof(testo), "riposo %d s", (int)((gruppoRiposoFinoMs - millis()) / 1000) + 1);
  else if (!gruppoPuoEntrare()) snprintf(testo, sizeof(testo), "ora non si puo invitare");
  else snprintf(testo, sizeof(testo), "tocca per invitare");
  c.setTextColor(COLORE_VALORI);
  c.setTextSize(1);
  c.setTextDatum(middle_center);
  c.drawString(testo, x, y);
}

// Il pannello entra da sinistra: x0 è dove sta il suo bordo sinistro (da -LARGHEZZA a 0).
// Se la molla va un po' oltre (x0 > 0) il fondo resta nero e si spostano solo i puntini: si vede il rimbalzo.
void disegnaMenuSinistra(M5Canvas& c, int x0) {
  int destra = min(x0 + LARGHEZZA, LARGHEZZA);
  if (x0 > 0) destra = LARGHEZZA;
  c.fillRect(0, 0, destra, ALTEZZA, NERO);
  for (int y = MENU_PASSO_GRIGLIA / 2; y < ALTEZZA; y += MENU_PASSO_GRIGLIA)
    for (int x = MENU_PASSO_GRIGLIA / 2; x < LARGHEZZA; x += MENU_PASSO_GRIGLIA)
      if (x0 + x >= 0) c.fillCircle(x0 + x, y, MENU_RAGGIO_PUNTINI, GRIGIO_MENU);
  c.setTextColor(COLORE_VALORI);
  c.setTextSize(1);
  c.setTextDatum(middle_center);
  c.drawString("unisono di gruppo", x0 + LARGHEZZA / 2, MENU_INVITO_TITOLO_Y);
  disegnaTastoInvito(c, x0 + MENU_INVITO_X, MENU_INVITO_Y, menuSinistraTastoMs != 0);
  disegnaStatoInvito(c, x0 + MENU_INVITO_X, MENU_INVITO_STATO_Y);
  if (x0 + LARGHEZZA < LARGHEZZA) c.drawFastVLine(x0 + LARGHEZZA - 1, 0, ALTEZZA, GRIGIO_BORDO_MENU);   // il bordo, mentre entra o esce
}
