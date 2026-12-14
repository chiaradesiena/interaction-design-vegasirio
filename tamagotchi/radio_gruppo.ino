// =====================================================================
//  RADIO GRUPPO — l'Unisono di gruppo: una stella invita, le altre accettano, e quando sono almeno
//  GRUPPO_MINIMO suonano insieme con un orologio comune (lo stesso sistema di riferimenti/TestSincronia).
//  Legge i pacchetti della radio (li passa riceviMessaggioUnisono in radio.ino) e i comandi dal Monitor seriale;
//  scrive gruppoFase, gruppoSonoOrigine, gruppoSessione, gruppoInizioMusicaMs, gruppoRiposoFinoMs. Non disegna.
//
//  Come funziona l'orologio comune, in breve:
//    - le board non hanno un'ora comune: ognuna conta il tempo da quando si è accesa
//    - chi tiene l'orologio (l'ORIGINE) ogni 2 s manda un SYNC: "sono passati tot ms dall'inizio della musica"
//    - chi lo riceve ricava quando inizia la musica nel PROPRIO orologio, e da lì sa da solo a che nota si è
//    - se l'origine sparisce, la stella con l'id più basso prende l'orologio e la musica non si ferma
// =====================================================================

#include <esp_timer.h>   // orologio in microsecondi, più preciso di millis()

uint8_t  gruppoMioId = 0;                 // 1..250, ricavato dall'ultimo byte dell'indirizzo della radio
uint16_t gruppoMioSeq = 0;                // contatore dei propri pacchetti
uint8_t  gruppoOrigineId = 0;             // chi tiene l'orologio del gruppo in cui si è
uint16_t gruppoSessioneChiusa = 0;        // gruppo appena finito: i suoi pacchetti in ritardo si ignorano
uint16_t gruppoDurataS = 0;               // durata del gruppo in cui si è (arriva col SYNC)
double   gruppoScarto = 0;                // correzione dell'orologio ancora da applicare, in ms
double   gruppoUltimoErrore = 0;          // di quanto era sbagliato l'orologio all'ultimo SYNC, in ms
int      gruppoUltimoHop = 0;             // il SYNC accettato per ultimo era stato inoltrato tante volte
double   gruppoTempoCorrezione = 0;       // ultimo istante in cui si è corretto l'orologio
long     gruppoUltimoPasso = 0;           // l'ultimo passo già "suonato", per non ripeterlo

InvitoGruppo gruppoInvitoSentito;         // l'ultimo invito sentito (da libera)
uint32_t gruppoInvitoSentitoMs = 0;       // quando (0 = nessuno)
SyncGruppo gruppoSyncSentito;             // l'ultimo SYNC sentito, di qualsiasi gruppo: serve a entrare in un gruppo già in corso
double   gruppoSyncSentitoMs = -1e9;      // quando è arrivato, nel proprio orologio di precisione

uint32_t gruppoRaccoltaInizioMs = 0;      // quando è iniziata la raccolta (per chi invita)
uint32_t gruppoDallOrigineMs = 0;         // l'ultima volta che si è sentita l'origine durante la raccolta
uint32_t gruppoUltimoAnnuncioMs = 0, gruppoUltimoInvitoMs = 0, gruppoUltimoSyncInviatoMs = 0;
uint32_t gruppoUltimoSyncRicevutoMs = 0, gruppoUltimoInoltroMs = 0;

bool gruppoInoltroPendente = false;       // un SYNC ricevuto aspetta il suo ritardo casuale prima di ripartire
SyncGruppo gruppoDaInoltrare;
uint32_t gruppoInoltroMs = 0;

// Le altre stelle, in una tabella per id (0..255): quando si sono annunciate e in che gruppo dicono di essere
uint32_t gruppoVivaMs[256];
uint16_t gruppoSessioneDi[256];
uint16_t gruppoUltimoSeqDi[256];          // ultimo seq visto da quell'id, per scartare le copie
uint32_t gruppoVistoMs[256];
AspettoGruppo gruppoAspettoDi[256];       // come appare ogni stella (dal suo ultimo annuncio): serve alla galassia

// Coda dei pacchetti arrivati: la radio scrive (fuori dal loop), il loop legge, con un lucchetto in mezzo
const int GRUPPO_CODA = 16;               // non va tarato: quanti pacchetti possono aspettare il loop
ArrivoGruppo gruppoCoda[GRUPPO_CODA];
int gruppoCodaTesta = 0, gruppoCodaFondo = 0;
portMUX_TYPE lucchettoGruppo = portMUX_INITIALIZER_UNLOCKED;

