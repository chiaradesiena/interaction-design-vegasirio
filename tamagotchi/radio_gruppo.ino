// =====================================================================
//  RADIO GRUPPO — l'Unisono di gruppo, sopra il protocollo comune a tutte le specie.
//  UNISONO COMUNE: radio, pacchetti, orologio, SYNC, inoltro, elezione, fine e riposo stanno in unisono_comune.h
//  (uguale per tutte le creature, non si modifica). Questo file è lo strato sottile della stella:
//    - chiama unisono::aggiorna() a ogni giro e fa seguire a gruppoFase quello che dice unisono::attivo()
//    - racconta l'aspetto della stella nell'annuncio comune e legge quello delle altre (tabella gruppoAspettoDi)
//    - proporre (invitaGruppo), uscire (esciDalGruppo), rientrare; comandi dal Monitor seriale
//  Non c'è più nessuna stretta di mano: chi propone apre subito la sessione, chi sente un SYNC entra da sola,
//  da qualsiasi stato e schermata. Le condizioni della stella valgono solo per proporre (gruppoPuoProporre).
//  Scrive gruppoFase (dati.h) e gli annunci; non disegna.
// =====================================================================

AspettoGruppo gruppoAspettoDi[256];       // come appare ogni creatura vicina, per id (dal suo ultimo annuncio): serve alla galassia
long gruppoUltimoPasso = 0;               // l'ultimo passo già "suonato" dal clic di prova, per non ripeterlo
String gruppoRigaComando;                 // i caratteri del comando che si sta scrivendo sul Monitor seriale

// ---------------------------------------------------------------- l'aspetto dentro l'annuncio comune
// UNISONO COMUNE: l'annuncio comune ha solo stato, bisogni[5], flag e generazione. La stella ci mette il suo aspetto così
// (lo leggono solo le altre stelle, specie UNISONO_SPECIE_STELLA; le altre creature vedono numeri senza significato):
//    stato        ANNUNCIO_STATO_NORMALE / _MALATA / _ESPLOSA
//    bisogni[0]   colore della stella adesso (RGB565), metà bassa
//    bisogni[1]   colore, metà alta
//    bisogni[2]   vita (larghezza fra le punte) divisa per ANNUNCIO_VITA_PASSO
//    bisogni[3]   affilatura divisa per ANNUNCIO_AFFILATURA_PASSO
//    bisogni[4]   salute, da 0 a 100
//    generazione  numero di punte
//    flag         ANNUNCIO_FLAG_SIRIO acceso = Sirio, spento = Vega (il bit 0 è del file comune: "in unisono")

// La stella è esplosa e non si vede più: resta nel gruppo, ma non ha una voce e le altre non la disegnano
bool stellaSparita() {
  return faseEsplosione == ESPLOSIONE_LAMPO_BIANCO || faseEsplosione == ESPLOSIONE_SPARITA;
}

// Un numero con la virgola in un byte: diviso per il passo, arrotondato, fra 0 e 255
uint8_t inUnByte(float valore, float passo) {
  return (uint8_t)constrain((int)(valore / passo + 0.5f), 0, 255);
}

// A ogni giro: quello che la stella racconta di sé. Parte col prossimo annuncio (lo manda il file comune, ogni secondo)
void scriviAnnuncioStella() {
  unisono::annStato = stellaSparita() ? ANNUNCIO_STATO_ESPLOSA : (malata ? ANNUNCIO_STATO_MALATA : ANNUNCIO_STATO_NORMALE);
  unisono::annBisogni[0] = (uint8_t)(aspetto.colore & 0xFF);
  unisono::annBisogni[1] = (uint8_t)(aspetto.colore >> 8);
  unisono::annBisogni[2] = inUnByte(STELLA_VITA, ANNUNCIO_VITA_PASSO);
  unisono::annBisogni[3] = inUnByte(STELLA_AFFILATURA, ANNUNCIO_AFFILATURA_PASSO);
  unisono::annBisogni[4] = inUnByte(bisogni.salute, 1);
  unisono::annGenerazione = (uint8_t)STELLA_NUMERO_PUNTE;
  unisono::annFlag = strcmp(NOME_PERSONAGGIO, "Sirio") == 0 ? ANNUNCIO_FLAG_SIRIO : 0;
}

