// =====================================================================
//  DISEGNO OCCHIO DELL'UNIVERSO — la stella che muta nell'occhio (immagine docs/eye_of the universe.png):
//  la stella si stringe verso il centro, al suo posto un buco nero, intorno un labirinto di trattini a gradini,
//  poi spine corte e raggi lunghi e sottili di lunghezze diverse (tabella OCCHIO_RAGGI in config_stati.h), tutto a puntini.
//  Ogni raggio cresce col suo ritardo, il labirinto cresce dal centro verso fuori.
//  Legge "aspetto", occhioForma e occhioRotazione (logica_occhio_universo.ino).
// =====================================================================

// Numero fra 0 e 1 sempre uguale per la stessa coppia (a, b): così la forma dell'occhio non cambia da un fotogramma all'altro
float casoOcchio(int a, int b) {
  uint32_t h = (uint32_t)a * 73856093u ^ (uint32_t)b * 19349663u ^ (uint32_t)OCCHIO_SEME * 83492791u;
  h ^= h >> 13;
  h *= 0x5bd1e995u;
  h ^= h >> 15;
  return (h & 0xFFFF) / 65535.0f;
}

// Quanto è cresciuto un pezzo che parte in ritardo (ritardo 0-1 come parte della mutazione): 0 = niente, 1 = intero
float crescitaOcchio(float ritardo) {
  float spazio = 1 - OCCHIO_RITARDO_MAX;
  return occhioDolce((occhioForma - ritardo * OCCHIO_RITARDO_MAX) / spazio);
}

// Un raggio a puntini dal centro verso fuori: grosso alla base, appuntito in cima. Angolo in radianti (y verso l'alto).
void raggioOcchio(M5Canvas& c, int cx, int cy, float angolo, float inizio, float fine, float puntinoBase, uint16_t colore) {
  if (fine <= inizio) return;
  float ca = cosf(angolo), sa = sinf(angolo);
  for (float d = inizio; d <= fine; d += OCCHIO_PASSO_PUNTINI_PX) {
    float t = (d - inizio) / (fine - inizio);
    float r = puntinoBase * (1 - t);
    c.fillCircle(cx + (int)(d * ca), cy - (int)(d * sa), (int)(r + 0.5f), colore);   // raggio 0 = un solo pixel
  }
}

// Un pezzo di cerchio a puntini, fra due angoli (radianti), a distanza r dal centro
void arcoOcchio(M5Canvas& c, int cx, int cy, float r, float da, float a, uint16_t colore) {
  int n = (int)(fabsf(a - da) * r / OCCHIO_PASSO_PUNTINI_PX) + 1;
  for (int i = 0; i <= n; i++) {
    float ang = da + (a - da) * i / n;
    c.fillCircle(cx + (int)(r * cosf(ang)), cy - (int)(r * sinf(ang)), OCCHIO_LABIRINTO_PUNTINO_PX, colore);
  }
}

// Il labirinto intorno al buco: anelli divisi in settori; ogni settore, a caso, ha un tratto di cerchio e/o un tratto
// verso fuori. Insieme fanno trattini spezzati a gradini, come un circuito. Gli anelli compaiono dal centro verso fuori.
void labirintoOcchio(M5Canvas& c, int cx, int cy, float rot, uint16_t colore) {
  float rDentro = OCCHIO_LABIRINTO_DENTRO * OCCHIO_RAGGIO_PX;
  float passoR = (OCCHIO_LABIRINTO_FUORI - OCCHIO_LABIRINTO_DENTRO) * OCCHIO_RAGGIO_PX / OCCHIO_LABIRINTO_ANELLI;
  float passoA = 2 * PI / OCCHIO_LABIRINTO_SETTORI;
  for (int k = 0; k < OCCHIO_LABIRINTO_ANELLI; k++) {
    if (crescitaOcchio((float)k / OCCHIO_LABIRINTO_ANELLI) < 0.5f) continue;   // questo anello non è ancora comparso
    float r0 = rDentro + passoR * k, r1 = r0 + passoR;
    for (int s = 0; s < OCCHIO_LABIRINTO_SETTORI; s++) {
      float a0 = rot + passoA * s;
      if (casoOcchio(k, s * 2) < OCCHIO_LABIRINTO_PIENO) arcoOcchio(c, cx, cy, r1, a0, a0 + passoA, colore);
      if (casoOcchio(k, s * 2 + 1) < OCCHIO_LABIRINTO_PIENO) raggioOcchio(c, cx, cy, a0, r0, r1, OCCHIO_LABIRINTO_PUNTINO_PX, colore);
    }
  }
}

// Disegna la stella che muta: al posto di disegnaStella in schermataHome quando occhioForma > 0
void disegnaStellaOcchio(M5Canvas& c, int cx, int cy, const AspettoStella& a) {
  float f = occhioForma;
  AspettoStella stella = a;                         // la stella di prima si stringe nel centro
  stella.raggio = a.raggio * (1 - f);
  if (stella.raggio >= 1) disegnaStella(c, cx, cy, stella);
  float rot = occhioRotazione * PI / 180.0f;
  float rBuco = OCCHIO_BUCO * OCCHIO_RAGGIO_PX * f;
  if (rBuco >= 1) c.fillCircle(cx, cy, (int)rBuco, coloreFondo);   // il buco nero al centro
  labirintoOcchio(c, cx, cy, rot, a.colore);
  float inizio = OCCHIO_LABIRINTO_DENTRO * OCCHIO_RAGGIO_PX;
  for (int i = 0; i < OCCHIO_SPINE_NUMERO; i++) {   // spine corte tutto intorno al labirinto
    float g = crescitaOcchio(casoOcchio(100 + i, 0));
    float ang = rot + 2 * PI * i / OCCHIO_SPINE_NUMERO + (casoOcchio(100 + i, 1) - 0.5f) * OCCHIO_SPINE_DISORDINE_GRADI * PI / 180.0f;
    float lung = OCCHIO_SPINE_MIN + casoOcchio(100 + i, 2) * (OCCHIO_SPINE_MAX - OCCHIO_SPINE_MIN);
    raggioOcchio(c, cx, cy, ang, inizio, inizio + (lung * OCCHIO_RAGGIO_PX - inizio) * g, OCCHIO_SPINE_PUNTINO_PX, a.colore);
  }
  for (int i = 0; i < OCCHIO_RAGGI_NUMERO; i++) {   // raggi lunghi e sottili
    float g = crescitaOcchio(casoOcchio(200 + i, 0));
    float ang = rot + OCCHIO_RAGGI[i][0] * PI / 180.0f;
    raggioOcchio(c, cx, cy, ang, inizio, inizio + (OCCHIO_RAGGI[i][1] * OCCHIO_RAGGIO_PX - inizio) * g, OCCHIO_RAGGI_PUNTINO_PX, a.colore);
  }
}
