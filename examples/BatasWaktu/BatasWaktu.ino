#include <RelayAman.h>

RelayAman pompa(19);  // ganti dengan pin relay kalian

void setup() {
  Serial.begin(115200);
  pompa.mulai();
  pompa.batas(10);  // paling lama 10 detik

  delay(3000);
  Serial.println("pompa nyala, lalu sengaja tidak dimatikan");
  pompa.nyala();
}

void loop() {
  if (pompa.cek()) Serial.println("kelamaan, dimatikan");
}
