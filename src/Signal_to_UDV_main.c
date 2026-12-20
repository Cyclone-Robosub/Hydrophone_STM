#include "PDOA.h"
#include "UDV.h"
#include <stdint.h>

uint64_t Timestamp_POA;
// read and store in respective ADC memory + timestamp

void poll(){

  
}
void calc_signal_to_udv(){
	PDOA_Stage();
	UDV_Stage();
}
void send_to_pi(){
  //  calculate/read time stamp
  //  send unit vector + timestamp on USB.
  // else
  //  send error msg USB
}


