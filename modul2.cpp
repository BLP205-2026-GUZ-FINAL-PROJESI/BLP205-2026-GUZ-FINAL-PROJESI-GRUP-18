#include "modul2.h" // Kendi başlık dosyamızdaki fonksiyon imzalarını ve Kitap yapısını ekler
#include <iostream>   // Ekrana yazdırma ve klavyeden veri alma işlemleri için
#include <algorithm>  // std::sort sıralama algoritmasını kullanmak için
#include <cctype>     // tolower küçük harfe çevirme fonksiyonu için
#include <cstdlib>    // system("cls") gibi sistem komutları için

using namespace std; // std:: ön eki yazmadan string, vector, cout, cin kullanmayı sağlar

struct OduncDugum { // Ödünç kuyruğundaki her bir talebi tutan bağlı liste düğümü
    int kitapId;      // Ödünç istenen kitabın benzersiz kimlik numarası
    string ogrenciAd; // Kitabı talep eden öğrencinin adı
    OduncDugum* next; // Kuyruktaki bir sonraki ödünç düğümünü gösteren işaretçi
};

struct GecmisDugum {  // İşlem geçmişi yığınındaki her bir kaydı tutan düğüm
    string islemDetay; // Gerçekleşen işlemin açıklama metni
    GecmisDugum* next; // Yığındaki bir alttaki (bir önceki) işlem düğümünü gösteren işaretçi
};

static OduncDugum* kuyrukBas = NULL; // Ödünç kuyruğunun başını (ilk çıkacak elemanı) tutar; başlangıçta boş
static OduncDugum* kuyrukSon = NULL; // Ödünç kuyruğunun sonunu (yeni eklenecek yer) tutar; başlangıçta boş
static GecmisDugum* yiginTepe = NULL; // İşlem geçmişi yığınının en üstünü (en son işlem) tutar; başlangıçta boş

static string kucukHarfYap(const string& metin) { // Büyük/küçük harf farkına takılmadan arama ve sıralama yapmak için yardımcı fonksiyon
    string sonuc = metin; // Asıl metni bozmamak için kopyasını oluşturur
    for (size_t i = 0; i < sonuc.size(); ++i) { // Metindeki her karakteri tek tek gezer
        // unsigned char türüne çevirerek özel/Türkçe karakterlerde tanımsız davranış riskini azaltır ve küçük harfe çevirir
        sonuc[i] = static_cast<char>(tolower(static_cast<unsigned char>(sonuc[i])));
    }
    return sonuc; // Tamamı küçük harfe çevrilmiş metni geri döndürür
}

static void gecmisEkle(const string& detay) { // Yapılan işlemi yığının (son giren ilk çıkar) en üstüne yeni düğüm olarak ekler
    GecmisDugum* yeni = new GecmisDugum; // Yığın için dinamik bellekten yeni düğüm ayırır
    yeni->islemDetay = detay; // İşlem açıklamasını düğüme yazar
    yeni->next = yiginTepe; // Yeni düğümün bağlantısını mevcut tepeye bağlar
    yiginTepe = yeni; // Yeni düğümü yığının yeni tepesi yapar
}

static void kitapYazdir(const Kitap& k) { // Tek bir Kitap kaydını düzenli biçimde ekrana basar
    cout << "ID: " << k.id
         << " | Kitap: " << k.ad
         << " | Yazar: " << k.yazar
         << " | Sayfa: " << k.sayfa << "\n";
}

