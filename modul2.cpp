#include "modul2.h"                                                   // Kendi baslik dosyamizdaki tanimlari dahil eder
#include <iostream>                                                   // Konsol giris/cikis (std::cin, std::cout) islemleri icindir
#include <limits>                                                     // Giris tamponunu temizlerken maksimum deger limiti icindir

// --- YIGIN (STACK) FONKSIYONLARI ---

IslemYigini::IslemYigini() : tepe(nullptr) {                          // Yigin olusturulurken tepe bos (nullptr) yapilir
}

IslemYigini::~IslemYigini() {                                         // Yigin nesnesi yok edilirken calisir
    temizle();                                                        // Ayrilmis tum dinamik bellek dugumlerini siler
}

bool IslemYigini::bosMu() const {                                      // Yiginin bos olup olmadigini kontrol eder
    return tepe == nullptr;                                           // tepe nullptr ise yigin bostur
}

void IslemYigini::push(const std::string& aciklama) {                  // Yiginin en ustune yeni islem ekler
    IslemDugumu* yeniDugum = new IslemDugumu;                         // Heap uzerinde yeni bir islem dugumu ayirir
    yeniDugum->islemAciklamasi = aciklama;                            // Yeni dugume islem aciklamasini yazar
    yeniDugum->sonraki = tepe;                                        // Yeni dugumun sonrakini mevcut tepe dugumune baglar
    tepe = yeniDugum;                                                 // Yiginin yeni tepesini eklenen dugum yapar
}

bool IslemYigini::pop(std::string& cikarilanAciklamasi) {                // Yiginin en ustundeki islemi cikarir
    if (bosMu()) {                                                    // Yigin bossa cikarma yapilamaz
        return false;                                                 // Basarisiz oldugunu bildirmek icin false dondurur
    }

    IslemDugumu* gecici = tepe;                                       // Silinecek tepe dugumunun adresini gecici degiskende tutar
    cikarilanAciklamasi = gecici->islemAciklamasi;                    // Cikarilan islemin metnini disari aktarir
    tepe = tepe->sonraki;                                             // Tepe isaretcisini bir alttaki dugume kaydirir
    delete gecici;                                                    // Eski tepe dugumunun bellegini serbest birakir
    return true;                                                      // Cikarma isleminin basarili oldugunu dondurur
}

bool IslemYigini::peek(std::string& enUstAciklama) const {             // En ustteki islemi silmeden goruntuler
    if (bosMu()) {                                                    // Yigin bossa okunacak eleman yoktur
        return false;                                                 // Basarisiz oldugunu bildirmek icin false dondurur
    }

    enUstAciklama = tepe->islemAciklamasi;                            // En ustteki islemin metnini silmeden kopyalar
    return true;                                                      // Okuma isleminin basarili oldugunu dondurur
}

void IslemYigini::listele() const {                                     // Yigindaki tum islemleri LIFO sirasinda yazdirir
    if (bosMu()) {                                                    // Yigin bos ise kullaniciya bilgi verir
        std::cout << "[Bilgi] Islem gecmisi yigini bos.\n";           // Yiginin bos oldugunu ekrana yazar
        return;                                                       // Fonksiyondan erken cikar
    }

    std::cout << "\n--- Islem Gecmisi Yigini (LIFO - En Ustten En Alta) ---\n"; // Liste basligini ekrana yazar
    IslemDugumu* suanki = tepe;                                       // Gezinmeye en ustteki tepe dugumunden baslar
    int sira = 1;                                                     // Ekranda sira numarasi gostermek icin sayac baslatir

    while (suanki != nullptr) {                                       // Listenin sonuna (nullptr) ulasana kadar doner
        std::cout << sira << ". " << suanki->islemAciklamasi << "\n"; // Siradaki islemi numarasini vererek ekrana yazar
        suanki = suanki->sonraki;                                     // Bir alttaki islem dugumune gecer
        sira++;                                                       // Sira numarasini bir artirir
    }
}

void IslemYigini::temizle() {                                         // Yigindaki tum dugumleri bellekten siler
    while (!bosMu()) {                                                // Yigin bosalana kadar donguyu surdurur
        std::string dummy;                                            // pop fonksiyonunun parametresi icin gecici metin degiskeni
        pop(dummy);                                                   // En ustteki dugumu cikarip delete ile serbest birakir
    }
}

// --- KUYRUK (QUEUE) FONKSIYONLARI ---

OduncKuyrugu::OduncKuyrugu() : on(nullptr), arka(nullptr) {           // Kuyruk olusturulurken on ve arka nullptr yapilir
}

