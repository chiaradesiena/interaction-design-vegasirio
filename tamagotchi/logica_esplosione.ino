// =====================================================================
//  LOGICA ESPLOSIONE — stato ESPLOSIONE (in decadenza): se la salute resta a 0 per ESPLOSIONE_ATTESA_S,
//  la stella esplode. Prima tutti i raggi si accendono e si spengono a caso, veloci (fase dei lampi);
//  poi, ogni ESPLOSIONE_PASSO_SPEGNIMENTO_MS, se ne spengono per sempre 2-3 alla volta, finché non resta
//  solo lo sfondo. Sparito l'ultimo raggio, un'onda bianca parte dal centro e copre lo schermo, resta 1 secondo
//  e poi torna lo sfondo di prima, senza stella. Da esplosa i bisogni restano fermi e i tocchi non fanno niente;
//  lo stato resta anche da spenta (chiave "esplosa" in memoria). Durante l'esplosione la stella si disegna sempre a raggi.
//  Dopo il bianco lo sfondo torna nero coi puntini del cielo, senza il rosso della malattia.
//  Rinascita: da esplosa accetta l'invito di Unisono di una stella vicina (unisonoInvitata); alla fine di Unisono
//  i bisogni ripartono da ESPLOSIONE_RINASCITA_BISOGNI, la costellazione torna alla sola stella, la malattia finisce,
//  e la stella si ricostruisce: prima il nucleo, poi i raggi pochi alla volta.
//  Legge bisogni.salute; scrive faseEsplosione, i raggi accesi (li legge disegno_raggi.ino), esplosioneOndaPx
//  (la legge disegno_esplosione.ino), coloreFondo e i colori del cielo, unisonoInvitata, bisogni e malata alla rinascita. Non disegna.
// =====================================================================

// Variabili interne
bool esplosioneContando = false;                // la salute è a 0 e il minuto di attesa sta passando
uint32_t esplosioneZeroDaMs = 0;                // da quando la salute è a 0
uint32_t esplosioneFaseMs = 0;                  // quando è iniziata la fase in corso
uint32_t esplosioneProssimoSpegnimentoMs = 0;   // quando si spegne il prossimo gruppo di raggi
bool raggioSpentoPerSempre[RAGGI_MAX];          // vero = questo raggio è già sparito
bool raggioAccesoOra[RAGGI_MAX];                // nei lampi: questo raggio in questo momento è acceso
uint32_t raggioProssimoCambioMs[RAGGI_MAX];     // quando questo raggio cambia (da acceso a spento o al contrario)
int raggiRimasti = 0;                           // quanti raggi non sono ancora spariti
bool esplosioneNucleoAcceso = true;             // il nucleo resta acceso fino all'ultimo gruppo di raggi
Bisogni esplosioneBisogni;                      // i bisogni al momento dell'esplosione: restano questi finché è esplosa
float esplosioneAllungamento = 1;               // quante volte più lunghi sono i raggi adesso (1 = come sempre; sale verso ESPLOSIONE_RAGGI_ALLUNGAMENTO a salute 0)
float esplosioneBianco = 0;
float esplosioneNucleoScala = 1;                // rinascita: grandezza del nucleo (0 = non c'è ancora, 1 = intero)
uint32_t rinascitaNucleoMs = 0;                 // rinascita: quanto ci mette il nucleo a ricrescere
uint32_t rinascitaRaggiMs = 0;                  // rinascita: in quanto tempo tornano tutti i raggi (0 = un gruppo ogni ESPLOSIONE_PASSO_SPEGNIMENTO_MS)                     // 0 = sfondo normale, 1 = schermo tutto bianco (dopo l'onda)
uint32_t statoCasualeEsplosione = ESPLOSIONE_SEME;   // numeri "a caso" ripetibili: con lo stesso seme l'esplosione è sempre uguale

// Un numero intero a caso fra 0 e quanti-1
uint32_t casualeEsplosione(uint32_t quanti) {
  if (quanti <= 1) return 0;
  statoCasualeEsplosione = statoCasualeEsplosione * 1664525UL + 1013904223UL;
  return (statoCasualeEsplosione >> 8) % quanti;
}

// Quanti raggi ha la propria stella (gli stessi che disegna disegno_raggi.ino)
int numeroRaggiEsplosione() {
  return constrain(RAGGI_MIEI.numero, 1, RAGGI_MAX);
}

