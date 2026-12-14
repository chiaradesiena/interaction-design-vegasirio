// =====================================================================
//  DISEGNO MENU SINISTRA — il pannello dell'Unisono di gruppo: nero con la griglia di puntini del menu,
//  il tasto rotondo "invito" al centro e sotto una riga che dice a che punto è il gruppo.
//  Legge menuSinistraApertura, menuSinistraTastoMs, gruppoFase e, da unisono_comune.h, riposo e rientro; non legge i sensori.
// =====================================================================

// Il tasto: un cerchio con la scritta dentro. Appena toccato si riempie di bianco per un attimo;
// finché la stella è in una sessione ha un secondo cerchio più largo, per dire che l'invito è partito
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
  // UNISONO COMUNE: niente più "stelle 2 di 3" (non c'è un numero minimo); il riposo è quello comune (10 s)
  if (gruppoFase == GRUPPO_INVITO) snprintf(testo, sizeof(testo), "invito mandato, sei sola");
  else if (gruppoFase == GRUPPO_IN_CORSO) snprintf(testo, sizeof(testo), "il gruppo suona");
  else if (unisono::puoRientrare()) snprintf(testo, sizeof(testo), "tocca per rientrare");
  else if (gruppoInRiposo()) snprintf(testo, sizeof(testo), "riposo %d s", (int)(unisono::riposoResiduoMs() / 1000) + 1);
  else if (!gruppoPuoProporre()) snprintf(testo, sizeof(testo), "ora non si puo invitare");
  else snprintf(testo, sizeof(testo), "tocca per invitare");
  c.setTextColor(COLORE_VALORI);
  c.setTextSize(1);
  c.setTextDatum(middle_center);
  c.drawString(testo, x, y);
}

// L'interruttore dell'Unisono di coppia: una pillola con una pallina che scorre. Acceso = pillola bianca e pallina nera a destra;
// spento = pillola nera col bordo grigio e pallina grigia a sinistra
void disegnaSwitchCoppia(M5Canvas& c, int x, int y) {
  int l = MENU_COPPIA_LARGHEZZA_PX, a = MENU_COPPIA_ALTEZZA_PX;
  float t = coppiaSwitch.valore;
  uint16_t fondo = t > 0.5f ? BIANCO : NERO;
  c.fillRoundRect(x - l / 2, y - a / 2, l, a, a / 2, fondo);
  c.drawRoundRect(x - l / 2, y - a / 2, l, a, a / 2, t > 0.5f ? BIANCO : GRIGIO_BORDO_MENU);
  int raggio = a / 2 - 4;
  int corsa = l - a;                                                  // quanto può scorrere il centro della pallina
  int pallinaX = x - corsa / 2 + (int)(corsa * t);
  c.fillCircle(pallinaX, y, raggio, t > 0.5f ? NERO : GRIGIO_BORDO_MENU);
  c.setTextColor(COLORE_VALORI);
  c.setTextSize(1);
  c.setTextDatum(middle_center);
  c.drawString("unisono di coppia", x, MENU_COPPIA_TESTO_Y);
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
  disegnaSwitchCoppia(c, x0 + MENU_INVITO_X, MENU_COPPIA_Y);
  if (x0 + LARGHEZZA < LARGHEZZA) c.drawFastVLine(x0 + LARGHEZZA - 1, 0, ALTEZZA, GRIGIO_BORDO_MENU);   // il bordo, mentre entra o esce
}