OduncKuyrugu::~OduncKuyrugu() {                                         // Kuyruk nesnesi yok edilirken calisir
    temizle();                                                        // Kuyruktaki tum dinamik dugumleri temizler
}

bool OduncKuyrugu::bosMu() const {                                      // Kuyrukta bekleyen ogrenci olup olmadigini kontrol eder
    return on == nullptr;                                             // on nullptr ise kuyruk bostur
}

void OduncKuyrugu::enqueue(const std::string& ogrenciNo,            // Kuyrugun sonuna yeni ogrenci ekler
                           const std::string& adSoyad,              // Ogrencinin ad soyad bilgisini alir
                           const std::string& talepEdilenKitap) {     // Talep edilen kitap adini alir
    OgrenciDugumu* yeniDugum = new OgrenciDugumu;                     // Heap uzerinde yeni bir ogrenci dugumu ayirir
    yeniDugum->ogrenciNo = ogrenciNo;                                 // Ogrenci numarasini dugume kaydeder
    yeniDugum->adSoyad = adSoyad;                                     // Ogrenci ad soyadini dugume kaydeder
    yeniDugum->talepEdilenKitap = talepEdilenKitap;                 // Talep edilen kitabi dugume kaydeder
    yeniDugum->sonraki = nullptr;                                     // Son dugum olacagi icin sonraki isaretcisini nullptr yapar

    if (bosMu()) {                                                    // Kuyruk tamamen bossa
        on = yeniDugum;                                               // Yeni dugum ayni zamanda kuyrugun onu olur
        arka = yeniDugum;                                             // Yeni dugum ayni zamanda kuyrugun arkasi olur
    } else {                                                          // Kuyrukta en az bir ogrenci varsa
        arka->sonraki = yeniDugum;                                    // Mevcut son dugumun arkasina yeni dugumu baglar
        arka = yeniDugum;                                             // Kuyrugun arka isaretcisini yeni dugum yapar
    }
}

bool OduncKuyrugu::dequeue(OgrenciDugumu& cikarilanOgrenci) {         // Kuyrugun basindaki ilk ogrenciyi cikarir
    if (bosMu()) {                                                    // Kuyruk bossa cikarma yapilamaz
        return false;                                                 // Basarisiz oldugunu bildirmek icin false dondurur
    }

    OgrenciDugumu* gecici = on;                                       // Kuyrugun basindaki dugumu silmek uzere geciciye alir
    cikarilanOgrenci.ogrenciNo = gecici->ogrenciNo;                   // Cikarilan ogrencinin numarasini kopyalar
    cikarilanOgrenci.adSoyad = gecici->adSoyad;                       // Cikarilan ogrencinin ad soyadini kopyalar
    cikarilanOgrenci.talepEdilenKitap = gecici->talepEdilenKitap;     // Cikarilan ogrencinin kitap talebini kopyalar
    cikarilanOgrenci.sonraki = nullptr;                               // Disari verilen kopyanin baglantisini sifirlar

    on = on->sonraki;                                                 // Kuyrugun basini bir sonraki ogrenciye kaydirir

    if (on == nullptr) {                                              // Eger kuyruktaki son ogrenci de ciktiysa
        arka = nullptr;                                               // arka isaretcisini de nullptr yaparak kuyrugu sifirlar
    }

    delete gecici;                                                    // Kuyruktan cikarilan dugumun bellegini serbest birakir
    return true;                                                      // Cikarma isleminin basarili oldugunu dondurur
}

void OduncKuyrugu::listele() const {                                     // Kuyruktaki bekleyen ogrencileri FIFO sirasinda yazar
    if (bosMu()) {                                                    // Kuyruk bos ise kullaniciya bilgi verir
        std::cout << "[Bilgi] Odunc kitap bekleyen ogrenci kuyrugu bos.\n"; // Kuyrugun bos oldugunu ekrana yazar
        return;                                                       // Fonksiyondan erken cikar
    }

    std::cout << "\n--- Bekleyen Ogrenci Kuyrugu (FIFO - Ilk Giren Ilk Cikar) ---\n"; // Liste basligini ekrana yazar
    OgrenciDugumu* suanki = on;                                       // Gezinmeye kuyrugun basindan (on) baslar
    int sira = 1;                                                     // Kuyruk sira numarasini tutan sayac

    while (suanki != nullptr) {                                       // Kuyruk sonuna ulasana kadar ilerler
        std::cout << sira << ". Ogrenci No: " << suanki->ogrenciNo   // Siradaki ogrencinin numarasini yazar
                  << " | Ad Soyad: " << suanki->adSoyad               // Siradaki ogrencinin ad soyadini yazar
                  << " | Kitap: " << suanki->talepEdilenKitap << "\n";// Talep edilen kitabi yazar
        suanki = suanki->sonraki;                                     // Bir sonraki ogrenci dugumune gecer
        sira++;                                                       // Sira numarasini bir artirir
    }
}