String gruppoRigaComando;                 // i caratteri del comando che si sta scrivendo sul Monitor seriale

// ---------------------------------------------------------------- orologio e condizioni

// Orologio di precisione in ms con i decimali: serve a misurare scarti di frazioni di ms
double oraGruppoMs() { return esp_timer_get_time() / 1000.0; }

bool gruppoInRiposo() { return (int32_t)(gruppoRiposoFinoMs - millis()) > 0; }

// La stella può invitare o accettare con qualsiasi salute (malata compresa), ma non se è esplosa, né in Unisono a due,
// né nel riposo, né se Sirio o Vega sono occupati
bool gruppoPuoEntrare() {
  if (!radioOk || gruppoInRiposo()) return false;
  if (unisonoFase != UNISONO_NO || sirioOccupato() || vegaOccupato() || schermataCorrente == GIOCO) return false;
  return !esplosioneInCorso();                     // da esplosa non può né invitare né accettare (logica_esplosione.ino)
}

// A che passo della musica si è adesso (negativo prima della partenza). Due board con lo stesso inizio
// (ognuna nel suo orologio) calcolano lo stesso passo nello stesso istante, senza parlarsi
long passoGruppo() {
  return (long)floor((oraGruppoMs() - gruppoInizioMusicaMs) * GRUPPO_BPM * GRUPPO_GRIGLIA / 60000.0);
}

// Millisecondi che mancano alla fine della musica, nel proprio orologio
double residuoGruppoMs() { return gruppoDurataS * 1000.0 - (oraGruppoMs() - gruppoInizioMusicaMs); }

// Quante stelle ci sono nel gruppo, compresa questa
int stelleNelGruppo() {
  if (gruppoFase == GRUPPO_LIBERO) return 0;
  int n = 1;
  uint32_t ora = millis();
  for (int id = 1; id < 256; id++)
    if (id != gruppoMioId && gruppoVivaMs[id] && ora - gruppoVivaMs[id] < GRUPPO_VIVA_MS && gruppoSessioneDi[id] == gruppoSessione) n++;
  return n;
}

// Gli id delle stelle del gruppo, compresa questa, dal più basso al più alto (al massimo "quanti").
// Ogni board ottiene lo stesso elenco: serve a dividersi le note della melodia senza parlarsi
int idsNelGruppo(uint8_t* ids, int quanti) {
  int n = 0;
  uint32_t ora = millis();
  for (int id = 1; id < 256 && n < quanti; id++) {
    bool dentro = id == gruppoMioId
                  || (gruppoVivaMs[id] && ora - gruppoVivaMs[id] < GRUPPO_VIVA_MS && gruppoSessioneDi[id] == gruppoSessione);
    if (dentro) ids[n++] = (uint8_t)id;
  }
  return n;
}

// C'è un id più basso fra le stelle vive del gruppo? Non serve votare: ognuna guarda la sua tabella.
// Le board TestSincronia non contano: non sanno tenere l'orologio delle stelle
bool sonoIlPiuBassoDelGruppo() {
  uint32_t ora = millis();
  for (int id = 1; id < gruppoMioId; id++)
    if (!gruppoAspettoDi[id].test && gruppoSessioneDi[id] == gruppoSessione && gruppoVivaMs[id] && ora - gruppoVivaMs[id] < GRUPPO_SILENZIO_ELEZIONE_MS) return false;
  return true;
}

// Da libera: c'è un invito (o un gruppo in corso) che si può accettare adesso?
bool invitoGruppoInArrivo() {
  if (gruppoFase != GRUPPO_LIBERO || !gruppoPuoEntrare()) return false;
  if (gruppoInvitoSentitoMs != 0 && millis() - gruppoInvitoSentitoMs < GRUPPO_INVITO_VALIDO_MS) return true;
  return syncSentitoAccettabile();
}

