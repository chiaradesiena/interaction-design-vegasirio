// =====================================================================
//  LOGICA UNISONO GRUPPO — quando il gruppo parte (gruppoFase = GRUPPO_IN_CORSO) la stella entra nella galassia
//  dell'Unisono a due (stessi bracci e stesso disegno), con le stelle del gruppo; suona la melodia frigia
//  (logica_melodia_frigia.ino) e alla fine torna alla schermata normale con la socialità al 100%.
//  Legge gruppoFase e le stelle del gruppo (radio_gruppo.ino); scrive galassia, luceMia, schermataCorrente, bisogni.socialita.
// =====================================================================

uint8_t gruppoIdGalassia[UNISONO_MAX_STELLE];   // l'id della stella che sta in galassia[i]

// Nella schermata normale (o con un menu aperto): se il gruppo è partito, si entra nella galassia
void controllaInizioUnisonoGruppo(uint32_t ora) {
  if (gruppoFase != GRUPPO_IN_CORSO) return;
  if (schermataCorrente != HOME && schermataCorrente != MENU && schermataCorrente != MENU_SINISTRA) return;
  chiudiMenuSubito();                            // i menu si chiudono di colpo (logica_menu.ino)
  schermataCorrente = UNISONO_GRUPPO;
  numeroGalassia = 0;
  unisonoInizioMs = ora;                         // calcolaGalassia lo usa come inizio del rimpicciolimento (unisonoFase resta UNISONO_NO)
  luceMia = 0;
  luceVisibile = 0;                              // il braccio di luce dell'Unisono a due qui non c'è
  iniziaOndeGruppo();                            // niente onde, nessuna stella gonfia (logica_onde_gruppo.ino)
  iniziaMelodiaFrigia();
  iniziaGlitchGruppo();                          // sottofondo di click e impulsi (logica_glitch_gruppo.ino)
  iniziaBaseGruppo();                            // base sonora sotto la melodia (logica_base_gruppo.ino)
  Serial.println("gruppo: galassia");
}

// Le stelle del gruppo che non sono ancora nella galassia arrivano lungo i bracci, con il loro aspetto
void aggiungiStelleGruppo(uint32_t ora) {
  uint8_t ids[UNISONO_MAX_STELLE + 1];
  int n = idsNelGruppo(ids, UNISONO_MAX_STELLE + 1);
  for (int k = 0; k < n; k++) {
    if (ids[k] == mioIdGruppo()) continue;
    bool giaDentro = false;
    for (int i = 0; i < numeroGalassia; i++)
      if (gruppoIdGalassia[i] == ids[k]) giaDentro = true;
    if (giaDentro || numeroGalassia >= UNISONO_MAX_STELLE) continue;
    AspettoGruppo a = aspettoStellaGruppo(ids[k]);
    uint8_t mac[6] = { 0, 0, 0, 0, 0, ids[k] };   // qui non serve l'indirizzo vero: basta l'id
    gruppoIdGalassia[numeroGalassia] = ids[k];
    aggiungiStellaGalassia(mac, a.test ? "Test" : (a.sirio ? "Sirio" : "Vega"), a.colore, a.punte, a.vita, a.affilatura, "", ora);
    if (a.test) galassia[numeroGalassia - 1].puntino = true;   // board TestSincronia: un puntino (disegno_puntino_test.ino)
  }
}

// La stella della galassia con questo id suona la sua nota: pulsa e lancia l'onda (logica_onde_gruppo.ino);
// i puntini TestSincronia si accendono anche, come prima
void illuminaStellaGruppo(uint8_t id) {
  for (int i = 0; i < numeroGalassia; i++)
    if (gruppoIdGalassia[i] == id) {
      if (galassia[i].puntino) illuminaStellaGalassia(i);
      pulsaStellaGruppo(i);
    }
}

// Le stelle illuminate tornano piano normali
void spegniLuciGruppo(float dt) {
  luceMia -= dt / UNISONO_LUCE_SPEGNIMENTO_S;
  if (luceMia < 0) luceMia = 0;
  for (int i = 0; i < numeroGalassia; i++) {
    galassia[i].luce -= dt / UNISONO_LUCE_SPEGNIMENTO_S;
    if (galassia[i].luce < 0) galassia[i].luce = 0;
  }
}

// Quanto le stelle stanno "partendo" alla fine: 0 = ferme, 1 = ripartite (l'ultimo UNISONO_ARRIVO_S della musica)
float partenzaGalassiaGruppo() {
  return frazioneDolce(-residuoGruppoMs() / 1000.0f, -UNISONO_ARRIVO_S, 0);
}

// Fine: si torna alla schermata normale. Se il gruppo è arrivato alla fine (c'è il riposo), socialità al 100%
void fineUnisonoGruppo() {
  if (gruppoInRiposo()) bisogni.socialita = BISOGNO_MAX;
  ripristinaVolumiOrchestra();
  fineGlitchGruppo();
  fineBaseGruppo();
  numeroGalassia = 0;
  schermataCorrente = HOME;
  Serial.println(gruppoInRiposo() ? "gruppo: finito, socialita al 100%" : "gruppo: finito");
}

// Ogni fotogramma durante l'Unisono di gruppo (al posto del solito aggiornaStato): cielo, colore, aspetto,
// galassia e melodia; i bisogni restano fermi e tocchi, voce e scosse non contano (solo il doppio tocco per uscire)
void aggiornaUnisonoGruppo(uint32_t ora, float dt) {
  controllaUscitaGruppoGalassia(ora);            // due tocchi sulla stella: si esce (logica_uscita_gruppo.ino)
  if (gruppoFase != GRUPPO_IN_CORSO) { fineUnisonoGruppo(); return; }
  aggiornaOrientamento(dt);
  aggiornaRespiroCielo(ora);
  aggiornaColoreSalute(ora);
  aggiornaAspettoStella(ora);
  unisonoAngolo = fmodf(unisonoAngolo + 2 * PI * dt / UNISONO_GIRO_S, 2 * PI);
  aggiungiStelleGruppo(ora);
  spegniLuciGruppo(dt);
  aggiornaMelodiaFrigia();
  aggiornaGlitchGruppo();
  aggiornaBaseGruppo();
  calcolaGalassia(ora, dt);
  applicaOrbiteGruppo(ora, dt);                  // niente bracci: le stelle girano su orbite lente (logica_orbite_gruppo.ino)
  applicaOndeGruppo(ora, dt);                    // chi suona pulsa e lancia un'onda (logica_onde_gruppo.ino)
  suonoInCorso = true;                          // il microfono resta spento per tutta la musica
}
