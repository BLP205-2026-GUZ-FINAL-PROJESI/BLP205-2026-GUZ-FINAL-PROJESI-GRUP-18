#include "modul3.h"
#include <iostream>
#include <iomanip>

using namespace std;

// Dizideki kitaplari tablo halinde ekrana yazdirir
void kitapDizisiniYazdir(const Kitap* dizi, int boyut, const string& baslik) {
    cout << "\n--- " << baslik << " ---\n";
    if (boyut <= 0 || dizi == nullptr) {
        cout << "[!] Listelenecek kitap bulunamadi.\n";
        return;
    }

    cout << left << setw(8) << "ID"
         << setw(28) << "Kitap Adi"
         << setw(22) << "Yazar"
         << setw(10) << "Sayfa" << endl;
    cout << string(68, '-') << endl;

    for (int i = 0; i < boyut; i++) {
        cout << left << setw(8) << dizi[i].id
             << setw(28) << dizi[i].ad
             << setw(22) << dizi[i].yazar
             << setw(10) << dizi[i].sayfaSayisi << endl;
    }
    cout << string(68, '-') << endl;
}

// Bagli listedeki dugum sayisini hesaplar
int listeBoyutuBul(KitapDugum* head) {
    int sayac = 0;
    KitapDugum* gecici = head;
    while (gecici != nullptr) {
        sayac++;
        gecici = gecici->next;
    }
    return sayac;
}

// Bagli listedeki kitaplari dinamik bir diziye kopyalar
Kitap* bagliListedenDiziyeAktar(KitapDugum* head, int& boyut) {
    boyut = listeBoyutuBul(head);
    if (boyut == 0) {
        return nullptr;
    }

    Kitap* dizi = new Kitap[boyut];
    KitapDugum* gecici = head;
    int indeks = 0;

    while (gecici != nullptr) {
        dizi[indeks] = gecici->veri;
        gecici = gecici->next;
        indeks++;
    }

    return dizi;
}

// Mevcut bir dizinin kopyasini olusturur
Kitap* diziKopyala(const Kitap* kaynak, int boyut) {
    if (boyut <= 0 || kaynak == nullptr) return nullptr;
    Kitap* kopya = new Kitap[boyut];
    for (int i = 0; i < boyut; i++) {
        kopya[i] = kaynak[i];
    }
    return kopya;
}

// 1. BUBBLE SORT (Sayfa Sayisina Gore Kucukten Buyuge)
void bubbleSortSayfa(Kitap* dizi, int boyut, long long& karsilastirmaSayisi, long long& takasSayisi) {
    karsilastirmaSayisi = 0;
    takasSayisi = 0;

    for (int i = 0; i < boyut - 1; i++) {
        bool takasYapildi = false;
        for (int j = 0; j < boyut - i - 1; j++) {
            karsilastirmaSayisi++;
            if (dizi[j].sayfaSayisi > dizi[j + 1].sayfaSayisi) {
                Kitap gecici = dizi[j];
                dizi[j] = dizi[j + 1];
                dizi[j + 1] = gecici;

                takasSayisi++;
                takasYapildi = true;
            }
        }
        if (!takasYapildi) {
            break;
        }
    }
}

// 2. INSERTION SORT (Sayfa Sayisina Gore Kucukten Buyuge)
void insertionSortSayfa(Kitap* dizi, int boyut, long long& karsilastirmaSayisi, long long& kaydirmaSayisi) {
    karsilastirmaSayisi = 0;
    kaydirmaSayisi = 0;

    for (int i = 1; i < boyut; i++) {
        Kitap anahtar = dizi[i];
        int j = i - 1;

        while (j >= 0) {
            karsilastirmaSayisi++;
            if (dizi[j].sayfaSayisi > anahtar.sayfaSayisi) {
                dizi[j + 1] = dizi[j];
                kaydirmaSayisi++;
                j--;
            } else {
                break;
            }
        }
        dizi[j + 1] = anahtar;
    }
}

// 3. QUICK SORT (Kitap ID Degerine Gore)
int partitionID(Kitap* dizi, int dusuk, int yuksek, long long& karsilastirmaSayisi, long long& takasSayisi) {
    int pivot = dizi[yuksek].id;
    int i = dusuk - 1;

    for (int j = dusuk; j < yuksek; j++) {
        karsilastirmaSayisi++;
        if (dizi[j].id < pivot) {
            i++;
            if (i != j) {
                Kitap gecici = dizi[i];
                dizi[i] = dizi[j];
                dizi[j] = gecici;
                takasSayisi++;
            }
        }
    }

    if (i + 1 != yuksek) {
        Kitap gecici = dizi[i + 1];
        dizi[i + 1] = dizi[yuksek];
        dizi[yuksek] = gecici;
        takasSayisi++;
    }

    return i + 1;
}

void quickSortID(Kitap* dizi, int dusuk, int yuksek, long long& karsilastirmaSayisi, long long& takasSayisi) {
    if (dusuk < yuksek) {
        int pivotIndeks = partitionID(dizi, dusuk, yuksek, karsilastirmaSayisi, takasSayisi);
        quickSortID(dizi, dusuk, pivotIndeks - 1, karsilastirmaSayisi, takasSayisi);
        quickSortID(dizi, pivotIndeks + 1, yuksek, karsilastirmaSayisi, takasSayisi);
    }
}

