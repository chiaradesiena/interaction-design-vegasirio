// =====================================================================
//  LOGICA IRRADIARE — stato IRRADIARE: di notte, in ombra, con l'umore sopra IRRADIARE_SOGLIA_UMORE
//  la stella emette raggi larghi dietro al corpo, che ruotano con lei (li disegna disegno_raggi_irradiare.ino).
//  I raggi crescono e spariscono piano. Niente raggi da malata, da esplosa o fuori dalla schermata principale.
//  Legge umore, zona di luce, giorno/notte, malata, esplosione; scrive irradiare e irradiareCrescita.
// =====================================================================

void aggiornaIrradiare(float dt) {
  bool prima = irradiare;
  irradiare = !eGiorno() && sensi.luceOk && zonaLuce() == LUCE_OMBRA && bisogni.umore > IRRADIARE_SOGLIA_UMORE
              && !malata && malataSfumatura <= 0 && !esplosioneInCorso() && giocoFase == GIOCO_NO && !occhioAttivo;
  if (irradiare != prima) Serial.printf("irradiare: %s\n", irradiare ? "entra (raggi)" : "esce");
  float passo = IRRADIARE_COMPARSA_S > 0 ? dt / IRRADIARE_COMPARSA_S : 1.0f;   // i raggi crescono e spariscono in IRRADIARE_COMPARSA_S secondi
  irradiareCrescita += irradiare ? passo : -passo;
  irradiareCrescita = constrain(irradiareCrescita, 0.0f, 1.0f);
}
