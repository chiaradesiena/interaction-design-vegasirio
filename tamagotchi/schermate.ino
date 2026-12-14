// =====================================================================
//  SCHERMATE — una funzione per schermata; lo switch è nel loop (tamagotchi.ino).
// =====================================================================

void schermataHome(M5Canvas& c) {
  c.fillScreen(coloreFondo);                         // nero, o rosso se la stella è malata (logica_malata.ino)
  disegnaCielo(c, orientamento, orientamentoPrecedente);
  disegnaAloneSirio(c, LARGHEZZA / 2 + (int)(dragX.valore + aspetto.spostamentoX), ALTEZZA / 2 + (int)(dragY.valore + aspetto.spostamentoY));   // l'alone di Sirio, sopra il cielo e sotto la stella (disegno_alone_sirio.ino)
  disegnaSciaVega(c);                                // la scia di Vega, dietro alla stella (disegno_scia_vega.ino)
  disegnaSciaScossa(c);                              // la scia di carica della scossa, dietro alla stella (disegno_scia_scossa.ino)
  disegnaVegaPolare(c, LARGHEZZA / 2 + (int)(dragX.valore + aspetto.spostamentoX), ALTEZZA / 2 + (int)(dragY.valore + aspetto.spostamentoY));   // stelline e archi di "stella polare", dietro a Vega (disegno_vega_polare.ino)
  disegnaVegaDisco(c, LARGHEZZA / 2 + (int)(dragX.valore + aspetto.spostamentoX), ALTEZZA / 2 + (int)(dragY.valore + aspetto.spostamentoY), true);    // "disco di polvere": metà alta dell'anello, dietro a Vega (disegno_vega_disco.ino)
  disegnaStellaCadente(c);                           // di notte, ogni tanto, una stella cadente nel cielo (disegno_stelle_cadenti.ino)
  disegnaCostellazione(c, LARGHEZZA / 2 + (int)(dragX.valore + aspetto.spostamentoX), ALTEZZA / 2 + (int)(dragY.valore + aspetto.spostamentoY), aspettoPiccola);
  disegnaCompagnaSirio(c, LARGHEZZA / 2 + (int)(dragX.valore + aspetto.spostamentoX), ALTEZZA / 2 + (int)(dragY.valore + aspetto.spostamentoY), true);    // il puntino di Sirio quando è dietro: la stella lo copre (disegno_compagna_sirio.ino)
  disegnaSfumaturaIrradiare(c, aspetto);             // IRRADIARE: luce dal basso nel colore dello stato (disegno_sfumatura_irradiare.ino)
  disegnaRaggiIrradiare(c, LARGHEZZA / 2 + (int)(dragX.valore + aspetto.spostamentoX), ALTEZZA / 2 + (int)(dragY.valore + aspetto.spostamentoY), aspetto);   // IRRADIARE: raggi dietro la stella (disegno_raggi_irradiare.ino)
  disegnaFiloOcchio(c);                              // il filo che si spezza alla fine dell'occhio dell'universo, dietro la stella (disegno_filo_occhio.ino)
  disegnaSonda(c);                                   // la sonda di Vega in volo, esce da sotto la stella (disegno_sonde.ino)
  if (occhioForma > 0) disegnaStellaOcchio(c, LARGHEZZA / 2 + (int)(dragX.valore + aspetto.spostamentoX), ALTEZZA / 2 + (int)(dragY.valore + aspetto.spostamentoY), aspetto);   // la stella che muta nell'occhio dell'universo (disegno_occhio_universo.ino)
  else disegnaStella(c, LARGHEZZA / 2 + (int)(dragX.valore + aspetto.spostamentoX), ALTEZZA / 2 + (int)(dragY.valore + aspetto.spostamentoY), aspetto);
  disegnaInvitoGioco(c, LARGHEZZA / 2 + (int)(dragX.valore + aspetto.spostamentoX), ALTEZZA / 2 + (int)(dragY.valore + aspetto.spostamentoY), aspetto);   // richiesta di gioco: i cerchi che invitano a toccare (disegno_invito_gioco.ino)
  disegnaVegaDisco(c, LARGHEZZA / 2 + (int)(dragX.valore + aspetto.spostamentoX), ALTEZZA / 2 + (int)(dragY.valore + aspetto.spostamentoY), false);   // "disco di polvere": metà bassa dell'anello, davanti a Vega (disegno_vega_disco.ino)
  disegnaCompagnaSirio(c, LARGHEZZA / 2 + (int)(dragX.valore + aspetto.spostamentoX), ALTEZZA / 2 + (int)(dragY.valore + aspetto.spostamentoY), false);   // il puntino di Sirio quando è davanti
  disegnaOndaEsplosione(c);                          // l'onda bianca quando la stella è appena sparita (disegno_esplosione.ino)
  disegnaPulsanteProva(c);                           // TEMPORANEO: pulsante di prova per far rinascere la stella (logica_prova_esplosione.ino)
  disegnaInvitoGruppo(c);                            // la scritta in basso dell'Unisono di gruppo: invito mandato, o come rientrare (disegno_invito_gruppo.ino)
}

