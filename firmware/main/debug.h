/**
 * @file debug.h
 * @brief Serial debug defines
 */
#ifndef _DEBUG_H_
#define _DEBUG_H_
#include "flags.h"

#ifdef ENABLE_DEBUG
#include <HardwareSerial.h>
#define DEBUG_INIT(_BOARD_RATE) Serial.begin((_BOARD_RATE))
#define DEBUG(_fmt, ...) Serial.printf((_fmt), ##__VA_ARGS__)
#else
#define DEBUG_INIT(_BOARD_RATE)
#define DEBUG(_fmt, ...)
#endif /* ENABLE_DEBUG */

#endif /* _DEBUG_H_ */