// L'ultimo SYNC sentito è recente, di un gruppo non chiuso e con abbastanza musica davanti?
bool syncSentitoAccettabile() {
  if (oraGruppoMs() - gruppoSyncSentitoMs >= GRUPPO_OGNI_SYNC_MS + 1000) return false;
  if (gruppoSyncSentito.sessione == gruppoSessioneChiusa) return false;
  double resta = gruppoSyncSentito.durataS * 1000.0 - (double)gruppoSyncSentito.trascorso - (oraGruppoMs() - gruppoSyncSentitoMs);
  return resta >= GRUPPO_RESIDUA_MIN_MS;
}

// ---------------------------------------------------------------- ricezione
// La chiama riceviMessaggioUnisono (radio.ino) per ogni pacchetto: se è del gruppo lo mette in coda e risponde true.
// Gira "di nascosto", fuori dal loop: fa solo la copia. L'istante d'arrivo si prende come prima cosa,
// perché è da lui che dipende la precisione dell'orologio
bool riceviPacchettoGruppo(const esp_now_recv_info_t* info, const uint8_t* dati, int lunghezza) {
  int64_t tempoUs = esp_timer_get_time();
  if (lunghezza < (int)sizeof(IntestazioneGruppo) || lunghezza > (int)sizeof(gruppoCoda[0].dati)) return false;
  const IntestazioneGruppo* h = (const IntestazioneGruppo*)dati;
  if (h->firma != GRUPPO_FIRMA || h->versione != GRUPPO_VERSIONE) return false;
  portENTER_CRITICAL(&lucchettoGruppo);
  int prossima = (gruppoCodaTesta + 1) % GRUPPO_CODA;
  if (prossima != gruppoCodaFondo) {               // se la coda è piena il pacchetto si perde (verrà ripetuto)
    ArrivoGruppo& a = gruppoCoda[gruppoCodaTesta];
    memcpy(a.dati, dati, lunghezza);
    a.lunghezza = lunghezza;
    a.tempoUs = tempoUs;
    a.da = info->src_addr[5] % 250 + 1;
    gruppoCodaTesta = prossima;
  }
  portEXIT_CRITICAL(&lucchettoGruppo);
  return true;
}

// Il lato loop della coda: un pacchetto alla volta, sotto lo stesso lucchetto
bool estraiPacchettoGruppo(ArrivoGruppo& a) {
  bool c = false;
  portENTER_CRITICAL(&lucchettoGruppo);
  if (gruppoCodaFondo != gruppoCodaTesta) { a = gruppoCoda[gruppoCodaFondo]; gruppoCodaFondo = (gruppoCodaFondo + 1) % GRUPPO_CODA; c = true; }
  portEXIT_CRITICAL(&lucchettoGruppo);
  return c;
}

// ---------------------------------------------------------------- invio
// Tutto va "a tutti" (broadcast), senza conferma di ricezione: per questo ciò che conta si ripete

void intestazioneGruppo(IntestazioneGruppo& h, uint8_t tipo) {
  h.firma = GRUPPO_FIRMA; h.versione = GRUPPO_VERSIONE; h.tipo = tipo; h.id = gruppoMioId; h.seq = ++gruppoMioSeq;
}

void inviaGruppo(const void* p, size_t n) { esp_now_send(INDIRIZZO_TUTTI, (const uint8_t*)p, n); }

void inviaAnnuncioGruppo() {
  AnnuncioGruppo a = {};
  intestazioneGruppo(a.h, 1);
  a.sessione = gruppoSessione;
  a.colore = aspetto.colore;
  a.punte = (uint8_t)STELLA_NUMERO_PUNTE;
  a.sirio = strcmp(NOME_PERSONAGGIO, "Sirio") == 0 ? 1 : 0;
  a.vita = STELLA_VITA;
  a.affilatura = STELLA_AFFILATURA;
  inviaGruppo(&a, sizeof(a));
}

void inviaInvitoGruppo() {
  InvitoGruppo i = {};
  intestazioneGruppo(i.h, 2);
  i.sessione = gruppoSessione; i.origine = gruppoMioId; i.stelle = (uint8_t)stelleNelGruppo();
  inviaGruppo(&i, sizeof(i));
}

void inviaSyncGruppo() {
  SyncGruppo s = {};
  intestazioneGruppo(s.h, 3);
  s.sessione = gruppoSessione; s.origine = gruppoMioId; s.hop = 0;
  s.trascorso = (int32_t)(oraGruppoMs() - gruppoInizioMusicaMs);   // calcolato nel momento in cui parte
  s.durataS = gruppoDurataS;                                         // con trascorso, dice a tutti quando finisce
  inviaGruppo(&s, sizeof(s));
}

