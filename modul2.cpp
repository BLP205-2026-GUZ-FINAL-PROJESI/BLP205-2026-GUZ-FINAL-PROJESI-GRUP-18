#include "modul2.h"
#include <iostream>
#include <algorithm>
#include <cctype>
#include <cstdlib>

using namespace std;

struct OduncDugum {
    int kitapId;
    string ogrenciAd;
    OduncDugum* next;
};

struct GecmisDugum {
    string islemDetay;
    GecmisDugum* next;
};

static OduncDugum* kuyrukBas = NULL;
static OduncDugum* kuyrukSon = NULL;
static GecmisDugum* yiginTepe = NULL;

static string kucukHarfYap(const string& metin) {
    string sonuc = metin;
    for (size_t i = 0; i < sonuc.size(); ++i) {
        sonuc[i] = static_cast<char>(tolower(static_cast<unsigned char>(sonuc[i])));
    }
    return sonuc;
}

static void gecmisEkle(const string& detay) {
    GecmisDugum* yeni = new GecmisDugum;
    yeni->islemDetay = detay;
    yeni->next = yiginTepe;
    yiginTepe = yeni;
}

static void kitapYazdir(const Kitap& k) {
    cout << "ID: " << k.id
         << " | Kitap: " << k.ad
         << " | Yazar: " << k.yazar
         << " | Sayfa: " << k.sayfa << "\n";
}

void kitapAraIdVeyaAd(const vector<Kitap>& kitaplar) {
    if (kitaplar.empty()) {
        cout << "Arama yapilacak kitap bulunmuyor. Once Modul 1'de kitap ekleyin veya yukleyin.\n";
        return;
    }

    int secim;
    cout << "1. ID ile ara\n2. Kitap adina gore ara\nSecim: ";
    cin >> secim;

    bool bulundu = false;

    if (secim == 1) {
        int arananId;
        cout << "Aranacak ID: ";
        cin >> arananId;

        for (size_t i = 0; i < kitaplar.size(); ++i) {
            if (kitaplar[i].id == arananId) {
                kitapYazdir(kitaplar[i]);
                bulundu = true;
                break;
            }
        }
    } else if (secim == 2) {
        cin.ignore();
        string arananAd;
        cout << "Aranacak kitap adi (veya parcasi): ";
        getline(cin, arananAd);

        string arananKucuk = kucukHarfYap(arananAd);
        for (size_t i = 0; i < kitaplar.size(); ++i) {
            if (kucukHarfYap(kitaplar[i].ad).find(arananKucuk) != string::npos) {
                kitapYazdir(kitaplar[i]);
                bulundu = true;
            }
        }
    } else {
        cout << "Gecersiz arama secimi.\n";
        return;
    }

    if (!bulundu) {
        cout << "Eslesen kitap bulunamadi.\n";
    }
}

void kitaplariSayfayaGoreSirala(vector<Kitap> kitaplar, bool artan) {
    if (kitaplar.empty()) {
        cout << "Siralanacak kitap bulunmuyor.\n";
        return;
    }

    sort(kitaplar.begin(), kitaplar.end(), [artan](const Kitap& a, const Kitap& b) {
        if (artan)
            return a.sayfa < b.sayfa;
        return a.sayfa > b.sayfa;
    });

    cout << (artan ? "\n--- Sayfa Sayisina Gore (Artan) ---\n" : "\n--- Sayfa Sayisina Gore (Azalan) ---\n");
    for (size_t i = 0; i < kitaplar.size(); ++i) {
        kitapYazdir(kitaplar[i]);
    }
}

void kitaplariAdaGoreSirala(vector<Kitap> kitaplar) {
    if (kitaplar.empty()) {
        cout << "Siralanacak kitap bulunmuyor.\n";
        return;
    }

    sort(kitaplar.begin(), kitaplar.end(), [](const Kitap& a, const Kitap& b) {
        return kucukHarfYap(a.ad) < kucukHarfYap(b.ad);
    });

    cout << "\n--- Kitap Adina Gore (A-Z) ---\n";
    for (size_t i = 0; i < kitaplar.size(); ++i) {
        kitapYazdir(kitaplar[i]);
    }
}

