#include <RelayAman.h>

RelayAman pompa(19);  // ganti dengan pin relay kalian

void setup() {
  pompa.mulai();
}

void loop() {
  pompa.nyala();
  delay(1000);
  pompa.mati();
  delay(5000);
}
