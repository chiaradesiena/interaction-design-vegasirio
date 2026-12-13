// =====================================================================
//  MUSICA OCCHIO — la musica dell'occhio dell'universo, l'animazione segreta di Vega.
//  La musica vera è protetta da copyright, quindi NON sta su GitHub: è nel file musica_occhio_privata.h,
//  che ci si passa a mano e si mette in questa cartella (git lo ignora, vedi .gitignore).
//  Se il file c'è viene usato da solo; se manca l'animazione funziona lo stesso, ma senza musica.
// =====================================================================
#pragma once

#if __has_include("musica_occhio_privata.h")
  #include "musica_occhio_privata.h"
#else
const uint32_t MUSICA_OCCHIO_CAMPIONI_AL_S = 16000;   // non va tarato
const uint32_t MUSICA_OCCHIO_NUMERO = 8;              // non va tarato: solo un attimo di silenzio
static const uint8_t MUSICA_OCCHIO[MUSICA_OCCHIO_NUMERO] = { 128, 128, 128, 128, 128, 128, 128, 128 };
#endif
