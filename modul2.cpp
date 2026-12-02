#include "modul2.h"
#include <iostream>
#include <limits>

namespace {
    // Hatali giris veya kalan satir sonu (\n) karakterlerini temizler; sonsuz donguyu onler
    void tamponuTemizle() {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }

    // Bos olmayan metin satiri okur (ad soyad, kitap adi gibi alanlar icin)
    std::string satirOku(const std::string& istem) {
        std::string girdi;
        while (true) {
            std::cout << istem;
            if (!std::getline(std::cin, girdi)) {
                tamponuTemizle();
                continue;
            }
            if (!girdi.empty()) {
                return girdi;
            }
            std::cout << "[Uyari] Bos deger girilemez. Lutfen tekrar deneyin.\n";
        }
    }

    // Menu ve sayisal secimlerde harf/hatali giris gelirse programin bozulmasini engeller
    int tamSayiOku(const std::string& istem) {
        int deger;
        while (true) {
            std::cout << istem;
            if (std::cin >> deger) {
                tamponuTemizle();
                return deger;
            }
            std::cout << "[Hata] Gecersiz sayisal giris. Lutfen tam sayi girin.\n";
            tamponuTemizle();
        }
    }
}

// --- KuyrukDugumu ---
// Her ogrenci kaydi icin veri alanlari ve siradaki dugume giden sonraki isaretcisi
KuyrukDugumu::KuyrukDugumu(const std::string& no, const std::string& adSoyad, const std::string& kitap)
    : ogrenciNo(no), ogrenciAdSoyad(adSoyad), talepEdilenKitap(kitap), sonraki(nullptr) {}

// --- OduncKuyrugu ---
// Baslangicta kuyruk bos: on ve arka nullptr, eleman sayisi 0
OduncKuyrugu::OduncKuyrugu() : on(nullptr), arka(nullptr), elemanSayisi(0) {}

// Nesne omru bittiginde dinamik dugumleri serbest birakir (bellegi temizler)
OduncKuyrugu::~OduncKuyrugu() {
    temizle();
}

bool OduncKuyrugu::bosMu() const {
    return on == nullptr;
}

int OduncKuyrugu::boyut() const {
    return elemanSayisi;
}

// FIFO kurali: yeni ogrenci her zaman kuyrugun sonuna (arka) eklenir
void OduncKuyrugu::enqueue(const std::string& ogrenciNo, const std::string& ogrenciAdSoyad, const std::string& talepEdilenKitap) {
    KuyrukDugumu* yeniDugum = new KuyrukDugumu(ogrenciNo, ogrenciAdSoyad, talepEdilenKitap);
    if (bosMu()) {
        // Kuyruk bossa ilk ve son eleman ayni dugumdur
        on = arka = yeniDugum;
    } else {
        // Eski son dugumu yeni dugume bagla ve arka isaretcisini guncelle
        arka->sonraki = yeniDugum;
        arka = yeniDugum;
    }
    ++elemanSayisi;
}

// FIFO kurali: siradaki ilk ogrenci kuyrugun basindan (on) cikarilir
bool OduncKuyrugu::dequeue(KuyrukDugumu& cikanKayit) {
    if (bosMu()) {
        return false;
    }
    KuyrukDugumu* silinecek = on;
    cikanKayit = *silinecek;
    cikanKayit.sonraki = nullptr; // Disari verilen kaydin liste bagini kopar

    on = on->sonraki;
    if (on == nullptr) {
        // Son eleman da ciktiysa kuyruk tamamen bosalir, arka da nullptr yapilir
        arka = nullptr;
    }
    delete silinecek; // Ayrilan heap bellegi iade et
    --elemanSayisi;
    return true;
}

