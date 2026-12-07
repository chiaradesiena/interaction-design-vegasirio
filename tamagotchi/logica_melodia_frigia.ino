// =====================================================================
//  LOGICA MELODIA FRIGIA — la musica dell'Unisono di gruppo: la melodia MELODIA_FRIGIA (scala frigia di Do)
//  passa da una board all'altra: ogni nota va a una board estratta a sorte (la stessa estrazione su tutte). Ogni board
//  sa da sola, dall'orologio comune (passoGruppo), quale nota è adesso e di chi è: suona solo le sue e illumina chi suona.
//  Le note delle board TestSincronia le suona la stella che tiene l'orologio.
//  Legge passoGruppo(), idsNelGruppo(); usa suonaOndaSuCanale(); fa pulsare la stella che suona (logica_onde_gruppo.ino).
// =====================================================================

long melodiaUltimoPasso = 0;          // l'ultimo passo già controllato, per non suonare due volte la stessa nota

// All'ingresso nella galassia: si parte dal passo attuale (le note già passate non si suonano)
void iniziaMelodiaFrigia() {
  melodiaUltimoPasso = passoGruppo();
  impostaVolumeCanale(ORCHESTRA_CANALE_MIO, MELODIA_VOLUME);
}

// Frequenza di un grado della scala: 0-6 nell'ottava centrale, 7-13 un'ottava sopra (frequenza doppia), e così via
float frequenzaFrigia(int grado) {
  return SCALA_FRIGIA_HZ[grado % 7] * (float)(1 << (grado / 7));
}

// Quante note vere (non pause) ci sono nella melodia prima della casella "indice"
int noteVerePrima(int indice) {
  int n = 0;
  for (int i = 0; i < indice; i++) if (MELODIA_FRIGIA[i] >= 0) n++;
  return n;
}

// Ogni fotogramma durante la galassia: quando inizia una nota nuova, la suona chi tocca.
// Si contano solo le note vere, così le stelle si alternano davvero una nota a testa anche con le pause
void aggiornaMelodiaFrigia() {
  long p = passoGruppo();
  if (p <= melodiaUltimoPasso) return;           // "minore o uguale": se l'orologio torna un po' indietro, una nota non si ripete
  melodiaUltimoPasso = p;
  if (p < 0 || p % MELODIA_PASSI_PER_NOTA != 0) return;
  if (residuoGruppoMs() < MELODIA_FINE_PRIMA_S * 1000) return;
  long casella = p / MELODIA_PASSI_PER_NOTA;
  int indice = casella % MELODIA_LUNGHEZZA;
  int grado = MELODIA_FRIGIA[indice];
  if (grado < 0) return;                         // pausa
  long giri = casella / MELODIA_LUNGHEZZA;
  long numeroNota = giri * noteVerePrima(MELODIA_LUNGHEZZA) + noteVerePrima(indice);
  uint8_t ids[UNISONO_MAX_STELLE + 1];
  int quante = idsNelGruppo(ids, UNISONO_MAX_STELLE + 1);
  uint8_t chi = ids[turnoEstratto(numeroNota, quante)];
  if (chi == mioIdGruppo() || suonoPerLaBoardTest(chi))
    suonaOndaSuCanale(frequenzaFrigia(grado), MELODIA_NOTA_MS, ORCHESTRA_CANALE_MIO, TRIOON_ONDA, sizeof(TRIOON_ONDA));
  if (chi == mioIdGruppo()) pulsaMiaGruppo();    // la propria stella pulsa e lancia l'onda (logica_onde_gruppo.ino)
  else illuminaStellaGruppo(chi);
}

// Chi suona questa nota, estratto a sorte. Tutte le board fanno la stessa estrazione senza parlarsi:
// il risultato dipende solo dal numero del gruppo e dal numero della nota (mescolati con dei calcoli fissi)
int turnoEstratto(long numeroNota, int quante) {
  uint32_t x = ((uint32_t)gruppoSessione << 16) ^ (uint32_t)numeroNota;
  x ^= x >> 16; x *= 0x7feb352dUL;               // numeri fissi del "mescolatore": non vanno tarati
  x ^= x >> 15; x *= 0x846ca68bUL;
  x ^= x >> 16;
  return (int)(x % (uint32_t)quante);
}

// Le board TestSincronia non sanno suonare: la loro nota la suona la stella che tiene l'orologio
bool suonoPerLaBoardTest(uint8_t chi) {
  return gruppoSonoOrigine && aspettoStellaGruppo(chi).test;
}