// Una durata a caso fra minimo e massimo, in ms
uint32_t durataCasualeEsplosione(uint32_t minimo, uint32_t massimo) {
  if (massimo <= minimo) return minimo;
  return minimo + casualeEsplosione(massimo - minimo + 1);
}

// Vero dall'inizio dei lampi in poi: la stella si disegna a raggi e alcuni raggi possono essere spenti
bool esplosioneInCorso() {
  return faseEsplosione != ESPLOSIONE_NO;
}

// Per disegno_raggi.ino: questo raggio si vede adesso?
bool raggioEsplosioneVisibile(int i) {
  if (i < 0 || i >= RAGGI_MAX) return true;
  return !raggioSpentoPerSempre[i] && raggioAccesoOra[i];
}

// Per disegno_raggi.ino: quante volte più lunghi disegnare i raggi della propria stella
float allungamentoRaggiEsplosione() {
  return esplosioneAllungamento;
}

// A salute 0 (minuto di attesa ed esplosione) i raggi si allungano piano, così quando lampeggiano escono dal buco
// della fame e si vedono bene; se la salute risale (o dopo la rinascita) tornano piano alla loro lunghezza
void aggiornaAllungamentoEsplosione(float dt) {
  bool aZero = esplosioneContando || (esplosioneInCorso() && faseEsplosione != ESPLOSIONE_RINASCITA);   // nella rinascita tornano piano alla loro lunghezza
  float bersaglio = aZero ? ESPLOSIONE_RAGGI_ALLUNGAMENTO : 1.0f;
  float k = min(ESPLOSIONE_ALLUNGAMENTO_VELOCITA * dt, 1.0f);
  esplosioneAllungamento += (bersaglio - esplosioneAllungamento) * k;
}

// Per disegno_raggi.ino: quanto è grande il nucleo (1 = intero; nella rinascita cresce da 0)
float nucleoEsplosioneScala() {
  return faseEsplosione == ESPLOSIONE_RINASCITA ? esplosioneNucleoScala : 1.0f;
}

// Per disegno_raggi.ino: il nucleo si vede adesso?
bool nucleoEsplosioneVisibile() {
  return esplosioneNucleoAcceso;
}

// Passato il minuto a salute 0: ogni raggio parte acceso o spento a caso, col suo ritmo
void iniziaEsplosione(uint32_t ora) {
  int n = numeroRaggiEsplosione();
  for (int i = 0; i < RAGGI_MAX; i++) {
    raggioSpentoPerSempre[i] = i >= n;            // i posti in più non sono raggi veri
    raggioAccesoOra[i] = casualeEsplosione(2) == 1;
    raggioProssimoCambioMs[i] = ora + durataCasualeEsplosione(ESPLOSIONE_SPENTO_MIN_MS, ESPLOSIONE_ACCESO_MAX_MS);
  }
  raggiRimasti = n;
  esplosioneNucleoAcceso = true;
  esplosioneContando = false;
  faseEsplosione = ESPLOSIONE_LAMPI;
  esplosioneFaseMs = ora;
  festaAttiva = false;                            // se c'era la festa dell'energia, finisce subito (anche la sua musica)
  festaNotaCorrente = -1;
  suonoNotaCorrente = -1;                         // e il richiamo della fame si interrompe: da esplosa non chiama più
  esplosioneBisogni = bisogni;
  memoria.putBool("esplosa", true);               // resta esplosa anche dopo lo spegnimento
  suonoEsplosioneCarica(ora);                     // si fermano gli altri suoni e parte la carica (logica_suono_esplosione.ino)
  Serial.printf("esplosione: la stella esplode (%d raggi)\n", n);
}

// Ogni raggio ancora vivo passa da acceso a spento e al contrario, per tempi brevi e a caso
void lampeggiaRaggiEsplosione(uint32_t ora) {
  int n = numeroRaggiEsplosione();
  for (int i = 0; i < n; i++) {
    if (raggioSpentoPerSempre[i]) continue;
    if ((int32_t)(ora - raggioProssimoCambioMs[i]) < 0) continue;
    raggioAccesoOra[i] = !raggioAccesoOra[i];
    raggioProssimoCambioMs[i] = ora + (raggioAccesoOra[i]
      ? durataCasualeEsplosione(ESPLOSIONE_ACCESO_MIN_MS, ESPLOSIONE_ACCESO_MAX_MS)
      : durataCasualeEsplosione(ESPLOSIONE_SPENTO_MIN_MS, ESPLOSIONE_SPENTO_MAX_MS));
  }
}

