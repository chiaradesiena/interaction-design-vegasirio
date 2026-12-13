// =====================================================================
//  DISEGNO OCCHIO DELL'UNIVERSO — la stella che muta nell'occhio (immagine docs/eye_of the universe.png):
//  la stella si stringe verso il centro, al suo posto un buco nero, intorno il labirinto e poi le punte, a linee piene.
//  Labirinto e punte sono ricavati dall'immagine e stanno in forma_occhio.h. Il labirinto si scopre dal centro
//  verso fuori, poi ogni punta cresce col suo ritardo; tutto l'occhio gira piano.
//  Legge "aspetto", occhioForma e occhioRotazione (logica_occhio_universo.ino).
// =====================================================================

// Variabili di questo modulo (le usa solo questo file)
const int OCCHIO_LUCI = 32;                          // in quante luci, da vuoto a pieno, si sfumano i bordi delle linee
uint16_t occhioSfumature[OCCHIO_LUCI + 1];           // i colori dal fondo (0) al colore della stella (OCCHIO_LUCI)
uint16_t occhioRiga[LARGHEZZA];                      // un tratto di riga del labirinto, preparato qui e poi copiato sullo schermo

// Numero fra 0 e 1 sempre uguale per la stessa coppia (a, b): così ogni punta ha sempre lo stesso ritardo
float casoOcchio(int a, int b) {
  uint32_t h = (uint32_t)a * 73856093u ^ (uint32_t)b * 19349663u ^ (uint32_t)OCCHIO_SEME * 83492791u;
  h ^= h >> 13;
  h *= 0x5bd1e995u;
  h ^= h >> 15;
  return (h & 0xFFFF) / 65535.0f;
}

// Quanto è cresciuta una punta: partono quando il labirinto è completo, ognuna col suo ritardo (0-1),
// e l'ultima finisce insieme alla mutazione. 0 = niente, 1 = intera
float crescitaPunta(float ritardo) {
  float spazio = 1 - OCCHIO_LABIRINTO_FINE;
  return occhioDolce((occhioForma - OCCHIO_LABIRINTO_FINE - ritardo * OCCHIO_RITARDO_MAX * spazio) / (spazio * (1 - OCCHIO_RITARDO_MAX)));
}

// Luce (0-255) della griglia del labirinto in un punto fra le caselle: mescola le 4 più vicine, così girando non seghetta.
// u e v sono in caselle moltiplicate per 65536 (numeri interi: molto più veloci dei decimali)
int luceLabirinto(int32_t u, int32_t v) {
  int i = u >> 16, j = v >> 16;
  if (i < 0 || j < 0 || i >= FORMA_LABIRINTO_LATO - 1 || j >= FORMA_LABIRINTO_LATO - 1) return 0;
  int fu = (u >> 8) & 255, fv = (v >> 8) & 255;
  const uint8_t* p = FORMA_LABIRINTO + j * FORMA_LABIRINTO_LATO + i;
  int sopra = p[0] * (256 - fu) + p[1] * fu;
  int sotto = p[FORMA_LABIRINTO_LATO] * (256 - fu) + p[FORMA_LABIRINTO_LATO + 1] * fu;
  return (sopra * (256 - fv) + sotto * fv) >> 16;
}

// Copia sullo schermo i primi "quanti" px di occhioRiga, da x in poi. Niente colore "trasparente" della libreria M5GFX:
// con questo tipo di colori non lo riconosce e lo disegna (era un alone viola intorno all'occhio)
void copiaTrattoOcchio(M5Canvas& c, int x, int y, int quanti) {
  if (quanti > 0) c.pushImage(x, y, quanti, 1, (const lgfx::rgb565_t*)occhioRiga);
}

// Il labirinto col buco, girato, scoperto fino alla distanza "raggio" dal centro. Una riga dello schermo alla volta
void labirintoOcchio(M5Canvas& c, int cx, int cy, float rot, float scala, float raggio) {
  float caselle = FORMA_LABIRINTO_CASELLE_PX / scala;
  float ca = cosf(rot) * caselle, sa = sinf(rot) * caselle;
  int32_t passoU = (int32_t)(ca * 65536), passoV = (int32_t)(sa * 65536);
  float centro = (FORMA_LABIRINTO_LATO - 1) / 2.0f;
  float fondo2 = OCCHIO_FONDO_NERO_PX * scala * OCCHIO_FONDO_NERO_PX * scala;
  int yMin = max(0, cy - (int)raggio), yMax = min(ALTEZZA - 1, cy + (int)raggio);
  for (int y = yMin; y <= yMax; y++) {
    int dy = y - cy;
    int meta = (int)sqrtf(max(raggio * raggio - dy * dy, 0.0f));
    int xMin = max(0, cx - meta), xMax = min(LARGHEZZA - 1, cx + meta);
    if (xMax < xMin) continue;
    int dx = xMin - cx;
    int32_t u = (int32_t)((centro + dx * ca - dy * sa) * 65536);
    int32_t v = (int32_t)((centro + dx * sa + dy * ca) * 65536);
    int tratto = 0;                                    // px pronti da copiare, uno di fila all'altro
    for (int x = xMin; x <= xMax; x++, dx++, u += passoU, v += passoV) {
      int luce = (luceLabirinto(u, v) * OCCHIO_LUCI + 127) / 255;
      if (luce == 0 && dx * dx + dy * dy > fondo2) {   // fuori dal labirinto non si disegna: si continua a vedere il cielo
        copiaTrattoOcchio(c, x - tratto, y, tratto);
        tratto = 0;
        continue;
      }
      occhioRiga[tratto++] = occhioSfumature[luce];
    }
    copiaTrattoOcchio(c, xMax + 1 - tratto, y, tratto);
  }
}

