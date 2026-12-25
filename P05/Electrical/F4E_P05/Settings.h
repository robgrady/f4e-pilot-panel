#pragma once
// P05 / 10-bit readings at the 45 printed selector marks.
// Enter readings in clockwise SHAFT order, even for a reversed pot.
// A row must rise or fall consistently, with at least 24 counts per step.
// Nominal values assume 300 degrees of linear travel centered on the marks.
// A3  NOSE, NOSE & TAIL, TAIL, SAFE
const uint16_t fuzeADC[] = {51, 358, 665, 972};
// A4  INST O/S, LOFT, O/S, T LAD, TL, OFF, DIRECT, TGT FIND, DT, DL, L, OFF SET, AGM-45
const uint16_t deliveryADC[] = {51, 128, 205, 281, 358, 435, 512, 588, 665, 742, 818, 895, 972};
// A5  RKTS & DISP, ARM, TV, C, B, A, AGM-12, BOMBS
const uint16_t weaponADC[] = {58, 188, 317, 447, 576, 706, 835, 965};
// A6  OFF, R FWD, R WING, R AFT, STORES, L AFT, L WING, L FWD
const uint16_t jettADC[] = {58, 188, 317, 447, 576, 706, 835, 965};
// A7  P, S, C, 18, 12, 9, 6, 5, 4, 3, 2, 1
const uint16_t qtyADC[] = {61, 143, 225, 307, 389, 471, 552, 634, 716, 798, 880, 962};
const uint16_t selectorRestMs = 110; // wait for the wiper to settle
// DCS-BIOS index tables. The simulator values below are provisional.
// Confirm by reading each switch in DCS. A value of 255 suppresses one position.
// Order is shaft travel clockwise as seen by the pilot, except for qtyPrinted.
// A3  NOSE, NOSE & TAIL, TAIL, SAFE
const uint8_t fuzeMap[] = {1,2,3,0};
// A4  INST O/S through DIRECT (index 6) to AGM-45
const uint8_t deliveryMap[] = {0,1,2,3,4,5,6,7,8,9,10,11,12};
// A5  RKTS & DISP, ARM, TV, C, B, A, AGM-12, BOMBS
const uint8_t weaponMap[] = {2,3,4,5,6,7,0,1};
// A6  OFF, R FWD, R WING, R AFT, STORES, L AFT, L WING, L FWD
const uint8_t jettMap[] = {0,1,2,3,4,5,6,7};
// DCS value for each named quantity. Keep this table in label order.
// P,1,2,3,4,5,6,9,12,18,C,S
const uint8_t qtyPrinted[] = {0,1,2,3,4,5,6,7,8,9,10,11};
// Keep true for the moving quantity dial. A7 advances from P to S clockwise.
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
const bool enableInputs = false;
