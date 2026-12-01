#include "modul1.h"
#include <iostream>
#include <fstream>
#include <cstdlib>
#include <vector>
#include <sstream>

using namespace std;

// Kitaplar için çift yönlü bağlı liste düğümü
struct KitapDugum {
    Kitap kitap;
    KitapDugum* next; // Sonraki kitap
    KitapDugum* prev; // Önceki kitap
};

// Duyurular için dairesel bağlı liste düğümü
struct DuyuruDugum {
    string metin;
    DuyuruDugum* next;
};

KitapDugum* bas = NULL;                  // Kitap listesinin başı
KitapDugum* son = NULL;                  // Kitap listesinin sonu
DuyuruDugum* duyuru_bas = NULL;          // Duyuru listesinin başı
bool dosya_bir_kez_okundu = false;       // Menü her açıldığında dosya tekrar okunmasın diye

// Aynı ID'ye sahip kitap var mı diye listeyi gezip kontrol eder
bool kitapIdVarMi(int id) {
    for (KitapDugum* gez = bas; gez != NULL; gez = gez->next) {
        if (gez->kitap.id == id)
            return true;
    }
    return false;
}

// Kitap bilgilerini kullanıcıdan alır, geçersizse false döner
// Üç ekleme fonksiyonunda aynı kodu tekrar yazmamak için kullanılır
bool kitapBilgisiAl(Kitap& k) {
    cout << "Kitap ID: ";
    cin >> k.id;

    // ID daha önce kullanıldıysa eklemeyi iptal et
    if (kitapIdVarMi(k.id)) {
        cout << "Bu ID zaten kullanılıyor.\n";
        return false;
    }

    cin.ignore(); // cin >> işleminden kalan Enter'ı temizler
    cout << "Kitap adı: ";
    getline(cin, k.ad);
    cout << "Yazar adı: ";
    getline(cin, k.yazar);
    cout << "Sayfa sayısı: ";
    cin >> k.sayfa;

    // Sayfa sayısı 0 veya negatif olamaz
    if (k.sayfa <= 0) {
        cout << "Sayfa sayısı pozitif olmalıdır.\n";
        return false;
    }
    return true;
}

// Verilen kitabı listenin sonuna ekler (menü ve dosya okuma kullanıyor)
void sonaEkle(Kitap k) {
    KitapDugum* yeni = new KitapDugum;
    yeni->kitap = k;
    yeni->next = NULL;  // Sona eklendiği için arkasında kimse yok
    yeni->prev = son;   // Öncesi şu anki son düğüm

    // Liste boşsa yeni düğüm aynı zamanda baş olur
    if (son == NULL)
        bas = yeni;
    else
        son->next = yeni;

    son = yeni;
}

// Kitabı listenin başına ekler
void kitapEkleBasa() {
    Kitap k;
    if (!kitapBilgisiAl(k))
        return;

    KitapDugum* yeni = new KitapDugum;
    yeni->kitap = k;
    yeni->prev = NULL;  // Başa eklendiği için öncesinde kimse yok
    yeni->next = bas;   // Sonrası eski ilk düğüm

    // Liste boşsa yeni düğüm aynı zamanda son olur
    if (bas == NULL)
        son = yeni;
    else
        bas->prev = yeni;

    bas = yeni;
    cout << "Kitap başa eklendi.\n";
}

// Kitabı listenin sonuna ekler
void kitapEkleSona() {
    Kitap k;
    if (!kitapBilgisiAl(k))
        return;

    sonaEkle(k);
    cout << "Kitap sona eklendi.\n";
}

// Girilen ID'li kitabın önüne yeni kitap ekler
void kitapArayaEkle() {
    if (bas == NULL) {
        cout << "Liste boş. Önce kitap ekleyin.\n";
        return;
    }

    int hedef_id;
    cout << "Hangi ID'den önce eklensin? ";
    cin >> hedef_id;

    // Hedef kitabı bulana kadar listede ilerliyoruz
    KitapDugum* hedef = bas;
    while (hedef != NULL && hedef->kitap.id != hedef_id)
        hedef = hedef->next;

    if (hedef == NULL) {
        cout << "Belirtilen ID bulunamadı.\n";
        return;
    }

    Kitap k;
    if (!kitapBilgisiAl(k))
        return;

    // Yeni düğümü hedefle hedefin öncesindeki düğümün arasına koyuyoruz
    KitapDugum* yeni = new KitapDugum;
    yeni->kitap = k;
    yeni->next = hedef;
    yeni->prev = hedef->prev;

    // Hedef ilk düğümse yeni düğüm artık başa geçiyor
    if (hedef->prev == NULL)
        bas = yeni;
    else
        hedef->prev->next = yeni;

    hedef->prev = yeni;
    cout << "Kitap araya eklendi.\n";
}