// Bastan (on) sona dogru gezip FIFO bekleme sirasini yazdirir
void OduncKuyrugu::listeleFIFO() const {
    if (bosMu()) {
        std::cout << "[Bilgi] Odunc bekleme kuyrugu su anda bos.\n";
        return;
    }
    std::cout << "\n--- Odunc Bekleme Kuyrugu (FIFO - Ilk Giren Ilk Cikar) ---\n";
    const KuyrukDugumu* gecici = on;
    int sira = 1;
    while (gecici != nullptr) {
        std::cout << sira << ". Ogrenci No: " << gecici->ogrenciNo
                  << " | Ad Soyad: " << gecici->ogrenciAdSoyad
                  << " | Kitap: " << gecici->talepEdilenKitap << "\n";
        gecici = gecici->sonraki;
        ++sira;
    }
    std::cout << "Toplam bekleyen ogrenci: " << elemanSayisi << "\n";
}

// Tum kuyruk dugumlerini sirayla silerek bellek sizintisini onler
void OduncKuyrugu::temizle() {
    while (on != nullptr) {
        KuyrukDugumu* silinecek = on;
        on = on->sonraki;
        delete silinecek;
    }
    arka = nullptr;
    elemanSayisi = 0;
}

// --- YiginDugumu ---
// Yigindaki tek bir islem kaydini ve altindaki dugumu tutar
YiginDugumu::YiginDugumu(const std::string& aciklama)
    : islemAciklamasi(aciklama), sonraki(nullptr) {}

// --- IslemYigini ---
IslemYigini::IslemYigini() : ust(nullptr), elemanSayisi(0) {}

// Yigin yok edilirken tum dugumleri delete eder
IslemYigini::~IslemYigini() {
    temizle();
}

bool IslemYigini::bosMu() const {
    return ust == nullptr;
}

int IslemYigini::boyut() const {
    return elemanSayisi;
}

// LIFO kurali: yeni islem en uste (ust / top) eklenir
void IslemYigini::push(const std::string& islemAciklamasi) {
    YiginDugumu* yeniDugum = new YiginDugumu(islemAciklamasi);
    yeniDugum->sonraki = ust; // Yeni dugumun altina mevcut en ust dugumu bagla
    ust = yeniDugum;          // Yeni en ust (top) dugum artik bu
    ++elemanSayisi;
}

// LIFO kurali: en ustteki kaydi okur, dugumu siler ve ust isaretcisini bir alta indirir
bool IslemYigini::pop(std::string& cikanIslem) {
    if (bosMu()) {
        return false;
    }
    YiginDugumu* silinecek = ust;
    cikanIslem = silinecek->islemAciklamasi;
    ust = ust->sonraki;
    delete silinecek;
    --elemanSayisi;
    return true;
}

// Silme yapmadan sadece en ustteki (top) islemi dondurur
bool IslemYigini::peek(std::string& ustIslem) const {
    if (bosMu()) {
        return false;
    }
    ustIslem = ust->islemAciklamasi;
    return true;
}

// En ustten (LIFO) en alta dogru islem gecmisini listeler
void IslemYigini::listeleLIFO() const {
    if (bosMu()) {
        std::cout << "[Bilgi] Islem gecmisi yigini su anda bos.\n";
        return;
    }
    std::cout << "\n--- Islem Gecmisi Yigini (LIFO - En Ustten En Alta) ---\n";
    const YiginDugumu* gecici = ust;
    int sira = 1;
    while (gecici != nullptr) {
        std::cout << sira << (sira == 1 ? " [TOP] " : "       ")
                  << gecici->islemAciklamasi << "\n";
        gecici = gecici->sonraki;
        ++sira;
    }
    std::cout << "Toplam kayitli islem: " << elemanSayisi << "\n";
}

void IslemYigini::temizle() {
    while (ust != nullptr) {
        YiginDugumu* silinecek = ust;
        ust = ust->sonraki;
        delete silinecek;
    }
    elemanSayisi = 0;
}