// Spegne per sempre un gruppo di raggi scelti a caso fra quelli rimasti; con l'ultimo gruppo se ne va anche il nucleo
void spegniGruppoRaggi(uint32_t ora) {
  int n = numeroRaggiEsplosione();
  int quanti = ESPLOSIONE_RAGGI_PER_VOLTA_MIN + (int)casualeEsplosione(max(ESPLOSIONE_RAGGI_PER_VOLTA_MAX - ESPLOSIONE_RAGGI_PER_VOLTA_MIN + 1, 1));
  for (int k = 0; k < quanti && raggiRimasti > 0; k++) {
    int scelto = (int)casualeEsplosione(raggiRimasti);           // il "scelto"-esimo fra i raggi ancora vivi
    for (int i = 0; i < n; i++) {
      if (raggioSpentoPerSempre[i]) continue;
      if (scelto-- > 0) continue;
      raggioSpentoPerSempre[i] = true;
      raggiRimasti--;
      break;
    }
  }
  suonoEsplosioneScintilla(n - raggiRimasti, n);  // una scintilla, più grave man mano che la stella si svuota (logica_suono_esplosione.ino)
  if (raggiRimasti <= 0) {
    esplosioneNucleoAcceso = false;
    faseEsplosione = ESPLOSIONE_LAMPO_BIANCO;
    esplosioneFaseMs = ora;
    suonoEsplosioneColpoFinale(ora);              // il fragore si ferma e parte il colpo finale, con l'onda bianca
    Serial.println("esplosione: la stella e' sparita, lampo bianco");
  }
}

// Ogni fotogramma (dopo aggiornaMalata)
void aggiornaEsplosione(uint32_t ora, float dt) {
  switch (faseEsplosione) {
    case ESPLOSIONE_NO:
      if (bisogni.salute < ESPLOSIONE_SALUTE_ZERO) {
        if (!esplosioneContando) {
          esplosioneContando = true;
          esplosioneZeroDaMs = ora;
          Serial.printf("esplosione: salute a 0, esplode fra %.0f s\n", ESPLOSIONE_ATTESA_S);
        } else if (ora - esplosioneZeroDaMs >= (uint32_t)(ESPLOSIONE_ATTESA_S * 1000)) {
          iniziaEsplosione(ora);
        }
      } else if (esplosioneContando) {
        esplosioneContando = false;               // la salute è risalita in tempo: niente esplosione
        Serial.println("esplosione: la salute e' risalita, niente esplosione");
      }
      break;
    case ESPLOSIONE_LAMPI:
      lampeggiaRaggiEsplosione(ora);
      if (ora - esplosioneFaseMs >= ESPLOSIONE_LAMPI_MS) {
        faseEsplosione = ESPLOSIONE_SPEGNIMENTO;
        esplosioneFaseMs = ora;
        esplosioneProssimoSpegnimentoMs = ora;
        suonoEsplosioneFragore(ora);              // parte il fragore, lungo quanto lo spegnimento (logica_suono_esplosione.ino)
      }
      break;
    case ESPLOSIONE_SPEGNIMENTO:
      lampeggiaRaggiEsplosione(ora);              // quelli rimasti continuano a lampeggiare
      if ((int32_t)(ora - esplosioneProssimoSpegnimentoMs) >= 0) {
        spegniGruppoRaggi(ora);
        esplosioneProssimoSpegnimentoMs = ora + ESPLOSIONE_PASSO_SPEGNIMENTO_MS;
      }
      break;
    case ESPLOSIONE_LAMPO_BIANCO:
      aggiornaLampoBianco(ora);
      break;
    case ESPLOSIONE_SPARITA:
      break;                                      // resta solo lo sfondo (e si aspetta l'invito di Unisono)
    case ESPLOSIONE_RINASCITA:
      aggiornaRinascita(ora);
      break;
  }
  unisonoInvitata = faseEsplosione == ESPLOSIONE_SPARITA && !suonoEsplosioneInCorso();   // finito il colpo finale (se no la musica non si sentirebbe); da esplosa può entrare in Unisono anche se è malata (logica_unisono.ino)
  cieloNeroEsplosione(ora);
  imbiancaSfondoEsplosione();
  aggiornaAllungamentoEsplosione(dt);
}

