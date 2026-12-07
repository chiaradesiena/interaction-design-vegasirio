// =====================================================================
//  LOGICA GIOCO — la richiesta di gioco (la stella si avvicina e aspetta un tocco), l'entrata e l'uscita dal gioco.
//  Sirio gioca a nascondino (logica_nascondino.ino), Vega al percorso (logica_percorso.ino).
//  Legge sensi (tocco), salute e cosa sta facendo la stella; scrive giocoFase, giocoVicino, "aspetto", schermataCorrente.
// =====================================================================

uint32_t richiestaProssimaMs = 0;    // quando la stella chiederà di giocare (0 = ancora da decidere)
uint32_t richiestaInizioMs = 0;      // quando ha cominciato a chiedere
uint32_t giocoUltimoToccoMs = 0;     // ultimo tocco durante il gioco (per il doppio tocco; 0 = nessuno)
uint32_t giocoUltimaAttivitaMs = 0;  // ultima volta che si è fatto qualcosa durante il gioco
int giocoUltimoToccoX = 0, giocoUltimoToccoY = 0;   // dove è stato l'ultimo tocco

// Sceglie a caso fra quanto arriva la prossima richiesta
void programmaRichiesta(uint32_t ora) {
  float attesaS = RICHIESTA_ATTESA_MIN_S + casuale01() * (RICHIESTA_ATTESA_MAX_S - RICHIESTA_ATTESA_MIN_S);
  richiestaProssimaMs = ora + (uint32_t)(attesaS * 1000);
}

// La stella non è impegnata in altro: quello che succede già ha la precedenza sul gioco
bool giocoPossibile() {
  return schermataCorrente != UNISONO && schermataCorrente != UNISONO_GRUPPO && unisonoFase == UNISONO_NO
         && gruppoFase == GRUPPO_LIBERO && !invitoGruppoInArrivo()
         && !festaAttiva && !vegaAttiva && !sirioOccupato() && !malataVisibile() && !esplosioneInCorso();
}

void fineRichiesta(uint32_t ora) {
  giocoFase = GIOCO_NO;
  programmaRichiesta(ora);
}

void iniziaGioco(uint32_t ora) {
  giocoFase = GIOCO_IN_CORSO;
  schermataCorrente = GIOCO;
  giocoUltimoToccoMs = 0;
  giocoUltimaAttivitaMs = ora;
  dragX = {0, 0}; dragY = {0, 0};
  if (GIOCO_TIPO == GIOCO_NASCONDINO) iniziaNascondino(ora);   // logica_nascondino.ino
  if (GIOCO_TIPO == GIOCO_PERCORSO) iniziaPercorso(ora);       // logica_percorso.ino
  Serial.println("gioco: inizio");
}

void fineGioco(uint32_t ora) {
  schermataCorrente = HOME;
  if (GIOCO_TIPO == GIOCO_NASCONDINO) fineNascondino();
  if (GIOCO_TIPO == GIOCO_PERCORSO) finePercorso();
  fineRichiesta(ora);
  Serial.println("gioco: fine");
}

// Se parte Unisono mentre sta chiedendo, la richiesta si annulla subito: nella galassia la stella non deve restare vicina
void annullaRichiestaInUnisono(uint32_t ora) {
  if (schermataCorrente != UNISONO && schermataCorrente != UNISONO_GRUPPO) return;
  if (giocoFase == GIOCO_RICHIESTA) fineRichiesta(ora);
  giocoVicino = 0;
}

// Gioco vinto (Sirio trovata, percorso di Vega completato): un momento passato insieme, la socialità sale
void premiaGioco() {
  bisogni.socialita = min(bisogni.socialita + GIOCO_PREMIO_SOCIALITA, (float)BISOGNO_MAX);
  Serial.printf("gioco: vinto, socialita %d\n", (int)bisogni.socialita);
}