// --- Ornek Veri ve Alt Menu ---
// Test icin once mevcut verileri temizleyip ornek kuyruk ve yigin kayitlari yukler
void modul2OrnekVeriYukle(OduncKuyrugu& kuyruk, IslemYigini& yigin) {
    kuyruk.temizle();
    yigin.temizle();

    kuyruk.enqueue("202507012144", "Burak Bal", "Veri Yapilari ve Algoritmalar");
    kuyruk.enqueue("202507012113", "Mert Mirac Sari", "Modern Isletim Sistemleri");
    kuyruk.enqueue("202507012072", "Tunahan Coban", "Arayuz Tasarimi Esaslari");

    yigin.push("Kuyruga kayit eklendi: 202507012144 - Burak Bal");
    yigin.push("Kuyruga kayit eklendi: 202507012113 - Mert Mirac Sari");
    yigin.push("Kuyruga kayit eklendi: 202507012072 - Tunahan Coban");
}

// Modulu ana menuden bagimsiz yonetmek icin alt menu dongusu
void modul2Menu(OduncKuyrugu& kuyruk, IslemYigini& yigin) {
    int secim = -1;
    while (true) {
        std::cout << "\n[MODUL 2: YIGIN (STACK) & KUYRUK (QUEUE)]\n";
        std::cout << "1. Odunc Sirasina Ogrenci Ekle (Queue Enqueue)\n";
        std::cout << "2. Siradaki Ogrenciye Kitap Ver ve Cikar (Queue Dequeue)\n";
        std::cout << "3. Bekleyen Ogrenci Kuyrugunu Listele (FIFO)\n";
        std::cout << "4. Islem Gecmisi Yiginini Goruntule (Stack LIFO)\n";
        std::cout << "5. En Son Yapilan Islemi Gor (Stack Peek/Top)\n";
        std::cout << "6. Son Islemi Geri Al / Yigindan Cikar (Stack Pop/Undo)\n";
        std::cout << "0. Ana Menuye Don\n";

        secim = tamSayiOku("Alt Seciminiz: ");

        if (secim == 0) {
            std::cout << "[Bilgi] Ana menuye donuluyor.\n";
            break;
        }

        switch (secim) {
            case 1: {
                std::string no = satirOku("Ogrenci Numarasi: ");
                std::string adSoyad = satirOku("Ogrenci Ad Soyad: ");
                std::string kitap = satirOku("Talep Edilen Kitap: ");
                kuyruk.enqueue(no, adSoyad, kitap);
                // Yapilan kuyruk ekleme islemini gecmis yiginina (push) kaydeder
                yigin.push("Enqueue: " + no + " (" + adSoyad + ") -> " + kitap);
                std::cout << "[OK] Ogrenci kuyrugun sonuna eklendi.\n";
                break;
            }
            case 2: {
                KuyrukDugumu verilenKayit("", "", "");
                if (kuyruk.dequeue(verilenKayit)) {
                    std::cout << "[OK] Kitap verildi ve kuyruktan cikarildi: "
                              << verilenKayit.ogrenciNo << " - "
                              << verilenKayit.ogrenciAdSoyad << " ("
                              << verilenKayit.talepEdilenKitap << ")\n";
                    // Teslim/cikarma islemini de islem gecmisi yiginina ekler
                    yigin.push("Dequeue: " + verilenKayit.ogrenciNo + " - " + verilenKayit.talepEdilenKitap);
                } else {
                    std::cout << "[Uyari] Kuyruk bos, hizmet verilecek ogrenci yok.\n";
                }
                break;
            }
            case 3: {
                kuyruk.listeleFIFO();
                break;
            }
            case 4: {
                yigin.listeleLIFO();
                break;
            }
            case 5: {
                std::string sonIslem;
                if (yigin.peek(sonIslem)) {
                    std::cout << "[TOP / PEEK] En son islem: " << sonIslem << "\n";
                } else {
                    std::cout << "[Uyari] Yigin bos, goruntulenecek islem yok.\n";
                }
                break;
            }
            case 6: {
                std::string geriAlinan;
                if (yigin.pop(geriAlinan)) {
                    std::cout << "[POP / UNDO] Yigindan cikarilan islem: " << geriAlinan << "\n";
                } else {
                    std::cout << "[Uyari] Yigin bos, geri alinacak islem yok.\n";
                }
                break;
            }
            default: {
                std::cout << "[Hata] Gecersiz secim. Lutfen 0-6 arasinda bir deger girin.\n";
                break;
            }
        }
    }
}
