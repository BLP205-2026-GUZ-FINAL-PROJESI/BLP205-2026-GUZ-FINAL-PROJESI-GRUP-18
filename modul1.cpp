#include "modul1.h"
#include <iostream>
#include <fstream>
#include <cstdlib>
#include <vector>
#include <sstream>

using namespace std;

struct KitapDugum {
    Kitap kitap;
    KitapDugum* next;
    KitapDugum* prev;
};

struct DuyuruDugum {
    string metin;
    DuyuruDugum* next;
};

KitapDugum* bas = NULL;
KitapDugum* son = NULL;
DuyuruDugum* duyuruBas = NULL;
bool dosyaBirKezOkundu = false;

bool kitapIdVarMi(int id) {
    KitapDugum* gez = bas;

    while (gez != NULL) {
        if (gez->kitap.id == id)
            return true;

        gez = gez->next;
    }

    return false;
}

void kitapEkleBasa() {
    Kitap yeniKitap;
    cout << "Kitap ID: ";
    cin >> yeniKitap.id;

    if (kitapIdVarMi(yeniKitap.id)) {
        cout << "Bu ID zaten kullaniliyor.\n";
        return;
    }

    cin.ignore();
    cout << "Kitap adi: ";
    getline(cin, yeniKitap.ad);
    cout << "Yazar adi: ";
    getline(cin, yeniKitap.yazar);
    cout << "Sayfa sayisi: ";
    cin >> yeniKitap.sayfa;

    if (yeniKitap.sayfa <= 0) {
        cout << "Sayfa sayisi pozitif olmalidir.\n";
        return;
    }

    KitapDugum* yeni = new KitapDugum;
    yeni->kitap = yeniKitap;
    yeni->prev = NULL;
    yeni->next = bas;

    if (bas != NULL)
        bas->prev = yeni;
    else
        son = yeni;

    bas = yeni;
    cout << "Kitap basa eklendi.\n";
}

void kitapEkleSona() {
    Kitap yeniKitap;
    cout << "Kitap ID: ";
    cin >> yeniKitap.id;

    if (kitapIdVarMi(yeniKitap.id)) {
        cout << "Bu ID zaten kullaniliyor.\n";
        return;
    }

    cin.ignore();
    cout << "Kitap adi: ";
    getline(cin, yeniKitap.ad);
    cout << "Yazar adi: ";
    getline(cin, yeniKitap.yazar);
    cout << "Sayfa sayisi: ";
    cin >> yeniKitap.sayfa;

    if (yeniKitap.sayfa <= 0) {
        cout << "Sayfa sayisi pozitif olmalidir.\n";
        return;
    }

    KitapDugum* yeni = new KitapDugum;
    yeni->kitap = yeniKitap;
    yeni->next = NULL;
    yeni->prev = son;

    if (son != NULL)
        son->next = yeni;
    else
        bas = yeni;

    son = yeni;
    cout << "Kitap sona eklendi.\n";
}

void kitapArayaEkle() {
    if (bas == NULL) {
        cout << "Liste bos. Once kitap ekleyin.\n";
        return;
    }

    int hedefID;
    Kitap yeniKitap;

    cout << "Hangi ID'den once eklensin? ";
    cin >> hedefID;

    KitapDugum* hedef = bas;
    while (hedef != NULL && hedef->kitap.id != hedefID)
        hedef = hedef->next;

    if (hedef == NULL) {
        cout << "Belirtilen ID bulunamadi.\n";
        return;
    }

    cout << "Yeni kitap ID: ";
    cin >> yeniKitap.id;

    if (kitapIdVarMi(yeniKitap.id)) {
        cout << "Bu ID zaten kullaniliyor.\n";
        return;
    }

    cin.ignore();
    cout << "Kitap adi: ";
    getline(cin, yeniKitap.ad);
    cout << "Yazar adi: ";
    getline(cin, yeniKitap.yazar);
    cout << "Sayfa sayisi: ";
    cin >> yeniKitap.sayfa;

    if (yeniKitap.sayfa <= 0) {
        cout << "Sayfa sayisi pozitif olmalidir.\n";
        return;
    }

    KitapDugum* yeni = new KitapDugum;
    yeni->kitap = yeniKitap;
    yeni->next = hedef;
    yeni->prev = hedef->prev;

    if (hedef->prev != NULL)
        hedef->prev->next = yeni;
    else
        bas = yeni;

    hedef->prev = yeni;
    cout << "Kitap araya eklendi.\n";
}

