// =====================================================================
//  LOGICA MENU SINISTRA — il menu dell'Unisono di gruppo: entra da sinistra con uno swipe verso destra
//  e si chiude con uno swipe verso sinistra, con la stessa molla del menu delle impostazioni.
//  Dentro c'è il tasto "Invito", che manda l'invito alle altre stelle (invitaGruppo, radio_gruppo.ino).
//  Legge "sensi" (swipe e tocchi); scrive menuSinistraAperto, menuSinistraApertura, menuSinistraTastoMs e schermataCorrente.
// =====================================================================

// Il menu di sinistra è sullo schermo (aperto, oppure sta ancora uscendo): il menu delle impostazioni allora aspetta
bool menuSinistraAttivo() {
  return schermataCorrente == MENU_SINISTRA;
}

// Il dito ha toccato dentro il tasto "Invito"?
bool dentroTastoInvito(int x, int y) {
  int dx = x - MENU_INVITO_X, dy = y - MENU_INVITO_Y;
  return dx * dx + dy * dy <= MENU_INVITO_AREA_PX * MENU_INVITO_AREA_PX;
}

// Un tocco sul tasto: si manda l'invito (se adesso si può) e il tasto si illumina per un attimo
void aggiornaTastoInvito(uint32_t ora) {
  if (!menuSinistraAperto || !sensi.cliccato) return;
  if (!dentroTastoInvito(sensi.toccoX, sensi.toccoY)) return;
  menuSinistraTastoMs = ora == 0 ? 1 : ora;
  if (!invitaGruppo()) Serial.println("menu sinistra: ora non si puo invitare");
}

// Ogni fotogramma: guarda gli swipe e il tasto, muove la molla e decide quale schermata si vede.
// La stella intanto continua a vivere, come col menu delle impostazioni
void aggiornaMenuSinistra(uint32_t ora, float dt) {
  if (!menuSinistraAperto && schermataCorrente == HOME && !menuAperto && swipeVerso(1)
      && tempoContinuoS <= MENU_IGNORA_DOPO_CAREZZA_S) {           // uno swipe alla fine di una carezza non apre il menu
    menuSinistraAperto = true;
    schermataCorrente = MENU_SINISTRA;
    Serial.println("menu sinistra: aperto");
  } else if (menuSinistraAperto && swipeVerso(-1)) {
    menuSinistraAperto = false;
    Serial.println("menu sinistra: chiuso");
  }
  if (schermataCorrente != MENU_SINISTRA) return;
  aggiornaTastoInvito(ora);
  if (menuSinistraTastoMs != 0 && ora - menuSinistraTastoMs >= MENU_LAMPO_TASTO_MS) menuSinistraTastoMs = 0;
  aggiornaMolla(menuSinistraApertura, menuSinistraAperto ? 1.0f : 0.0f, MENU_FREQUENZA, MENU_SMORZAMENTO, dt);
  if (!menuSinistraAperto && menuSinistraApertura.valore < 0.01f && fabsf(menuSinistraApertura.velocita) < 0.1f) {   // finito di uscire
    menuSinistraApertura = {0, 0};
    schermataCorrente = HOME;
  }
  sensi.toccato = false;                                            // con il menu davanti i tocchi non sono carezze
  sensi.premuto = false;
}

// Se parte un'altra schermata (es. l'animazione della costellazione), il menu si chiude di colpo
void chiudiMenuSinistraSubito() {
  menuSinistraAperto = false;
  menuSinistraApertura = {0, 0};
  menuSinistraTastoMs = 0;
  if (schermataCorrente == MENU_SINISTRA) schermataCorrente = HOME;
}
