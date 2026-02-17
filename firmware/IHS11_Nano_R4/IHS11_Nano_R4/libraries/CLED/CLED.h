#ifndef CLED_H
#define CLED_H
#define byte uint8_t
#include "Sensor.h"

// *************************** CLED ********************************
class CLED {
  public:
    CLED(bool isLine);      // dmy: Error countermeasures
    void set(byte* ary, bool isInd = true);
    void set(byte val1_6);

  private:
    void setIndiEna(bool val) {
      indiEna = val;
      msStart = 0;
    }
    int inCnt;              // indicator counter
	  unsigned long msStart;  // millis() initial value
    bool inOn;              // indicator is On
	  bool indiEna;			      // indicator enable
    bool indiLine;			    // default: false
    static const byte color[8];
};

#endif
