#pragma once
#include <Arduino.h>

class RelayAman {
 public:
  RelayAman(int pin, int aktif = HIGH) : pin_(pin), aktif_(aktif) {}

  void mulai() {
    pinMode(pin_, OUTPUT);
    mati();
  }
  void nyala() {
    digitalWrite(pin_, aktif_);
    if (!menyala_) sejak_ = millis();
    menyala_ = true;
  }
  void mati() {
    digitalWrite(pin_, !aktif_);
    menyala_ = false;
  }

  // Paling lama menyala, dalam detik. 0 berarti tanpa batas.
  void batas(unsigned long detik) { batas_ = detik * 1000; }

  // Panggil terus di loop(). Mematikan relay yang kelamaan menyala.
  bool cek() {
    if (!menyala_ || batas_ == 0 || millis() - sejak_ < batas_) return false;
    mati();
    return true;
  }

 private:
  int pin_;
  int aktif_;
  bool menyala_ = false;
  unsigned long sejak_ = 0;
  unsigned long batas_ = 0;
};
