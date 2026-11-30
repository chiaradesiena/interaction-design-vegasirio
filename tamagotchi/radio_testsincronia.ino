// =====================================================================
//  RADIO TESTSINCRONIA — il ponte fra l'Unisono di gruppo e le board che usano riferimenti/TestSincronia.
//  Le board TestSincronia parlano un'altra "lingua" radio (altra firma, pacchetti un po' diversi): la stella che tiene
//  l'orologio la parla anche lei, così quelle board entrano nel gruppo da sole e lampeggiano a tempo con la musica.
//  Legge i loro annunci (li passa riceviMessaggioUnisono in radio.ino) e le variabili del gruppo (radio_gruppo.ino);
//  scrive le tabelle del gruppo (gruppoVivaMs, gruppoSessioneDi, gruppoAspettoDi) e manda i pacchetti di TestSincronia.
//
//  In breve:
//    - TestSincronia non ha un invito: una board libera entra nella prima sessione di cui sente l'orologio (SYNC)
//    - quando questa stella invita, il suo orologio "TestSincronia" parte subito; la musica del gruppo partirà
//      a un numero intero di battute da lì, così i lampi delle board TestSincronia cadono sui battiti
//    - le board TestSincronia dicono ogni secondo in che sessione sono: quelle nel nostro gruppo contano nel gruppo
// =====================================================================

// Le variabili del ponte. I commenti stanno sopra e non a destra: a destra confondevano Arduino IDE,
// che metteva l'elenco delle funzioni prima delle librerie e lo sketch non compilava più.
//   ponteMioSeq: contatore dei pacchetti TestSincronia di questa stella
//   ponteSessione: il gruppo per cui questa stella ha fatto partire l'orologio TestSincronia all'invito
//   ponteInizioMs: quando è partito quell'orologio, nel proprio orologio di precisione (oraGruppoMs)
uint16_t ponteMioSeq = 0;
uint16_t ponteSessione = 0;
double   ponteInizioMs = 0;
uint32_t ponteUltimoSyncMs = 0;
uint32_t ponteUltimoAnnuncioMs = 0;

// Le board TestSincronia sentite, per id: le scrive la radio (fuori dal loop), le legge il loop, con un lucchetto in mezzo.
//   ponteSentitaMs: quando si è sentito il suo ultimo annuncio (0 = mai)
//   ponteSessioneDi: in che sessione dice di essere (0 = libera)
//   ponteCopiataMs: l'ultimo annuncio già copiato nelle tabelle del gruppo
uint32_t ponteSentitaMs[256];
uint16_t ponteSessioneDi[256];
uint32_t ponteCopiataMs[256];
portMUX_TYPE lucchettoPonte = portMUX_INITIALIZER_UNLOCKED;

// ---------------------------------------------------------------- ricezione
// La chiama riceviMessaggioUnisono (radio.ino): se il pacchetto è di TestSincronia risponde true.
// Servono solo gli annunci delle board TestSincronia (specie 0); quelli delle stelle (specie 1) si ignorano
bool riceviPacchettoTest(const esp_now_recv_info_t* info, const uint8_t* dati, int lunghezza) {
  if (lunghezza < (int)sizeof(IntestazioneTest)) return false;
  const IntestazioneTest* h = (const IntestazioneTest*)dati;
  if (h->firma != PONTE_FIRMA || h->versione != PONTE_VERSIONE) return false;
  if (h->tipo == 1 && lunghezza == (int)sizeof(AnnuncioTest) && h->specie != PONTE_SPECIE_STELLA) {
    const AnnuncioTest* a = (const AnnuncioTest*)dati;
    uint32_t ora = millis();
    portENTER_CRITICAL(&lucchettoPonte);
    ponteSentitaMs[h->id] = ora == 0 ? 1 : ora;
    ponteSessioneDi[h->id] = a->sessione;
    portEXIT_CRITICAL(&lucchettoPonte);
  }
  return true;
}

// Gli annunci nuovi delle board TestSincronia finiscono nelle tabelle del gruppo, come se fossero stelle:
// così stelleNelGruppo e idsNelGruppo le contano. Il segno "test" dice alla galassia di disegnarle come puntini
void copiaBoardTest() {
  for (int id = 1; id < 256; id++) {
    if (id == gruppoMioId) continue;
    portENTER_CRITICAL(&lucchettoPonte);
    uint32_t sentita = ponteSentitaMs[id];
    uint16_t sessione = ponteSessioneDi[id];
    portEXIT_CRITICAL(&lucchettoPonte);
    if (sentita == 0 || sentita == ponteCopiataMs[id]) continue;
    ponteCopiataMs[id] = sentita;
    if (gruppoFase != GRUPPO_LIBERO && sessione == gruppoSessione && gruppoSessioneDi[id] != sessione)
      Serial.printf("ponte: la board TestSincronia %d e' nel gruppo %u\n", id, gruppoSessione);
    gruppoVivaMs[id] = sentita;
    gruppoSessioneDi[id] = sessione;
    gruppoAspettoDi[id] = {};
    gruppoAspettoDi[id].test = true;
  }
}

// ---------------------------------------------------------------- l'orologio per TestSincronia

double durataBattutaMs() { return 60000.0 / GRUPPO_BPM * PONTE_BATTITI_PER_BATTUTA; }

