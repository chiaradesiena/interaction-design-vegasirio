// =====================================================================
//  DISEGNO INVITO GRUPPO — la scritta in basso sullo schermo quando arriva un invito all'Unisono di gruppo
//  ("Accettare l'invito?") o quando è stato accettato. Legge scrittaInvitoGruppo(); la scritta sta ferma, non segue la stella.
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