void kitapAraIdVeyaAd(const vector<Kitap>& kitaplar) { // Kullanıcıya kimlik numarası (ID) veya kitap adına göre arama imkânı sunar
    if (kitaplar.empty()) { // Listede hiç kitap yoksa uyarı verip fonksiyondan çıkar
        cout << "Arama yapilacak kitap bulunmuyor. Once Modul 1'de kitap ekleyin veya yukleyin.\n";
        return;
    }

    int secim; // Arama türü seçimi (1: ID, 2: Ad)
    cout << "1. ID ile ara\n2. Kitap adina gore ara\nSecim: ";
    cin >> secim;

    bool bulundu = false; // Eşleşen kayıt bulunup bulunmadığını takip eder

    if (secim == 1) { // Kimlik numarası (ID) ile tam eşleşme araması
        int arananId;
        cout << "Aranacak ID: ";
        cin >> arananId;

        for (size_t i = 0; i < kitaplar.size(); ++i) { // Tüm kitap listesini tarar
            if (kitaplar[i].id == arananId) { // Numara eşleşirse kitabı yazdırıp döngüden çıkar
                kitapYazdir(kitaplar[i]);
                bulundu = true;
                break;
            }
        }
    } else if (secim == 2) { // Kitap adına göre kısmi ve büyük/küçük harf duyarsız arama
        cin.ignore(); // Önceki okuma işleminden kalan satır sonu karakterini tamponda temizler
        string arananAd;
        cout << "Aranacak kitap adi (veya parcasi): ";
        getline(cin, arananAd); // Boşluk içeren kitap adlarını satır olarak okur

        string arananKucuk = kucukHarfYap(arananAd); // Aranan ifadeyi küçük harfe çevirir
        for (size_t i = 0; i < kitaplar.size(); ++i) {
            // Kitap adının küçük harfli halinde aranan parça geçiyorsa ekrana yazar
            if (kucukHarfYap(kitaplar[i].ad).find(arananKucuk) != string::npos) {
                kitapYazdir(kitaplar[i]);
                bulundu = true;
            }
        }
    } else { // 1 ve 2 dışında bir değer girilirse
        cout << "Gecersiz arama secimi.\n";
        return;
    }

    if (!bulundu) { // Hiçbir kitap eşleşmediyse bilgilendirir
        cout << "Eslesen kitap bulunamadi.\n";
    }
}

void kitaplariSayfayaGoreSirala(vector<Kitap> kitaplar, bool artan) { // Liste kopyası üzerinde sayfa sayısına göre sıralama yapar (Modül 1'deki asıl listeyi bozmaz)
    if (kitaplar.empty()) { // Sıralanacak kitap yoksa uyarı verir
        cout << "Siralanacak kitap bulunmuyor.\n";
        return;
    }

    // artan doğruysa küçükten büyüğe, yanlışsa büyükten küçüğe sıralar
    sort(kitaplar.begin(), kitaplar.end(), [artan](const Kitap& a, const Kitap& b) {
        if (artan)
            return a.sayfa < b.sayfa;
        return a.sayfa > b.sayfa;
    });

    cout << (artan ? "\n--- Sayfa Sayisina Gore (Artan) ---\n" : "\n--- Sayfa Sayisina Gore (Azalan) ---\n");
    for (size_t i = 0; i < kitaplar.size(); ++i) { // Sıralanmış listeyi ekrana basar
        kitapYazdir(kitaplar[i]);
    }
}

void kitaplariAdaGoreSirala(vector<Kitap> kitaplar) { // Kitapları kitap adına göre A'dan Z'ye sıralar
    if (kitaplar.empty()) { // Liste boşsa uyarı verir
        cout << "Siralanacak kitap bulunmuyor.\n";
        return;
    }

    // Büyük/küçük harf farkını ortadan kaldırmak için küçük harfe çevirerek karşılaştırır
    sort(kitaplar.begin(), kitaplar.end(), [](const Kitap& a, const Kitap& b) {
        return kucukHarfYap(a.ad) < kucukHarfYap(b.ad);
    });

    cout << "\n--- Kitap Adina Gore (A-Z) ---\n";
    for (size_t i = 0; i < kitaplar.size(); ++i) { // Sıralanmış kitapları listeler
        kitapYazdir(kitaplar[i]);
    }
}

