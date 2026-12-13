// =====================================================================
//  SENSORI — l'unico modulo che parla con l'hardware: giroscopio, accelerometro,
//  tocco, microfono e altoparlante. Scrive in "sensi"; suona() manda le note.
// =====================================================================

void calibraGiroscopio() {
  Serial.println("calibrazione: tieni fermo il dispositivo...");
  float sx = 0, sy = 0, sz = 0;
  int letti = 0;
  for (int i = 0; i < CAMPIONI_CALIBRAZIONE; i++) {
    float gx, gy, gz;
    if (CoreS3.Imu.getGyro(&gx, &gy, &gz)) { sx += gx; sy += gy; sz += gz; letti++; }
    delay(10);
  }
  if (letti > 0) { offsetX = sx / letti; offsetY = sy / letti; offsetZ = sz / letti; }
  Serial.printf("offset giroscopio  x %.2f  y %.2f  z %.2f\n", offsetX, offsetY, offsetZ);
}

float zonaMorta(float v) {
  return fabsf(v) < ZONA_MORTA_GRADI_S ? 0 : v;
}

// Microfono e altoparlante usano lo stesso canale audio e non possono lavorare insieme:
// di solito ascolta il microfono; quando serve un suono si passa all'altoparlante e, finito il suono, si torna al microfono.
// Tutti i suoni passano di qui (al posto di CoreS3.Speaker.tone): se il microfono è acceso, lo spegne e riaccende l'altoparlante
void suona(float hz, uint32_t durataMs) {
  if (altriSuoniBloccati()) return;               // mentre suona l'esplosione non parte nient'altro (logica_suono_esplosione.ino)
  if (micAttivo) {
    CoreS3.Mic.end();
    CoreS3.Speaker.begin();
    micAttivo = false;
    micHaDati = false;
    volumeVoceLetto = 0;
  }
  CoreS3.Speaker.tone(hz, durataMs);
  fineSuonoMs = millis() + durataMs;
}

// Come suona(), ma su un canale scelto (0-7). L'altoparlante mescola da solo fino a 8 canali,
// come le piste di un mixer: note su canali diversi si sentono insieme (serve all'orchestra di Unisono)
void suonaSuCanale(float hz, uint32_t durataMs, int canale) {
  if (altriSuoniBloccati()) return;               // mentre suona l'esplosione non parte nient'altro
  if (micAttivo) {
    CoreS3.Mic.end();
    CoreS3.Speaker.begin();
    micAttivo = false;
    micHaDati = false;
    volumeVoceLetto = 0;
  }
  CoreS3.Speaker.tone(hz, durataMs, canale);
  uint32_t fine = millis() + durataMs;
  if ((int32_t)(fine - fineSuonoMs) > 0) fineSuonoMs = fine;   // il microfono aspetta la fine della nota più lunga
}

// Come suonaSuCanale(), ma con una forma d'onda scelta: una tabella di valori (0-255) che disegna una vibrazione
// e si ripete. Cambia il timbro della nota: sinusoide = morbida, triangolare = più presente (serve a Trioon)
void suonaOndaSuCanale(float hz, uint32_t durataMs, int canale, const uint8_t* onda, size_t lunghezza) {
  if (altriSuoniBloccati()) return;               // mentre suona l'esplosione passano solo le sue note
  if (micAttivo) {
    CoreS3.Mic.end();
    CoreS3.Speaker.begin();
    micAttivo = false;
    micHaDati = false;
    volumeVoceLetto = 0;
  }
  CoreS3.Speaker.tone(hz, durataMs, canale, true, onda, lunghezza);
  uint32_t fine = millis() + durataMs;
  if ((int32_t)(fine - fineSuonoMs) > 0) fineSuonoMs = fine;   // il microfono aspetta la fine della nota più lunga
}

// Volume di un solo canale (0-255), rispetto al volume generale scelto nel menu
void impostaVolumeCanale(int canale, uint8_t volume) {
  if (altriSuoniBloccati()) return;               // durante l'esplosione i volumi dei canali li decide lei
  CoreS3.Speaker.setChannelVolume(canale, volume);
}

