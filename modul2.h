// Header guard: bu dosyanin ayni derlemede birden fazla kez dahil edilip hata vermesini onler
#ifndef MODUL2_H
#define MODUL2_H

#include <string>

// Kuyruk (Queue - FIFO) dugumu: odunc kitap bekleyen ogrenci kaydi
struct KuyrukDugumu {
    std::string ogrenciNo;
    std::string ogrenciAdSoyad;
    std::string talepEdilenKitap;
    KuyrukDugumu* sonraki; // Kuyruktaki bir sonraki ogrenci dugumunu gosterir

    KuyrukDugumu(const std::string& no, const std::string& adSoyad, const std::string& kitap);
};

// Bagli liste tabanli Kuyruk (Queue) sinifi
class OduncKuyrugu {
private:
    KuyrukDugumu* on;   // Ilk cikacak dugum (front - FIFO baslangici)
    KuyrukDugumu* arka;  // Son eklenen dugum (rear - yeni kayitlar buraya eklenir)
    int elemanSayisi;   // Kuyruktaki toplam ogrenci sayisini O(1) zamanda tutar

public:
    OduncKuyrugu();
    ~OduncKuyrugu();    // Yikici (destructor): nesne yok edilirken dugumleri delete eder

    bool bosMu() const;
    int boyut() const;
    void enqueue(const std::string& ogrenciNo, const std::string& ogrenciAdSoyad, const std::string& talepEdilenKitap);
    bool dequeue(KuyrukDugumu& cikanKayit); // Cikan kaydi referans (ref) ile disari aktarir
    void listeleFIFO() const;               // const: nesne verisini degistirmeden okur
    void temizle();                         // Tum dinamik dugumleri serbest birakir
};

// Yigin (Stack - LIFO) dugumu: islem gecmisi kaydi
struct YiginDugumu {
    std::string islemAciklamasi;
    YiginDugumu* sonraki; // Yiginda bir alttaki islem dugumunu gosterir

    // explicit: tek parametreli kurucunun (constructor) ortulu (implicit) donusum yapmasini onler
    explicit YiginDugumu(const std::string& aciklama);
};

// Bagli liste tabanli Yigin (Stack) sinifi
class IslemYigini {
private:
    YiginDugumu* ust; // En ustteki dugum (top - push/pop/peek buradan yapilir)
    int elemanSayisi;

public:
    IslemYigini();
    ~IslemYigini();

    bool bosMu() const;
    int boyut() const;
    void push(const std::string& islemAciklamasi);
    bool pop(std::string& cikanIslem);
    bool peek(std::string& ustIslem) const; // Silmeden sadece en ustteki kaydi okur
    void listeleLIFO() const;
    void temizle();
};

// Ana programin (main.cpp) modul 2'ye erismek icin kullanacagi dis arayuz fonksiyonlari
void modul2OrnekVeriYukle(OduncKuyrugu& kuyruk, IslemYigini& yigin);
void modul2Menu(OduncKuyrugu& kuyruk, IslemYigini& yigin);

#endif