// Tre volte: un FINE perso lascerebbe qualcuno ad aspettare da solo
void inviaFineGruppo(uint8_t motivo) {
  FineGruppo f = {};
  intestazioneGruppo(f.h, 4);
  f.sessione = gruppoSessione; f.motivo = motivo;
  for (int i = 0; i < 3; i++) inviaGruppo(&f, sizeof(f));
  inviaFineTest(motivo);                           // anche le board TestSincronia (radio_testsincronia.ino)
}

// ---------------------------------------------------------------- inviti, entrate e uscite

// Tasto "Invito" (o comando "invita"): questa stella apre un gruppo nuovo e inizia a raccogliere le altre
bool invitaGruppo() {
  if (gruppoFase != GRUPPO_LIBERO || !gruppoPuoEntrare()) return false;
  do { gruppoSessione = random(1, 65536); } while (gruppoSessione == gruppoSessioneChiusa);
  gruppoFase = GRUPPO_RACCOLTA;
  gruppoSonoOrigine = true;
  gruppoOrigineId = gruppoMioId;
  gruppoRaccoltaInizioMs = millis();
  gruppoUltimoInvitoMs = millis() - GRUPPO_OGNI_INVITO_MS;   // il primo invito parte subito
  Serial.printf("gruppo: invito mandato (gruppo %u)\n", gruppoSessione);
  return true;
}

// Tocco sull'invito (o comando "accetta"): se c'è già la musica si entra a tempo, altrimenti si aspetta con chi ha invitato
bool accettaInvitoGruppo() {
  if (!invitoGruppoInArrivo()) return false;
  if (syncSentitoAccettabile()) {
    entraNelGruppo(gruppoSyncSentito, gruppoSyncSentitoMs);
    return true;
  }
  gruppoSessione = gruppoInvitoSentito.sessione;
  gruppoOrigineId = gruppoInvitoSentito.origine;
  gruppoFase = GRUPPO_RACCOLTA;
  gruppoSonoOrigine = false;
  gruppoDallOrigineMs = millis();
  gruppoUltimoAnnuncioMs = millis() - GRUPPO_OGNI_ANNUNCIO_MS;   // l'annuncio parte subito: chi invita ci conta
  Serial.printf("gruppo: invito accettato (gruppo %u di %u)\n", gruppoSessione, gruppoOrigineId);
  return true;
}

// Si entra nella musica: l'inizio comune si ricava dal SYNC e dall'istante in cui è arrivato.
// Esempio: il SYNC dice "sono passati 5000 ms" ed è arrivato quando il proprio orologio segnava 12000:
// per questa stella la musica è iniziata a 7000 (meno il tempo in aria)
void entraNelGruppo(const SyncGruppo& s, double arrivoMs) {
  gruppoSessione = s.sessione;
  gruppoOrigineId = s.origine;
  gruppoDurataS = s.durataS;
  gruppoInizioMusicaMs = arrivoMs - (double)s.trascorso - GRUPPO_LATENZA_MS;
  gruppoScarto = 0; gruppoUltimoErrore = 0; gruppoUltimoHop = s.hop;
  gruppoUltimoPasso = passoGruppo();               // altrimenti "suonerebbe" tutti i passi già passati
  gruppoUltimoSyncRicevutoMs = millis();
  gruppoSonoOrigine = false;
  gruppoFase = GRUPPO_IN_CORSO;
  gruppoUltimoAnnuncioMs = millis() - GRUPPO_OGNI_ANNUNCIO_MS;
  Serial.printf("gruppo: si suona (gruppo %u, origine %u, mancano %.0f s)\n", gruppoSessione, gruppoOrigineId, residuoGruppoMs() / 1000.0);
}

// Chi invita: le stelle sono abbastanza, la musica parte fra GRUPPO_PARTENZA_MS (così tutte ricevono l'orologio in tempo)
void iniziaMusicaGruppo() {
  gruppoDurataS = (uint16_t)GRUPPO_DURATA_S;
  gruppoInizioMusicaMs = oraGruppoMs() + GRUPPO_PARTENZA_MS;
  gruppoInizioMusicaMs = allineaInizioAlleBattute(gruppoInizioMusicaMs);   // a battute intere per le board TestSincronia (radio_testsincronia.ino)
  gruppoScarto = 0; gruppoUltimoErrore = 0; gruppoUltimoHop = 0;
  gruppoUltimoPasso = passoGruppo();
  gruppoFase = GRUPPO_IN_CORSO;
  gruppoUltimoSyncInviatoMs = millis() - GRUPPO_OGNI_SYNC_MS;   // il primo SYNC parte subito
  Serial.printf("gruppo: %d stelle, la musica parte fra %u ms\n", stelleNelGruppo(), (unsigned)GRUPPO_PARTENZA_MS);
}

