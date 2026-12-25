#pragma once
// P03 / index tables. These are provisional starting values.
// Confirm by reading each switch in DCS. A value of 255 suppresses one throw.
// Order is shaft travel clockwise as seen by the pilot, except for qtyPrinted.
// D22..25  NOSE, NOSE & TAIL, TAIL, SAFE
const uint8_t fuzeMap[] = {1,2,3,0};
// NKK FR01AR16PB-S real code. C to GND. Bits 1, 2, 4, 8 on D26..29.
// Raw 1..13 clockwise with 7 at DIRECT. Set true if codes fall CW,
// then align 13 at INST O/S instead. Raw 0, 14, 15 are always invalid.
const bool deliveryDescending = false;
const uint8_t deliveryMap[] = {0,1,2,3,4,5,6,7,8,9,10,11,12};
// D39..46  RKTS & DISP, ARM, TV, C, B, A, AGM-12, BOMBS
const uint8_t weaponMap[] = {2,3,4,5,6,7,0,1};
// D47..53,A3  OFF, R FWD, R WING, R AFT, STORES, L AFT, L WING, L FWD
const uint8_t jettMap[] = {0,1,2,3,4,5,6,7};
// Clockwise PRINTED order on the moving disc, read at the fixed pointer.
// P,1,2,3,4,5,6,9,12,18,C,S
const uint8_t qtyPrinted[] = {0,1,2,3,4,5,6,7,8,9,10,11};
// True for A4=P and A5=S when turning the SHAFT clockwise from P.
// Set false if wired in printed order (A4=P, A5=1, ..., A15=S).
const bool qtyReverse = true;
// Each two-position row runs from open/down to grounded/up.
// RDR MSL runs from down through center to up.
const uint8_t masterMap[] = {0,1};    // SAFE, ARM
const uint8_t interlockMap[] = {0,1}; // OUT, IN
const uint8_t multiplierMap[] = {0,1};// NORM, X10
const uint8_t radarMap[] = {0,1,2};   // OFF, STBY, CW ON

// A0 FLT INST, A1 DIM, A2 interval. Read the 10-bit endpoints in bench mode.
// Set low and high to ADC readings at the minimum and maximum cockpit settings.
// A reversed pot can simply use a larger reading at its minimum.
const uint16_t potLow[3]  = {0,0,0};
const uint16_t potHigh[3] = {1023,1023,1023};
// Use simulator brightness for station and blue lamp PWM.
// Set false to run lit channels at full brightness while testing.
const bool followBrightness = true;
// Keep a lit bit visible at low exported brightness. Zero permits full extinction.
const uint8_t minimumLitPWM = 32;
// Leave true to send only deliberate changes to DCS. Setting this false
// makes the panel a read-only indicator display, including during calibration.
const bool enableInputs = true;

// On the D21 bench strap, keep unconnected station inputs high and skip
// analog knob reports so a single selector can be tested with just USB.
// Set false for a wired, complete P03 panel's analog calibration session.
const bool selectorBench = false; // Panel Lab: fit all three trims for the full sweep.