// Il lampo bianco: prima l'onda che si allarga dal centro (esplosioneOndaPx = fin dove arriva il suo bordo esterno),
// poi tutto bianco per ESPLOSIONE_BIANCO_TENUTA_MS, poi il bianco sfuma e torna lo sfondo di prima
void aggiornaLampoBianco(uint32_t ora) {
  uint32_t t = ora - esplosioneFaseMs;
  float fineOndaPx = sqrtf((float)LARGHEZZA * LARGHEZZA + (float)ALTEZZA * ALTEZZA) / 2 + ESPLOSIONE_BIANCO_BORDO_PX;   // così il bianco pieno copre anche gli angoli
  if (t < ESPLOSIONE_ONDA_MS) {
    float k = t / (float)ESPLOSIONE_ONDA_MS;
    esplosioneOndaPx = fineOndaPx * (1.0f - (1.0f - k) * (1.0f - k));   // parte veloce e rallenta verso i bordi
    esplosioneBianco = 0;
    return;
  }
  esplosioneOndaPx = 0;
  uint32_t dopo = t - ESPLOSIONE_ONDA_MS;
  if (dopo < ESPLOSIONE_BIANCO_TENUTA_MS) { esplosioneBianco = 1; return; }
  dopo -= ESPLOSIONE_BIANCO_TENUTA_MS;
  if (dopo < ESPLOSIONE_BIANCO_RITORNO_MS) { esplosioneBianco = 1.0f - dopo / (float)ESPLOSIONE_BIANCO_RITORNO_MS; return; }
  esplosioneBianco = 0;
  faseEsplosione = ESPLOSIONE_SPARITA;
  Serial.println("esplosione: resta solo lo sfondo");
}

// Mentre lo schermo è bianco: sfondo e puntini del cielo diventano bianchi (dopo aggiornaMalata, che li ha già colorati)
void imbiancaSfondoEsplosione() {
  if (esplosioneBianco <= 0) return;
  coloreFondo = mescolaColori(coloreFondo, BIANCO, esplosioneBianco);
  for (int i = 0; i < PUNTI_SULLA_SFERA; i++) {
    cielo[i].colore     = mescolaColori(cielo[i].colore, BIANCO, esplosioneBianco);
    cielo[i].coloreScia = mescolaColori(cielo[i].coloreScia, BIANCO, esplosioneBianco);
  }
}

// Dopo l'onda bianca la malattia non si vede più: sfondo nero e puntini del cielo bianchi e grigi come sempre
// (aggiornaMalata li ha appena colorati di rosso: qui si ricolorano da capo)
void cieloNeroEsplosione(uint32_t ora) {
  bool dopoOnda = faseEsplosione == ESPLOSIONE_SPARITA || faseEsplosione == ESPLOSIONE_RINASCITA
                  || (faseEsplosione == ESPLOSIONE_LAMPO_BIANCO && esplosioneOndaPx <= 0);
  if (!dopoOnda) return;
  coloreFondo = NERO;
  aggiornaRespiroCielo(ora);
}

// Alla fine di Unisono (la chiama fineUnisono, se la rinascita non è già partita) e col pulsante di prova:
// se la stella è esplosa rinasce coi tempi brevi (nucleo in ESPLOSIONE_RINASCITA_NUCLEO_MS, poi un gruppo di raggi alla volta)
void rinasciDopoUnisono(uint32_t ora) {
  if (faseEsplosione != ESPLOSIONE_SPARITA) return;
  iniziaRinascita(ora, ESPLOSIONE_RINASCITA_NUCLEO_MS, 0);
}

// Quando parte la musica di Unisono (la chiama aggiornaUnisono): da esplosa si ricostruisce in durataMs,
// cioè quanto suona l'altra stella. Il nucleo prende ESPLOSIONE_RINASCITA_NUCLEO_FRAZIONE del tempo, i raggi il resto.
void rinasciInUnisono(uint32_t ora, uint32_t durataMs) {
  if (!unisonoInvitata || faseEsplosione != ESPLOSIONE_SPARITA) return;
  uint32_t nucleo = (uint32_t)(durataMs * ESPLOSIONE_RINASCITA_NUCLEO_FRAZIONE);
  iniziaRinascita(ora, nucleo, max(durataMs - nucleo, (uint32_t)1));
}