// Si torna libere e non si segue più questo gruppo
void chiudiGruppo() {
  gruppoSessioneChiusa = gruppoSessione;
  gruppoInoltroPendente = false;
  gruppoSonoOrigine = false;
  gruppoFase = GRUPPO_LIBERO;
  gruppoInvitoSentitoMs = 0;
}

// La fine vera: la durata è raggiunta (o è arrivato il FINE che lo conferma). Poi il riposo
void finisciGruppo(const char* perche) {
  Serial.printf("gruppo: fine (%s)\n", perche);
  if (gruppoSonoOrigine) inviaFineGruppo(1);
  chiudiGruppo();
  gruppoRiposoFinoMs = millis() + (uint32_t)(GRUPPO_RIPOSO_S * 1000);
  gruppoAppenaFinito = true;
}

// La raccolta non è andata (scaduta, o chi invitava è sparito): si torna libere, senza riposo
void annullaRaccoltaGruppo(const char* perche) {
  Serial.printf("gruppo: raccolta annullata (%s)\n", perche);
  if (gruppoSonoOrigine) inviaFineGruppo(2);
  chiudiGruppo();
}

// ---------------------------------------------------------------- pacchetti ricevuti

void gestisciAnnuncioGruppo(const AnnuncioGruppo& a) {
  gruppoVivaMs[a.h.id] = millis();
  gruppoSessioneDi[a.h.id] = a.sessione;
  gruppoAspettoDi[a.h.id] = { a.colore, a.punte, a.sirio != 0, a.vita, a.affilatura };
}

void gestisciInvitoGruppo(const InvitoGruppo& inv) {
  if (inv.sessione == gruppoSessioneChiusa) return;
  if (gruppoFase == GRUPPO_LIBERO) {                                       // un invito da accettare
    gruppoInvitoSentito = inv;
    gruppoInvitoSentitoMs = millis();
  } else if (gruppoFase == GRUPPO_RACCOLTA && inv.sessione == gruppoSessione) {
    gruppoDallOrigineMs = millis();                                        // chi ha invitato c'è ancora
  } else if (gruppoFase == GRUPPO_RACCOLTA && gruppoSonoOrigine && inv.origine < gruppoMioId) {
    // due inviti insieme: vince l'id più basso. Questa stella chiude il suo e si unisce all'altro
    annullaRaccoltaGruppo("un altro invito con id piu basso");
    gruppoSessione = inv.sessione;
    gruppoOrigineId = inv.origine;
    gruppoFase = GRUPPO_RACCOLTA;
    gruppoDallOrigineMs = millis();
    gruppoUltimoAnnuncioMs = millis() - GRUPPO_OGNI_ANNUNCIO_MS;
  }
}

