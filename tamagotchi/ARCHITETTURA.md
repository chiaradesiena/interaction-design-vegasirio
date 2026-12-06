# Architettura di `tamagotchi/` (mappa per Claude)

Leggi questa mappa prima di cercare nel codice: dice in quali 2–3 file mettere le mani.
Va aggiornata quando si aggiunge, toglie o rinomina un file, una schermata o un punto di aggancio.

## Come gira

`tamagotchi.ino`: `setup()` carica la memoria (`caricaStato`, `caricaMalata`, `caricaEsplosione`, `caricaStile`), calibra e avvia la radio.
Ogni giro di `loop()`: **LEGGI** `leggiSensori()` + `aggiornaRadio()` → **AGGIORNA** `aggiornaStato()` → **DISEGNA** `switch (schermataCorrente)` → `tela.pushSprite`. Poi la diagnostica: le righe al secondo sul Monitor seriale, nel `loop` stesso.
`tamagotchi.ino`: `setup()` carica la memoria (`caricaStato`, `caricaMalata`, `caricaStile`), calibra e avvia la radio.
Ogni giro di `loop()`: **LEGGI** `leggiSensori()` + `aggiornaRadio()` + `aggiornaRadioGruppo()` → **AGGIORNA** `aggiornaStato()` → **DISEGNA** `switch (schermataCorrente)` → `tela.pushSprite`. Poi la diagnostica: le righe al secondo sul Monitor seriale, nel `loop` stesso.

Gli `.ino` sono uniti in ordine alfabetico dopo `tamagotchi.ino`. I tipi stanno in `tipi.h`, le costanti nei `config_*.h`, le variabili condivise in `dati.h`: tutti inclusi in cima a `tamagotchi.ino`.

## Punti di aggancio (dove si collega una cosa nuova)

| Cosa | Dove |
|---|---|
| Aggiornamento a ogni fotogramma | `aggiornaStato()` in `logica_stato.ino`: elenco di chiamate **in ordine**. Prima tutti gli `aggiornaX` (calcolano), poi `aggiornaAspettoStella` (riparte dai valori di base), poi gli `applicaX` (ritoccano `aspetto`: movimento, ascolto, costellazione, Vega, Sirio, zoom, malata, esplosione). Un effetto nuovo sulla stella = `aggiornaX` prima di `aggiornaAspettoStella` + `applicaX` dopo. Con `ANIMAZIONE_COSTELLAZIONE` o `UNISONO` gira solo quel modulo. |
| Aggiornamento a ogni fotogramma | `aggiornaStato()` in `logica_stato.ino`: elenco di chiamate **in ordine**. Prima tutti gli `aggiornaX` (calcolano), poi `aggiornaAspettoStella` (riparte dai valori di base), poi gli `applicaX` (ritoccano `aspetto`: movimento, ascolto, costellazione, Vega, Sirio, umore, zoom, malata). Un effetto nuovo sulla stella = `aggiornaX` prima di `aggiornaAspettoStella` + `applicaX` dopo. Con `ANIMAZIONE_COSTELLAZIONE`, `UNISONO` o `UNISONO_GRUPPO` gira solo quel modulo. |
| Aspetto base della stella | `aggiornaAspettoStella()` in `logica_stato.ino`: colore dalla salute, pulsazione, buco, lampeggio, tremolio, punte/vita/affilatura da config |
| Cosa si disegna | `schermate.ino`: una funzione per schermata. Lo `switch` è nel `loop`, l'`enum Schermata` in `tipi.h` (`HOME, ANIMAZIONE_COSTELLAZIONE, MENU, UNISONO, MENU_SINISTRA, UNISONO_GRUPPO`; `UNISONO_GRUPPO` riusa `schermataUnisono`) |
| Chi cambia schermata | `logica_menu.ino` (MENU), `logica_menu_sinistra.ino` (MENU_SINISTRA), `logica_animazione_costellazione.ino`, `logica_unisono.ino`, `logica_unisono_gruppo.ino` (UNISONO_GRUPPO) |
| Comportamento diverso fra Sirio e Vega | enum `Tipo*` in `tipi.h` + costante `*_TIPO` in `config_sirio.h` / `config_vega.h` + `if`/`switch` sul tipo nel modulo |
| Memoria permanente | `logica_memoria.ino` (oggetto `memoria`, `Preferences`, spazio "stella"). Chiavi: `bisogni` (tutta la struct `Bisogni` in blocco), `malata`, `esplosa`, `stile`, `cost_stelle`, `cost_ultima` |
| Hardware | solo `sensori.ino` (scrive `Sensi sensi`; `suona`, `suonaSuCanale`, `impostaVolume*`) e `radio.ino` (ESP-NOW). Eccezioni rimaste: `setup()` chiama `CoreS3.Speaker.setVolume` |
| Memoria permanente | `logica_memoria.ino` (oggetto `memoria`, `Preferences`, spazio "stella"). Chiavi: `bisogni` (tutta la struct `Bisogni` in blocco), `malata`, `stile`, `cost_stelle`, `cost_ultima` |
| Hardware | solo `sensori.ino` (scrive `Sensi sensi`; `suona`, `suonaSuCanale`, `impostaVolume*`) e `radio.ino` (ESP-NOW; i pacchetti del gruppo passano da `riceviMessaggioUnisono` a `riceviPacchettoGruppo`). Eccezioni rimaste: `setup()` chiama `CoreS3.Speaker.setVolume` |

