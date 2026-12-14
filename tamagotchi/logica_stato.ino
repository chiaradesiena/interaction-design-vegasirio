// =====================================================================
//  LOGICA STATO — mette insieme tutto: calcola l'aspetto della stella e, a ogni fotogramma,
//  chiama gli aggiornamenti di tutti i moduli nell'ordine giusto.
// =====================================================================

// La stella "respira" piano; il colore arriva dalla salute (aggiornaColoreSalute).
// Qui, più avanti, ogni stato dell'automa sceglierà colore, punte, ritmo...
void aggiornaAspettoStella(uint32_t ora) {
  float fase = (ora % PULSAZIONE_PERIODO_MS) / (float)PULSAZIONE_PERIODO_MS;
  aspetto.colore      = rgb((uint8_t)coloreStellaRGB[0], (uint8_t)coloreStellaRGB[1], (uint8_t)coloreStellaRGB[2]);
  aspetto.raggio      = STELLA_RAGGIO * STELLA_SCALA * (1 + PULSAZIONE_AMPIEZZA * sinf(2 * PI * fase)) * scalaCarezza.valore;   // STELLA_SCALA: grandezza propria di ogni stella
  aspetto.buco = bucoCorrente;
  aspetto.luminosita = luminositaStella;
  aspetto.spostamentoX = tremolioX;
  aspetto.spostamentoY = tremolioY;
  aspetto.numeroPunte = STELLA_NUMERO_PUNTE;
  aspetto.vita        = STELLA_VITA;
  aspetto.affilatura  = STELLA_AFFILATURA;
  aspetto.rotazione   = fmodf(ora / 1000.0f * STELLA_ROTAZIONE_GRADI_S, 360);
  aspetto.opacita = 1;                               // piena; la cambia l'umore (applicaUmore in logica_umore.ino)
  aspetto.giroVerticale = 0;                        // di fronte; lo cambia solo l'animazione di Vega (logica_vega.ino)
}