// Volume dell'altoparlante (0-255): lo sceglie il menu, qui lo si manda all'hardware
void impostaVolume(uint8_t volume) {
  if (altriSuoniBloccati()) return;               // durante l'esplosione resta alto: il volume del menu (volumeCorrente) torna alla fine
  CoreS3.Speaker.setVolume(volume);
}

// Ferma subito tutto quello che sta suonando, su tutti gli 8 canali (all'inizio dell'esplosione e prima del colpo finale)
void fermaAltoparlante() {
  if (!micAttivo) CoreS3.Speaker.stop();          // col microfono acceso l'altoparlante è già spento
}

// Come suona(), ma per un suono già pronto fatto di campioni (oggi non la usa nessuno: è pronta per suoni futuri).
// I campioni devono restare in memoria finché il suono finisce (per questo stanno in dati.h).
void suonaCampioni(const int16_t* campioni, size_t numero, uint32_t campioniAlSecondo) {
  if (altriSuoniBloccati()) return;               // mentre suona l'esplosione non parte nient'altro
  if (micAttivo) {
    CoreS3.Mic.end();
    CoreS3.Speaker.begin();
    micAttivo = false;
    micHaDati = false;
    volumeVoceLetto = 0;
  }
  CoreS3.Speaker.playRaw(campioni, numero, campioniAlSecondo);
  fineSuonoMs = millis() + (uint32_t)(numero * 1000 / campioniAlSecondo);
}

// Suona su un canale scelto un suono lungo già pronto, fatto di numeri da 0 a 255 (la base dell'Unisono di gruppo).
// Non tocca fineSuonoMs: così, se la base viene fermata prima, il microfono non resta spento ad aspettarla
void suonaBaseSuCanale(const uint8_t* campioni, size_t numero, uint32_t campioniAlSecondo, int canale) {
  if (altriSuoniBloccati()) return;               // mentre suona l'esplosione non parte nient'altro
  if (micAttivo) {
    CoreS3.Mic.end();
    CoreS3.Speaker.begin();
    micAttivo = false;
    micHaDati = false;
    volumeVoceLetto = 0;
  }
  CoreS3.Speaker.playRaw(campioni, numero, campioniAlSecondo, false, 1, canale, true);
}

// Ferma quello che suona su un solo canale (gli altri continuano)
void fermaCanale(int canale) {
  if (!micAttivo) CoreS3.Speaker.stop(canale);    // col microfono acceso l'altoparlante è già spento
}

// Misura il volume dell'ambiente (0-1, stessa scala della pagina Microfono dell'esploratore) senza fermare il loop
void leggiMicrofono(uint32_t ora) {
  if (!micAttivo) {
    bool libero = !suonoInCorso && !CoreS3.Speaker.isPlaying() && (int32_t)(ora - fineSuonoMs) >= (int32_t)MIC_ATTESA_DOPO_SUONO_MS;
    if (!libero) { sensi.volumeVoce = 0; return; }
    CoreS3.Speaker.end();
    CoreS3.Mic.begin();
    micAttivo = true;
    micHaDati = false;
  }
  if (CoreS3.Mic.isEnabled() && !CoreS3.Mic.isRecording()) {
    if (micHaDati) {                                              // c'è una misura pronta: la trasformo in volume
      double somma = 0;
      for (size_t i = 0; i < MIC_CAMPIONI; i++) somma += (double)bufferMic[i] * bufferMic[i];
      float rms = sqrtf((float)(somma / MIC_CAMPIONI)) / 32768.0f;
      float db = 20.0f * log10f(rms < 1e-5f ? 1e-5f : rms);
      volumeVoceLetto = constrain((db + 60.0f) / 60.0f, 0.0f, 1.0f);
    }
    micHaDati = CoreS3.Mic.record(bufferMic, MIC_CAMPIONI, MIC_FREQUENZA_HZ);   // chiede la misura successiva
  }
  sensi.volumeVoce = volumeVoceLetto;
}

