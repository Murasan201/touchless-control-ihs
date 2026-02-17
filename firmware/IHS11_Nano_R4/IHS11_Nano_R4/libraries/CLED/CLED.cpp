#include "Arduino.h"
#include "CLED.h"
#include <SPI.h>
// *************************** CLED ********************************
/*val1_6	  BGR 	color
       0    0:000	off
	   1    1:001	Red
	   2	3:011	yellow
	   3	2:010	Green
	   4	6:110	light blue
	   5	4:100	Blue
	   6	5:101	purple
	  (7	7:111	white) */
const byte CLED::color[8] = {0, 1, 3, 2, 6, 4, 5, 7};
const int INDI_ON = 4000;								// indicator ON counter
const int INDI_OFF = 700;								// indicator OFF counter
const unsigned long INDI_BREAK_MS = 500;				// indicator short break time
// *************************** GPIO ********************************
extern const int SEL_SEN;      							// 10:power off while LED on
extern const int FIX_CLED;      						// 12:FIX_CLED
extern int OE_CLED;      			 					// 13,OE_CLED
extern const int PWM_CLED;								// 14:PWM_CLED
#ifdef ARDUINO_NANO_R4
extern const int customSSPin;
#endif

CLED::CLED(bool isLine):inCnt(0),inOn(false),msStart(0),indiEna(true),indiLine(isLine) {				// dmy: Error countermeasures
	digitalWrite(SEL_SEN, HIGH);						// sellect sensor
}

void CLED::set(byte* pAry, bool isInd) { 				// 1-12[8]:{7, 3,..}
	unsigned long tmpMs;
	if (isInd) {										// *** blink indicator ***
		if (++inCnt == INDI_ON) {						 
			inCnt = 0;
			inOn = true;
		} else if (inCnt == INDI_OFF) {
			inOn = false;
		}
		int colSum = 0;
		for (int col = 0; col < COL_LEN; col++)
			colSum += pAry[col];
		if ((colSum == 0) && (!indiEna)) {
			tmpMs = millis();
			if (msStart == 0) {
				msStart = tmpMs;
			}
			else if (tmpMs > msStart) {// Avoid error out of range and reset to zero
				if ((tmpMs - msStart) >= INDI_BREAK_MS) {
					setIndiEna(true);
				}
			} else {
				msStart = tmpMs;
			}
		} else if ((colSum != 0) && indiEna) {
			setIndiEna(false);
		}
	}
// ****************************
	const int ARY_LEN = 16;								// length of showAry
	const int LINE_ON = 512;//800
	const unsigned char showAry[ARY_LEN] = {0x80,0x40,0x20,0x10,0x08,0x04,0x02,0x01, 0x01,0x02,0x04,0x08,0x10,0x20,0x40,0x80};
	int lineIdx = inCnt / (LINE_ON / ARY_LEN + ((LINE_ON % ARY_LEN) ? 1 : 0));
	unsigned long val24 = 0;
	byte indiCol;
	for (int col = 0; col < COL_LEN; col++) { 			// LED number is opposit direction
		if (indiEna) {
			indiCol = 0;
			if (indiLine) {
				int idx = lineIdx % ARY_LEN;
				if ((showAry[idx] >> col) & 0x01) {
					int colo = lineIdx / ARY_LEN;
					if (colo < 6)
						indiCol = colo + 1;
				}
			} else if (inOn && (col == COL_LEN - 1)) {
				indiCol = 6;
			}
		} else {
			indiCol = pAry[col];
		}
		val24 += (unsigned long)color[indiCol] << col * 3;
	}
	digitalWrite(SEL_SEN, LOW);
	digitalWrite(OE_CLED, LOW);
#ifdef ARDUINO_NANO_R4
	digitalWrite(customSSPin, LOW);
#else
	digitalWrite(SS, LOW);
#endif
	for (int b = 2; b>=0; b--) {
		SPI.transfer((val24 >> b * COL_LEN) & 0xff);
	}
	digitalWrite(FIX_CLED, HIGH);
	digitalWrite(FIX_CLED, LOW);
#ifdef ARDUINO_NANO_R4
	digitalWrite(customSSPin, HIGH);
#else
	digitalWrite(SS, HIGH);
#endif
	digitalWrite(OE_CLED, HIGH);
}

void CLED::set(byte val1_6) {
    byte ary[COL_LEN];
    for (int i=0; i<COL_LEN; i++)
        ary[i] = val1_6;
    set(ary);
}
