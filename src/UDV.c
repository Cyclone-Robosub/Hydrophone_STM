#include "UDV.h"
// Unit body direction vector
float unit_body_direction_vector[3] = {0, 0, 0};
// D Inverse square matrix
static const float d_inv_matrix[3][3];

static void update_unit_direction_vect() {
  for (int row = 0; row < 3; row++) {
    for (int col = 0; col < 3; col++) {
      unit_body_direction_vector[row] +=
          d_inv_matrix[row][col] * phase_diff_vector[col];
    }
  }
  // if verify unit vector's mag is 1.
}

void UDV_Stage(){
	update_unit_direction_vect();
}