void oduncIstegiEkle() { // Mevcut bir kitap için öğrenci ödünç talebini kuyruğun sonuna ekler
    vector<Kitap> mevcutKitaplar = kitaplariDiziyeAktar(); // Modül 1'deki güncel kitapları alır
    if (mevcutKitaplar.empty()) { // Kayıtlı kitap yoksa işlem yapmaz
        cout << "Odunc verilecek kitap bulunmuyor.\n";
        return;
    }

    int id;
    cout << "Odunc istenecek kitap ID: ";
    cin >> id;

    bool idGecerli = false; // Girilen numaranın sistemde var olup olmadığı
    string kitapAdi;       // Geçmiş kaydında kitap adını da göstermek için saklanır
    for (size_t i = 0; i < mevcutKitaplar.size(); ++i) {
        if (mevcutKitaplar[i].id == id) {
            idGecerli = true;
            kitapAdi = mevcutKitaplar[i].ad;
            break;
        }
    }

    if (!idGecerli) { // Olmayan bir kitap numarası girildiyse uyarı verip çıkar
        cout << "Bu ID'ye sahip bir kitap bulunamadi.\n";
        return;
    }

    cin.ignore(); // Önceki okumadan kalan satır sonunu temizler
    string ogrenci;
    cout << "Talep eden ogrenci adi: ";
    getline(cin, ogrenci); // Öğrenci adını boşluklarıyla birlikte okur

    OduncDugum* yeni = new OduncDugum; // Yeni kuyruk düğümü oluşturur
    yeni->kitapId = id;
    yeni->ogrenciAd = ogrenci;
    yeni->next = NULL; // Kuyruğun sonuna ekleneceği için sonraki bağlantısı boş olur

    if (kuyrukSon == NULL) { // Kuyruk tamamen boşsa hem baş hem son yeni düğüm olur
        kuyrukBas = yeni;
        kuyrukSon = yeni;
    } else { // Kuyruk doluysa mevcut son düğümün arkasına ekler ve kuyruk sonunu günceller
        kuyrukSon->next = yeni;
        kuyrukSon = yeni;
    }

    gecmisEkle("Odunc kuyruguna eklendi: ID " + to_string(id) + " (" + kitapAdi + ") - " + ogrenci); // İşlemi geçmiş yığınına kaydeder
    cout << "Odunc istegi kuyruga eklendi.\n";
}

void oduncIstegiIsle() { // İlk giren ilk çıkar kuralına göre kuyruğun başındaki isteği işler
    if (kuyrukBas == NULL) { // Bekleyen istek yoksa uyarı verir
        cout << "Bekleyen odunc istegi yok.\n";
        return;
    }

    OduncDugum* islenen = kuyrukBas; // İşlenecek ilk düğümü geçici işaretçide tutar
    kuyrukBas = kuyrukBas->next; // Kuyruk başını bir sonraki düğüme kaydırır
    if (kuyrukBas == NULL) { // Kuyruktaki son eleman da çıkarıldıysa kuyruk sonunu boş yapar
        kuyrukSon = NULL;
    }

    cout << "Islenen odunc talebi -> Kitap ID: " << islenen->kitapId
         << " | Ogrenci: " << islenen->ogrenciAd << "\n";

    gecmisEkle("Odunc talebi onaylandi/islendi: ID " + to_string(islenen->kitapId) + " - " + islenen->ogrenciAd); // İşlemi geçmişe yazar
    delete islenen; // İşlenen düğümü dinamik bellekten siler
}

void oduncKuyrugunuListele() { // Kuyrukta sıradaki tüm ödünç isteklerini baştan sona listeler
    if (kuyrukBas == NULL) { // Kuyruk boşsa bilgi verir
        cout << "Odunc kuyrugu bos.\n";
        return;
    }

    cout << "\n--- Bekleyen Odunc Kuyrugu (Ilk Giren Ilk Cikar) ---\n";
    OduncDugum* gez = kuyrukBas; // Kuyruğun başından gezmeye başlar
    int sira = 1; // Sıra numarasını tutar
    while (gez != NULL) { // Kuyruk sonuna kadar ilerler
        cout << sira << ". Kitap ID: " << gez->kitapId
             << " | Ogrenci: " << gez->ogrenciAd << "\n";
        gez = gez->next;
        sira++;
    }
}

