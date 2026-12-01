#ifndef MODUL2_H
#define MODUL2_H

#include "modul1.h"
#include <string>
#include <vector>

void modul2Menu();

void kitapAraIdVeyaAd(const std::vector<Kitap>& kitaplar);
void kitaplariSayfayaGoreSirala(std::vector<Kitap> kitaplar, bool artan = true);
void kitaplariAdaGoreSirala(std::vector<Kitap> kitaplar);
void oduncIstegiEkle();
void oduncIstegiIsle();
void oduncKuyrugunuListele();
void sonIslemleriGoster();
void modul2BellekTemizle();