// Gioco: il cielo, l'alone del nascondino e la stella (la logica è in logica_gioco.ino)
void schermataGioco(M5Canvas& c) {
  c.fillScreen(NERO);
  disegnaCielo(c, orientamento, orientamentoPrecedente);
  disegnaAloneSirio(c, giocoAloneX, giocoAloneY);
  if (GIOCO_TIPO == GIOCO_PERCORSO) disegnaPercorso(c);   // i punti del gioco di Vega (disegno_percorso.ino)
  disegnaStella(c, LARGHEZZA / 2 + (int)aspetto.spostamentoX, ALTEZZA / 2 + (int)aspetto.spostamentoY, aspetto);
}

// Menu delle impostazioni: mentre entra o esce si vede ancora la stella dietro, poi solo il pannello
void schermataMenu(M5Canvas& c) {
  int x0 = (int)((1.0f - menuApertura.valore) * LARGHEZZA);
  if (x0 > 0) schermataHome(c);
  disegnaMenu(c, x0);
  if (orarioApertura.valore > 0.001f) disegnaPaginaOrario(c, (int)((1.0f - orarioApertura.valore) * LARGHEZZA));   // la pagina giorno/notte scorre sopra il menu (disegno_menu_orario.ino)
  if (batteriaApertura.valore > 0.001f) disegnaBatteria(c, (int)((1.0f - batteriaApertura.valore) * LARGHEZZA));   // la pagina della batteria scorre sopra il menu
}

// Menu di sinistra (Unisono di gruppo): entra da sinistra; mentre entra o esce si vede ancora la stella dietro
void schermataMenuSinistra(M5Canvas& c) {
  int x0 = (int)((menuSinistraApertura.valore - 1.0f) * LARGHEZZA);
  if (x0 < 0) schermataHome(c);
  disegnaMenuSinistra(c, x0);
}

// Unisono: il cielo e la galassia delle stelle che si sono incontrate (la logica è in logica_unisono.ino)
void schermataUnisono(M5Canvas& c) {
  c.fillScreen(NERO);
  disegnaCielo(c, orientamento, orientamentoPrecedente);
  if (unisonoInvitata && schermataCorrente == UNISONO) { disegnaStella(c, LARGHEZZA / 2, ALTEZZA / 2, aspetto); return; }   // da esplosa nell'Unisono di coppia: solo la propria stella che rinasce (logica_esplosione.ino). UNISONO COMUNE: nel gruppo, dove entra anche da esplosa, si vede la galassia
  disegnaOndeGruppo(c);                              // Unisono di gruppo: le onde di chi suona, sotto le stelle (disegno_onde_gruppo.ino)
  disegnaGalassia(c);
}

// Animazione della nuova stella della costellazione (10 secondi). La logica (logica_animazione_costellazione.ino)
// decide cosa si vede; qui si disegna: fondo da nero a bianco e ritorno, cielo, due puntini neri col tratto, stelle.
void schermataAnimazioneCostellazione(M5Canvas& c) {
  c.fillScreen(scurisciColore(BIANCO, animBianco));
  if (animCielo) disegnaCielo(c, orientamento, orientamentoPrecedente);
  if (animPuntiAccesi) disegnaPuntiCostellazione(c, animCentroX, animCentroY, animTratto, animNuovoAcceso);
  if (animStelle) {
    int cx = LARGHEZZA / 2 + (int)(dragX.valore + aspetto.spostamentoX), cy = ALTEZZA / 2 + (int)(dragY.valore + aspetto.spostamentoY);
    disegnaCostellazione(c, cx, cy, aspettoPiccola);
    disegnaStella(c, cx, cy, aspetto);
  }
}