void OduncKuyrugu::temizle() {                                         // Kuyruktaki tum dugumleri bellekten siler
    while (!bosMu()) {                                                // Kuyruk bosalana kadar donguyu surdurur
        OgrenciDugumu dummy;                                          // dequeue parametresi icin gecici ogrenci nesnesi
        dequeue(dummy);                                               // Bastaki ogrenciyi cikarip delete ile serbest birakir
    }
}

// --- YARDIMCI VE MENU FONKSIYONLARI ---

namespace {                                                           // Yalnizca bu cpp dosyasina ozel yardimci fonksiyonlar
    int tamSayiOku() {                                                // Kullanicidan hatasiz tam sayi okumayi saglar
        int deger;                                                    // Okunacak tam sayi degiskeni
        while (!(std::cin >> deger)) {                                // Sayi yerine harf vb. girilirse donguye girer
            std::cin.clear();                                         // Hata bayragini temizler
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // Hatali satiri tamponda temizler
            std::cout << "[Hata] Lutfen gecerli bir sayi giriniz: ";  // Kullaniciyi uyarir
        }
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // Giris sonundaki '\n' karakterini temizler
        return deger;                                                 // Gecerli tam sayiyi dondurur
    }

    std::string satirOku(const std::string& mesaj) {                  // Bosluklu metinleri satir bazli okur
        std::cout << mesaj;                                           // Kullaniciya istenecek alanin mesajini yazar
        std::string girdi;                                            // Okunacak metin degiskeni
        std::getline(std::cin, girdi);                                // Satir sonuna kadar tum metni okur
        while (girdi.empty()) {                                       // Bos satir girilirse tekrar ister
            std::cout << "[Uyari] Bu alan bos birakilamaz. Tekrar giriniz: "; // Bos gecilemeyecegini bildirir
            std::getline(std::cin, girdi);                            // Yeni girdiyi okur
        }
        return girdi;                                                 // Dolu metni dondurur
    }
}

void modul2OrnekVeriYukle(IslemYigini& yigin, OduncKuyrugu& kuyruk) {  // Baslangic/demo icin ornek verileri yukler
    kuyruk.enqueue("202507012144", "Burak Bal", "Veri Yapilari ve Algoritmalar"); // Kuyruga 1. ornek ogrenciyi ekler
    kuyruk.enqueue("202507012113", "Mert Mirac Sari", "C++ ile Nesne Yonelimli Programlama"); // Kuyruga 2. ogrenciyi ekler
    kuyruk.enqueue("202507012072", "Tunahan Coban", "Bilgisayar Aglari"); // Kuyruga 3. ogrenciyi ekler

    yigin.push("Kuyruga ogrenci eklendi: 202507012144 - Burak Bal"); // Yigina 1. ornek islem kaydini ekler
    yigin.push("Kuyruga ogrenci eklendi: 202507012113 - Mert Mirac Sari"); // Yigina 2. ornek islem kaydini ekler
    yigin.push("Kuyruga ogrenci eklendi: 202507012072 - Tunahan Coban"); // Yigina 3. ornek islem kaydini ekler
}