// ID'si girilen kitabı listeden siler
void kitapSil() {
    if (bas == NULL) {
        cout << "Liste boş.\n";
        return;
    }

    int id;
    cout << "Silinecek kitap ID: ";
    cin >> id;

    // Silinecek düğümü buluyoruz
    KitapDugum* gez = bas;
    while (gez != NULL && gez->kitap.id != id)
        gez = gez->next;

    if (gez == NULL) {
        cout << "Kitap bulunamadı.\n";
        return;
    }

    // Önceki ve sonraki düğümleri birbirine bağlıyoruz
    // Silinen baş ise başı, son ise sonu güncellememiz lazım
    if (gez->prev == NULL)
        bas = gez->next;
    else
        gez->prev->next = gez->next;

    if (gez->next == NULL)
        son = gez->prev;
    else
        gez->next->prev = gez->prev;

    delete gez; // Bellekten sil
    cout << "Kitap silindi.\n";
}

// Tek bir kitabın bilgilerini ekrana yazar
void kitapYazdir(Kitap k) {
    cout << "ID: " << k.id
         << " | Kitap: " << k.ad
         << " | Yazar: " << k.yazar
         << " | Sayfa: " << k.sayfa << "\n";
}

// Kitapları baştan sona listeler
void kitaplariIleriListele() {
    if (bas == NULL) {
        cout << "Kitap listesi boş.\n";
        return;
    }

    for (KitapDugum* gez = bas; gez != NULL; gez = gez->next)
        kitapYazdir(gez->kitap);
}

// Kitapları sondan başa listeler
// Çift yönlü liste olduğu için prev ile geriye gidebiliyoruz
void kitaplariGeriListele() {
    if (son == NULL) {
        cout << "Kitap listesi boş.\n";
        return;
    }

    for (KitapDugum* gez = son; gez != NULL; gez = gez->prev)
        kitapYazdir(gez->kitap);
}

// Toplam, ortalama, en az ve en çok sayfalı kitapları hesaplar
void katalogAnalizi() {
    if (bas == NULL) {
        cout << "Analiz yapılacak kitap bulunmuyor.\n";
        return;
    }

    int sayi = 0;
    int toplam = 0;
    KitapDugum* enAz = bas;   // En az sayfalı kitap
    KitapDugum* enCok = bas;  // En çok sayfalı kitap

    // Tek döngüde bütün hesaplamaları yapıyoruz
    for (KitapDugum* gez = bas; gez != NULL; gez = gez->next) {
        sayi++;
        toplam += gez->kitap.sayfa;

        if (gez->kitap.sayfa < enAz->kitap.sayfa)
            enAz = gez;
        if (gez->kitap.sayfa > enCok->kitap.sayfa)
            enCok = gez;
    }

    cout << "Toplam kitap sayısı: " << sayi << "\n";
    cout << "Toplam sayfa sayısı: " << toplam << "\n";
    cout << "Ortalama sayfa sayısı: " << toplam / sayi << "\n";
    cout << "En az sayfalı: " << enAz->kitap.ad << " (" << enAz->kitap.sayfa << " sayfa)\n";
    cout << "En çok sayfalı: " << enCok->kitap.ad << " (" << enCok->kitap.sayfa << " sayfa)\n";

    // Kullanıcının girdiği eşikten fazla sayfası olan kitapları yazdırıyoruz
    int esik;
    cout << "Sayfa eşiği girin: ";
    cin >> esik;

    cout << "Eşikten fazla sayfası olan kitaplar:\n";
    bool bulundu = false; // Hiç kitap bulunamazsa mesaj vermek için

    for (KitapDugum* gez = bas; gez != NULL; gez = gez->next) {
        if (gez->kitap.sayfa > esik) {
            cout << gez->kitap.ad << " - " << gez->kitap.sayfa << " sayfa\n";
            bulundu = true;
        }
    }

    if (!bulundu)
        cout << "Bu eşiği aşan kitap yok.\n";
}

// Duyuruyu dairesel listenin sonuna ekler
void duyuruEkle() {
    cin.ignore();
    string metin;
    cout << "Duyuru metni: ";
    getline(cin, metin);

    DuyuruDugum* yeni = new DuyuruDugum;
    yeni->metin = metin;

    if (duyuru_bas == NULL) {
        // İlk duyuru, dairesel olduğu için next'i kendini gösteriyor
        duyuru_bas = yeni;
        yeni->next = yeni;
    } else {
        // Son duyuruyu bulup arkasına yeni duyuruyu ekliyoruz
        DuyuruDugum* son_duyuru = duyuru_bas;
        while (son_duyuru->next != duyuru_bas)
            son_duyuru = son_duyuru->next;

        son_duyuru->next = yeni;
        yeni->next = duyuru_bas; // Daireyi kapatıyoruz
    }

    cout << "Duyuru eklendi.\n";
}

