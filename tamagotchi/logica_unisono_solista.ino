// =====================================================================
//  LOGICA UNISONO SOLISTA — l'Unisono con una stella esplosa: la stella viva suona da sola al centro
//  (la sua parte di Trioon e quella dell'altra, logica_trioon.ino) e al posto dei bracci c'è un'orbita
//  che pulsa a ogni nota (disegno_orbita_solista.ino). La stella esplosa intanto rinasce sulla sua board
//  (logica_esplosione.ino). Legge galassia (chi è esplosa) e unisonoInvitata. Non scrive niente: decide solo.
// =====================================================================

// Vero sulla board della stella viva quando nella galassia c'è una stella esplosa
bool unisonoSolista() {
  if (unisonoInvitata) return false;               // la stella esplosa non fa l'assolo: rinasce
  for (int i = 0; i < numeroGalassia; i++)
    if (galassia[i].esplosa) return true;
  return false;
}

// Una stella vicina va bene per Unisono? Due stelle esplose non possono farsi rinascere a vicenda
bool compagnaAccettabile(const StellaVicina& v) {
  return !(unisonoInvitata && v.esplosa);
}