// Nella schermata principale: quando è il momento parte la richiesta; un tocco breve la accetta
void aggiornaRichiesta(uint32_t ora, float dt) {
  float k = min(RICHIESTA_AVVICINA * dt, 1.0f);
  giocoVicino += ((giocoFase == GIOCO_RICHIESTA ? 1.0f : 0.0f) - giocoVicino) * k;

  if (giocoFase == GIOCO_NO) {
    if (bisogni.salute < STATO_PROPRIO_SOGLIA_SALUTE) { richiestaProssimaMs = 0; return; }
    if (richiestaProssimaMs == 0) programmaRichiesta(ora);
    bool libera = schermataCorrente == HOME && !menuAperto && !carezzando && !scossaRecente && !voceAttiva;
    if ((int32_t)(ora - richiestaProssimaMs) >= 0 && libera && giocoPossibile()) {
      giocoFase = GIOCO_RICHIESTA;
      richiestaInizioMs = ora;
      Serial.println("gioco: la stella chiede di giocare");
    }
    return;
  }
  if (!giocoPossibile() || ora - richiestaInizioMs >= (uint32_t)(RICHIESTA_DURATA_S * 1000)) {
    fineRichiesta(ora);
    Serial.println("gioco: richiesta finita");
    return;
  }
  if (schermataCorrente == HOME && !menuAperto && sensi.cliccato) iniziaGioco(ora);
}

// Dentro il gioco: il cielo continua a ruotare; doppio tocco o troppo tempo senza far niente = si esce
void aggiornaGioco(uint32_t ora, float dt) {
  aggiornaOrientamento(dt);
  aggiornaRespiroCielo(ora);
  giocoVicino -= giocoVicino * min(RICHIESTA_AVVICINA * dt, 1.0f);   // la stella torna alla sua distanza
  aggiornaAspettoStella(ora);
  applicaGioco();
  if (GIOCO_TIPO == GIOCO_NASCONDINO) {
    aggiornaNascondino(ora, dt);
    if (giocoFase != GIOCO_IN_CORSO) return;           // Sirio è stata trovata e il gioco è finito
  }
  if (GIOCO_TIPO == GIOCO_PERCORSO) {
    aggiornaPercorso(ora, dt);
    if (giocoFase != GIOCO_IN_CORSO) return;           // il percorso è riuscito e il gioco è finito
  }
  if (sensi.premuto) giocoUltimaAttivitaMs = ora;
  if (sensi.cliccato) {
    bool vicini = abs(sensi.toccoX - giocoUltimoToccoX) <= GIOCO_DOPPIO_TOCCO_PX && abs(sensi.toccoY - giocoUltimoToccoY) <= GIOCO_DOPPIO_TOCCO_PX;
    if (giocoUltimoToccoMs != 0 && ora - giocoUltimoToccoMs <= GIOCO_DOPPIO_TOCCO_MS && vicini) { fineGioco(ora); return; }
    giocoUltimoToccoMs = ora;
    giocoUltimoToccoX = sensi.toccoX; giocoUltimoToccoY = sensi.toccoY;
  }
  if (ora - giocoUltimaAttivitaMs >= (uint32_t)(GIOCO_INATTIVITA_S * 1000)) fineGioco(ora);
}

// Subito dopo la carezza: mentre chiede di giocare un dito sullo schermo non la accarezza (serve ad accettare)
void fermaReazioniGioco() {
  if (giocoFase != GIOCO_RICHIESTA) return;
  carezzando = false;
  tempoContinuoS = 0;
  tempoCrescitaS = 0;
  tremolioIntensita = 0;
}

// Avvicinamento: la stella va al centro e cresce finché il cerchio centrale è largo RICHIESTA_NUCLEO_PX
void applicaGioco() {
  if (giocoVicino < 0.001f) return;
  float respiro = 1.0f + RICHIESTA_RESPIRO * sinf(2 * PI * (millis() % PULSAZIONE_PERIODO_MS) / (float)PULSAZIONE_PERIODO_MS);
  float raggioVicino = RICHIESTA_NUCLEO_PX / 2.0f / (STELLA_VITA * RAGGI_MIEI.nucleo) * respiro;
  aspetto.raggio += (raggioVicino - aspetto.raggio) * giocoVicino;
  aspetto.vita += (STELLA_VITA - aspetto.vita) * giocoVicino;
  aspetto.spostamentoX += (-dragX.valore - aspetto.spostamentoX) * giocoVicino;
  aspetto.spostamentoY += (-dragY.valore - aspetto.spostamentoY) * giocoVicino;
}

// I raggi si allungano un po' mentre è vicina, per riempire tutto lo schermo (lo usa disegno_raggi.ino)
float allungamentoRaggiGioco() {
  return 1.0f + (RICHIESTA_RAGGI_ALLUNGAMENTO - 1.0f) * giocoVicino;
}