## Dati condivisi principali

- `Sensi sensi` (`tipi.h`): giroscopio, tocco/swipe/clic, `volumeVoce`, `scossa`, orologio, batteria. Lo scrive `sensori.ino`; il menu ci spegne i tocchi quando è aperto.
- `Bisogni bisogni` (`tipi.h`): `nutrimento, socialita, energia, umore, salute` (0–100). La scrive `logica_bisogni.ino`; `salute` è la media dei **4** bisogni. `umore` lo scrive `logica_umore.ino` (parte da `BISOGNO_MAX`). **Non aggiungere campi a `Bisogni`**: si salva in blocco con `putBytes` e, se cambia la dimensione, i valori già salvati sulla board non si caricano più. Per un valore nuovo da ricordare usa una chiave di memoria a parte.
- `AspettoStella aspetto` (`tipi.h`): colore, raggio, punte, vita, affilatura, rotazione, spostamento, buco, luminosità, passo griglia, giro verticale, opacità (trasparenza: `disegno_stella.ino` non copre il cielo e mescola ogni puntino con quello che ha dietro; raggi e costellazione usano `coloreConOpacita`). La scrive la logica, la legge solo il disegno. Uno stato nuovo cambia questi numeri; un campo nuovo si aggiunge solo se serve un effetto grafico che oggi non c'è (e allora va letto in `disegno_stella.ino` e `disegno_raggi.ino`).
- `schermataCorrente`, `stileStella`, `festaAttiva`, `malata`, `statoProprio`, `costellazioneStelle`, `carezzando`/`tempoContinuoS`, `voceAttiva`, `scossaRecente`, `dragX/dragY`: in `dati.h`.
- Unisono di gruppo: `gruppoFase` (`GRUPPO_LIBERO / RACCOLTA / IN_CORSO`), `gruppoSonoOrigine`, `gruppoSessione`, `gruppoInizioMusicaMs`, `gruppoRiposoFinoMs`, `gruppoAppenaFinito` in `dati.h`; le scrive solo `radio_gruppo.ino`. Le sue variabili interne (tabelle delle stelle, aspetto, coda) non si vedono dai file che vengono prima in ordine alfabetico: si leggono con `idsNelGruppo`, `stelleNelGruppo`, `aspettoStellaGruppo`, `mioIdGruppo`, `passoGruppo`, `residuoGruppoMs`, `invitoGruppoInArrivo`.