// Giorni dal 1° gennaio 2000 a una data (calendario normale, con gli anni bisestili)
uint32_t giorniDal2000(int anno, int mese, int giorno) {
  anno -= mese <= 2;                                              // gennaio e febbraio contano come fine dell'anno prima
  int era = anno / 400;
  int annoEra = anno - era * 400;
  int giornoAnno = (153 * (mese + (mese > 2 ? -3 : 9)) + 2) / 5 + giorno - 1;
  int giornoEra = annoEra * 365 + annoEra / 4 - annoEra / 100 + giornoAnno;
  return (uint32_t)(era * 146097 + giornoEra - 730425);         // 730425 = giorni dall'anno 0 al 2000
}

// Ora in cui il computer ha compilato lo sketch (__DATE__ = "Nov 30 2026", __TIME__ = "14:03:22"),
// trasformata nel formato dell'orologio della board. Serve a dare all'orologio l'ora vera.
m5::rtc_datetime_t oraDelComputer() {
  const char* d = __DATE__;
  const char* mesi = "JanFebMarAprMayJunJulAugSepOctNovDec";
  m5::rtc_datetime_t t;
  t.date.month = (strstr(mesi, String(d).substring(0, 3).c_str()) - mesi) / 3 + 1;
  t.date.date  = atoi(d + 4);
  t.date.year  = atoi(d + 7);
  t.date.weekDay = 0;
  t.time.hours   = atoi(__TIME__);
  t.time.minutes = atoi(__TIME__ + 3);
  t.time.seconds = atoi(__TIME__ + 6);
  return t;
}

// Secondi dal 1° gennaio 2000 di una data e ora dell'orologio
uint32_t secondiDal2000(const m5::rtc_datetime_t& t) {
  return giorniDal2000(t.date.year, t.date.month, t.date.date) * 86400UL
         + t.time.hours * 3600UL + t.time.minutes * 60UL + t.time.seconds;
}

// Alla prima lettura: se l'orologio della board è indietro rispetto a quando lo sketch è stato compilato
// (mai regolato, o regolato a una data finta), gli si dà l'ora del computer. Se è avanti non si tocca,
// così riaccendere la board non lo rimette indietro.
bool regolaOrologioDalComputer(const m5::rtc_datetime_t& letta) {
  if (!OROLOGIO_REGOLA_DAL_COMPUTER || orologioControllato) return false;
  orologioControllato = true;
  m5::rtc_datetime_t computer = oraDelComputer();
  bool valida = letta.date.year >= 2000 && letta.date.month >= 1 && letta.date.month <= 12 && letta.date.date >= 1;
  if (valida && secondiDal2000(letta) >= secondiDal2000(computer)) return false;
  CoreS3.Rtc.setDateTime(computer);
  Serial.printf("orologio: regolato con l'ora del computer, %02d/%02d/%d %02d:%02d\n",
                computer.date.date, computer.date.month, computer.date.year, computer.time.hours, computer.time.minutes);
  return true;
}

// Orologio della board (RTC): va a batteria tampone, quindi conta il tempo anche da spenta.
// Si legge una volta al secondo; se non risponde, orologioOk resta falso e si usa millis().
void leggiOrologio(uint32_t ora) {
  if (ultimaLetturaOrologioMs != 0 && ora - ultimaLetturaOrologioMs < OROLOGIO_INTERVALLO_MS) return;
  ultimaLetturaOrologioMs = ora;
  sensi.orologioOk = false;
  if (!CoreS3.Rtc.isEnabled()) {
    if (!orologioAvvisato) { Serial.println("orologio: non disponibile, la pausa conta solo a board accesa"); orologioAvvisato = true; }
    return;
  }
  auto dt = CoreS3.Rtc.getDateTime();
  if (regolaOrologioDalComputer(dt)) return;                    // appena regolato: si legge di nuovo fra un secondo
  if (dt.date.year < 2000 || dt.date.month < 1 || dt.date.month > 12 || dt.date.date < 1) {
    // orologio mai regolato: lo si fa partire da una data qualsiasi (OROLOGIO_ANNO_PARTENZA): conta solo il tempo che passa
    m5::rtc_datetime_t partenza;
    partenza.date.year = OROLOGIO_ANNO_PARTENZA; partenza.date.month = 1; partenza.date.date = 1; partenza.date.weekDay = 0;
    partenza.time.hours = 0; partenza.time.minutes = 0; partenza.time.seconds = 0;
    CoreS3.Rtc.setDateTime(partenza);
    Serial.printf("orologio: non era regolato, riparte dal 1/1/%d\n", OROLOGIO_ANNO_PARTENZA);
    return;
  }
  sensi.orologioS = giorniDal2000(dt.date.year, dt.date.month, dt.date.date) * 86400UL
                    + dt.time.hours * 3600UL + dt.time.minutes * 60UL + dt.time.seconds;
  sensi.orologioOk = true;
}