// 4. BINARY SEARCH (ID'ye Gore Sirali Dizi Uzerinde Ikili Arama)
int binarySearchID(const Kitap* dizi, int boyut, int arananID, int& adimSayisi) {
    int sol = 0;
    int sag = boyut - 1;
    adimSayisi = 0;

    while (sol <= sag) {
        adimSayisi++;
        int orta = sol + (sag - sol) / 2;

        if (dizi[orta].id == arananID) {
            return orta;
        } else if (dizi[orta].id < arananID) {
            sol = orta + 1;
        } else {
            sag = orta - 1;
        }
    }

    return -1;
}

// MODUL 3 ANA MENU VE KONTROL FONKSIYONU
void modul3Menu(KitapDugum* katalogHead) {
    int secim = -1;

    while (secim != 0) {
        cout << "\n============================================================\n";
        cout << "[MODUL 3: SIRALAMA VE ARAMA ALGORITMALARI]\n";
        cout << "1. Bubble Sort vs Insertion Sort (Sayfa Sayisina Gore Karsilastirma)\n";
        cout << "2. Quick Sort (ID'ye Gore) ve Binary Search (Ikili Arama)\n";
        cout << "0. Ana Menuye Don\n";
        cout << "Alt Seciminiz: ";

        if (!(cin >> secim)) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "[HATA] Gecersiz giris! Lutfen sadece rakam giriniz.\n";
            secim = -1;
            continue;
        }

        if (secim == 0) {
            cout << "[BILGI] Ana menuye donuluyor...\n";
            break;
        }

        int kitapSayisi = 0;
        Kitap* anaDizi = bagliListedenDiziyeAktar(katalogHead, kitapSayisi);

        if (anaDizi == nullptr || kitapSayisi == 0) {
            cout << "[UYARI] Katalog bos! Islem yapabilmek icin once Modul 1'den kitap ekleyiniz.\n";
            continue;
        }

        if (secim == 1) {
            Kitap* bubbleDizi = diziKopyala(anaDizi, kitapSayisi);
            Kitap* insertionDizi = diziKopyala(anaDizi, kitapSayisi);

            long long bubbleKarsilastirma = 0, bubbleTakas = 0;
            long long insertionKarsilastirma = 0, insertionKaydirma = 0;

            bubbleSortSayfa(bubbleDizi, kitapSayisi, bubbleKarsilastirma, bubbleTakas);
            insertionSortSayfa(insertionDizi, kitapSayisi, insertionKarsilastirma, insertionKaydirma);

            kitapDizisiniYazdir(bubbleDizi, kitapSayisi, "SAYFA SAYISINA GORE SIRALI KATALOG (Kucukten Buyuge)");

            cout << "\n[ALGORITMA PERFORMANS RAPORU - SAYFA SAYISI]\n";
            cout << "Toplam Kayit Sayisi (N) : " << kitapSayisi << "\n";
            cout << "1) Bubble Sort    -> Karsilastirma: " << bubbleKarsilastirma
                 << " | Takas (Swap)    : " << bubbleTakas << "\n";
            cout << "2) Insertion Sort -> Karsilastirma: " << insertionKarsilastirma
                 << " | Kaydirma (Shift): " << insertionKaydirma << "\n";

            delete[] bubbleDizi;
            delete[] insertionDizi;

        } else if (secim == 2) {
            long long quickKarsilastirma = 0, quickTakas = 0;

            quickSortID(anaDizi, 0, kitapSayisi - 1, quickKarsilastirma, quickTakas);

            kitapDizisiniYazdir(anaDizi, kitapSayisi, "QUICK SORT SONRASI ID'YE GORE SIRALI KATALOG");

            cout << "\n[QUICK SORT PERFORMANS RAPORU]\n";
            cout << "Karsilastirma Sayisi: " << quickKarsilastirma
                 << " | Takas (Swap) Sayisi: " << quickTakas << "\n";

            int arananID;
            cout << "\nBinary Search ile aranacak Kitap ID giriniz: ";
            if (!(cin >> arananID)) {
                cin.clear();
                cin.ignore(10000, '\n');
                cout << "[HATA] Gecersiz Kitap ID girdiniz!\n";
            } else {
                int adimSayisi = 0;
                int bulunanIndeks = binarySearchID(anaDizi, kitapSayisi, arananID, adimSayisi);

                cout << "\n[BINARY SEARCH SONUCU]\n";
                cout << "Aranan ID          : " << arananID << "\n";
                cout << "Arama Adim Sayisi  : " << adimSayisi << "\n";

                if (bulunanIndeks != -1) {
                    cout << "Durum              : BULUNDU (Dizi Indeksi: " << bulunanIndeks << ")\n";
                    cout << "Kitap Bilgisi      : [" << anaDizi[bulunanIndeks].id << "] "
                         << anaDizi[bulunanIndeks].ad << " - "
                         << anaDizi[bulunanIndeks].yazar << " ("
                         << anaDizi[bulunanIndeks].sayfaSayisi << " sayfa)\n";
                } else {
                    cout << "Durum              : BULUNAMADI (Bu ID'ye sahip kitap katalogda yok)\n";
                }
            }

        } else {
            cout << "[HATA] Gecersiz secim! Lutfen 0, 1 veya 2 giriniz.\n";
        }

        delete[] anaDizi;
    }
}