// Appena questa stella invita, il suo orologio TestSincronia parte: le board TestSincronia entrano già durante la raccolta
void preparaOrologioTest(uint32_t ora) {
  if (!gruppoSonoOrigine || gruppoFase != GRUPPO_RACCOLTA || ponteSessione == gruppoSessione) return;
  ponteSessione = gruppoSessione;
  ponteInizioMs = oraGruppoMs();
  ponteUltimoSyncMs = ora - GRUPPO_OGNI_SYNC_MS;   // il primo SYNC parte subito
  Serial.printf("ponte: orologio TestSincronia partito (gruppo %u)\n", gruppoSessione);
}

// La chiama iniziaMusicaGruppo (radio_gruppo.ino): sposta la partenza della musica alla prossima battuta intera
// dell'orologio TestSincronia, così il lampo giallo delle board TestSincronia cade sul primo battito della musica
double allineaInizioAlleBattute(double inizio) {
  if (!PONTE_TEST_ACCESO) return inizio;
  preparaOrologioTest(millis());
  if (ponteSessione != gruppoSessione) return inizio;
  double battuta = durataBattutaMs();
  return ponteInizioMs + ceil((inizio - ponteInizioMs) / battuta) * battuta;
}

// Da quando conta l'orologio TestSincronia: quello partito all'invito, oppure (se l'orologio l'ha preso questa stella
// dopo che chi invitava è uscita) l'inizio della musica. La differenza è di battute intere: i lampi restano a tempo
double inizioOrologioTest() {
  return ponteSessione == gruppoSessione ? ponteInizioMs : gruppoInizioMusicaMs;
}

// Quanti secondi dura la sessione per le board TestSincronia, contati dall'inizio del loro orologio.
// Durante la raccolta la fine non si sa ancora: si manda il tempo più lungo possibile (scade la raccolta, poi tutta la musica);
// le board TestSincronia escono comunque col FINE, mandato alla fine vera
uint16_t durataOrologioTestS(double inizio) {
  double fineMs;
  if (gruppoFase == GRUPPO_IN_CORSO) fineMs = gruppoInizioMusicaMs + gruppoDurataS * 1000.0;
  else fineMs = inizio + GRUPPO_ATTESA_MAX_S * 1000.0 + GRUPPO_PARTENZA_MS + durataBattutaMs() + GRUPPO_DURATA_S * 1000.0;
  return (uint16_t)ceil((fineMs - inizio) / 1000.0);
}

// ---------------------------------------------------------------- invio

void intestazioneTest(IntestazioneTest& h, uint8_t tipo) {
  h.firma = PONTE_FIRMA; h.versione = PONTE_VERSIONE; h.tipo = tipo;
  h.specie = PONTE_SPECIE_STELLA; h.id = gruppoMioId; h.seq = ++ponteMioSeq;
}

// SYNC nel formato di TestSincronia: "sono passati tot ms dall'inizio della sessione"
void inviaSyncTest() {
  double inizio = inizioOrologioTest();
  SyncTest s = {};
  intestazioneTest(s.h, 3);
  s.sessione = gruppoSessione; s.origine = gruppoMioId; s.hop = 0;
  s.bpm = (uint8_t)GRUPPO_BPM; s.griglia = (uint8_t)GRUPPO_GRIGLIA; s.scala = 0; s.tonica = PONTE_TONICA;
  s.durata = durataOrologioTestS(inizio);
  double trascorso = oraGruppoMs() - inizio;      // calcolato per ultimo, appena prima di partire
  if (trascorso < 0) return;                      // TestSincronia non capisce i tempi negativi
  s.trascorso = (uint32_t)trascorso;
  inviaGruppo(&s, sizeof(s));
}

// ANNUNCIO nel formato di TestSincronia: serve alle board TestSincronia per sapere chi c'è nella sessione
// (lo usano per decidere chi prende l'orologio se l'origine sparisce)
void inviaAnnuncioTest() {
  AnnuncioTest a = {};
  intestazioneTest(a.h, 1);
  a.flag = 1;                                     // "in unisono"
  a.sessione = gruppoSessione;
  inviaGruppo(&a, sizeof(a));
}

// La chiama inviaFineGruppo (radio_gruppo.ino): anche le board TestSincronia escono. Tre volte, come il FINE del gruppo
void inviaFineTest(uint8_t motivo) {
  if (!PONTE_TEST_ACCESO || !radioOk) return;
  FineTest f = {};
  intestazioneTest(f.h, 5);
  f.sessione = gruppoSessione; f.motivo = motivo;
  for (int i = 0; i < 3; i++) inviaGruppo(&f, sizeof(f));
}

// ---------------------------------------------------------------- ogni giro del loop
// La chiama aggiornaRadioGruppo: copia gli annunci sentiti; chi tiene l'orologio manda il SYNC TestSincronia,
// e tutte le stelle del gruppo si annunciano anche nella lingua di TestSincronia
void aggiornaPonteTest(uint32_t ora) {
  if (!PONTE_TEST_ACCESO) return;
  copiaBoardTest();
  preparaOrologioTest(ora);
  if (gruppoFase == GRUPPO_LIBERO) return;
  if (gruppoSonoOrigine && ora - ponteUltimoSyncMs >= GRUPPO_OGNI_SYNC_MS) { ponteUltimoSyncMs = ora; inviaSyncTest(); }
  if (ora - ponteUltimoAnnuncioMs >= GRUPPO_OGNI_ANNUNCIO_MS) { ponteUltimoAnnuncioMs = ora; inviaAnnuncioTest(); }
}
