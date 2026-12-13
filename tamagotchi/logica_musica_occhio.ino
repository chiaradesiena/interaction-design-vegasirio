// =====================================================================
//  LOGICA MUSICA OCCHIO — la musica dell'occhio dell'universo (MUSICA_OCCHIO in musica_occhio.h).
//  Parte quando la stella comincia a trasformarsi, sale piano e alla fine sfuma fino al silenzio.
//  La comanda logica_occhio_universo.ino; legge l'orologio e occhioAttivo; usa suonaBaseSuCanale(),
//  impostaVolumeCanale(), fermaCanale(). Intanto il richiamo della fame tace (logica_stato.ino).
// =====================================================================

// Volume della musica in questo momento (t = secondi dall'inizio): sale all'inizio, scende prima della fine.
// La fine è quella della musica o quella dell'animazione: conta quella che arriva prima
uint8_t volumeMusicaOcchio(float t) {
  float durataMusicaS = MUSICA_OCCHIO_NUMERO / (float)MUSICA_OCCHIO_CAMPIONI_AL_S;
  float fineS = min(durataMusicaS, OCCHIO_MUTAZIONE_S + OCCHIO_TENUTA_S + OCCHIO_RITORNO_S);
  float quanto = min(t / MUSICA_OCCHIO_ENTRATA_S, (fineS - t) / MUSICA_OCCHIO_USCITA_S);
  return (uint8_t)(MUSICA_OCCHIO_VOLUME * constrain(quanto, 0.0f, 1.0f));
}

// Comincia l'animazione: si interrompono le melodie a note e parte la musica, da volume zero
void iniziaMusicaOcchio() {
  suonoNotaCorrente = -1;                            // il richiamo della fame
  pienoNotaCorrente = -1;                            // la melodia del nutrimento pieno
  impostaVolumeCanale(MUSICA_OCCHIO_CANALE, 0);
  suonaBaseSuCanale(MUSICA_OCCHIO, MUSICA_OCCHIO_NUMERO, MUSICA_OCCHIO_CAMPIONI_AL_S, MUSICA_OCCHIO_CANALE);
}

// Ogni fotogramma durante l'animazione: regola il volume
void aggiornaMusicaOcchio(float t) {
  impostaVolumeCanale(MUSICA_OCCHIO_CANALE, volumeMusicaOcchio(t));
}

// Fine dell'animazione: la musica si ferma e il canale torna a volume pieno
void fineMusicaOcchio() {
  fermaCanale(MUSICA_OCCHIO_CANALE);
  impostaVolumeCanale(MUSICA_OCCHIO_CANALE, 255);
}