void sonIslemleriGoster() { // Son giren ilk çıkar mantığıyla en son yapılan işlemden geriye doğru listeler
    if (yiginTepe == NULL) { // Yığın boşsa uyarı verir
        cout << "Henuz kayitli islem gecmisi yok.\n";
        return;
    }

    cout << "\n--- Son Islemler (Son Giren Ilk Cikar) ---\n";
    GecmisDugum* gez = yiginTepe; // En son işlemden başlar
    int sira = 1;
    while (gez != NULL) { // Yığın tabanına kadar ilerler
        cout << sira << ". " << gez->islemDetay << "\n";
        gez = gez->next;
        sira++;
    }
}

void modul2BellekTemizle() { // Program kapanırken kuyruk ve yığındaki tüm dinamik düğümleri temizler
    while (kuyrukBas != NULL) { // Ödünç kuyruğundaki tüm düğümleri sırayla siler
        OduncDugum* sil = kuyrukBas;
        kuyrukBas = kuyrukBas->next;
        delete sil;
    }
    kuyrukSon = NULL; // Son işaretçisini sıfırlar

    while (yiginTepe != NULL) { // İşlem geçmişi yığınındaki tüm düğümleri sırayla siler
        GecmisDugum* sil = yiginTepe;
        yiginTepe = yiginTepe->next;
        delete sil;
    }
}

void modul2Menu() { // Modül 2 işlemlerini kullanıcıya seçenekler halinde sunan döngü
    int secim; // Kullanıcının menüden yaptığı seçim

    do { // Kullanıcı 0 (Ana menüye dön) seçene kadar devam eder
        system("cls"); // Windows konsol ekranını temizler
        cout << "\n--- MODUL 2: ARAMA, SIRALAMA, KUYRUK VE YIGIN ISLEMLERI ---\n";
        cout << "1. Kitap ara (ID veya Ad)\n";
        cout << "2. Kitaplari sayfa sayisina gore sirala (Artan)\n";
        cout << "3. Kitaplari sayfa sayisina gore sirala (Azalan)\n";
        cout << "4. Kitaplari ada gore sirala (A-Z)\n";
        cout << "5. Odunc istegi ekle (Kuyruk)\n";
        cout << "6. Siradaki odunc istegini isle\n";
        cout << "7. Odunc kuyrugunu listele\n";
        cout << "8. Islem gecmisini goster (Yigin)\n";
        cout << "0. Ana menuye don\n";
        cout << "Seciminiz: ";
        cin >> secim;

        switch (secim) { // Seçime göre ilgili fonksiyonu çağırır
            case 1:
                kitapAraIdVeyaAd(kitaplariDiziyeAktar()); // Güncel kitap listesini alıp arama yapar
                break;
            case 2:
                kitaplariSayfayaGoreSirala(kitaplariDiziyeAktar(), true); // Artan sayfa sıralaması
                break;
            case 3:
                kitaplariSayfayaGoreSirala(kitaplariDiziyeAktar(), false); // Azalan sayfa sıralaması
                break;
            case 4:
                kitaplariAdaGoreSirala(kitaplariDiziyeAktar()); // Ada göre A-Z sıralama
                break;
            case 5:
                oduncIstegiEkle(); // Yeni ödünç talebi ekler
                break;
            case 6:
                oduncIstegiIsle(); // Sıradaki ödünç talebini işler
                break;
            case 7:
                oduncKuyrugunuListele(); // Bekleyen ödünç kuyruğunu gösterir
                break;
            case 8:
                sonIslemleriGoster(); // İşlem geçmişini listeler
                break;
            case 0:
                cout << "Ana menuye donuluyor.\n"; // Menüden çıkış mesajı
                break;
            default:
                cout << "Gecersiz secim.\n"; // Tanımsız seçim uyarısı
        }

        if (secim != 0) { // Çıkış dışındaki seçimlerde ekran temizlenmeden önce sonucun okunabilmesi için bekler
            cout << "\nDevam etmek icin Enter'a basin...";
            cin.ignore();
            cin.get();
        }
    } while (secim != 0);
}
