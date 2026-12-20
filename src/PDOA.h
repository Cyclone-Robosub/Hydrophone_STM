#ifndef __PDOA_H
#define __PDOA_H
#include "QLPF.h"

// i + jQ hydrophone array
extern i_q_num i_q_hydrophone_vect[3];

// i + jQ for the reference hydrophone
extern i_q_num i_q_ref_hydrophone;

void PDOA_Stage();

#endif