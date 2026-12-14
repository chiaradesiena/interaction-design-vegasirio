// =====================================================================
//  LOGICA GLITCH GRUPPO — il sottofondo dell'Unisono di gruppo: click e impulsi brevi (GLITCH_RITMO, da "Aurora")
//  sempre accesi sotto la melodia, sul canale GLITCH_CANALE. Botta e risposta: le Vega suonano i passi pari, le Sirio
//  i dispari, una sola a turno se ce n'è più d'una; una stella da sola suona tutto. Le creature delle altre specie non suonano.
//  Legge passoGruppo(), idsNelGruppo(), aspettoStellaGruppo(); usa suonaOndaSuCanale(), impostaVolumeCanale().
// =====================================================================

long glitchUltimoPasso = 0;           // l'ultimo passo già controllato, per non suonare due volte lo stesso colpo

// All'ingresso nella galassia: si parte dal passo attuale (i colpi già passati non si suonano)
void iniziaGlitchGruppo() {
  glitchUltimoPasso = passoGruppo();
}

// Questa board è Sirio? (lo stesso controllo che si manda via radio nell'annuncio del gruppo)
bool glitchSonoSirio() {
  return strcmp(NOME_PERSONAGGIO, "Sirio") == 0;
}

// Ogni fotogramma durante la galassia: a ogni passo nuovo, se c'è un colpo e tocca a questa stella, lo suona
void aggiornaGlitchGruppo() {
  if (!GLITCH_ACCESO) return;                    // click spenti (config_unisono.h)
  long p = passoGruppo();
  if (p <= glitchUltimoPasso) return;            // "minore o uguale": se l'orologio torna un po' indietro, un colpo non si ripete
  glitchUltimoPasso = p;
  if (p < 0) return;
  if (residuoGruppoMs() < MELODIA_FINE_PRIMA_S * 1000) return;   // smette insieme alla melodia
  uint8_t codice = GLITCH_RITMO[p % GLITCH_LUNGHEZZA];
  if (codice == GLITCH_NIENTE) return;
  if (!toccaAMeIlGlitch(p)) return;
  suonaColpoGlitch(codice);
}

// Chi suona il passo p. Tutte le board fanno lo stesso conto senza parlarsi: i passi pari sono delle Vega, i dispari
// delle Sirio; fra le stelle dello stesso tipo (in ordine di id) si va a turno. Se nel gruppo non c'è nessuna stella
// di quel tipo il passo resta muto; se c'è una sola stella in tutto, suona lei ogni passo
bool toccaAMeIlGlitch(long p) {
  uint8_t ids[UNISONO_MAX_STELLE + 1];
  int quante = idsNelGruppo(ids, UNISONO_MAX_STELLE + 1);
  bool turnoDiSirio = (p % 2) != 0;
  uint8_t mio = mioIdGruppo();
  uint8_t delTipo[UNISONO_MAX_STELLE + 1];
  int numeroDelTipo = 0;
  int stelle = 0;
  for (int i = 0; i < quante; i++) {
    bool sirio;
    if (ids[i] == mio) sirio = glitchSonoSirio();
    else {
      AspettoGruppo a = aspettoStellaGruppo(ids[i]);
      if (a.altraSpecie) continue;               // le creature delle altre specie non suonano glitch
      sirio = a.sirio;
    }
    stelle++;
    if (sirio == turnoDiSirio) delTipo[numeroDelTipo++] = ids[i];
  }
  if (stelle <= 1) return true;                  // da sola: tutti i passi
  if (numeroDelTipo == 0) return false;          // nessuna stella di quel tipo: buco
  return delTipo[(p / 2) % numeroDelTipo] == mio;
}

// Suona un colpo: click, impulso o click debole, con il timbro della stella (TRIOON_ONDA), sul canale del glitch
void suonaColpoGlitch(uint8_t codice) {
  float hz = GLITCH_CLICK_HZ;
  uint32_t durata = GLITCH_CLICK_MS;
  uint8_t volume = GLITCH_VOLUME;
  if (codice == GLITCH_IMPULSO) { hz = GLITCH_IMPULSO_HZ; durata = GLITCH_IMPULSO_MS; }
  else if (codice == GLITCH_CLICK_DEBOLE) { durata = GLITCH_CLICK_DEBOLE_MS; volume = (uint8_t)(GLITCH_VOLUME * GLITCH_DEBOLE_FRAZIONE); }
  impostaVolumeCanale(GLITCH_CANALE, volume);
  suonaOndaSuCanale(hz, durata, GLITCH_CANALE, TRIOON_ONDA, sizeof(TRIOON_ONDA));
}

// Alla fine dell'Unisono di gruppo il canale del glitch torna a volume pieno, così gli altri suoni restano come prima
void fineGlitchGruppo() {
  impostaVolumeCanale(GLITCH_CANALE, 255);
}