void aggiornaStato() {
  uint32_t ora = millis();
  float dt = (ora - ultimoAggiornamento) / 1000.0;   // secondi dall'ultimo fotogramma
  ultimoAggiornamento = ora;
  if (dt > 0.1) dt = 0.1;                            // evita salti se un fotogramma tarda
  aggiornaSuonoEsplosione(ora);                      // i suoni dell'esplosione vanno avanti in ogni schermata (logica_suono_esplosione.ino)
  aggiornaCieloOcchio(ora);                          // il cielo che trema, cade e ritorna con l'occhio dell'universo, in ogni schermata (logica_cielo_occhio.ino)
  controllaInizioUnisonoGruppo(ora);                 // UNISONO COMUNE: in una sessione con altre creature si entra nella galassia da qualsiasi schermata (logica_unisono_gruppo.ino)
  annullaRichiestaInUnisono(ora);                    // Unisono ha la precedenza sul gioco (logica_gioco.ino)
  if (schermataCorrente == ANIMAZIONE_COSTELLAZIONE) { aggiornaAnimazioneCostellazione(ora, dt); return; }   // tutto il resto aspetta
  if (schermataCorrente == UNISONO) { aggiornaUnisono(ora, dt); return; }   // anche durante Unisono
  if (schermataCorrente == UNISONO_GRUPPO) { aggiornaUnisonoGruppo(ora, dt); return; }   // Unisono di gruppo (logica_unisono_gruppo.ino)
  if (schermataCorrente == GIOCO) { aggiornaGioco(ora, dt); return; }   // durante il gioco il resto aspetta (logica_gioco.ino)
  aggiornaMenuSinistra(ora, dt);                     // menu di sinistra, Unisono di gruppo (logica_menu_sinistra.ino)
  aggiornaMenu(ora, dt);                             // prima di tutto: col menu aperto i tocchi non arrivano alla stella
  aggiornaInvitoGruppo();                            // UNISONO COMUNE: un tocco sulla stella rientra nel gruppo lasciato (logica_invito_gruppo.ino); prima dell'uscita, così il tocco che esce non fa rientrare
  controllaUscitaGruppoHome(ora);                    // due tocchi sulla stella: si esce dall'Unisono di gruppo (logica_uscita_gruppo.ino)
  aggiornaOrientamento(dt);
  aggiornaDragStella(dt);
  aggiornaRespiroCielo(ora);
  aggiornaCarezza(ora, dt);
  fermaReazioniSirio();                              // durante l'animazione di Sirio la carezza non fa crescere la stella (logica_sirio.ino)
  fermaReazioniVega();                               // durante "stella polare" carezza e voce non cambiano Vega (logica_vega_polare.ino)
  fermaReazioniEsplosione();                         // da esplosa i tocchi e la voce non fanno niente (logica_esplosione.ino)
  fermaReazioniGioco();                              // mentre chiede di giocare il dito non la accarezza (logica_gioco.ino)
  aggiornaNutrimento(dt);
  aggiornaSocialita(ora, dt);
  aggiornaEnergia(ora, dt);
  aggiornaUmore(dt);                                 // luce di giorno, buio di notte (logica_umore.ino)
  aggiornaBrillare();                                // di notte con umore basso: ha bisogno di buio (logica_brillare.ino)
  aggiornaIrradiare(dt);                             // di notte, al buio, con umore alto: raggi dietro la stella (logica_irradiare.ino)
  aggiornaStelleCadenti(ora, dt);                    // di notte, ogni tanto, una stella cadente (logica_stelle_cadenti.ino)
  bloccaBisogniSirio();                              // durante l'animazione di Sirio i bisogni restano fermi (logica_sirio.ino)
  bloccaBisogniVega();                               // durante "stella polare" nutrimento ed energia fermi, socialità sale solo parlando (logica_vega_polare.ino)
  bloccaBisogniEsplosione();                         // da esplosa i bisogni restano fermi (logica_esplosione.ino)
  aggiornaSalute();
  aggiornaCostellazione(ora, dt);
  controllaIncontroUnisono(ora);
  aggiornaLampeggio(ora);
  aggiornaMalata(ora, dt);                           // stato malata: fondo rosso, lampeggio affannoso, cielo rosso scuro (logica_malata.ino)
  aggiornaEsplosione(ora, dt);                       // salute a 0 per un minuto: la stella esplode (logica_esplosione.ino)
  controllaPulsanteProva(ora);                       // TEMPORANEO: pulsante di prova per far rinascere la stella (logica_prova_esplosione.ino)
  controllaProvaOcchio(ora);                         // TEMPORANEO: tasto di prova dell'occhio dell'universo nel menu (logica_prova_occhio.ino)
  aggiornaBuco(dt);
  aggiornaColoreSalute(ora);
  if (!esplosioneInCorso() && !occhioAttivo) aggiornaSuonoNutrimento(ora);   // da esplosa (logica_esplosione.ino) e durante l'occhio dell'universo niente richiamo della fame
  aggiornaMelodiaPieno(ora);
  aggiornaSuonoCarezza(ora);
  aggiornaFesta(ora);
  aggiornaRichiesta(ora, dt);                        // la stella chiede di giocare (logica_gioco.ino)
  aggiornaVega(ora, dt);                             // stato proprio di Vega: giro come una trottola e scivolata (logica_vega.ino)
  aggiornaSirio(ora, dt);                            // stato proprio di Sirio: le sue animazioni (logica_sirio.ino)
  aggiornaOcchioUniverso(ora, dt);                   // easter egg: la stella diventa l'occhio dell'universo (logica_occhio_universo.ino)
  aggiornaSonde(ora, dt);                            // easter egg: costellazione completa, Vega lancia sonde (logica_sonde.ino)
  aggiornaAttivita(dt);
  aggiornaMovimento(ora);
  aggiornaScossa(dt);                                // risposta visiva allo scuotimento (logica_scossa.ino)
  aggiornaAscolto(dt);
  aggiornaAspettoStella(ora);
  applicaMovimento();
  applicaAscolto();
  aggiornaCerchioCostellazione(ora, dt);
  aggiornaZoomCostellazione(dt);                     // più stelle = scena più piccola (logica_costellazione.ino)
  applicaCostellazione();
  applicaVega();
  applicaSirio();
  applicaUmore();                                    // umore basso: la stella sbiadisce verso il nero (logica_umore.ino)
  applicaZoomCostellazione();                       // anche la stella principale rimpicciolisce con la scena
  applicaScossa();                                   // scossa: la stella si sposta col rimbalzo (logica_scossa.ino)
  applicaGioco();                                    // richiesta di gioco: la stella si avvicina (logica_gioco.ino)
  applicaOcchioUniverso();                           // occhio dell'universo: blu-viola, ferma al centro (logica_occhio_universo.ino)
  applicaMalata();                                   // da malata la stella diventa nera (logica_malata.ino)
  applicaEsplosione();                               // durante l'esplosione ogni raggio lampeggia per conto suo (logica_esplosione.ino)
  aggiornaSciaVega(ora, dt);                         // dopo tutto il resto: la scia nasce dove la stella è davvero (logica_vega.ino)
  aggiornaSciaScossa(dt);                            // scia di carica della scossa (logica_scossa.ino)
  salvaStato(ora);
  suonoInCorso = suonoNotaCorrente >= 0 || pienoNotaCorrente >= 0 || festaNotaCorrente >= 0 || sirioNotaCorrente >= 0
                 || suonoEsplosioneInCorso();     // il microfono aspetta finché c'è un suono
}
