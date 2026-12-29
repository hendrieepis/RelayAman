#pragma once
#include <Arduino.h>

class RelayAman {
 public:
  RelayAman(int pin, int aktif = HIGH) : pin_(pin), aktif_(aktif) {}

  void mulai() {
    pinMode(pin_, OUTPUT);
    mati();
  }
  void nyala() { digitalWrite(pin_, aktif_); }
  void mati() { digitalWrite(pin_, !aktif_); }

 private:
  int pin_;
  int aktif_;
};
