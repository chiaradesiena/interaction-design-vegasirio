// =====================================================================
//  DISEGNO INVITO GRUPPO — la scritta in basso sullo schermo dell'Unisono di gruppo: "invito mandato" finché chi ha
//  invitato è ancora sola, "tocca la stella per rientrare" dopo un'uscita col doppio tocco (UNISONO COMUNE: l'invito
//  non si accetta più, si entra da sole). Legge scrittaInvitoGruppo(); la scritta sta ferma, non segue la stella.
// =====================================================================

// Centrata in orizzontale, all'altezza INVITO_TESTO_Y
void disegnaInvitoGruppo(M5Canvas& c) {
  const char* testo = scrittaInvitoGruppo();
  if (testo == nullptr) return;
  c.setTextColor(COLORE_VALORI);
  c.setTextSize(INVITO_TESTO_GRANDEZZA);
  c.setTextDatum(middle_center);
  c.drawString(testo, LARGHEZZA / 2, INVITO_TESTO_Y);
}