// Batteria: percentuale e stato di carica, letti ogni BATTERIA_INTERVALLO_MS (non serve a ogni fotogramma)
void leggiBatteria(uint32_t ora) {
  if (ultimaLetturaBatteriaMs != 0 && ora - ultimaLetturaBatteriaMs < BATTERIA_INTERVALLO_MS) return;
  ultimaLetturaBatteriaMs = ora;
  int livello = CoreS3.Power.getBatteryLevel();
  if (livello >= 0) sensi.batteriaPercento = constrain(livello, 0, 100);   // se non risponde resta l'ultimo valore
  sensi.inCarica = CoreS3.Power.isCharging();
}

// Sensore di luce e prossimità (LTR553): si accende una volta in setup(), come nello sketch del professore.
// Il driver non segnala errori: se la luce resta sempre a 0, il sensore non risponde.
void avviaSensoreLuce() {
  Ltr5xx_Init_Basic_Para p = LTR5XX_BASE_PARA_CONFIG_DEFAULT;
  p.als_gain = LTR5XX_ALS_GAIN_48X;                                // stessa sensibilità dello sketch del professore: le soglie si confrontano coi suoi numeri
  p.als_measurement_rate = LTR5XX_ALS_MEASUREMENT_RATE_100MS;     // una misura nuova ogni 100 ms
  CoreS3.Ltr553.begin(&p);
  CoreS3.Ltr553.setAlsMode(LTR5XX_ALS_ACTIVE_MODE);
  sensi.luceOk = true;
}

// Luce ambiente, letta ogni LUCE_INTERVALLO_MS (il sensore non ne fa di più)
void leggiLuce(uint32_t ora) {
  if (!sensi.luceOk) return;
  if (ultimaLetturaLuceMs != 0 && ora - ultimaLetturaLuceMs < LUCE_INTERVALLO_MS) return;
  ultimaLetturaLuceMs = ora;
  sensi.luce = CoreS3.Ltr553.getAlsValue();
}

void leggiSensori() {
  leggiOrologio(millis());
  leggiBatteria(millis());
  leggiLuce(millis());
  auto tocco = CoreS3.Touch.getDetail();
  sensi.toccato = tocco.wasPressed();
  sensi.premuto = tocco.isPressed();
  sensi.toccoX  = tocco.x;
  sensi.toccoY  = tocco.y;
  sensi.cliccato = tocco.wasClicked();
  sensi.swipe   = tocco.wasFlicked();
  sensi.swipeDX = tocco.distanceX();
  sensi.swipeDY = tocco.distanceY();
  leggiMicrofono(millis());

  float gx, gy, gz;
  sensi.imuOk = CoreS3.Imu.isEnabled() && CoreS3.Imu.getGyro(&gx, &gy, &gz);
  float ax, ay, az;                                                // scossa = quanto l'accelerazione si allontana dalla sola gravità (1 g)
  sensi.scossa = 0;
  sensi.giuX = 0; sensi.giuY = 0;
  if (sensi.imuOk && CoreS3.Imu.getAccel(&ax, &ay, &az)) {
    sensi.scossa = fabsf(sqrtf(ax * ax + ay * ay + az * az) - 1.0f);
    sensi.giuX = -ax * SEGNO_GRAVITA_X;                            // assi come nella livella del professore (EsploratoreCoreS3)
    sensi.giuY = ay * SEGNO_GRAVITA_Y;
  }
  if (!sensi.imuOk) { sensi.giroX = sensi.giroY = sensi.giroZ = 0; return; }
  sensi.giroX = zonaMorta(gx - offsetX) * SEGNO_ASSE_X;
  sensi.giroY = zonaMorta(gy - offsetY) * SEGNO_ASSE_Y;
  sensi.giroZ = zonaMorta(gz - offsetZ) * SEGNO_ASSE_Z;
}