## Moduli

| File | Cosa fa | Legge → Scrive |
|---|---|---|
| `sensori.ino` | IMU, tocco, microfono, altoparlante, orologio, batteria, luce ambiente (`avviaSensoreLuce` in `setup()`, `sensi.luce`). All'accensione, se l'orologio è indietro, gli dà l'ora in cui il computer ha compilato lo sketch (`regolaOrologioDalComputer`, `OROLOGIO_REGOLA_DAL_COMPUTER`): così l'orologio ha l'ora vera | hardware → `sensi` |
| `radio.ino` | ESP-NOW: chiamate di Unisono, elenco stelle vicine | radio, `aspetto.colore` → `stelleVicine` |
| `logica_orientamento.ino` | cielo che ruota, molle (`aggiornaMolla`), drag, respiro del cielo | `sensi` → `orientamento`, `dragX/Y` |
| `logica_bisogni.ino` | nutrimento, socialità, energia, salute, colore della salute, buco, lampeggio | `sensi`, carezza → `bisogni`, `coloreStellaRGB`, `bucoCorrente`, `luminositaStella` |
| `logica_memoria.ino` | salva e riprende i bisogni, reset | `bisogni` ↔ memoria |
| `logica_umore.ino` | giorno e notte (`eGiorno`, `minutoDelGiorno`; orari `GIORNO_*`; forzati con `modalitaOrario` dalla pagina giorno/notte), 4 zone di luce (`zonaLuce`, `ZonaLuce` in `tipi.h`, soglie `LUCE_SOGLIA_*`), `aggiornaUmore`: scende col tempo (più in fretta di giorno, il doppio nella zona del "--": `UMORE_PERDITA_*`), sale secondo la zona (`UMORE_AUMENTO_GIORNO` / `_NOTTE`); riga `stampaUmore` nel Monitor seriale. `applicaUmore` (dopo `applicaSirio`, prima di `applicaMalata`): mette `aspetto.opacita` e `aspettoPiccola.opacita` (costellazione) da 100% a `UMORE_OPACITA_MINIMA` secondo l'umore (verso il 100% da malata); `umoreTendenza` (in `dati.h`) = segno della zona di luce per l'indicatore (++ + - --) | `sensi.orologioS`, `sensi.luce` → `bisogni.umore`, `aspetto.colore` |
| `logica_brillare.ino` | stato BRILLARE: di notte con umore sotto `BRILLARE_SOGLIA_ENTRATA` (bisogno di buio), esce sopra `BRILLARE_SOGLIA_USCITA` o di giorno. Per ora solo logica e Monitor seriale | umore, giorno/notte → `brillare` |
| `logica_irradiare.ino` / `disegno_raggi_irradiare.ino` | stato IRRADIARE: di notte, in ombra, umore sopra `IRRADIARE_SOGLIA_UMORE` (non da malata o esplosa): raggi larghi a puntini dietro ogni punta, ruotano con la stella, crescono in `IRRADIARE_COMPARSA_S`. Si disegnano in `schermataHome` subito prima di `disegnaStella` | umore, zona di luce, giorno/notte → `irradiare`, `irradiareCrescita` (in `dati.h`) |
| `logica_stelle_cadenti.ino` / `disegno_stelle_cadenti.ino` | di notte una stella cadente ogni `STELLE_CADENTI_ATTESA_MIN_S`–`_MAX_S` secondi, in diagonale, sopra il cielo e sotto la stella | giorno/notte → `stellaCadente*` (in `dati.h`) |
| `logica_menu_orario.ino` / `disegno_menu_orario.ino` | pagina giorno/notte fra menu e batteria: il tasto cambia auto → giorno → notte (`modalitaOrario`, non si salva) | `sensi` → `modalitaOrario`, `orarioApertura` |
| `logica_carezza.ino` | carezza, crescita (`CRESCITA_TIPO`), tremolio | `sensi` → `carezzando`, `scalaCarezza`, `tremolio*` |
| `logica_ascolto.ino` | reazione alla voce (`ASCOLTO_TIPO`) | `voceAttiva` → `aspetto` |
| `logica_movimento.ino` | statica con energia bassa, orbite (`ORBITA_TIPO`), festa al 100% di energia (`FESTA_TIPO`) | `bisogni.energia`, `sensi.scossa` → `attivita`, `festaAttiva`, `aspetto` |
| `logica_suoni.ino` | richiamo della fame, melodia del pieno, battito della carezza | bisogni, carezza → `suona()` |
| `logica_stile.ino` | versione della stella con lo swipe verticale | `sensi.swipe` → `stileStella` (+ memoria) |
| `logica_malata.ino` | stato MALATA: entrata, lampeggio affannoso, guarigione nel bianco | `bisogni.salute` → `malata`, `coloreFondo`, colori del cielo, `aspetto` |
| `logica_esplosione.ino` | stato ESPLOSIONE: salute a 0 per `ESPLOSIONE_ATTESA_S`, poi raggi che lampeggiano a caso e spariscono 2-3 alla volta, poi lampo bianco (onda dal centro in `disegno_esplosione.ino`, bianco pieno con `coloreFondo` e cielo) e resta solo lo sfondo nero col cielo (`cieloNeroEsplosione` copre il rosso della malata). Rinascita: da `ESPLOSIONE_SPARITA` mette `unisonoInvitata` (Unisono la accetta anche da malata; nella galassia il suo posto resta vuoto perché `aspetto.luminosita` è 0); quando parte la musica di Unisono `aggiornaUnisono` chiama `rinasciInUnisono` (durata = `durataBranoUnisono()` in `logica_trioon.ino`); `iniziaRinascita` mette i bisogni a `ESPLOSIONE_RINASCITA_BISOGNI`, finisce la malattia senza passaggio, costellazione a 1, poi `ESPLOSIONE_RINASCITA`: nucleo che ricresce (`nucleoEsplosioneScala`) e raggi che tornano 2-3 alla volta, finendo con la musica. Durante Unisono sulla board esplosa gira `aggiornaEsplosioneInUnisono` e `schermataUnisono` disegna solo la propria stella; niente musica (`aggiornaOrchestra`). `rinasciDopoUnisono` (tempi brevi) resta per il pulsante di prova e come riserva in `fineUnisono` (`FaseEsplosione` in `tipi.h`, `faseEsplosione` e `esplosioneOndaPx` in `dati.h`). Da esplosa `fermaReazioniEsplosione()` spegne carezza e voce, `bloccaBisogniEsplosione()` tiene fermi i bisogni, niente richiamo della fame, stelle piccole nascoste; chiave di memoria `esplosa`. Durante l'esplosione la propria stella si disegna sempre a raggi: `disegno_stella.ino` chiama `esplosioneInCorso()`, `disegno_raggi.ino` salta i raggi e il nucleo spenti (`raggioEsplosioneVisibile`, `nucleoEsplosioneVisibile`) | `bisogni.salute` → `faseEsplosione`, raggi accesi, `aspetto.luminosita` |
| `logica_suono_esplosione.ino` | suoni dell'esplosione (`esplosione_sirio.h` / `esplosione_vega.h`, inclusi da `config.h` secondo `personaggio.h`), suonati a tempo come Trioon: `suonoEsplosioneCarica` (in `iniziaEsplosione`, ferma l'altoparlante e alza il volume a `ESPLOSIONE_SUONO_VOLUME`), `suonoEsplosioneFragore` (inizio di `ESPLOSIONE_SPEGNIMENTO`), `suonoEsplosioneScintilla` (in `spegniGruppoRaggi`, variante = spariti × 7 / totali, canale 7), `suonoEsplosioneColpoFinale` (inizio di `ESPLOSIONE_LAMPO_BIANCO`, ferma il fragore; continua dentro `ESPLOSIONE_SPARITA`). `aggiornaSuonoEsplosione` è in cima ad `aggiornaStato` (gira in ogni schermata). Finché suona: `altriSuoniBloccati()` fa rifiutare a `sensori.ino` ogni altro suono e ogni cambio di volume, `suonoInCorso` tiene spento il microfono, `unisonoInvitata` resta falso. Alla fine canali a 255 e volume generale = `volumeCorrente` | fasi dell'esplosione → `suonaOndaSuCanale`, `impostaVolume*`, `fermaAltoparlante` |
| `logica_prova_esplosione.ino` | **TEMPORANEO** per le prove: con `ESPLOSIONE_PULSANTE_PROVA` (config di Sirio/Vega) da esplosa un cerchio al centro (`disegnaPulsanteProva` in `disegno_esplosione.ino`) fa rinascere la stella con `rinasciDopoUnisono` | `sensi` (clic) → rinascita |
| `logica_vega.ino` | stato proprio di Vega (`STATO_PROPRIO_TIPO`): trottola, scivolata, scia | bisogni, festa, carezza → `statoProprio`, `vega*`, `scia*`, `aspetto` |
| `logica_sirio.ino` | stato proprio di Sirio (`PROPRIO_SIRIO`): due animazioni scelte a caso (`AnimazioneSirio` in `tipi.h`). "Si guarda intorno" (molle `sirioX/Y`), sballottata con la scossa; "illumina lo schermo" (fasi a tempo, starnuto con `suona()`, alone; con la carezza, catturata in `fermaReazioniSirio()` prima di spegnerla, piccoli suoni e alone al 90%). Durante l'animazione `sirioOccupato()` blocca Unisono e costellazione, `bloccaBisogniSirio()` tiene fermi i bisogni, `fermaReazioniSirio()` spegne crescita/tremolio/battito della carezza e pallino della voce. Variabili interne in testa al file | bisogni, carezza, scossa, voce, `movimentoX/Y` → `statoProprio`, `bisogni` (li rimette com'erano), `aspetto`, `aloneSirio*` |
| `logica_sirio_compagna.ino` / `disegno_compagna_sirio.ino` | terza animazione dello stato proprio di Sirio (`SIRIO_COMPAGNA`, scelta in `iniziaSirio` con `SIRIO_PROBABILITA_COMPAGNA`): "Sirio e la sua compagna", 4 parti a tempo (`SIRIO_COMPAGNA_DURATE_S`), senza suoni. Una nana bianca rotonda a puntini (`disegnaStella` con un `AspettoStella` proprio: `vita` 1, `passoGriglia` = `SIRIO_COMPAGNA_PASSO_GRIGLIA`, quindi a puntini anche se Sirio è a raggi) gira su un'orbita ovale come un pianeta (Keplero: veloce vicino, lento lontano), vista di traverso: `compagnaSirioDietro` decide se `schermataHome` la disegna prima o dopo Sirio. Con la voce gira più veloce e negli ultimi `SIRIO_COMPAGNA_ARRIVO_S` si regola per arrivare dietro Sirio in tempo. Sirio ondeggia dalla parte opposta (`applicaCompagnaSirio`, chiamata da `applicaSirio`). Variabili condivise `compagnaSirio*` in `dati.h` | orologio, `voceAttiva`, `sirioInizioMs`, `sirioVerso` → `compagnaSirio*`, `aspetto.spostamento*` |
| `logica_costellazione.ino` | nuova stella con salute al 100%, cerchio, zoom; le stelle piccole si nascondono (`costellazioneVisibile`) durante la festa e le animazioni dello stato proprio di Vega e Sirio | `bisogni`, orologio → `costellazioneStelle` (+ memoria), `aspettoPiccola` |
| `logica_animazione_costellazione.ino` | i 10 s dell'animazione della stella nuova | → `anim*`, `aspetto`, `schermataCorrente` |
| `logica_unisono.ino` | incontro, attesa, galassia, fine (socialità al 100%; poi `rinasciDopoUnisono` se la stella era esplosa) | `stelleVicine`, `bisogni` → `galassia`, `aspettoUnisono`, `schermataCorrente` |
| `logica_unisono_solista.ino` / `disegno_orbita_solista.ino` | assolo di Unisono quando la compagna è esplosa (campo `esplosa` nel messaggio radio, versione 3): `unisonoSolista()` sceglie l'orbita al posto di bracci/luce/altre stelle in `disegnaGalassia`, e in `aggiornaTrioon` la stella suona anche la parte dell'altra; `compagnaAccettabile()` impedisce Unisono fra due esplose | `galassia[i].esplosa`, `unisonoInvitata` → orbita, musica |
| `logica_orchestra.ino` / `logica_trioon.ino` | musica di Unisono (`MUSICA_TIPO`: ritmo / Trioon I; partenza comune con `startSong()`) | galassia → `suona*`, luci delle stelle |
| `logica_menu.ino` | menu (volume, numero di stelle); con gli swipe a sinistra: pagina giorno/notte (`orarioAperto`), poi pagina della batteria | `sensi` → `menu*`, `volumeLivello`, `schermataCorrente` |
| `radio_gruppo.ino` | Unisono di gruppo, radio e orologio comune (da `riferimenti/TestSincronia`): invito, accettazione, raccolta fino a `GRUPPO_MINIMO`, SYNC con inoltro ed elezione dell'origine, fine e riposo, uscita (`esciDalGruppo`), comandi seriali `invita`/`accetta`/`gruppo` | pacchetti radio → `gruppo*` |
| `logica_menu_sinistra.ino` | menu di sinistra (swipe verso destra) col tasto "invito" | `sensi` → `menuSinistra*`, `schermataCorrente`, `invitaGruppo()` |
| `logica_invito_gruppo.ino` | "Accettare l'invito?" in basso; un tocco sulla stella accetta | `sensi`, invito → `accettaInvitoGruppo()` |
| `logica_uscita_gruppo.ino` | doppio tocco sulla stella (in attesa o nella galassia) = uscire dal gruppo | `sensi` → `esciDalGruppo()` |
| `logica_unisono_gruppo.ino` | entrata nella galassia quando il gruppo parte, stelle del gruppo sui bracci, fine (socialità al 100% se arrivata alla fine) | `gruppoFase`, stelle del gruppo → `galassia`, `schermataCorrente`, `bisogni.socialita` |
| `radio_testsincronia.ino` | ponte verso le board con `riferimenti/TestSincronia` (altra firma, `PONTE_*`): chi tiene l'orologio manda anche SYNC/FINE nel loro formato (`SyncTest`, `FineTest` in `tipi.h`), tutte le stelle del gruppo mandano anche `AnnuncioTest` (specie 1); gli annunci delle board TestSincronia (specie 0) finiscono nelle tabelle del gruppo con `AspettoGruppo.test`, così contano per `GRUPPO_MINIMO` e nella melodia ma non nell'elezione dell'origine. Agganci: `riceviPacchettoTest` (radio.ino), `aggiornaPonteTest` (fine di `aggiornaRadioGruppo`), `allineaInizioAlleBattute` (`iniziaMusicaGruppo`: la musica parte a battute intere dall'invito), `inviaFineTest` (`inviaFineGruppo`) | annunci TestSincronia, `gruppo*` → tabelle del gruppo, pacchetti TestSincronia |
| `logica_melodia_frigia.ino` | melodia in Do frigio (`MELODIA_FRIGIA`), dall'orologio comune; ogni nota va a una board estratta a sorte (`turnoEstratto`: stessa estrazione su tutte, da numero del gruppo e numero della nota); le note delle board TestSincronia le suona la stella che tiene l'orologio (`suonoPerLaBoardTest`). Melodia da "Aurora" (Alva Noto & Ryuichi Sakamoto, *Insen*, 2005): 64 ottavi = 8 battute, 3 giri = `GRUPPO_DURATA_S` 64 s | `passoGruppo()`, `idsNelGruppo()` → `suonaOndaSuCanale`, luci delle stelle |
| `logica_glitch_gruppo.ino` | glitch di sottofondo dell'Unisono di gruppo (`GLITCH_RITMO`, ritmo di "Aurora"), sul canale `GLITCH_CANALE` (7) per non interrompere la melodia: Vega i passi pari, Sirio i dispari, una sola a turno fra stelle dello stesso tipo (in ordine di id), buco se quel tipo manca, tutto se la stella è sola; le board TestSincronia non suonano. Agganci in `logica_unisono_gruppo.ino`: `iniziaGlitchGruppo`, `aggiornaGlitchGruppo`, `fineGlitchGruppo` (rimette il canale a volume pieno) | `passoGruppo()`, `idsNelGruppo()`, `aspettoStellaGruppo().sirio` → `suonaOndaSuCanale` |
| `disegno_puntino_test.ino` | una board TestSincronia nella galassia: puntino luminoso (`galassia[i].puntino`, `PUNTINO_TEST_*`) che si accende quando suona la sua nota | `galassiaX/Y`, `galassia[i].luce` |
| `logica_stato.ino` | ordine degli aggiornamenti e aspetto base | tutto → `aspetto` |
| `disegno_cielo.ino` | punti del cielo e scie | `orientamento`, `cielo` |
| `disegno_stella.ino` / `disegno_raggi.ino` | stella halftone / versione a raggi | `aspetto` |
| `disegno_costellazione.ino`, `disegno_galassia.ino`, `disegno_menu.ino`, `disegno_batteria.ino`, `disegno_scia_vega.ino`, `disegno_esplosione.ino` (onda bianca, sopra a tutto), `disegno_alone_sirio.ino` (luce sfumata a cerchi pieni, sopra il cielo e sotto la stella) | disegno delle rispettive parti | i dati del modulo logico corrispondente |
| `disegno_costellazione.ino`, `disegno_galassia.ino`, `disegno_menu.ino`, `disegno_batteria.ino`, `disegno_scia_vega.ino`, `disegno_menu_sinistra.ino`, `disegno_indicatore_umore.ino` ("umore 87% +" in alto a sinistra nella HOME, si spegne con `UMORE_INDICATORE`), `disegno_invito_gruppo.ino`, `disegno_alone_sirio.ino` (luce sfumata a cerchi pieni, sopra il cielo e sotto la stella) | disegno delle rispettive parti | i dati del modulo logico corrispondente |
| `schermate.ino` | compone le schermate | — |

