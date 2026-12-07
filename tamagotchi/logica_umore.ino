// =====================================================================
//  LOGICA UMORE — giorno e notte, zone di luce e umore: di giorno sale con la luce (la stella si ricarica),
//  di notte col buio (la stella brilla); col tempo scende sempre, di giorno un po' più in fretta.
//  Legge l'orologio e la luce in "sensi", scrive "bisogni.umore".
// =====================================================================

float umoreAumento = 0;          // punti al secondo che l'umore sta guadagnando adesso (per il Monitor seriale)

// Minuto del giorno (0 = mezzanotte, 1439 = 23:59) dall'orologio della board.
// orologioS conta i secondi dalla mezzanotte del 1° gennaio 2000, quindi il resto della divisione per un giorno è l'ora.
int minutoDelGiorno() {
  return (sensi.orologioS % 86400UL) / 60;
}

// Giorno dalle GIORNO_INIZIO alle GIORNO_FINE comprese, notte il resto.
// Dalla pagina giorno/notte del menu si può forzare uno dei due, per le prove (modalitaOrario).
bool eGiorno() {
  if (modalitaOrario == ORARIO_GIORNO) return true;
  if (modalitaOrario == ORARIO_NOTTE) return false;
  if (!sensi.orologioOk) return GIORNO_SENZA_OROLOGIO;
  int m = minutoDelGiorno();
  return m >= GIORNO_INIZIO_ORA * 60 + GIORNO_INIZIO_MINUTI && m <= GIORNO_FINE_ORA * 60 + GIORNO_FINE_MINUTI;
}

// In quale delle 4 zone cade la luce che sente il sensore
ZonaLuce zonaLuce() {
  if (sensi.luce >= LUCE_SOGLIA_PIENA)    return LUCE_PIENA;
  if (sensi.luce >= LUCE_SOGLIA_NATURALE) return LUCE_NATURALE;
  if (sensi.luce >= LUCE_SOGLIA_PENOMBRA) return LUCE_PENOMBRA;
  return LUCE_OMBRA;
}

const char* nomeZonaLuce(ZonaLuce z) {
  switch (z) {
    case LUCE_OMBRA:    return "ombra";
    case LUCE_PENOMBRA: return "penombra";
    case LUCE_NATURALE: return "naturale";
    default:            return "piena";
  }
}

// L'umore scende col tempo (più in fretta di giorno, il doppio nella zona del "--") e sale secondo la zona di luce:
// di giorno guadagna con la luce, di notte col buio (tabelle UMORE_AUMENTO_GIORNO / _NOTTE).
void aggiornaUmore(float dt) {
  bool giorno = eGiorno();
  float intervallo = giorno ? UMORE_INTERVALLO_GIORNO_S : UMORE_INTERVALLO_NOTTE_S;
  float perdita = 1;                               // nella zona del "--" scende più in fretta (UMORE_PERDITA_GIORNO / _NOTTE)
  umoreAumento = 0;
  if (sensi.luceOk) {
    ZonaLuce z = zonaLuce();
    umoreAumento = giorno ? UMORE_AUMENTO_GIORNO[z] : UMORE_AUMENTO_NOTTE[z];
    perdita      = giorno ? UMORE_PERDITA_GIORNO[z] : UMORE_PERDITA_NOTTE[z];
  }
  bisogni.umore -= UMORE_DECADIMENTO / intervallo * perdita * MOLTIPLICATORE_TEMPO * dt;
  bisogni.umore += umoreAumento * dt;
  if (bisogni.umore < 0) bisogni.umore = 0;
  if (bisogni.umore > BISOGNO_MAX) bisogni.umore = BISOGNO_MAX;
}

// Una riga per il Monitor seriale: ora, giorno o notte, luce e zona, umore e quanto sta guadagnando
void stampaUmore() {
  int m = minutoDelGiorno();
  Serial.printf("ora %02d:%02d   %s (orologio %s)   luce %u (%s)   umore %.0f   guadagno %.0f punti/s   opacita %.0f%%\n",
                m / 60, m % 60, eGiorno() ? "giorno" : "notte", sensi.orologioOk ? "ok" : "non risponde",
                (unsigned)sensi.luce, sensi.luceOk ? nomeZonaLuce(zonaLuce()) : "sensore spento",
                bisogni.umore, umoreAumento, opacitaUmore() * 100);
  Serial.printf("giorno/notte %s   brillare %d   irradiare %d (raggi %.0f%%)   stella cadente %d\n",
                nomeModalitaOrario(modalitaOrario), brillare, irradiare, irradiareCrescita * 100, stellaCadenteAttiva);
}

// Opacità della stella: con umore 100 è piena (non si vede attraverso), più l'umore scende più è trasparente,
// fino a UMORE_OPACITA_MINIMA con umore 0. In mezzo cambia in modo proporzionale (umore 60 = opaca al 60%).
float opacitaUmore() {
  return UMORE_OPACITA_MINIMA + (1.0f - UMORE_OPACITA_MINIMA) * bisogni.umore / BISOGNO_MAX;
}

// Mette l'opacità nell'aspetto della stella e delle stelle piccole della costellazione (copiate prima da aspetto):
// la trasparenza vera la fa il disegno, mescolando ogni puntino con quello che c'è dietro (cielo e sfondo).
// Da malata la stella deve diventare nera e piena: l'opacità torna verso il 100% insieme alla malattia.
void applicaUmore() {
  float opacita = opacitaUmore();
  opacita += (1.0f - opacita) * malataSfumatura;
  aspetto.opacita = opacita;
  aspettoPiccola.opacita = opacita;
  aggiornaTendenzaUmore();
}

// Segno dell'indicatore secondo la zona di luce, come nello schema dei punteggi.
// Di giorno: luce piena ++, luce naturale +, penombra -, ombra --. Di notte al contrario: ombra ++ ... luce piena --.
void aggiornaTendenzaUmore() {
  if (!sensi.luceOk) { umoreTendenza = 0; return; }
  const int segnoGiorno[4] = { -2, -1, 1, 2 };     // { ombra, penombra, naturale, piena }
  int s = segnoGiorno[zonaLuce()];
  umoreTendenza = eGiorno() ? s : -s;
}
