// =====================================================================
//  LOGICA TRIOON — la musica di Unisono con MUSICA_TIPO = MUSICA_TRIOON: "Trioon I" (Alva Noto & Ryuichi Sakamoto).
//  Ogni stella suona solo la sua parte (Vega vega_song.h, Sirio sirio_song.h) con il suo timbro (TRIOON_ONDA).
//  Le due stelle chiamano startSong() nello stesso istante (l'inizio comune della galassia), così suonano insieme.
//  Legge vega_song.h, sirio_song.h e galassia; usa suonaOndaSuCanale(); scrive luceMia, galassia[i].luce e trioon*.
// =====================================================================

// La parte di questa stella (si suona) e quella dell'altra (non si suona: serve a illuminare le altre stelle)
#ifdef PERSONAGGIO_VEGA
  const SongEvent* const TRIOON_MIA   = vega_song;
  const int TRIOON_MIA_NUMERO         = sizeof(vega_song) / sizeof(vega_song[0]);
  const SongEvent* const TRIOON_ALTRA = sirio_song;
  const int TRIOON_ALTRA_NUMERO       = sizeof(sirio_song) / sizeof(sirio_song[0]);
#else
  const SongEvent* const TRIOON_MIA   = sirio_song;
  const int TRIOON_MIA_NUMERO         = sizeof(sirio_song) / sizeof(sirio_song[0]);
  const SongEvent* const TRIOON_ALTRA = vega_song;
  const int TRIOON_ALTRA_NUMERO       = sizeof(vega_song) / sizeof(vega_song[0]);
#endif

// Fa partire il brano dalla prima nota. partenzaMs è l'istante comune a tutti i dispositivi
// (lo stesso da cui parte la galassia): chiamandola con lo stesso istante, le stelle suonano a tempo
void startSong(uint32_t partenzaMs) {
  trioonInizioMs = partenzaMs;
  trioonProssimaMia = 0;
  trioonProssimaAltra = 0;
  trioonInCorso = true;
}

// Ferma il brano (all'inizio di ogni Unisono, prima che parta la galassia)
void fermaSong() {
  trioonInCorso = false;
}

// Ogni fotogramma durante Unisono: suona le note della propria parte il cui momento è arrivato.
// Le stelle si illuminano solo con le note della melodia (canali 0-6), non con i glitch (canale 7)
void aggiornaTrioon(uint32_t ora, bool attiva) {
  if (!attiva || !trioonInCorso) return;
  if ((int32_t)(ora - trioonInizioMs) < 0) return;                     // non è ancora il momento
  uint32_t t = ora - trioonInizioMs;
  while (trioonProssimaMia < TRIOON_MIA_NUMERO && TRIOON_MIA[trioonProssimaMia].start_ms <= t) {
    const SongEvent& e = TRIOON_MIA[trioonProssimaMia++];
    impostaVolumeCanale(e.channel, e.volume);
    suonaOndaSuCanale(e.freq_hz, e.dur_ms, e.channel, TRIOON_ONDA, sizeof(TRIOON_ONDA));
    if (e.channel != TRIOON_CANALE_GLITCH) luceMia = 1;
  }
  bool altraSuona = false;
  bool solista = unisonoSolista();               // l'altra è esplosa: questa stella suona anche la sua parte (logica_unisono_solista.ino)
  while (trioonProssimaAltra < TRIOON_ALTRA_NUMERO && TRIOON_ALTRA[trioonProssimaAltra].start_ms <= t) {
    const SongEvent& e = TRIOON_ALTRA[trioonProssimaAltra++];
    if (e.channel != TRIOON_CANALE_GLITCH) altraSuona = true;
    if (!solista) continue;
    impostaVolumeCanale(e.channel, (uint8_t)(e.volume * SOLISTA_VOLUME_ALTRA));
    suonaOndaSuCanale(e.freq_hz, e.dur_ms, e.channel, TRIOON_ONDA, sizeof(TRIOON_ONDA));
    if (e.channel != TRIOON_CANALE_GLITCH) luceMia = 1;
  }
  if (altraSuona)
    for (int i = 0; i < numeroGalassia; i++) illuminaStellaGalassia(i);
}

// Quanto dura la musica di Unisono, in ms: con Trioon la parte più lunga delle due, col ritmo la galassia meno la fine
uint32_t durataBranoUnisono() {
  if (MUSICA_TIPO == MUSICA_TRIOON) return max(vega_song_length_ms, sirio_song_length_ms);
  return (uint32_t)((UNISONO_DURATA_S - ORCHESTRA_FINE_PRIMA_S) * 1000);
}

// Alla fine di Unisono tutti gli 8 canali tornano a volume pieno, così gli altri suoni restano come prima
void ripristinaVolumiTrioon() {
  for (int c = 0; c < 8; c++) impostaVolumeCanale(c, 255);
}
