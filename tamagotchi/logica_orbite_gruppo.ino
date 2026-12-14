// =====================================================================
//  LOGICA ORBITE GRUPPO — Unisono di gruppo: niente bracci a spirale; le stelle piccole girano lente intorno
//  alla propria stella, ognuna su un'orbita sua (un'ellisse un po' inclinata). Le orbite sono distribuite fra
//  GRUPPO_ORBITA_RAGGIO_MIN_PX e _MAX_PX; quelle vicine al centro girano più veloci. Quando arriva una stella nuova
//  le altre si spostano piano per farle posto. All'inizio ogni stella arriva da fuori dallo schermo, alla fine riparte.
//  Vale anche per i puntini delle creature di altre specie. L'Unisono a due non cambia (bracci e braccio di luce restano).
//  La chiama logica_unisono_gruppo.ino dopo calcolaGalassia; legge galassia, unisonoCentroX/Y;
//  scrive galassiaX/Y (al posto dei bracci) e bracciVisibili (a 0).
// =====================================================================

// Variabili di questo modulo (le usa solo questo file)
uint32_t orbitaArrivoMs[UNISONO_MAX_STELLE];   // quando è arrivata la stella che sta su quest'orbita (se cambia, è una stella nuova)
float orbitaAngolo[UNISONO_MAX_STELLE];        // dove sta ogni stella sulla sua orbita, in radianti
float orbitaInclinazione[UNISONO_MAX_STELLE];  // quanto è storta ogni orbita, in radianti
float orbitaPosto[UNISONO_MAX_STELLE];         // a che distanza sta ogni orbita (0 = la più vicina, 1 = la più lontana); si sposta piano

// Una stella nuova: parte da un punto a caso della sua orbita, che è storta a caso; arriva sull'orbita più lontana
void iniziaOrbitaGruppo(int i) {
  orbitaArrivoMs[i] = galassia[i].arrivoMs;
  orbitaAngolo[i] = casuale01() * 2 * PI;
  orbitaInclinazione[i] = (casuale01() * 2 - 1) * GRUPPO_ORBITA_INCLINAZIONE_GRADI * PI / 180.0f;
  orbitaPosto[i] = 1;
}

// Ogni fotogramma, dopo calcolaGalassia: sposta le stelle dai bracci alle loro orbite
void applicaOrbiteGruppo(uint32_t ora, float dt) {
  bracciVisibili = 0;                            // i bracci non si disegnano
  float partenza = partenzaGalassiaGruppo();     // alla fine le stelle ripartono verso fuori
  float k = UNISONO_VELOCITA_POSTO * dt;
  if (k > 1.0f) k = 1.0f;
  for (int i = 0; i < numeroGalassia; i++) {
    if (orbitaArrivoMs[i] != galassia[i].arrivoMs) iniziaOrbitaGruppo(i);
    // Orbite distribuite fra la più vicina e la più lontana; con una sola stella sta a metà
    float postoGiusto = numeroGalassia > 1 ? (float)i / (numeroGalassia - 1) : 0.5f;
    orbitaPosto[i] += (postoGiusto - orbitaPosto[i]) * k;          // si sposta piano quando ne arriva un'altra
    float raggio = GRUPPO_ORBITA_RAGGIO_MIN_PX + (GRUPPO_ORBITA_RAGGIO_MAX_PX - GRUPPO_ORBITA_RAGGIO_MIN_PX) * orbitaPosto[i];
    float velocita = GRUPPO_ORBITA_VELOCITA_MAX_GRADI_S + (GRUPPO_ORBITA_VELOCITA_MIN_GRADI_S - GRUPPO_ORBITA_VELOCITA_MAX_GRADI_S) * orbitaPosto[i];
    orbitaAngolo[i] += GRUPPO_ORBITA_VERSO * velocita * PI / 180.0f * dt;
    // Arrivo e partenza: la stella scivola da fuori dallo schermo alla sua orbita (e alla fine fa il contrario)
    float arrivo = frazioneDolce((ora - galassia[i].arrivoMs) / 1000.0f, 0, UNISONO_ARRIVO_S) * (1.0f - partenza);
    float lontano = raggio > 0 ? UNISONO_DISTANZA_ARRIVO_PX / raggio : 1;
    float scala = lontano + (1 - lontano) * arrivo;
    // Punto dell'ellisse, poi girato dell'inclinazione dell'orbita (y verso il basso: antiorario = angolo che sale)
    float x = raggio * cosf(orbitaAngolo[i]) * scala;
    float y = -raggio * GRUPPO_ORBITA_SCHIACCIAMENTO * sinf(orbitaAngolo[i]) * scala;
    float ci = cosf(orbitaInclinazione[i]), si = sinf(orbitaInclinazione[i]);
    galassiaX[i] = unisonoCentroX + (int)(x * ci - y * si);
    galassiaY[i] = unisonoCentroY + (int)(x * si + y * ci);
  }
}