// Un puntino della punta: pieno, oppure sul bordo mescolato con quello che c'è già dietro
void puntinoPunta(M5Canvas& c, int x, int y, float copertura, uint16_t colore) {
  if (copertura <= 0.03f || x < 0 || y < 0 || x >= LARGHEZZA || y >= ALTEZZA) return;
  c.drawPixel(x, y, copertura >= 1 ? colore : mescolaColori(c.readPixel(x, y), colore, copertura));
}

// Una punta piena da (x0, y0) a (x1, y1): larga w0 alla base e w1 in cima (mezze larghezze), coi bordi sfumati.
// Avanza di un px alla volta nella direzione più lunga. Le posizioni hanno i decimali: così girando piano non trema
void puntaOcchio(M5Canvas& c, float x0, float y0, float x1, float y1, float w0, float w1, uint16_t colore) {
  float dx = x1 - x0, dy = y1 - y0;
  float lunga = sqrtf(dx * dx + dy * dy);
  if (lunga < 0.5f) return;
  bool inPiedi = fabsf(dy) > fabsf(dx);
  float a0 = inPiedi ? y0 : x0, a1 = inPiedi ? y1 : x1, b0 = inPiedi ? x0 : y0, b1 = inPiedi ? x1 : y1;
  float coseno = fabsf(a1 - a0) / lunga;             // quanto è inclinata: serve a misurare la larghezza di traverso
  int inizio = (int)ceilf(min(a0, a1)), fine = (int)floorf(max(a0, a1));
  for (int a = inizio; a <= fine; a++) {
    float t = (a - a0) / (a1 - a0);
    float b = b0 + (b1 - b0) * t, w = w0 + (w1 - w0) * t;
    float mezza = (w + 0.5f) / coseno;
    for (int k = (int)ceilf(b - mezza); k <= (int)floorf(b + mezza); k++) {
      float copertura = min(w + 0.5f - fabsf(k - b) * coseno, min(2 * w, 1.0f));   // una punta più sottile di un px è più tenue
      if (inPiedi) puntinoPunta(c, k, a, copertura, colore);
      else puntinoPunta(c, a, k, copertura, colore);
    }
  }
}

// Tutte le punte, girate e cresciute ognuna fin dove è arrivata
void punteOcchio(M5Canvas& c, int cx, int cy, float rot, float scala, uint16_t colore) {
  float ca = cosf(rot) * scala, sa = sinf(rot) * scala;
  for (int i = 0; i < FORMA_PUNTE_NUMERO; i++) {
    float g = crescitaPunta(casoOcchio(200 + i, 0));
    if (g <= 0) continue;
    const float* p = FORMA_PUNTE[i];
    float x = p[0] + (p[2] - p[0]) * g, y = p[1] + (p[3] - p[1]) * g;   // la cima, per ora
    puntaOcchio(c, cx + p[0] * ca + p[1] * sa, cy - p[0] * sa + p[1] * ca,
                cx + x * ca + y * sa, cy - x * sa + y * ca, p[4] * scala, p[5] * scala, colore);
  }
}

// Disegna la stella che muta: al posto di disegnaStella in schermataHome quando occhioForma > 0
void disegnaStellaOcchio(M5Canvas& c, int cx, int cy, const AspettoStella& a) {
  float f = occhioForma;
  AspettoStella stella = a;                         // la stella di prima si stringe nel centro
  stella.raggio = a.raggio * (1 - f);
  if (stella.raggio >= 1) disegnaStella(c, cx, cy, stella);
  for (int i = 0; i <= OCCHIO_LUCI; i++) occhioSfumature[i] = mescolaColori(coloreFondo, a.colore, i / (float)OCCHIO_LUCI);
  float rot = occhioRotazione * PI / 180.0f;
  float scala = OCCHIO_RAGGIO_PX / FORMA_OCCHIO_RAGGIO_PX;
  float raggio = FORMA_LABIRINTO_RAGGIO_PX * scala * occhioDolce(f / OCCHIO_LABIRINTO_FINE);
  if (raggio >= 1) labirintoOcchio(c, cx, cy, rot, scala, raggio);
  punteOcchio(c, cx, cy, rot, scala, a.colore);
}