void kitapSil() {
    if (bas == NULL) {
        cout << "Liste bos.\n";
        return;
    }

    int id;
    cout << "Silinecek kitap ID: ";
    cin >> id;

    KitapDugum* gez = bas;
    while (gez != NULL && gez->kitap.id != id)
        gez = gez->next;

    if (gez == NULL) {
        cout << "Kitap bulunamadi.\n";
        return;
    }

    if (gez->prev != NULL)
        gez->prev->next = gez->next;
    else
        bas = gez->next;

    if (gez->next != NULL)
        gez->next->prev = gez->prev;
    else
        son = gez->prev;

    delete gez;
    cout << "Kitap silindi.\n";
}

void kitaplariIleriListele() {
    if (bas == NULL) {
        cout << "Kitap listesi bos.\n";
        return;
    }

    KitapDugum* gez = bas;
    while (gez != NULL) {
        cout << "ID: " << gez->kitap.id
             << " | Kitap: " << gez->kitap.ad
             << " | Yazar: " << gez->kitap.yazar
             << " | Sayfa: " << gez->kitap.sayfa << "\n";
        gez = gez->next;
    }
}

void kitaplariGeriListele() {
    if (son == NULL) {
        cout << "Kitap listesi bos.\n";
        return;
    }

    KitapDugum* gez = son;
    while (gez != NULL) {
        cout << "ID: " << gez->kitap.id
             << " | Kitap: " << gez->kitap.ad
             << " | Yazar: " << gez->kitap.yazar
             << " | Sayfa: " << gez->kitap.sayfa << "\n";
        gez = gez->prev;
    }
}

void katalogAnalizi() {
    if (bas == NULL) {
        cout << "Analiz yapilacak kitap bulunmuyor.\n";
        return;
    }

    int kitapSayisi = 0;
    int toplamSayfa = 0;
    int enAz = bas->kitap.sayfa;
    int enCok = bas->kitap.sayfa;
    KitapDugum* enAzKitap = bas;
    KitapDugum* enCokKitap = bas;

    KitapDugum* gez = bas;
    while (gez != NULL) {
        kitapSayisi++;
        toplamSayfa += gez->kitap.sayfa;

        if (gez->kitap.sayfa < enAz) {
            enAz = gez->kitap.sayfa;
            enAzKitap = gez;
        }

        if (gez->kitap.sayfa > enCok) {
            enCok = gez->kitap.sayfa;
            enCokKitap = gez;
        }

        gez = gez->next;
    }

    cout << "Toplam kitap sayisi: " << kitapSayisi << "\n";
    cout << "Toplam sayfa sayisi: " << toplamSayfa << "\n";
    cout << "Ortalama sayfa sayisi: " << toplamSayfa / kitapSayisi << "\n";
    cout << "En az sayfali: " << enAzKitap->kitap.ad
         << " (" << enAz << " sayfa)\n";
    cout << "En cok sayfali: " << enCokKitap->kitap.ad
         << " (" << enCok << " sayfa)\n";

    int esik;
    cout << "Sayfa esigi girin: ";
    cin >> esik;

    cout << "Esikten fazla sayfasi olan kitaplar:\n";
    gez = bas;
    bool bulundu = false;

    while (gez != NULL) {
        if (gez->kitap.sayfa > esik) {
            cout << gez->kitap.ad << " - " << gez->kitap.sayfa << " sayfa\n";
            bulundu = true;
        }
        gez = gez->next;
    }

    if (!bulundu)
        cout << "Bu esigi asan kitap yok.\n";
}

void duyuruEkle() {
    cin.ignore();
    string metin;
    cout << "Duyuru metni: ";
    getline(cin, metin);

    DuyuruDugum* yeni = new DuyuruDugum;
    yeni->metin = metin;

    if (duyuruBas == NULL) {
        duyuruBas = yeni;
        yeni->next = yeni;
    } else {
        DuyuruDugum* sonDuyuru = duyuruBas;

        while (sonDuyuru->next != duyuruBas)
            sonDuyuru = sonDuyuru->next;

        sonDuyuru->next = yeni;
        yeni->next = duyuruBas;
    }

    cout << "Duyuru eklendi.\n";
}

void duyurulariListele() {
    if (duyuruBas == NULL) {
        cout << "Duyuru bulunmuyor.\n";
        return;
    }

    DuyuruDugum* gez = duyuruBas;
    int sira = 1;

    cout << "Duyuru listesi:\n";
    do {
        cout << sira << ". " << gez->metin << "\n";
        gez = gez->next;
        sira++;
    } while (gez != duyuruBas);
}

