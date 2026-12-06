// =====================================================================
//  LOGICA MENU ORARIO — la pagina giorno/notte, fra il menu delle impostazioni e la batteria
//  (dal menu uno swipe verso sinistra; un altro porta alla batteria). Un tocco sul tasto cambia
//  "automatico" (giorno e notte dall'orologio) → "giorno" → "notte": serve a provare la notte di giorno e viceversa.
//  Legge sensi (tocchi); scrive modalitaOrario, orarioApertura, orarioTastoMs.
// =====================================================================

const char* nomeModalitaOrario(ModalitaOrario m) {
  switch (m) {
    case ORARIO_GIORNO: return "giorno";
    case ORARIO_NOTTE:  return "notte";
    default:            return "auto";
  }
}

void aggiornaPaginaOrario(uint32_t ora, float dt) {
  bool davanti = orarioAperto && !batteriaAperta;               // la pagina è quella in vista
  if (davanti && sensi.cliccato) {
    int dx = sensi.toccoX - ORARIO_TASTO_X, dy = sensi.toccoY - ORARIO_TASTO_Y;
    if (dx * dx + dy * dy <= ORARIO_TASTO_AREA_PX * ORARIO_TASTO_AREA_PX) {
      modalitaOrario = (ModalitaOrario)((modalitaOrario + 1) % 3);
      orarioTastoMs = ora;
      Serial.printf("giorno/notte: %s\n", nomeModalitaOrario(modalitaOrario));
    }
  }
  if (orarioTastoMs != 0 && ora - orarioTastoMs >= MENU_LAMPO_TASTO_MS) orarioTastoMs = 0;
  aggiornaMolla(orarioApertura, orarioAperto ? 1.0f : 0.0f, MENU_FREQUENZA, MENU_SMORZAMENTO, dt);
  if (!orarioAperto && orarioApertura.valore < 0.01f && fabsf(orarioApertura.velocita) < 0.1f) orarioApertura = {0, 0};   // finita di uscire
}