void modul2MenuCalistir(IslemYigini& yigin, OduncKuyrugu& kuyruk) {    // Modul 2 alt menusunu yonetir
    int secim = -1;                                                   // Kullanicinin menu secimini tutan degisken

    do {                                                              // Kullanici 0 secene kadar menuyu gosterir
        std::cout << "\n[MODUL 2: YIGIN (STACK) & KUYRUK (QUEUE)]\n";  // Modul basligini yazar
        std::cout << "1. Odunc Sirasina Ogrenci Ekle (Queue Enqueue)\n"; // 1. secenek
        std::cout << "2. Siradaki Ogrenciye Kitap Ver ve Cikar (Queue Dequeue)\n"; // 2. secenek
        std::cout << "3. Bekleyen Ogrenci Kuyrugunu Listele (FIFO)\n"; // 3. secenek
        std::cout << "4. Islem Gecmisi Yiginini Goruntule (Stack LIFO)\n"; // 4. secenek
        std::cout << "5. En Son Yapilan Islemi Gor (Stack Peek/Top)\n"; // 5. secenek
        std::cout << "6. Son Islemi Geri Al / Yigindan Cikar (Stack Pop/Undo)\n"; // 6. secenek
        std::cout << "0. Ana Menuye Don\n";                             // Cikis / ana menuye donus secenegi
        std::cout << "Alt Seciminiz: ";                                // Secim istem mesajini yazar

        secim = tamSayiOku();                                         // Kullanicidan secim degerini alir

        switch (secim) {                                              // Secilen numaraya gore ilgili islemi calistirir
            case 1: {                                                 // Kuyruga ogrenci ekleme secenegi
                std::string ogrenciNo = satirOku("Ogrenci Numarasi: "); // Ogrenci numarasini alir
                std::string adSoyad = satirOku("Ogrenci Ad Soyad: "); // Ogrenci ad soyadini alir
                std::string kitap = satirOku("Talep Edilen Kitap: "); // Talep edilen kitabi alir

                kuyruk.enqueue(ogrenciNo, adSoyad, kitap);            // Ogrenciyi kuyrugun sonuna ekler
                yigin.push("Enqueue: " + ogrenciNo + " - " + adSoyad + " (" + kitap + ")"); // Islemi yigina kaydeder
                std::cout << "[OK] Ogrenci odunc kuyruguna eklendi.\n"; // Basari mesajini yazar
                break;                                                // switch blogundan cikar
            }
            case 2: {                                                 // Siradaki ogrenciye kitap verme secenegi
                OgrenciDugumu hizmetAlan;                             // Kuyruktan cikarilan ogrenci bilgilerini tutar
                if (kuyruk.dequeue(hizmetAlan)) {                     // Kuyrugun basindaki ogrenciyi cikarir
                    std::cout << "[OK] Kitap teslim edildi -> Ogrenci No: " // Teslim mesajini baslatir
                              << hizmetAlan.ogrenciNo                 // Hizmet alan ogrenci numarasini yazar
                              << " | Ad Soyad: " << hizmetAlan.adSoyad // Hizmet alan ogrenci adini yazar
                              << " | Kitap: " << hizmetAlan.talepEdilenKitap << "\n"; // Verilen kitabi yazar
                    yigin.push("Dequeue: " + hizmetAlan.ogrenciNo + " (" + hizmetAlan.talepEdilenKitap + ")"); // Islemi yigina ekler
                } else {                                              // Kuyruk bos ise
                    std::cout << "[Uyari] Kuyruk bos, hizmet verilecek ogrenci yok.\n"; // Uyari mesajini yazar
                }
                break;                                                // switch blogundan cikar
            }
            case 3: {                                                 // Kuyrugu listeleme secenegi
                kuyruk.listele();                                     // Bekleyen ogrencileri FIFO sirasinda listeler
                break;                                                // switch blogundan cikar
            }
            case 4: {                                                 // Yigini listeleme secenegi
                yigin.listele();                                      // Islem gecmisini LIFO sirasinda listeler
                break;                                                // switch blogundan cikar
            }
            case 5: {                                                 // En son islemi gorme (Peek) secenegi
                std::string sonIslem;                                 // En ustteki islem metnini tutar
                if (yigin.peek(sonIslem)) {                           // Yiginin tepesindeki kaydi silmeden alir
                    std::cout << "[Stack Top/Peek] En son islem: " << sonIslem << "\n"; // En son islemi ekrana yazar
                } else {                                              // Yigin bos ise
                    std::cout << "[Uyari] Islem gecmisi yigini bos.\n"; // Bos yigin uyarisini yazar
                }
                break;                                                // switch blogundan cikar
            }
            case 6: {                                                 // Son islemi geri alma / cikarma (Pop) secenegi
                std::string geriAlinanIslem;                          // Cikarilan islem metnini tutar
                if (yigin.pop(geriAlinanIslem)) {                     // Yiginin tepesindeki dugumu cikarir ve siler
                    std::cout << "[Stack Pop/Undo] Cikarilan islem: " << geriAlinanIslem << "\n"; // Cikarilan islemi yazar
                } else {                                              // Yigin bos ise
                    std::cout << "[Uyari] Geri alinacak islem yok, yigin bos.\n"; // Bos yigin uyarisini yazar
                }
                break;                                                // switch blogundan cikar
            }
            case 0: {                                                 // Ana menuye donus secenegi
                std::cout << "[Bilgi] Ana menuye donuluyor...\n";     // Donus mesajini yazar
                break;                                                // switch blogundan cikar
            }
            default: {                                                // 0-6 disinda bir sayi girilirse
                std::cout << "[Hata] Gecersiz secim! Lutfen 0-6 arasinda bir deger giriniz.\n"; // Gecersiz secim uyarisi
                break;                                                // switch blogundan cikar
            }
        }
    } while (secim != 0);                                             // secim 0 olana kadar menuyu tekrar gosterir
}