void oduncIstegiEkle() {
    vector<Kitap> mevcutKitaplar = kitaplariDiziyeAktar();
    if (mevcutKitaplar.empty()) {
        cout << "Odunc verilecek kitap bulunmuyor.\n";
        return;
    }

    int id;
    cout << "Odunc istenecek kitap ID: ";
    cin >> id;

    bool idGecerli = false;
    string kitapAdi;
    for (size_t i = 0; i < mevcutKitaplar.size(); ++i) {
        if (mevcutKitaplar[i].id == id) {
            idGecerli = true;
            kitapAdi = mevcutKitaplar[i].ad;
            break;
        }
    }

    if (!idGecerli) {
        cout << "Bu ID'ye sahip bir kitap bulunamadi.\n";
        return;
    }

    cin.ignore();
    string ogrenci;
    cout << "Talep eden ogrenci adi: ";
    getline(cin, ogrenci);

    OduncDugum* yeni = new OduncDugum;
    yeni->kitapId = id;
    yeni->ogrenciAd = ogrenci;
    yeni->next = NULL;

    if (kuyrukSon == NULL) {
        kuyrukBas = yeni;
        kuyrukSon = yeni;
    } else {
        kuyrukSon->next = yeni;
        kuyrukSon = yeni;
    }

    gecmisEkle("Odunc kuyruguna eklendi: ID " + to_string(id) + " (" + kitapAdi + ") - " + ogrenci);
    cout << "Odunc istegi kuyruga eklendi.\n";
}

void oduncIstegiIsle() {
    if (kuyrukBas == NULL) {
        cout << "Bekleyen odunc istegi yok.\n";
        return;
    }

    OduncDugum* islenen = kuyrukBas;
    kuyrukBas = kuyrukBas->next;
    if (kuyrukBas == NULL) {
        kuyrukSon = NULL;
    }

    cout << "Islenen odunc talebi -> Kitap ID: " << islenen->kitapId
         << " | Ogrenci: " << islenen->ogrenciAd << "\n";

    gecmisEkle("Odunc talebi onaylandi/islendi: ID " + to_string(islenen->kitapId) + " - " + islenen->ogrenciAd);
    delete islenen;
}

void oduncKuyrugunuListele() {
    if (kuyrukBas == NULL) {
        cout << "Odunc kuyrugu bos.\n";
        return;
    }

    cout << "\n--- Bekleyen Odunc Kuyrugu (FIFO) ---\n";
    OduncDugum* gez = kuyrukBas;
    int sira = 1;
    while (gez != NULL) {
        cout << sira << ". Kitap ID: " << gez->kitapId
             << " | Ogrenci: " << gez->ogrenciAd << "\n";
        gez = gez->next;
        sira++;
    }
}

void sonIslemleriGoster() {
    if (yiginTepe == NULL) {
        cout << "Henuz kayitli islem gecmisi yok.\n";
        return;
    }

    cout << "\n--- Son Islemler (LIFO) ---\n";
    GecmisDugum* gez = yiginTepe;
    int sira = 1;
    while (gez != NULL) {
        cout << sira << ". " << gez->islemDetay << "\n";
        gez = gez->next;
        sira++;
    }
}

void modul2BellekTemizle() {
    while (kuyrukBas != NULL) {
        OduncDugum* sil = kuyrukBas;
        kuyrukBas = kuyrukBas->next;
        delete sil;
    }
    kuyrukSon = NULL;

    while (yiginTepe != NULL) {
        GecmisDugum* sil = yiginTepe;
        yiginTepe = yiginTepe->next;
        delete sil;
    }
}

void modul2Menu() {
    int secim;

    do {
        system("cls");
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

        switch (secim) {
            case 1:
                kitapAraIdVeyaAd(kitaplariDiziyeAktar());
                break;
            case 2:
                kitaplariSayfayaGoreSirala(kitaplariDiziyeAktar(), true);
                break;
            case 3:
                kitaplariSayfayaGoreSirala(kitaplariDiziyeAktar(), false);
                break;
            case 4:
                kitaplariAdaGoreSirala(kitaplariDiziyeAktar());
                break;
            case 5:
                oduncIstegiEkle();
                break;
            case 6:
                oduncIstegiIsle();
                break;
            case 7:
                oduncKuyrugunuListele();
                break;
            case 8:
                sonIslemleriGoster();
                break;
            case 0:
                cout << "Ana menuye donuluyor.\n";
                break;
            default:
                cout << "Gecersiz secim.\n";
        }

        if (secim != 0) {
            cout << "\nDevam etmek icin Enter'a basin...";
            cin.ignore();
            cin.get();
        }
    } while (secim != 0);
}
