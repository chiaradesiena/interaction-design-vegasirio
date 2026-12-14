// =====================================================================
//  LOGICA MENU SINISTRA — il menu dell'Unisono di gruppo: entra da sinistra con uno swipe verso destra
//  e si chiude con uno swipe verso sinistra, con la stessa molla del menu delle impostazioni.
//  Dentro c'è il tasto "Invito" (invitaGruppo, radio_gruppo.ino). UNISONO COMUNE: il tasto apre subito una sessione
//  (unisono::proponi, senza attesa né numero minimo) oppure, dopo un'uscita col doppio tocco, fa rientrare (unisono::rientra).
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

// Un tocco sul tasto: si apre la sessione o si rientra (se adesso si può) e il tasto si illumina per un attimo
void aggiornaTastoInvito(uint32_t ora) {
  if (!menuSinistraAperto || !sensi.cliccato) return;
  if (!dentroTastoInvito(sensi.toccoX, sensi.toccoY)) return;
  menuSinistraTastoMs = ora == 0 ? 1 : ora;
  if (!invitaGruppo()) Serial.println("menu sinistra: ora non si puo invitare");
}

// Il dito ha toccato l'interruttore "unisono di coppia"? (la zona sensibile è un po' più grande dell'interruttore)
bool dentroSwitchCoppia(int x, int y) {
  int mezzaL = MENU_COPPIA_LARGHEZZA_PX / 2 + MENU_COPPIA_MARGINE_TOCCO_PX;
  int mezzaA = MENU_COPPIA_ALTEZZA_PX / 2 + MENU_COPPIA_MARGINE_TOCCO_PX;
  return abs(x - MENU_INVITO_X) <= mezzaL && abs(y - MENU_COPPIA_Y) <= mezzaA;
}

// Un tocco sull'interruttore: l'Unisono di coppia si accende o si spegne, e si ricorda anche da spenta
void aggiornaSwitchCoppia() {
  if (!menuSinistraAperto || !sensi.cliccato) return;
  if (!dentroSwitchCoppia(sensi.toccoX, sensi.toccoY)) return;
  unisonoCoppiaAttiva = !unisonoCoppiaAttiva;
  memoria.putUChar("coppia", unisonoCoppiaAttiva ? 1 : 0);
  Serial.printf("menu sinistra: unisono di coppia %s\n", unisonoCoppiaAttiva ? "acceso" : "spento");
}

// All'accensione: riprende dalla memoria se l'Unisono di coppia era acceso o spento.
// Se non c'è nulla di salvato, o c'è stato un reset (azzera), resta acceso
void caricaCoppia(bool azzera) {
  if (azzera) memoria.remove("coppia");
  unisonoCoppiaAttiva = memoria.isKey("coppia") ? memoria.getUChar("coppia", 1) != 0 : true;
  coppiaSwitch = {unisonoCoppiaAttiva ? 1.0f : 0.0f, unisonoCoppiaAttiva ? 1.0f : 0.0f, 0, unisonoCoppiaAttiva ? 1.0f : 0.0f};
  Serial.printf("unisono di coppia: %s\n", unisonoCoppiaAttiva ? "acceso" : "spento");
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
  aggiornaSwitchCoppia();
  aggiornaTransizione(coppiaSwitch, unisonoCoppiaAttiva ? 1.0f : 0.0f, dt);   // la pallina scorre da un lato all'altro
  if (menuSinistraTastoMs != 0 && ora - menuSinistraTastoMs >= MENU_LAMPO_TASTO_MS) menuSinistraTastoMs = 0;
  aggiornaTransizione(menuSinistraApertura, menuSinistraAperto ? 1.0f : 0.0f, dt);
  if (!menuSinistraAperto && menuSinistraApertura.valore < 0.01f) {   // finito di uscire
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
