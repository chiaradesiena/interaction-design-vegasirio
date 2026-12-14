// =====================================================================
//  LOGICA USCITA COPPIA — durante la galassia dell'Unisono di coppia una stella può uscire con due tocchi
//  veloci al centro dello schermo. L'altra stella continua da sola. Una stella che sta rinascendo
//  (unisonoInvitata) non può uscire: rinasce e basta.
//  Legge sensi (tocco breve); scrive unisonoFase, unisonoFineMs e schermataCorrente. Non disegna.
// =====================================================================

uint32_t uscitaCoppiaPrimoToccoMs = 0;     // quando c'è stato il primo dei due tocchi (0 = nessuno in attesa del secondo)

// Due tocchi brevi al centro dello schermo entro USCITA_COPPIA_DOPPIO_TOCCO_MS
bool doppioToccoAlCentro(uint32_t ora) {
  if (!sensi.cliccato) return false;
  if (!toccoDentroCerchio(sensi.toccoX, sensi.toccoY, LARGHEZZA / 2, ALTEZZA / 2, USCITA_COPPIA_RAGGIO_PX)) { uscitaCoppiaPrimoToccoMs = 0; return false; }
  if (uscitaCoppiaPrimoToccoMs != 0 && ora - uscitaCoppiaPrimoToccoMs <= USCITA_COPPIA_DOPPIO_TOCCO_MS) { uscitaCoppiaPrimoToccoMs = 0; return true; }
  uscitaCoppiaPrimoToccoMs = ora == 0 ? 1 : ora;
  return false;
}

// Esce dall'Unisono di coppia: la musica si ferma e si torna alla schermata normale.
// Come in fineUnisono, parte la pausa dopo Unisono, ma la socialità non cambia: non è arrivata alla fine
void esciDaUnisonoCoppia(uint32_t ora) {
  fermaSong();
  unisonoFase = UNISONO_NO;
  unisonoFineMs = ora == 0 ? 1 : ora;
  ripristinaVolumiOrchestra();
  schermataCorrente = HOME;
  Serial.println("unisono: uscita con doppio tocco");
}

// Ogni fotogramma durante Unisono (la chiama aggiornaUnisono). Vale solo durante la galassia e non da esplosa.
// Ritorna true se la stella è appena uscita
bool controllaUscitaUnisonoCoppia(uint32_t ora) {
  if (unisonoFase != UNISONO_ANIMAZIONE || unisonoInvitata) { uscitaCoppiaPrimoToccoMs = 0; return false; }
  if (!doppioToccoAlCentro(ora)) return false;
  esciDaUnisonoCoppia(ora);
  return true;
}
