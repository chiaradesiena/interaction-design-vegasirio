// =====================================================================
//  LOGICA BASE GRUPPO — la base sonora dell'Unisono di gruppo (BASE_GRUPPO in base_gruppo.h, l'audio di Sara).
//  Tutte le stelle la suonano insieme, sotto la melodia, sul canale BASE_GRUPPO_CANALE. Parte con la musica; chi entra
//  in ritardo la prende dal punto in cui sono le altre; alla fine sfuma. Le creature delle altre specie non la suonano.
//  UNISONO COMUNE: l'orologio è quello di unisono_comune.h (unisono::trascorsoMs, unisono::t0, residuoGruppoMs). La sessione
//  dura 60 s e l'audio 64: gli ultimi 4 s dell'audio non si sentono, la base sfuma prima.
//  Usa suonaBaseSuCanale(), impostaVolumeCanale(), fermaCanale().
// =====================================================================

bool baseGruppoPartita = false;       // vero da quando la base è partita
double baseGruppoInizioMs = 0;        // l'inizio della sessione (unisono::t0) con cui è partita: se cambia troppo, va riallineata

// All'ingresso nella galassia: la base deve ancora partire
void iniziaBaseGruppo() {
  baseGruppoPartita = false;
}

// Volume della base in questo momento: pieno, poi scende fino a zero negli ultimi BASE_GRUPPO_SFUMATURA_S secondi
uint8_t volumeBaseGruppo() {
  float quanto = constrain((float)(residuoGruppoMs() / (BASE_GRUPPO_SFUMATURA_S * 1000.0)), 0.0f, 1.0f);
  return (uint8_t)(BASE_GRUPPO_VOLUME * quanto);
}

// Ogni fotogramma durante la galassia: fa partire la base al momento giusto, la riallinea se serve e ne regola il volume
void aggiornaBaseGruppo() {
  double trascorsiMs = unisono::trascorsoMs();   // UNISONO COMUNE: da quanto è iniziata la sessione, nell'orologio comune
  if (baseGruppoPartita && fabs(unisono::t0 - baseGruppoInizioMs) > BASE_GRUPPO_RIALLINEA_MS) {
    fermaCanale(BASE_GRUPPO_CANALE);             // l'orologio comune è cambiato: si riparte dal punto giusto
    baseGruppoPartita = false;
  }
  if (trascorsiMs < 0) return;
  impostaVolumeCanale(BASE_GRUPPO_CANALE, volumeBaseGruppo());
  if (baseGruppoPartita) return;
  uint32_t daSaltare = (uint32_t)(trascorsiMs * BASE_GRUPPO_CAMPIONI_AL_S / 1000.0);   // la parte già passata
  if (daSaltare >= BASE_GRUPPO_NUMERO) return;   // la base è già finita
  suonaBaseSuCanale(BASE_GRUPPO + daSaltare, BASE_GRUPPO_NUMERO - daSaltare, BASE_GRUPPO_CAMPIONI_AL_S, BASE_GRUPPO_CANALE);
  baseGruppoPartita = true;
  baseGruppoInizioMs = unisono::t0;
}

// Alla fine dell'Unisono di gruppo (o uscendo col doppio tocco): la base si ferma e il canale torna a volume pieno
void fineBaseGruppo() {
  fermaCanale(BASE_GRUPPO_CANALE);
  baseGruppoPartita = false;
  impostaVolumeCanale(BASE_GRUPPO_CANALE, 255);
}
