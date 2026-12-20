#include "PDOA.h"
#include <math.h>

// Phase difference vector
float phase_diff_vector[3];

static i_q_num i_q_conj_vect[3];

// Calculate resulting I + jQ conjugate for each pair in hydrophone array and store into the conj_vect
static void update_conjugate_vect(){
for (int index = 0; index < 3; index++) {
  i_q_conj_vect[index].Q =
      i_q_hydrophone_vect[index].Q * i_q_ref_hydrophone.I -
      (i_q_hydrophone_vect[index].I * i_q_ref_hydrophone.Q);
  i_q_conj_vect[index].I = i_q_hydrophone_vect[index].I * i_q_ref_hydrophone.I +
                           i_q_hydrophone_vect[index].Q * i_q_ref_hydrophone.Q;
}
}
// calculate and store phase_diff_vector
static void update_phase_diff_vect() {
  for (int index = 0; index < 3; index++) {
    phase_diff_vector[index] =
        atan2f(i_q_conj_vect[index].Q, i_q_conj_vect[index].I);
  }
}

void PDOA_Stage() {
  update_conjugate_vect();
  update_phase_diff_vect();
}
