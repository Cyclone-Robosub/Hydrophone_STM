#ifndef __SIGNAL_TO_UDV_H
#define __SIGNAL_TO_UDV_H
#include "QLPF.h"
#include "PDOA.h"
#include "UDV.h"

#include <stdint.h>


extern bool is_BULK_IN_ENABLED = false;
extern bool should_start = false;

void calc_signal_to_udv();
