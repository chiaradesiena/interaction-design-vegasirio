// =====================================================================
//  LOGICA BRILLARE — stato BRILLARE dell'automa: di notte, quando l'umore scende sotto BRILLARE_SOGLIA_ENTRATA,
//  la stella ha bisogno di buio per poter brillare; ne esce sopra BRILLARE_SOGLIA_USCITA o quando arriva il giorno.
//  Per ora non cambia l'aspetto (lo si vede già dalla stella trasparente): si legge nel Monitor seriale.
//  Legge bisogni.umore e giorno/notte (logica_umore.ino); scrive "brillare".
// =====================================================================

void aggiornaBrillare() {
  bool prima = brillare;
  if (eGiorno()) brillare = false;
  else if (!brillare && bisogni.umore < BRILLARE_SOGLIA_ENTRATA) brillare = true;
  else if (brillare && bisogni.umore > BRILLARE_SOGLIA_USCITA) brillare = false;
  if (brillare != prima) Serial.printf("brillare: %s\n", brillare ? "entra (ha bisogno di buio)" : "esce");
}