// UNISONO COMUNE: aggancio unisono::suAnnuncio (lo collega avviaRadio in radio.ino). Il file comune la chiama dal loop
// a ogni annuncio di un vicino: se è una stella se ne ricava l'aspetto, se è un'altra creatura sarà un puntino
void leggiAnnuncioGruppo(const unisono::Annuncio& a, int rssi) {
  AspettoGruppo& g = gruppoAspettoDi[a.h.id];
  g = {};
  g.altraSpecie = a.h.specie != UNISONO_SPECIE_STELLA;
  if (g.altraSpecie) return;
  g.colore = (uint16_t)(a.bisogni[0] | (a.bisogni[1] << 8));
  g.vita = a.bisogni[2] * ANNUNCIO_VITA_PASSO;
  g.affilatura = a.bisogni[3] * ANNUNCIO_AFFILATURA_PASSO;
  g.punte = a.generazione;
  g.sirio = (a.flag & ANNUNCIO_FLAG_SIRIO) != 0;
}

// ---------------------------------------------------------------- orologio e condizioni

// UNISONO COMUNE: il riposo dopo ogni uscita è quello del file comune (10 s, regola 11)
bool gruppoInRiposo() { return unisono::inRiposo(); }

// UNISONO COMUNE (regola 14): le condizioni della stella valgono SOLO per proporre un gruppo, mai per entrarci.
// Non propone se è esplosa, in Unisono a due, in gioco, nel riposo, o se Sirio o Vega sono occupati
bool gruppoPuoProporre() {
  if (!radioOk || gruppoInRiposo()) return false;
  if (unisonoFase != UNISONO_NO || sirioOccupato() || vegaOccupato() || schermataCorrente == GIOCO) return false;
  return !esplosioneInCorso();
}

// UNISONO COMUNE: il tempo della musica è solo quello del file comune. A che passo si è adesso: due board
// nella stessa sessione calcolano lo stesso passo nello stesso istante, senza parlarsi
long passoGruppo() { return unisono::passo(); }

// Millisecondi che mancano alla fine della sessione, nel proprio orologio
double residuoGruppoMs() { return unisono::residuoMs(); }

// La creatura con questo id si è annunciata da poco e dice di essere nella nostra sessione?
bool vicinaNelGruppo(int id) {
  if (!unisono::tVivo[id] || millis() - unisono::tVivo[id] >= unisono::VICINO_MS) return false;
  return unisono::sessione != 0 && unisono::sessVicino[id] == unisono::sessione;
}

// Quante creature ci sono nel gruppo, compresa questa
int stelleNelGruppo() {
  if (gruppoFase == GRUPPO_LIBERO) return 0;
  return 1 + unisono::viciniInSessione();
}

// Gli id di chi ha una voce nel gruppo, compresa questa stella (al massimo "quanti"): prima le stelle dal più basso
// al più alto, poi le altre creature. Le stelle esplose non hanno voce. Ogni stella ottiene lo stesso elenco:
// serve a dividersi le note della melodia senza parlarsi. UNISONO COMUNE: la tabella dei vicini è quella del file comune
int idsNelGruppo(uint8_t* ids, int quanti) {
  int n = 0;
  for (int giro = 0; giro < 2; giro++) {           // giro 0 = le stelle, giro 1 = le altre creature
    for (int id = 1; id < 256 && n < quanti; id++) {
      bool mia = id == unisono::mioId;
      if (!mia && !vicinaNelGruppo(id)) continue;
      bool stella = mia || unisono::specieVicino[id] == UNISONO_SPECIE_STELLA;
      if (stella != (giro == 0)) continue;
      bool sparita = mia ? stellaSparita() : unisono::statoVicino[id] == ANNUNCIO_STATO_ESPLOSA;
      if (stella && sparita) continue;
      ids[n++] = (uint8_t)id;
    }
  }
  return n;
}

// ---------------------------------------------------------------- proporre, uscire, rientrare

// Tasto "invito" (o comando "proponi"): se c'è un gruppo lasciato da poco ci si rientra (regola 10, un gesto esplicito),
// altrimenti, se la stella può, si apre subito una sessione (o si entra in quella che si sente, regola 12).
// UNISONO COMUNE: nessuna stretta di mano, il primo SYNC è l'invito (regola 8)
bool invitaGruppo() {
  if (unisono::attivo()) return false;
  if (unisono::puoRientrare()) return rientraNelGruppo();
  if (!gruppoPuoProporre()) return false;
  return unisono::proponi();
}

// UNISONO COMUNE (regola 10): rientro esplicito nel gruppo lasciato col doppio tocco, se si sente ancora.
// È un gesto della persona: non aspetta il riposo e non guarda le condizioni per proporre
bool rientraNelGruppo() {
  return unisono::rientra();
}