void dosyayaYaz() {
    ofstream dosya("kitaplar.txt");

    if (!dosya.is_open()) {
        cout << "Dosya yazmak icin acilamadi.\n";
        return;
    }

    KitapDugum* gez = bas;
    while (gez != NULL) {
        dosya << gez->kitap.id << "|"
              << gez->kitap.ad << "|"
              << gez->kitap.yazar << "|"
              << gez->kitap.sayfa << "\n";
        gez = gez->next;
    }

    dosya.close();
    cout << "Kitaplar kitaplar.txt dosyasina kaydedildi.\n";
}

void dosyadanOku() {
    ifstream dosya("kitaplar.txt");

    if (!dosya.is_open()) {
        cout << "Kayit dosyasi bulunamadi. Yeni listeyle devam ediliyor.\n";
        return;
    }

    string satir;
    while (getline(dosya, satir)) {
        stringstream ss(satir);
        string idMetin, ad, yazar, sayfaMetin;

        getline(ss, idMetin, '|');
        getline(ss, ad, '|');
        getline(ss, yazar, '|');
        getline(ss, sayfaMetin);

        if (idMetin.empty() || ad.empty() || yazar.empty() || sayfaMetin.empty())
            continue;

        int id = 0;
        int sayfa = 0;

        try {
            id = stoi(idMetin);
            sayfa = stoi(sayfaMetin);
        } catch (...) {
            continue;
        }

        if (sayfa <= 0 || kitapIdVarMi(id))
            continue;

        KitapDugum* yeni = new KitapDugum;
        yeni->kitap.id = id;
        yeni->kitap.ad = ad;
        yeni->kitap.yazar = yazar;
        yeni->kitap.sayfa = sayfa;
        yeni->next = NULL;
        yeni->prev = son;

        if (son != NULL)
            son->next = yeni;
        else
            bas = yeni;

        son = yeni;
    }

    dosya.close();
    cout << "Dosyadaki kitaplar yuklendi.\n";
}

vector<Kitap> kitaplariDiziyeAktar() {
    vector<Kitap> kitaplar;
    KitapDugum* gez = bas;

    while (gez != NULL) {
        kitaplar.push_back(gez->kitap);
        gez = gez->next;
    }

    return kitaplar;
}

void modul1BellekTemizle() {
    while (bas != NULL) {
        KitapDugum* silinecek = bas;
        bas = bas->next;
        delete silinecek;
    }
    son = NULL;

    if (duyuruBas != NULL) {
        DuyuruDugum* gez = duyuruBas->next;

        while (gez != duyuruBas) {
            DuyuruDugum* silinecek = gez;
            gez = gez->next;
            delete silinecek;
        }

        delete duyuruBas;
        duyuruBas = NULL;
    }
}

void modul1Menu() {
    if (!dosyaBirKezOkundu) {
        dosyadanOku();
        dosyaBirKezOkundu = true;
    }

    int secim;

    do {
        system("cls");
        cout << "\n--- MODUL 1: BAGLI LISTELER VE DOSYA ISLEMLERI ---\n";
        cout << "1. Kitap basa ekle\n";
        cout << "2. Kitap sona ekle\n";
        cout << "3. Belirtilen ID'den once kitap ekle\n";
        cout << "4. Kitap sil\n";
        cout << "5. Kitaplari bastan sona listele\n";
        cout << "6. Kitaplari sondan basa listele\n";
        cout << "7. Katalog analizi\n";
        cout << "8. Duyuru ekle\n";
        cout << "9. Duyurulari listele\n";
        cout << "10. Kitaplari dosyaya kaydet\n";
        cout << "11. Dosyadan kitaplari oku\n";
        cout << "0. Ana menuye don\n";
        cout << "Seciminiz: ";
        cin >> secim;

        switch (secim) {
            case 1: kitapEkleBasa(); break;
            case 2: kitapEkleSona(); break;
            case 3: kitapArayaEkle(); break;
            case 4: kitapSil(); break;
            case 5: kitaplariIleriListele(); break;
            case 6: kitaplariGeriListele(); break;
            case 7: katalogAnalizi(); break;
            case 8: duyuruEkle(); break;
            case 9: duyurulariListele(); break;
            case 10: dosyayaYaz(); break;
            case 11: dosyadanOku(); break;
            case 0: cout << "Ana menuye donuluyor.\n"; break;
            default: cout << "Gecersiz secim.\n";
             
        }


    } while (secim != 0);
}