void gestisciSyncGruppo(const SyncGruppo& s, double arrivoMs) {
  if (s.hop > GRUPPO_HOP_MAX || s.sessione == gruppoSessioneChiusa) return;
  gruppoSyncSentito = s; gruppoSyncSentitoMs = arrivoMs;   // da libera serve a entrare col tocco
  if (gruppoFase == GRUPPO_LIBERO) return;                  // senza aver accettato non si entra
  // Si accetta questo SYNC? La regola "vince l'id più basso" la applica ognuna da sola, e tutte arrivano alla stessa conclusione
  bool accetta;
  if (gruppoFase == GRUPPO_RACCOLTA)        accetta = s.sessione == gruppoSessione;   // chi ha invitato fa partire la musica
  else if (s.sessione == gruppoSessione)    accetta = !gruppoSonoOrigine || s.origine < gruppoMioId;   // due origini: cede l'id più alto
  else                                      accetta = s.origine < gruppoOrigineId;                    // due gruppi: vince l'origine più bassa
  if (!accetta) return;

  if (gruppoFase != GRUPPO_IN_CORSO || s.sessione != gruppoSessione || gruppoSonoOrigine) {
    entraNelGruppo(s, arrivoMs);
  } else {                                                  // già dentro: si misura di quanto ci si era spostati
    double stimato = arrivoMs - (double)s.trascorso - GRUPPO_LATENZA_MS;
    gruppoUltimoErrore = stimato - gruppoInizioMusicaMs;
    if (fabs(gruppoUltimoErrore) > GRUPPO_SALTO_MS) { gruppoInizioMusicaMs = stimato; gruppoScarto = 0; gruppoUltimoPasso = passoGruppo(); }
    else gruppoScarto = gruppoUltimoErrore;                 // si applica piano nel loop
    gruppoOrigineId = s.origine; gruppoDurataS = s.durataS; gruppoUltimoHop = s.hop;
    gruppoUltimoSyncRicevutoMs = millis();
  }
  // Inoltro: una volta ogni tanto, dopo un ritardo a caso, così l'orologio arriva anche a chi non sente l'origine
  uint32_t ora = millis();
  if (s.hop < GRUPPO_HOP_MAX && !gruppoInoltroPendente && ora - gruppoUltimoInoltroMs >= GRUPPO_OGNI_SYNC_MS * 3 / 4) {
    gruppoDaInoltrare = s;
    gruppoDaInoltrare.hop = s.hop + 1;
    gruppoInoltroMs = ora + random(GRUPPO_RITARDO_INOLTRO_MIN_MS, GRUPPO_RITARDO_INOLTRO_MAX_MS + 1);
    gruppoInoltroPendente = true;
  }
}

void gestisciFineGruppo(const FineGruppo& f, const uint8_t* dati, int lunghezza) {
  if (f.sessione == gruppoSessioneChiusa) return;
  inviaGruppo(dati, lunghezza);                             // si inoltra una volta; le copie le scarta chi riceve
  if (gruppoFase != GRUPPO_LIBERO && f.sessione == gruppoSessione) {
    if (f.motivo == 1) finisciGruppo("FINE ricevuto");
    else annullaRaccoltaGruppo("chi invitava ha annullato");
  } else {
    gruppoSessioneChiusa = f.sessione;                      // non ci si era dentro, ma non ci si entra più
    if (gruppoInvitoSentito.sessione == f.sessione) gruppoInvitoSentitoMs = 0;
  }
}

// Lo smistatore: scarta le copie già viste e passa il resto a chi lo gestisce
void gestisciPacchettoGruppo(const ArrivoGruppo& a) {
  const IntestazioneGruppo* h = (const IntestazioneGruppo*)a.dati;
  if (h->id == gruppoMioId) return;                         // i propri, tornati indietro da un inoltro
  uint32_t ora = millis();
  // copia già vista? (con 10 s di silenzio si riparte: un riavvio azzera seq). Il confronto con segno regge il giro da 65535 a 0
  if (gruppoVistoMs[h->id] && ora - gruppoVistoMs[h->id] < 10000 && (int16_t)(h->seq - gruppoUltimoSeqDi[h->id]) <= 0) return;
  gruppoUltimoSeqDi[h->id] = h->seq;
  gruppoVistoMs[h->id] = ora;
  double arrivoMs = a.tempoUs / 1000.0;
  if (h->tipo == 1 && a.lunghezza == sizeof(AnnuncioGruppo)) gestisciAnnuncioGruppo(*(const AnnuncioGruppo*)a.dati);
  if (h->tipo == 2 && a.lunghezza == sizeof(InvitoGruppo))   gestisciInvitoGruppo(*(const InvitoGruppo*)a.dati);
  if (h->tipo == 3 && a.lunghezza == sizeof(SyncGruppo))     gestisciSyncGruppo(*(const SyncGruppo*)a.dati, arrivoMs);
  if (h->tipo == 4 && a.lunghezza == sizeof(FineGruppo))     gestisciFineGruppo(*(const FineGruppo*)a.dati, a.dati, a.lunghezza);
}

// ---------------------------------------------------------------- ogni giro del loop

// L'orologio si corregge piano: al massimo GRUPPO_CORREZIONE_MS_AL_S ms per ogni secondo passato
void correggiOrologioGruppo() {
  double adesso = oraGruppoMs();
  double passoMax = GRUPPO_CORREZIONE_MS_AL_S * (adesso - gruppoTempoCorrezione) / 1000.0;
  gruppoTempoCorrezione = adesso;
  if (gruppoScarto == 0) return;
  double c = constrain(gruppoScarto, -passoMax, passoMax);
  gruppoInizioMusicaMs += c;
  gruppoScarto -= c;
}

