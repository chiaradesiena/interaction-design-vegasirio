// =====================================================================
//  LOGICA SUONO ESPLOSIONE — i suoni dell'esplosione (esplosione_sirio.h / esplosione_vega.h), divisi per fase:
//  carica coi lampi, fragore con lo spegnimento dei raggi (più una scintilla ogni volta che ne sparisce un gruppo),
//  colpo finale con l'onda bianca. Le note partono guardando l'orologio, senza fermare il loop.
//  Dalla carica alla fine del colpo finale nessun altro suono può partire (altriSuoniBloccati, letta da sensori.ino)
//  e il volume generale è ESPLOSIONE_SUONO_VOLUME; alla fine torna quello del menu (volumeCorrente).
//  Lo chiama logica_esplosione.ino; usa suonaOndaSuCanale(), impostaVolume*(), fermaAltoparlante().
// =====================================================================

// Variabili interne
bool suonoEsplosioneAttivo = false;         // vero dalla carica alla fine del colpo finale
bool suonoEsplosioneNotaMia = false;        // vero solo mentre questo modulo manda una nota (così sensori.ino la lascia passare)
bool suonoEsplosioneFinale = false;         // la parte in corso è il colpo finale: quando finisce, finisce tutto
const SfxEvent* suonoEsplosioneParte = nullptr;   // la parte che sta suonando (carica, fragore o finale)
uint16_t suonoEsplosioneNumero = 0;         // quante note ha quella parte
uint16_t suonoEsplosioneProssima = 0;       // la prossima nota da suonare
uint32_t suonoEsplosioneInizioMs = 0;       // quando è partita la parte
uint32_t suonoEsplosioneFineMs = 0;         // dopo quanti ms dall'inizio è finita l'ultima nota della parte

// Vero mentre suona l'esplosione: il microfono aspetta e l'Unisono non parte
bool suonoEsplosioneInCorso() {
  return suonoEsplosioneAttivo;
}

// Per sensori.ino: vero quando un suono che non è dell'esplosione va rifiutato
bool altriSuoniBloccati() {
  return suonoEsplosioneAttivo && !suonoEsplosioneNotaMia;
}

// Suona una nota del file: wave 0 = forma d'onda della stella (TRIOON_ONDA), wave 1 = rumore (noise_wave)
void suonaNotaEsplosione(const SfxEvent& e) {
  suonoEsplosioneNotaMia = true;
  impostaVolumeCanale(e.channel, e.volume);
  if (e.wave == 1) suonaOndaSuCanale(e.freq_hz, e.dur_ms, e.channel, noise_wave, sizeof(noise_wave));
  else             suonaOndaSuCanale(e.freq_hz, e.dur_ms, e.channel, TRIOON_ONDA, sizeof(TRIOON_ONDA));
  suonoEsplosioneNotaMia = false;
}

// Fa partire una parte dalla prima nota (quella di prima smette di andare avanti, ma le sue note già partite finiscono)
void avviaParteEsplosione(const SfxEvent* parte, uint16_t numero, uint32_t ora) {
  suonoEsplosioneParte = parte;
  suonoEsplosioneNumero = numero;
  suonoEsplosioneProssima = 0;
  suonoEsplosioneInizioMs = ora;
  suonoEsplosioneFineMs = 0;
  for (uint16_t i = 0; i < numero; i++)
    suonoEsplosioneFineMs = max(suonoEsplosioneFineMs, (uint32_t)(parte[i].start_ms + parte[i].dur_ms));
}

// 1) All'inizio dei lampi: si ferma ogni altro suono, si alza il volume e parte la carica
void suonoEsplosioneCarica(uint32_t ora) {
  suonoEsplosioneAttivo = true;
  suonoEsplosioneFinale = false;
  suonoEsplosioneNotaMia = true;
  fermaAltoparlante();
  impostaVolume(ESPLOSIONE_SUONO_VOLUME);
  suonoEsplosioneNotaMia = false;
  avviaParteEsplosione(esplosione_carica, esplosione_carica_count, ora);
}

// 2) All'inizio dello spegnimento dei raggi: parte il fragore
void suonoEsplosioneFragore(uint32_t ora) {
  if (!suonoEsplosioneAttivo) return;
  avviaParteEsplosione(esplosione_fragore, esplosione_fragore_count, ora);
}

// 2b) Ogni volta che spariscono dei raggi: una scintilla sopra il fragore, più grave man mano che la stella si svuota
void suonoEsplosioneScintilla(int spariti, int totali) {
  if (!suonoEsplosioneAttivo || totali <= 0) return;
  int variante = constrain(spariti * 7 / totali, 0, 7);
  suonaNotaEsplosione(esplosione_scintilla[variante]);
}

// 3) All'inizio del lampo bianco: si ferma quello che resta del fragore e parte il colpo finale
void suonoEsplosioneColpoFinale(uint32_t ora) {
  if (!suonoEsplosioneAttivo) return;
  suonoEsplosioneNotaMia = true;
  fermaAltoparlante();
  suonoEsplosioneNotaMia = false;
  suonoEsplosioneFinale = true;
  avviaParteEsplosione(esplosione_finale, esplosione_finale_count, ora);
}

// Finito il colpo finale: canali a volume pieno, volume generale di nuovo quello del menu, gli altri suoni tornano liberi
void fineSuonoEsplosione() {
  suonoEsplosioneAttivo = false;
  suonoEsplosioneParte = nullptr;
  for (int c = 0; c < 8; c++) impostaVolumeCanale(c, 255);
  impostaVolume(volumeCorrente);
  Serial.println("esplosione: suono finito, volume di nuovo quello del menu");
}

// Ogni fotogramma (in cima ad aggiornaStato, così va avanti anche se cambia schermata): suona le note il cui momento è arrivato
void aggiornaSuonoEsplosione(uint32_t ora) {
  if (!suonoEsplosioneAttivo || suonoEsplosioneParte == nullptr) return;
  if (!suonoEsplosioneFinale && !esplosioneInCorso()) { fineSuonoEsplosione(); return; }   // esplosione interrotta: non resta bloccato
  uint32_t t = ora - suonoEsplosioneInizioMs;
  while (suonoEsplosioneProssima < suonoEsplosioneNumero && suonoEsplosioneParte[suonoEsplosioneProssima].start_ms <= t)
    suonaNotaEsplosione(suonoEsplosioneParte[suonoEsplosioneProssima++]);
  if (suonoEsplosioneFinale && t >= suonoEsplosioneFineMs) fineSuonoEsplosione();
}