// La rinascita: bisogni, malattia, costellazione e memoria ripartono; il nucleo e i raggi si ricostruiscono nei tempi dati
void iniziaRinascita(uint32_t ora, uint32_t nucleoMs, uint32_t raggiMs) {
  bisogni.nutrimento = ESPLOSIONE_RINASCITA_BISOGNI;
  bisogni.socialita  = ESPLOSIONE_RINASCITA_BISOGNI;
  bisogni.energia    = ESPLOSIONE_RINASCITA_BISOGNI;
  bisogni.umore      = ESPLOSIONE_RINASCITA_BISOGNI;
  aggiornaSalute();
  esplosioneBisogni = bisogni;                    // durante la ricostruzione restano fermi a questi valori
  memoria.putBytes("bisogni", &bisogni, sizeof(Bisogni));
  memoria.putBool("esplosa", false);
  finisciMalattiaEsplosione();
  impostaStelleCostellazione(1);                  // costellazione da capo: solo la stella principale (logica_costellazione.ino)
  int n = numeroRaggiEsplosione();
  for (int i = 0; i < RAGGI_MAX; i++) { raggioSpentoPerSempre[i] = true; raggioAccesoOra[i] = true; }
  raggiRimasti = 0;
  esplosioneNucleoScala = 0;
  esplosioneNucleoAcceso = true;
  faseEsplosione = ESPLOSIONE_RINASCITA;
  esplosioneFaseMs = ora;
  rinascitaNucleoMs = nucleoMs;
  rinascitaRaggiMs = raggiMs;
  esplosioneProssimoSpegnimentoMs = ora + nucleoMs;   // i raggi arrivano quando il nucleo è intero
  Serial.printf("esplosione: la stella rinasce (%d raggi, nucleo %u ms, raggi %u ms)\n", n, (unsigned)nucleoMs, (unsigned)raggiMs);
}

// La malattia finisce di colpo, senza il passaggio rosso -> bianco -> nero: lo sfondo è già nero
void finisciMalattiaEsplosione() {
  malata = false;
  malataInUscita = false;
  malataSfumatura = 0;
  malataRosso = 0;
  malataBianco = 0;
  malataGuarigione = 0;
  memoria.putBool("malata", false);
}

// Riaccende un gruppo di raggi scelti a caso fra quelli che mancano ancora
void accendiGruppoRaggi() {
  int n = numeroRaggiEsplosione();
  int quanti = ESPLOSIONE_RAGGI_PER_VOLTA_MIN + (int)casualeEsplosione(max(ESPLOSIONE_RAGGI_PER_VOLTA_MAX - ESPLOSIONE_RAGGI_PER_VOLTA_MIN + 1, 1));
  for (int k = 0; k < quanti && raggiRimasti < n; k++) {
    int scelto = (int)casualeEsplosione(n - raggiRimasti);   // il "scelto"-esimo fra i raggi che mancano
    for (int i = 0; i < n; i++) {
      if (!raggioSpentoPerSempre[i]) continue;
      if (scelto-- > 0) continue;
      raggioSpentoPerSempre[i] = false;
      raggiRimasti++;
      break;
    }
  }
}

// Ricostruzione: il nucleo cresce in rinascitaNucleoMs, poi i raggi tornano 2-3 alla volta: a ritmo fisso,
// oppure (in Unisono) quanti servono per finire in rinascitaRaggiMs, insieme alla musica.
// Quando ci sono tutti la stella torna normale (e nello stile scelto con lo swipe)
void aggiornaRinascita(uint32_t ora) {
  if ((int32_t)(ora - esplosioneFaseMs) < 0) return;   // in Unisono può partire un attimo dopo: si aspetta
  uint32_t t = ora - esplosioneFaseMs;
  esplosioneNucleoScala = rinascitaNucleoMs > 0 ? min(t / (float)rinascitaNucleoMs, 1.0f) : 1.0f;
  if ((int32_t)(ora - esplosioneProssimoSpegnimentoMs) < 0) return;
  int n = numeroRaggiEsplosione();
  if (rinascitaRaggiMs > 0) {
    float fatto = min((t - rinascitaNucleoMs) / (float)rinascitaRaggiMs, 1.0f);
    while (raggiRimasti < n && raggiRimasti < fatto * n) {   // quanti raggi dovrebbero esserci a questo punto della musica
      int prima = raggiRimasti;
      accendiGruppoRaggi();
      if (raggiRimasti == prima) break;            // gruppo vuoto (ESPLOSIONE_RAGGI_PER_VOLTA_MIN a 0): si riprova al prossimo fotogramma
    }
  } else {
    accendiGruppoRaggi();
    esplosioneProssimoSpegnimentoMs = ora + ESPLOSIONE_PASSO_SPEGNIMENTO_MS;
  }
  if (raggiRimasti >= numeroRaggiEsplosione()) {
    faseEsplosione = ESPLOSIONE_NO;
    Serial.println("esplosione: la stella e' di nuovo intera");
  }
}