// Durante la raccolta: chi invita ripete l'invito e fa partire la musica appena le stelle sono abbastanza
void aggiornaRaccoltaGruppo(uint32_t ora) {
  if (gruppoSonoOrigine) {
    if (ora - gruppoUltimoInvitoMs >= GRUPPO_OGNI_INVITO_MS) { gruppoUltimoInvitoMs = ora; inviaInvitoGruppo(); }
    if (stelleNelGruppo() >= GRUPPO_MINIMO) iniziaMusicaGruppo();
    else if (ora - gruppoRaccoltaInizioMs >= (uint32_t)(GRUPPO_ATTESA_MAX_S * 1000)) annullaRaccoltaGruppo("tempo scaduto, stelle insufficienti");
  } else if (ora - gruppoDallOrigineMs >= GRUPPO_INVITO_VALIDO_MS) {
    annullaRaccoltaGruppo("chi invitava non si sente piu");
  }
}

// Durante la musica: l'origine manda l'orologio, chi l'ha ricevuto lo inoltra, e se l'origine tace
// la stella con l'id più basso prende l'orologio (stesso gruppo, stesso inizio: la musica non si ferma)
void aggiornaMusicaGruppo(uint32_t ora) {
  if (residuoGruppoMs() <= 0) { finisciGruppo("durata raggiunta"); return; }   // ognuna la calcola da sola: escono tutte insieme
  if (gruppoSonoOrigine && ora - gruppoUltimoSyncInviatoMs >= GRUPPO_OGNI_SYNC_MS) { gruppoUltimoSyncInviatoMs = ora; inviaSyncGruppo(); }
  if (gruppoInoltroPendente && (int32_t)(ora - gruppoInoltroMs) >= 0) {
    gruppoInoltroPendente = false;
    if (!gruppoSonoOrigine && gruppoDaInoltrare.sessione == gruppoSessione) {
      gruppoDaInoltrare.trascorso = (int32_t)(oraGruppoMs() - gruppoInizioMusicaMs);   // aggiornato al proprio orologio
      inviaGruppo(&gruppoDaInoltrare, sizeof(gruppoDaInoltrare));
      gruppoUltimoInoltroMs = ora;
    }
  }
  if (!gruppoSonoOrigine && (int32_t)(ora - gruppoUltimoSyncRicevutoMs) > (int32_t)GRUPPO_SILENZIO_ELEZIONE_MS && sonoIlPiuBassoDelGruppo()) {
    Serial.printf("gruppo: l'origine %u tace, prendo l'orologio\n", gruppoOrigineId);
    gruppoOrigineId = gruppoMioId;
    gruppoScarto = 0;
    gruppoSonoOrigine = true;
    gruppoUltimoSyncInviatoMs = ora - GRUPPO_OGNI_SYNC_MS;
  }
}

// Clic di prova a ogni battito (GRUPPO_CLIC_PROVA): se le board suonano insieme, l'orologio funziona.
// Si guarda "p > ultimo" e non "diverso": se l'orologio viene corretto all'indietro un passo non si risuona
void clicProvaGruppo() {
  long p = passoGruppo();
  if (p <= gruppoUltimoPasso) return;
  gruppoUltimoPasso = p;
  if (!GRUPPO_CLIC_PROVA || p < 0 || p % GRUPPO_GRIGLIA != 0) return;
  long battito = p / GRUPPO_GRIGLIA;
  suona(battito % 4 == 0 ? GRUPPO_CLIC_ACUTO_HZ : GRUPPO_CLIC_HZ, GRUPPO_CLIC_MS);
}

