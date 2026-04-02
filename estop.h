#include <string>

#ifdef test

#elifdef roundTripTime

#elifndef receiver
void amCurrentlyAwake();
void stop();
void setStatus(int r, int g, int b, bool force = true);
bool lowBattery();
bool send(const char* message, int timeoutMS = 1000);
bool safeToSend();
void read();
bool calculate(bool debounce);
bool getESTOPPressed();
void blinkESTOP();
bool hasMessage();
#elifdef receiver
// void amCurrentlyAwake();
// void stop();
void setStatus(int r, int g, int b, bool force = true);
// bool lowBattery();
bool send(const char* message, int timeoutMS = 1000);
bool safeToSend();
void read();
// bool calculate(bool debounce);
// bool getESTOPPressed();
// void blinkESTOP();
#endif
