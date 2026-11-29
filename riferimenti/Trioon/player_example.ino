// Riproduzione su M5Stack CoreS3 (M5Unified).
// Vega: sinusoide (morbida, "stellare").  Sirio: triangolare (un po' piu' presente).
// Per Sirio: commentare VEGA e scommentare SIRIO.
#include <M5Unified.h>

#define VEGA
// #define SIRIO

#ifdef VEGA
  #include "vega_song.h"
  #define SONG       vega_song
  #define SONG_COUNT vega_song_count
  static const uint8_t wave[16] = {   // sinusoide
    128, 177, 218, 245, 255, 245, 218, 177, 128,  79,  38,  11,   1,  11,  38,  79 };
#else
  #include "sirio_song.h"
  #define SONG       sirio_song
  #define SONG_COUNT sirio_song_count
  static const uint8_t wave[16] = {   // triangolare
    128, 160, 192, 224, 255, 224, 192, 160, 128,  96,  64,  32,   1,  32,  64,  96 };
#endif

uint32_t t0 = 0;
uint16_t idx = 0;

void startSong() {          // chiamarla su entrambi i dispositivi nello stesso istante
  t0 = millis();
  idx = 0;
}

void setup() {
  M5.begin();
  M5.Speaker.setVolume(160);
  startSong();
}

void loop() {
  M5.update();
  uint32_t now = millis() - t0;
  while (idx < SONG_COUNT && SONG[idx].start_ms <= now) {
    const SongEvent &e = SONG[idx++];
    M5.Speaker.setChannelVolume(e.channel, e.volume);
    M5.Speaker.tone(e.freq_hz, e.dur_ms, e.channel, true, wave, sizeof(wave));
  }
}
