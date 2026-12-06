// =====================================================================
//  DISEGNO COMPAGNA SIRIO — la nana bianca di "Sirio e la sua compagna" (logica_sirio_compagna.ino):
//  una piccola stella bianca rotonda, fatta di puntini come Sirio (halftone), con una griglia più fitta.
//  Resta a puntini anche quando Sirio è nella versione a raggi.
//  Si chiama due volte: prima di Sirio (quando la nana è dietro) e dopo (quando è davanti).
//  Legge compagnaSirioX/Y, compagnaSirioLuce, compagnaSirioDietro, costellazioneZoom e coloreFondo.
// =====================================================================

// cx, cy = centro di Sirio sullo schermo; dietro = true se si sta disegnando prima della stella
void disegnaCompagnaSirio(M5Canvas& c, int cx, int cy, bool dietro) {
  if (STATO_PROPRIO_TIPO != PROPRIO_SIRIO || compagnaSirioLuce <= 0 || compagnaSirioDietro != dietro) return;
  float zoom = costellazioneZoom > 0 ? costellazioneZoom : 1.0f;   // se la scena è rimpicciolita, anche l'orbita
  AspettoStella nana;
  nana.colore = mescolaColori(coloreFondo, BIANCO, compagnaSirioLuce);   // si accende e si spegne sfumando dal fondo
  nana.raggio = STELLA_RAGGIO * STELLA_SCALA * SIRIO_COMPAGNA_GRANDEZZA * zoom;
  nana.numeroPunte = STELLA_NUMERO_PUNTE;
  nana.vita = 1;                                   // 1 = niente punte: un dischetto rotondo
  nana.affilatura = 1;
  nana.rotazione = 0;
  nana.spostamentoX = 0;
  nana.spostamentoY = 0;
  nana.buco = 0;
  nana.luminosita = 1;
  nana.passoGriglia = SIRIO_COMPAGNA_PASSO_GRIGLIA;   // > 0: sempre a puntini, anche se Sirio è a raggi
  nana.giroVerticale = 0;
  disegnaStella(c, cx + (int)(compagnaSirioX * zoom), cy + (int)(compagnaSirioY * zoom), nana);
}