// Bütün duyuruları sırayla yazdırır
void duyurulariListele() {
    if (duyuru_bas == NULL) {
        cout << "Duyuru bulunmuyor.\n";
        return;
    }

    DuyuruDugum* gez = duyuru_bas;
    int sira = 1;

    cout << "Duyuru listesi:\n";

    // Dairesel liste olduğu için NULL'a değil, başa dönene kadar gidiyoruz
    // do-while kullandık ki ilk eleman da yazılsın
    do {
        cout << sira << ". " << gez->metin << "\n";
        gez = gez->next;
        sira++;
    } while (gez != duyuru_bas);
}

// Kitapları id|ad|yazar|sayfa şeklinde kitaplar.txt dosyasına yazar
void dosyayaYaz() {
    ofstream dosya("kitaplar.txt");

    if (!dosya.is_open()) {
        cout << "Dosya yazmak için açılamadı.\n";
        return;
    }

    for (KitapDugum* gez = bas; gez != NULL; gez = gez->next) {
        dosya << gez->kitap.id << "|" << gez->kitap.ad << "|"
              << gez->kitap.yazar << "|" << gez->kitap.sayfa << "\n";
    }

    dosya.close();
    cout << "Kitaplar kitaplar.txt dosyasına kaydedildi.\n";
}

// kitaplar.txt dosyasını satır satır okuyup kitapları listeye ekler
void dosyadanOku() {
    ifstream dosya("kitaplar.txt");

    // Dosya yoksa program çökmeyip boş listeyle devam etsin
    if (!dosya.is_open()) {
        cout << "Kayıt dosyası bulunamadı. Yeni listeyle devam ediliyor.\n";
        return;
    }

    string satir;
    while (getline(dosya, satir)) {
        stringstream ss(satir);
        string id, ad, yazar, sayfa;

        // Satırı | işaretine göre parçalıyoruz
        getline(ss, id, '|');
        getline(ss, ad, '|');
        getline(ss, yazar, '|');
        getline(ss, sayfa);

        // Eksik alanı olan bozuk satırları atlıyoruz
        if (id == "" || ad == "" || yazar == "" || sayfa == "")
            continue;

        Kitap k;
        k.id = atoi(id.c_str());         // Yazıyı sayıya çeviriyoruz
        k.ad = ad;
        k.yazar = yazar;
        k.sayfa = atoi(sayfa.c_str());

        // Geçersiz sayfa veya aynı ID'li kitap varsa atla
        if (k.sayfa <= 0 || kitapIdVarMi(k.id))
            continue;

        sonaEkle(k);
    }

    dosya.close();
    cout << "Dosyadaki kitaplar yüklendi.\n";
}

// Diğer modüller (2 ve 3) kitaplara bu fonksiyonla ulaşıyor
// Listenin kopyasını vector olarak veriyor, asıl listeyi bozmuyor
vector<Kitap> kitaplariDiziyeAktar() {
    vector<Kitap> kitaplar;

    for (KitapDugum* gez = bas; gez != NULL; gez = gez->next)
        kitaplar.push_back(gez->kitap);

    return kitaplar;
}

// Program kapanırken new ile oluşturduğumuz bütün düğümleri siler
void modul1BellekTemizle() {
    // Kitap listesini baştan sona siliyoruz
    while (bas != NULL) {
        KitapDugum* silinecek = bas;
        bas = bas->next; // Önce başı ilerletiyoruz, yoksa next'e ulaşamayız
        delete silinecek;
    }
    son = NULL;

    if (duyuru_bas != NULL) {
        // Dairesel listede sonsuz döngüye girmemek için önce daireyi kırıyoruz
        // Sonra normal liste gibi siliyoruz
        DuyuruDugum* son_duyuru = duyuru_bas;
        while (son_duyuru->next != duyuru_bas)
            son_duyuru = son_duyuru->next;

        son_duyuru->next = NULL;

        while (duyuru_bas != NULL) {
            DuyuruDugum* silinecek = duyuru_bas;
            duyuru_bas = duyuru_bas->next;
            delete silinecek;
        }
    }
}

void modul1Menu() {

    if (!dosya_bir_kez_okundu) {
        dosyadanOku();
        dosya_bir_kez_okundu = true;
    }

    int secim;

    do {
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