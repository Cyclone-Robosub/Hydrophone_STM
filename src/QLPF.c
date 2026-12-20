#include "QLPF.h"
// Perform Quadrature LPF
// i + jQ hydrophone array
i_q_num i_q_hydrophone_vect[3];

// i + jQ for the reference hydrophone
i_q_num i_q_ref_hydrophone;

static float fq_desired;