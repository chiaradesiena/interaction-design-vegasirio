// =====================================================================
//  LOGICA UNISONO GRUPPO — quando la stella è in una sessione con altre creature (gruppoFase = GRUPPO_IN_CORSO) entra nella
//  galassia dell'Unisono a due (stesso disegno, con le orbite), con le creature del gruppo; suona la melodia frigia
//  (logica_melodia_frigia.ino) e alla fine torna alla schermata normale, con la socialità al 100% se è arrivata alla fine.
//  UNISONO COMUNE: si entra da QUALSIASI stato e schermata (regole 1 e 2): quello che la stella stava facendo si chiude
//  (lasciaTuttoPerIlGruppo) e i bisogni restano fermi, così all'uscita è nello stato di prima. Il tempo è quello di unisono_comune.h.
//  Legge gruppoFase e le creature del gruppo (radio_gruppo.ino); scrive galassia, luceMia, schermataCorrente, bisogni.socialita.
// =====================================================================

uint16_t gruppoSessioneGalassia = 0;            // la sessione per cui è stata preparata la galassia (se cambia, si riparte: regola 12)
uint8_t gruppoIdGalassia[UNISONO_MAX_STELLE];   // l'id della stella che sta in galassia[i]

// UNISONO COMUNE: la sessione arriva in qualsiasi momento. Quello che era in corso si chiude in modo pulito, così
// alla fine la stella torna alla schermata normale nello stato in cui era (malata, esplosa, sazia... i bisogni non cambiano)
void lasciaTuttoPerIlGruppo(uint32_t ora) {
  if (schermataCorrente == UNISONO) { esciDaUnisonoCoppia(ora); Serial.println("gruppo: l'Unisono di coppia si interrompe"); }   // logica_uscita_coppia.ino
  if (schermataCorrente == GIOCO) fineGioco(ora);                                       // il gioco si chiude senza premio (logica_gioco.ino)
  if (schermataCorrente == ANIMAZIONE_COSTELLAZIONE) fineAnimazioneCostellazione();     // la stella nuova c'è già: si salta il resto dell'animazione
  if (occhioAttivo) fineOcchioUniverso();                                               // l'occhio dell'universo e la sua musica si fermano (logica_occhio_universo.ino)
  chiudiMenuSubito();                            // i menu si chiudono di colpo (logica_menu.ino)
}

// La galassia riparte da vuota e la musica dal punto in cui è la sessione (all'ingresso, o se la sessione cambia)
void preparaGalassiaGruppo(uint32_t ora) {
  gruppoSessioneGalassia = unisono::sessione;
  numeroGalassia = 0;
  unisonoInizioMs = ora;                         // calcolaGalassia lo usa come inizio del rimpicciolimento (unisonoFase resta UNISONO_NO)
  luceMia = 0;
  luceVisibile = 0;                              // il braccio di luce dell'Unisono a due qui non c'è
  iniziaOndeGruppo();                            // niente onde, nessuna stella gonfia (logica_onde_gruppo.ino)
  iniziaMelodiaFrigia();
  iniziaGlitchGruppo();                          // sottofondo di click e impulsi (logica_glitch_gruppo.ino)
  iniziaBaseGruppo();                            // base sonora sotto la melodia (logica_base_gruppo.ino)
}

// In cima ad aggiornaStato, in QUALSIASI schermata: se la stella è in una sessione con altre creature, entra nella galassia.
// UNISONO COMUNE: niente più "solo dalla schermata normale", niente condizioni (regole 1 e 2)
void controllaInizioUnisonoGruppo(uint32_t ora) {
  if (gruppoFase != GRUPPO_IN_CORSO || schermataCorrente == UNISONO_GRUPPO) return;
  lasciaTuttoPerIlGruppo(ora);
  schermataCorrente = UNISONO_GRUPPO;
  preparaGalassiaGruppo(ora);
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
    aggiungiStellaGalassia(mac, a.altraSpecie ? "Altra" : (a.sirio ? "Sirio" : "Vega"), a.colore, a.punte, a.vita, a.affilatura, "", ora);
    if (a.altraSpecie) galassia[numeroGalassia - 1].puntino = true;   // UNISONO COMUNE: una creatura di un'altra specie è un puntino (disegno_puntino_test.ino)
  }
}

// La stella della galassia con questo id suona la sua nota: pulsa e lancia l'onda (logica_onde_gruppo.ino);
// i puntini delle altre creature si accendono anche, come prima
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

// Fine: si torna alla schermata normale. UNISONO COMUNE: socialità al 100% solo se la sessione è arrivata alla fine
// (durata raggiunta, o il FINE che la conferma); dopo un'uscita personale col doppio tocco no
void fineUnisonoGruppo() {
  bool finoAllaFine = unisono::ultimaUscita == unisono::USCITA_DURATA || unisono::ultimaUscita == unisono::USCITA_FINE;
  if (finoAllaFine) bisogni.socialita = BISOGNO_MAX;
  ripristinaVolumiOrchestra();
  fineGlitchGruppo();
  fineBaseGruppo();
  numeroGalassia = 0;
  schermataCorrente = HOME;
  Serial.println(finoAllaFine ? "gruppo: finito, socialita al 100%" : "gruppo: uscita");
}

// Ogni fotogramma durante l'Unisono di gruppo (al posto del solito aggiornaStato): cielo, colore, aspetto,
// galassia e melodia; i bisogni restano fermi e tocchi, voce e scosse non contano (solo il doppio tocco per uscire)
void aggiornaUnisonoGruppo(uint32_t ora, float dt) {
  controllaUscitaGruppoGalassia(ora);            // due tocchi sulla stella: si esce (logica_uscita_gruppo.ino)
  if (gruppoFase != GRUPPO_IN_CORSO) { fineUnisonoGruppo(); return; }   // UNISONO COMUNE: la sessione è finita (unisono::attivo() è falso)
  if (unisono::sessione != gruppoSessioneGalassia) preparaGalassiaGruppo(ora);   // UNISONO COMUNE: è passata a un'altra sessione (regola 12)
  aggiornaOrientamento(dt);
  aggiornaRespiroCielo(ora);
  aggiornaColoreSalute(ora);
  aggiornaAspettoStella(ora);
  applicaEsplosione();                           // UNISONO COMUNE: entra anche da esplosa; il suo posto al centro resta vuoto (logica_esplosione.ino)
  unisonoAngolo = fmodf(unisonoAngolo + 2 * PI * dt / UNISONO_GIRO_S, 2 * PI);
  aggiungiStelleGruppo(ora);
  spegniLuciGruppo(dt);
  aggiornaMelodiaFrigia();
  if (!stellaSparita()) {                        // UNISONO COMUNE: una stella esplosa c'è e vede le altre, ma non suona (radio_gruppo.ino)
    aggiornaGlitchGruppo();
    aggiornaBaseGruppo();
  }
  calcolaGalassia(ora, dt);
  applicaOrbiteGruppo(ora, dt);                  // niente bracci: le stelle girano su orbite lente (logica_orbite_gruppo.ino)
  applicaOndeGruppo(ora, dt);                    // chi suona pulsa e lancia un'onda (logica_onde_gruppo.ino)
  suonoInCorso = true;                          // il microfono resta spento per tutta la musica
}