// Ogni fotogramma di Unisono, solo sulla board esplosa (al posto di aggiornaEsplosione, che lì non gira):
// la rinascita va avanti e l'aspetto della stella si aggiorna (spenta finché aspetta, poi nucleo e raggi)
void aggiornaEsplosioneInUnisono(uint32_t ora, float dt) {
  if (!unisonoInvitata) return;
  if (faseEsplosione == ESPLOSIONE_RINASCITA) aggiornaRinascita(ora);
  aggiornaBuco(dt);                               // il buco segue il nutrimento della rinascita (logica_bisogni.ino)
  aggiornaAllungamentoEsplosione(dt);
  aspetto.luminosita = 1;                         // il lampeggio della malattia qui non gira: a stella intera resta accesa
  applicaEsplosione();
}

// Subito dopo fermaReazioniSirio: da esplosa la carezza non fa crescere né tremare la stella e la voce non la fa reagire
void fermaReazioniEsplosione() {
  if (!esplosioneInCorso()) return;
  carezzando = false;
  tempoContinuoS = 0;
  tempoCrescitaS = 0;
  tremolioIntensita = 0;
  ascolto = 0;
}

// Subito dopo nutrimento, socialità ed energia: da esplosa restano dov'erano (non salgono con carezza, voce o scossa)
void bloccaBisogniEsplosione() {
  if (!esplosioneInCorso()) return;
  bisogni.nutrimento = esplosioneBisogni.nutrimento;
  bisogni.socialita  = esplosioneBisogni.socialita;
  bisogni.energia    = esplosioneBisogni.energia;
  bisogni.umore      = esplosioneBisogni.umore;
}

// All'accensione (dopo caricaMalata): se era esplosa quando si è spenta, resta solo lo sfondo.
// Dopo un azzeramento dei bisogni la stella riparte intera.
void caricaEsplosione() {
  bool salvata = memoria.isKey("bisogni") && memoria.getBool("esplosa", false);
  if (!salvata) {
    if (memoria.isKey("esplosa")) memoria.remove("esplosa");
    return;
  }
  faseEsplosione = ESPLOSIONE_SPARITA;
  raggiRimasti = 0;
  esplosioneNucleoAcceso = false;
  for (int i = 0; i < RAGGI_MAX; i++) raggioSpentoPerSempre[i] = true;
  esplosioneBisogni = bisogni;
  esplosioneAllungamento = ESPLOSIONE_RAGGI_ALLUNGAMENTO;
  Serial.println("esplosione: era esplosa allo spegnimento, resta esplosa");
}

// Dopo applicaMalata: durante l'esplosione il lampeggio della malattia non spegne tutta la stella
// (ogni raggio ha il suo); quando è sparita non si disegna più niente
void applicaEsplosione() {
  if (faseEsplosione == ESPLOSIONE_NO) return;
  bool sparita = faseEsplosione == ESPLOSIONE_LAMPO_BIANCO || faseEsplosione == ESPLOSIONE_SPARITA;
  aspetto.luminosita = sparita ? 0.0f : 1.0f;
  if (faseEsplosione == ESPLOSIONE_RINASCITA)       // il buco della fame torna piano insieme ai raggi, così il nucleo nuovo si vede
    aspetto.buco *= raggiRimasti / (float)numeroRaggiEsplosione();
}

// Una riga per il Monitor seriale
void stampaEsplosione(uint32_t ora) {
  int secondi = esplosioneContando ? (int)((ora - esplosioneZeroDaMs) / 1000) : 0;
  Serial.printf("esplosione fase %d   a salute 0 da %d s (esplode a %.0f s)   raggi rimasti %d   allungamento %.2f\n",
                faseEsplosione, secondi, ESPLOSIONE_ATTESA_S, raggiRimasti, esplosioneAllungamento);
}
