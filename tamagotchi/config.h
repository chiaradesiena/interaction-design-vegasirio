// =====================================================================
//  CONFIGURAZIONE — mette insieme i numeri comuni e quelli della stella
//  scelta in personaggio.h. Qui non c'è niente da tarare.
// =====================================================================
#pragma once

#include "personaggio.h"
// numeri comuni alle due stelle, un file per tema
#include "config_cielo.h"
#include "config_stella.h"
#include "config_bisogni.h"
#include "config_stati.h"
#include "config_suoni.h"
#include "config_menu.h"
#include "config_costellazione.h"
#include "config_unisono.h"

#if defined(PERSONAGGIO_SIRIO) && defined(PERSONAGGIO_VEGA)
  #error "In personaggio.h sono attive due righe: lasciane una sola (metti // davanti all'altra)"
#elif defined(PERSONAGGIO_SIRIO)
  #include "config_sirio.h"
#elif defined(PERSONAGGIO_VEGA)
  #include "config_vega.h"
#else
  #error "In personaggio.h non e' attiva nessuna stella: togli // davanti a una riga #define"
#endif

#include "vega_song.h"    // Trioon I, la parte di Vega (non si modifica: viene dal MIDI)
#include "sirio_song.h"   // Trioon I, la parte di Sirio (servono tutte e due: una si suona, l'altra illumina le stelle)
