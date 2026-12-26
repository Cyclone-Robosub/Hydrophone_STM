#ifndef __QLPF_H
#define __QLPF_H

// I + Q Number Object
typedef struct i_q_num {
  float I;
  float Q;
} i_q_num;

extern volatile float fq_desired;

// i + jQ hydrophone array
extern i_q_num i_q_hydrophone_vect[3];

// i + jQ for the reference hydrophone
extern i_q_num i_q_ref_hydrophone;

void QLPF_Stage();
#endif
