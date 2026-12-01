
#ifndef MODUL4_H
#define MODUL4_H

#include <string>

// Kampus binalari arasindaki ulasim agini ve en kisa rota hesaplamalarini yoneten sinif
class KampusGrafi {
private:
    static const int MAX_BINA = 6;       // Kampusteki toplam birim (dugum) sayisi
    static const int INF = 1000000000;   // Ulasilamayan mesafeler icin sonsuz (INF) degeri

    std::string binalar[MAX_BINA];                // Kampus birimlerinin isimlerini tutan dizi
    int komsulukMatrisi[MAX_BINA][MAX_BINA];      // Binalar arasi yurume mesafelerini tutan 2B matris

    // Kullanicidan alinan bina numarasinin (1 - MAX_BINA) gecerli aralikta olup olmadigini denetler
    bool gecerliBinaMi(int secim) const;

public:
    // Yapici (Constructor) fonksiyon: Kampus birimlerini tanimlar ve baslangic yollarini olusturur
    KampusGrafi();

    // Iki kampus birimi arasina cift yonlu (yonsuz) yurume mesafesi (kenar agirligi) ekler
    void baglantiEkle(int u, int v, int mesafe);

    // Kampusteki tum birimleri numaralariyla birlikte ekrana listeler
    void binalariListele() const;

    // Graf yapisini temsil eden iki boyutlu komsuluk matrisini tablo halinde yazdirir
    void komsulukMatrisiniYazdir() const;

    // Secilen baslangic binasindan itibaren Genislik Oncelikli Arama (BFS) gezinmesi yapar
    void bfsGezin(int baslangicNo) const;

    // Secilen baslangic binasindan itibaren Derinlik Oncelikli Arama (DFS) gezinmesi yapar
    void dfsGezin(int baslangicNo) const;

    // Dijkstra algoritmasi kullanarak iki bina arasindaki en kisa mesafeyi ve rotayi bulur
    void enKisaRotaBul(int baslangicNo, int hedefNo) const;

    // Modul 4 islemlerini yoneten konsol alt menusunu calistirir
    void altMenuCalistir();
};

#endif