// Doppio tocco sulla stella (logica_uscita_gruppo.ino): questa stella lascia il gruppo, le altre continuano.
// UNISONO COMUNE (regola 6): uscita personale, senza FINE. Se teneva l'orologio lo prende un'altra creatura (regola 9)
void esciDalGruppo() {
  unisono::esci();
}

// ---------------------------------------------------------------- ogni giro del loop

// UNISONO COMUNE: la fase del gruppo segue unisono::attivo(). Chi ha proposto ed è ancora sola resta in GRUPPO_INVITO
// (una fase solo per la grafica: la sessione è già aperta e il SYNC parte); appena c'è un'altra creatura, o se la
// stella è entrata nella sessione di un'altra, è GRUPPO_IN_CORSO
void seguiFaseGruppo() {
  if (!unisono::attivo()) { gruppoFase = GRUPPO_LIBERO; return; }
  if (gruppoFase == GRUPPO_LIBERO) {
    gruppoFase = unisono::ruolo == unisono::ORIGINE ? GRUPPO_INVITO : GRUPPO_IN_CORSO;
    gruppoUltimoPasso = passoGruppo();             // altrimenti il clic di prova "suonerebbe" tutti i passi già passati
  }
  if (gruppoFase == GRUPPO_INVITO && (unisono::ruolo != unisono::ORIGINE || unisono::viciniInSessione() > 0)) gruppoFase = GRUPPO_IN_CORSO;
}

// Clic di prova a ogni battito (GRUPPO_CLIC_PROVA): se le board suonano insieme, l'orologio funziona.
// Si guarda "p > ultimo" e non "diverso": se l'orologio viene corretto all'indietro un passo non si risuona
void clicProvaGruppo() {
  long p = passoGruppo();
  if (p <= gruppoUltimoPasso) return;
  gruppoUltimoPasso = p;
  int griglia = unisono::griglia > 0 ? unisono::griglia : 1;
  if (!GRUPPO_CLIC_PROVA || p < 0 || p % griglia != 0) return;
  long battito = p / griglia;
  suona(battito % unisono::BATTITI_BATTUTA == 0 ? GRUPPO_CLIC_ACUTO_HZ : GRUPPO_CLIC_HZ, GRUPPO_CLIC_MS);
}

// A ogni giro del loop (dopo aggiornaRadio, prima di aggiornaStato): annuncio, protocollo comune, fase del gruppo
void aggiornaRadioGruppo() {
  if (!radioOk) return;
  leggiComandiGruppo();
  scriviAnnuncioStella();
  unisono::aggiorna();                             // UNISONO COMUNE: tutto il protocollo
  seguiFaseGruppo();
  if (gruppoFase != GRUPPO_LIBERO) clicProvaGruppo();
}

// ---------------------------------------------------------------- Monitor seriale
// Per le prove: scrivere un comando e premere Invio

void eseguiComandoGruppo(String c) {
  c.trim();
  if (c == "proponi" || c == "invita") { if (!invitaGruppo()) Serial.println("gruppo: ora non si puo proporre"); }
  else if (c == "esci") { if (unisono::attivo()) esciDalGruppo(); else Serial.println("gruppo: non sei in un gruppo"); }
  else if (c == "rientra") { if (!rientraNelGruppo()) Serial.println("gruppo: nessun gruppo in cui rientrare"); }
  else if (c == "gruppo") stampaGruppo();
  else Serial.printf("comando sconosciuto: %s (comandi: proponi, esci, rientra, gruppo)\n", c.c_str());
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
  if (gruppoFase == GRUPPO_INVITO) return "invito (ancora sola)";
  if (gruppoFase == GRUPPO_IN_CORSO) return "in corso";
  return "libera";
}

// Per il Monitor seriale. UNISONO COMUNE: la prima riga è quella uguale per tutte le specie (unisono::rigaDebug)
void stampaGruppo() {
  unisono::stampaStato();
  Serial.printf("gruppo: fase %s   creature %d", nomeFaseGruppo(), stelleNelGruppo());
  if (gruppoFase != GRUPPO_LIBERO) Serial.printf("   passo %ld   errore %+.2f ms", passoGruppo(), unisono::ultimoErrore);
  else Serial.printf("   puo proporre %d   puo rientrare %d", gruppoPuoProporre(), unisono::puoRientrare());
  Serial.println();
}

// ---------------------------------------------------------------- per gli altri moduli
// (le variabili di questo file non si vedono dai file che vengono prima in ordine alfabetico: si leggono da qui)

uint8_t mioIdGruppo() { return unisono::mioId; }

// Come appare la creatura con questo id, dal suo ultimo annuncio
AspettoGruppo aspettoStellaGruppo(uint8_t id) { return gruppoAspettoDi[id]; }