## Configurazione (dove sta un numero)

| File | Temi |
|---|---|
| `personaggio.h` | quale stella caricare (una riga) |
| `config.h` | include tutti i config nell'ordine giusto; niente da tarare |
| `config_sirio.h`, `config_vega.h` | tutto ciò che è diverso fra le due stelle: `*_TIPO`, punte, scala, colori, note, costellazione, bisogni iniziali |
| `config_cielo.h` | schermo, punti del cielo, giroscopio, `SEGNO_ASSE_*`, elasticità, respiro, drag, conversioni, stelle cadenti (`STELLE_CADENTI_*`) |
| `config_stella.h` | forma halftone, pulsazione, rotazione, stili con lo swipe, raggi (`RAGGI_SIRIO`, `RAGGI_VEGA`), buco |
| `config_bisogni.h` | soglie della salute, nutrimento, socialità, microfono, carezza e crescita, memoria, energia, orari del giorno e della notte (`GIORNO_*`), soglie di BRILLARE (`BRILLARE_*`), zone di luce (`LUCE_*`), umore (`UMORE_*`) (`MOLTIPLICATORE_TEMPO` è nei config di Sirio e Vega) |
| `config_stati.h` | ascolto, movimento/orbite, festa, stato proprio (Vega, Sirio), malata, esplosione (il passo dello spegnimento dei raggi è in `config_sirio.h`/`config_vega.h`) |
| `config_suoni.h` | richiamo, battito, melodia del pieno, suono della festa, volume dell'esplosione (`ESPLOSIONE_SUONO_VOLUME`) |
| `config_menu.h` | menu, pagina giorno/notte (`ORARIO_*`), pagina della batteria, livelli del volume, menu di sinistra (`MENU_INVITO_*`) |
| `config_costellazione.h` | costellazione, cerchio, pallini, animazione, orologio |
| `config_unisono.h` | radio, galassia, bracci, braccio di luce, assolo (`SOLISTA_*`), orchestra, Trioon |
| `config_unisono.h` | radio, galassia, bracci, braccio di luce, orchestra, Trioon; Unisono di gruppo (`GRUPPO_*`, `INVITO_*`, scala e `MELODIA_*`, glitch `GLITCH_*`; le altezze `GLITCH_CLICK_HZ` / `GLITCH_IMPULSO_HZ` stanno in `config_sirio.h` / `config_vega.h`), ponte verso TestSincronia (`PONTE_*`, `PUNTINO_TEST_*`) |
| `colori.h` | `rgb()` e palette (anche i colori della malata) |
| `vega_song.h` / `sirio_song.h` | lo spartito di Unisono (Trioon I, dal MIDI: non si modificano) |
| `esplosione_sirio.h` / `esplosione_vega.h` | i suoni dell'esplosione in 4 parti (carica, fragore, scintilla, finale) più `noise_wave`; se ne include uno solo, secondo `personaggio.h` (non si modificano a mano) |

