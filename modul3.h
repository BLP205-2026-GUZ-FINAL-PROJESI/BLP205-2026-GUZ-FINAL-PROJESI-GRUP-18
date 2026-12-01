#ifndef MODUL3_H
#define MODUL3_H

#include <string>

using namespace std;

// ============================================================================
// VERI YAPILARI (Ortak bir header dosyasi yoksa burada tanimlanir)
// ============================================================================
struct Kitap {
    int id;
    string ad;
    string yazar;
    int sayfaSayisi;
};

struct KitapDugum {
    Kitap veri;
    KitapDugum* next;
    KitapDugum* prev;
};

// ============================================================================
// MODUL 3 FONKSIYON BILDIRIMLERI
// ============================================================================

// Yardimci fonksiyonlar
void kitapDizisiniYazdir(const Kitap* dizi, int boyut, const string& baslik);
int listeBoyutuBul(KitapDugum* head);
Kitap* bagliListedenDiziyeAktar(KitapDugum* head, int& boyut);
Kitap* diziKopyala(const Kitap* kaynak, int boyut);

// Siralama ve arama algoritmalari
void bubbleSortSayfa(Kitap* dizi, int boyut, long long& karsilastirmaSayisi, long long& takasSayisi);
void insertionSortSayfa(Kitap* dizi, int boyut, long long& karsilastirmaSayisi, long long& kaydirmaSayisi);
int partitionID(Kitap* dizi, int dusuk, int yuksek, long long& karsilastirmaSayisi, long long& takasSayisi);
void quickSortID(Kitap* dizi, int dusuk, int yuksek, long long& karsilastirmaSayisi, long long& takasSayisi);
int binarySearchID(const Kitap* dizi, int boyut, int arananID, int& adimSayisi);

// Modul 3 alt menu kontrol fonksiyonu
void modul3Menu(KitapDugum* katalogHead);

#endif // MODUL3_H