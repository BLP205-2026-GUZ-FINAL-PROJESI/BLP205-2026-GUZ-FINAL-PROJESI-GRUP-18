#ifndef MODUL3_H
#define MODUL3_H

#include <string>
#include <vector>
#include "modul1.h"

// ============================================================================
// MODUL 3 FONKSIYON BILDIRIMLERI
// Kitap yapisi modul1.h'tan geliyor, burada tekrar tanimlanmiyor
// ============================================================================

// Yardimci fonksiyonlar
void kitapDizisiniYazdir(const Kitap* dizi, int boyut, const std::string& baslik);
Kitap* vektordenDiziyeAktar(const std::vector<Kitap>& v, int& boyut);
Kitap* diziKopyala(const Kitap* kaynak, int boyut);

// Siralama ve arama algoritmalari
void bubbleSortSayfa(Kitap* dizi, int boyut, long long& karsilastirmaSayisi, long long& takasSayisi);
void insertionSortSayfa(Kitap* dizi, int boyut, long long& karsilastirmaSayisi, long long& kaydirmaSayisi);
int partitionID(Kitap* dizi, int dusuk, int yuksek, long long& karsilastirmaSayisi, long long& takasSayisi);
void quickSortID(Kitap* dizi, int dusuk, int yuksek, long long& karsilastirmaSayisi, long long& takasSayisi);
int binarySearchID(const Kitap* dizi, int boyut, int arananID, int& adimSayisi);

// Modul 3 alt menu kontrol fonksiyonu
void modul3Menu();

#endif // MODUL3_H