// A ogni giro del loop (dopo aggiornaRadio): pacchetti, orologio, inviti, musica
void aggiornaRadioGruppo() {
  gruppoAppenaFinito = false;
  if (!radioOk) return;
  if (gruppoMioId == 0) { gruppoMioId = mioMac[5] % 250 + 1; gruppoTempoCorrezione = oraGruppoMs(); }
  leggiComandiGruppo();
  ArrivoGruppo a;
  while (estraiPacchettoGruppo(a)) gestisciPacchettoGruppo(a);
  correggiOrologioGruppo();
  uint32_t ora = millis();
  if (gruppoFase == GRUPPO_RACCOLTA) aggiornaRaccoltaGruppo(ora);
  else if (gruppoFase == GRUPPO_IN_CORSO) aggiornaMusicaGruppo(ora);
  if (gruppoFase != GRUPPO_LIBERO && ora - gruppoUltimoAnnuncioMs >= GRUPPO_OGNI_ANNUNCIO_MS) {
    gruppoUltimoAnnuncioMs = ora;
    inviaAnnuncioGruppo();
  }
  if (gruppoFase == GRUPPO_IN_CORSO) clicProvaGruppo();
  aggiornaPonteTest(ora);                          // le board TestSincronia (radio_testsincronia.ino)
}

// ---------------------------------------------------------------- Monitor seriale
// Per le prove, finché non ci sono il tasto e il tocco: scrivere "invita", "accetta" o "gruppo" e premere Invio

void eseguiComandoGruppo(String c) {
  c.trim();
  if (c == "invita") { if (!invitaGruppo()) Serial.println("gruppo: ora non si puo invitare"); }
  else if (c == "accetta") { if (!accettaInvitoGruppo()) Serial.println("gruppo: nessun invito da accettare"); }
  else if (c == "gruppo") stampaGruppo();
  else Serial.printf("comando sconosciuto: %s (comandi: invita, accetta, gruppo)\n", c.c_str());
}

// Accumula i caratteri fino all'a capo, senza mai aspettare
void leggiComandiGruppo() {
  while (Serial.available()) {
    char ch = Serial.read();
    if (ch == '\n' || ch == '\r') { if (gruppoRigaComando.length()) eseguiComandoGruppo(gruppoRigaComando); gruppoRigaComando = ""; }
    else if (gruppoRigaComando.length() < 20) gruppoRigaComando += ch;
  }
}

const char* nomeFaseGruppo() {
  if (gruppoFase == GRUPPO_RACCOLTA) return "raccolta";
  if (gruppoFase == GRUPPO_IN_CORSO) return "in corso";
  return "libera";
}

// Una riga per il Monitor seriale
void stampaGruppo() {
  Serial.printf("gruppo: id %u   fase %s   %s   gruppo %u   origine %u   stelle %d/%d", gruppoMioId, nomeFaseGruppo(),
                gruppoSonoOrigine ? "ORIGINE" : "partecipante", gruppoSessione, gruppoOrigineId, stelleNelGruppo(), GRUPPO_MINIMO);
  if (gruppoFase == GRUPPO_IN_CORSO)
    Serial.printf("   passo %ld   mancano %.0f s   hop %d   errore %+.2f ms", passoGruppo(), residuoGruppoMs() / 1000.0, gruppoUltimoHop, gruppoUltimoErrore);
  if (gruppoFase == GRUPPO_LIBERO)
    Serial.printf("   invito in arrivo %d   riposo %d s", invitoGruppoInArrivo(),
                  gruppoInRiposo() ? (int)((gruppoRiposoFinoMs - millis()) / 1000) : 0);
  Serial.println();
}

// ---------------------------------------------------------------- per gli altri moduli
// (le variabili di questo file non si vedono dai file che vengono prima in ordine alfabetico: si leggono da qui)

uint8_t mioIdGruppo() { return gruppoMioId; }

// Come appare la stella con questo id, dal suo ultimo annuncio
AspettoGruppo aspettoStellaGruppo(uint8_t id) { return gruppoAspettoDi[id]; }

// Doppio tocco sulla stella (logica_uscita_gruppo.ino): questa stella lascia il gruppo, le altre continuano.
// Se è lei ad aver invitato e la musica non è ancora partita, l'invito si annulla per tutte; se tiene l'orologio
// durante la musica, dopo GRUPPO_SILENZIO_ELEZIONE_MS lo prende la stella con l'id più basso.
// Niente socialità al 100% e niente riposo: non è arrivata alla fine
void esciDalGruppo() {
  if (gruppoFase == GRUPPO_LIBERO) return;
  if (gruppoFase == GRUPPO_RACCOLTA && gruppoSonoOrigine) { annullaRaccoltaGruppo("chi invitava e' uscito"); return; }
  Serial.printf("gruppo: uscita (gruppo %u)\n", gruppoSessione);
  chiudiGruppo();
}