## Ricette

**Nuovo stato dell'automa o nuovo effetto sulla stella** (es. NOTTE, BRILLARE)
1. Nuovo file `logica_<stato>.ino` con commento di testa (cosa fa, legge, scrive), con le sue variabili interne in testa al file.
2. Costanti in `config_stati.h`; se è diverso fra Sirio e Vega, in `config_sirio.h`/`config_vega.h` (con un `*_TIPO` se cambia il comportamento).
3. In `logica_stato.ino`: `aggiornaX(ora, dt)` prima di `aggiornaAspettoStella`, `applicaX()` dopo (attento all'ordine: l'ultimo `applica` vince; `applicaMalata` e `applicaEsplosione` sono in fondo apposta).
4. Se va ricordato da spenta: chiave nuova in `memoria` (vedi `logica_malata.ino`), non un campo in `Bisogni`.
5. Se serve: variabili condivise in `dati.h`, una riga di diagnostica nel `loop`.

**Nuovo comportamento solo per una stella**: valore nuovo nell'enum `Tipo*` di `tipi.h`, costante `*_TIPO` in **tutti e due** `config_sirio.h` e `config_vega.h`, ramo nel modulo.

**Nuova costante**: nel `config_<tema>.h` giusto (tabella qui sopra), con commento a destra (cosa fa, unità, cosa succede se sale o scende). Se ha un valore diverso per ogni stella, va in tutti e due i config di Sirio e di Vega.

**Nuova schermata**: voce nell'`enum Schermata` (`tipi.h`), funzione `schermataX` in `schermate.ino`, `case` nel `loop`; se ha una logica propria, un `if (schermataCorrente == X)` in cima ad `aggiornaStato()`.

**Bisogno che cambia** (es. l'umore che sale o scende): funzione `aggiornaUmore` in `logica_bisogni.ino` (o in un file proprio se è lunga), chiamata vicino ad `aggiornaEnergia` in `aggiornaStato()`; decidere con Chiara se entra nella media di `aggiornaSalute()`.
