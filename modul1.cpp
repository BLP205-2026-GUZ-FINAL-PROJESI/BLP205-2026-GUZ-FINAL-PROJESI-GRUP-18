#include "modul1.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <cstdlib>
using namespace std;

// kitaplar için çift yönlü bağlı liste düğümü
struct BookNode {
    Kitap data;
    BookNode* prev;
    BookNode* next;
};

// duyurular için dairesel bağlı liste düğümü
struct AnnouncementNode {
    string text;
    AnnouncementNode* next;
};

static BookNode* head = NULL;
static BookNode* tail = NULL;
static AnnouncementNode* announcementHead = NULL;
static bool yuklendi = false; // dosya daha önce yüklendi mi

// girilen id listede var mı diye bakar
static bool kitapVarMi(int id) {
    BookNode* p = head;
    while (p != NULL) {
        if (p->data.id == id) {
            return true;
        }
        p = p->next;
    }
    return false;
}

// yeni düğüm oluşturup listenin sonuna ekler
static void kitapEkleSona(Kitap b) {
    BookNode* n = new BookNode;
    n->data = b;
    n->next = NULL;
    n->prev = tail;

    if (head == NULL) {
        head = n;
        tail = n;
    } else {
        tail->next = n;
        tail = n;
    }
}

// bütün kitapları dosyaya yazar id ad yazar sayfa şeklinde
static void dosyayaKaydet() {
    ofstream out("kitaplar.txt");
    BookNode* p = head;
    while (p != NULL) {
        out << p->data.id << "|" << p->data.ad << "|"
            << p->data.yazar << "|" << p->data.sayfa << "\n";
        p = p->next;
    }
    out.close();
}

// program açılınca dosyadaki kitapları listeye yükler
static void dosyadanYukle() {
    if (yuklendi) {
        return;
    }
    yuklendi = true;
    ifstream in("kitaplar.txt");
    if (!in) {
        return; // dosya yoksa boş başla
    }

    string line;
    while (getline(in, line)) {
        stringstream ss(line);
        string id, ad, yazar, sayfa;
        getline(ss, id, '|');
        getline(ss, ad, '|');
        getline(ss, yazar, '|');
        getline(ss, sayfa);

        Kitap b;
        b.id = atoi(id.c_str());
        b.ad = ad;
        b.yazar = yazar;
        b.sayfa = atoi(sayfa.c_str());

        if (!kitapVarMi(b.id)) {
            kitapEkleSona(b);
        }
    }
    in.close();
}

// kitap bilgilerini kullanıcıdan alır hata varsa false döner
// üç ekleme fonksiyonunda da aynı kodu yazmamak için ayrı fonksiyon yaptım
static bool kitapBilgisiAl(Kitap &b) {
    cout << "Kitap ID: ";
    if (!(cin >> b.id)) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Gecersiz ID.\n";
        return false;
    }
    cin.ignore(1000, '\n');

    if (kitapVarMi(b.id)) {
        cout << "Bu ID zaten var.\n";
        return false;
    }

    cout << "Kitap adi: ";
    getline(cin, b.ad);
    cout << "Yazar adi: ";
    getline(cin, b.yazar);

    cout << "Sayfa sayisi: ";
    if (!(cin >> b.sayfa) || b.sayfa <= 0) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Sayfa sayisi gecersiz.\n";
        return false;
    }
    cin.ignore(1000, '\n');

    // dosyada ayırıcı olarak dikey çizgi kullandığım için isimlerde olmamalı
    if (b.ad.find('|') != string::npos || b.yazar.find('|') != string::npos) {
        cout << "Isimde | kullanilamaz.\n";
        return false;
    }
    return true;
}

// reverse true ise sondan başa false ise baştan sona yazdırır
static void kitapListele(bool reverse = false) {
    BookNode* p;
    if (reverse) {
        p = tail;
    } else {
        p = head;
    }

    if (p == NULL) {
        cout << "Katalog bos.\n";
        return;
    }

    cout << "\n--- KITAP KATALOGU ---\n";
    while (p != NULL) {
        cout << "ID: " << p->data.id << " | " << p->data.ad
             << " | " << p->data.yazar << " | " << p->data.sayfa << " sayfa\n";
        if (reverse) {
            p = p->prev;
        } else {
            p = p->next;
        }
    }
}

static void kitapEkle() {
    Kitap b;
    if (!kitapBilgisiAl(b)) {
        return;
    }
    kitapEkleSona(b);
    dosyayaKaydet();
    cout << "Kitap eklendi.\n";
}

static void basaEkle() {
    Kitap b;
    if (!kitapBilgisiAl(b)) {
        return;
    }

    BookNode* n = new BookNode;
    n->data = b;
    n->prev = NULL;
    n->next = head;

    if (head != NULL) {
        head->prev = n; // eski ilk düğüm yeni düğümü göstersin
    } else {
        tail = n;       // liste boşsa tail de bu düğüm olur
    }
    head = n;

    dosyayaKaydet();
    cout << "Kitap basa eklendi.\n";
}

static void hedefOncesineEkle() {
    int hedef;
    cout << "Hangi ID'li kitabin oncesine eklenecek: ";
    if (!(cin >> hedef)) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Gecersiz ID.\n";
        return;
    }
    cin.ignore(1000, '\n');

    // hedef düğümü bul
    BookNode* target = head;
    while (target != NULL && target->data.id != hedef) {
        target = target->next;
    }
    if (target == NULL) {
        cout << "Hedef kitap bulunamadi.\n";
        return;
    }

    Kitap b;
    if (!kitapBilgisiAl(b)) {
        return;
    }

    BookNode* n = new BookNode;
    n->data = b;
    n->next = target;
    n->prev = target->prev;

    if (target->prev != NULL) {
        target->prev->next = n;
    } else {
        head = n; // hedef ilk düğümdü yeni düğüm başa geçti
    }
    target->prev = n;

    dosyayaKaydet();
    cout << "Kitap eklendi.\n";
}

static void kitapSil() {
    int id;
    cout << "Silinecek kitap ID: ";
    if (!(cin >> id)) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Gecersiz ID.\n";
        return;
    }
    cin.ignore(1000, '\n');

    BookNode* p = head;
    while (p != NULL && p->data.id != id) {
        p = p->next;
    }
    if (p == NULL) {
        cout << "Kitap bulunamadi.\n";
        return;
    }

    // önceki ve sonraki düğümü birbirine bağla
    if (p->prev != NULL) {
        p->prev->next = p->next;
    } else {
        head = p->next; // ilk düğüm siliniyor
    }

    if (p->next != NULL) {
        p->next->prev = p->prev;
    } else {
        tail = p->prev; // son düğüm siliniyor
    }

    delete p;
    dosyayaKaydet();
    cout << "Kitap silindi.\n";
}

static void katalogAnalizi() {
    if (head == NULL) {
        cout << "Kitap yok.\n";
        return;
    }

    int count = 0;
    int total = 0;
    BookNode* minNode = head;
    BookNode* maxNode = head;

    // tüm listeyi gezip toplam en az ve en çok sayfalı kitabı bul
    BookNode* p = head;
    while (p != NULL) {
        count++;
        total += p->data.sayfa;
        if (p->data.sayfa < minNode->data.sayfa) {
            minNode = p;
        }
        if (p->data.sayfa > maxNode->data.sayfa) {
            maxNode = p;
        }
        p = p->next;
    }

    cout << "Toplam kitap: " << count << endl;
    cout << "Toplam sayfa: " << total << endl;
    cout << "Ortalama sayfa: " << (double)total / count << endl;
    cout << "En az sayfali: " << minNode->data.ad << " (" << minNode->data.sayfa << ")" << endl;
    cout << "En cok sayfali: " << maxNode->data.ad << " (" << maxNode->data.sayfa << ")" << endl;

    int limit;
    cout << "Sayfa esigi: ";
    if (!(cin >> limit)) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Gecersiz esik.\n";
        return;
    }
    cin.ignore(1000, '\n');

    cout << "Esigi asan kitaplar:\n";
    p = head;
    while (p != NULL) {
        if (p->data.sayfa > limit) {
            cout << p->data.ad << " - " << p->data.sayfa << " sayfa\n";
        }
        p = p->next;
    }
}

static void duyuruEkle() {
    string s;
    cout << "Duyuru: ";
    getline(cin, s);

    AnnouncementNode* n = new AnnouncementNode;
    n->text = s;

    if (announcementHead == NULL) {
        announcementHead = n;
        n->next = n; // tek düğüm kendini gösterir
    } else {
        // son düğümü bul next değeri head olan düğüm
        AnnouncementNode* p = announcementHead;
        while (p->next != announcementHead) {
            p = p->next;
        }
        p->next = n;
        n->next = announcementHead; // daire kapansın
    }
    cout << "Duyuru eklendi.\n";
}

static void duyuruListele() {
    if (announcementHead == NULL) {
        cout << "Duyuru yok.\n";
        return;
    }

    cout << "--- DUYURULAR ---\n";
    AnnouncementNode* p = announcementHead;
    // liste dairesel olduğu için NULL değerine gelmez başa dönünce durur
    do {
        cout << "- " << p->text << endl;
        p = p->next;
    } while (p != announcementHead);
}

// diğer modüllerin kullanması için listeyi vector yapısına çevirir
vector<Kitap> kitaplariDiziyeAktar() {
    dosyadanYukle(); // modul 1 açılmadan çağrılırsa kitaplar yine gelsin
    vector<Kitap> result;
    BookNode* p = head;
    while (p != NULL) {
        result.push_back(p->data);
        p = p->next;
    }
    return result;
}

void modul1Menu() {
    dosyadanYukle();

    int secim;
    do {
        cout << "\n--- MODUL 1: KITAP VE DUYURU ---\n";
        cout << "1. Kitap sona ekle\n";
        cout << "2. Kitap basa ekle\n";
        cout << "3. Hedef ID oncesine ekle\n";
        cout << "4. ID'ye gore kitap sil\n";
        cout << "5. Bastan sona listele\n";
        cout << "6. Sondan basa listele\n";
        cout << "7. Katalog analizi\n";
        cout << "8. Duyuru ekle\n";
        cout << "9. Duyurulari listele\n";
        cout << "0. Ana menu\n";
        cout << "Secim: ";

        if (!(cin >> secim)) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Gecersiz secim.\n";
            secim = -1;
            continue;
        }
        cin.ignore(1000, '\n');

        switch (secim) {
            case 1: kitapEkle(); break;
            case 2: basaEkle(); break;
            case 3: hedefOncesineEkle(); break;
            case 4: kitapSil(); break;
            case 5: kitapListele(false); break;
            case 6: kitapListele(true); break;
            case 7: katalogAnalizi(); break;
            case 8: duyuruEkle(); break;
            case 9: duyuruListele(); break;
            case 0: break;
            default: cout << "Gecersiz secim.\n";
        }
    } while (secim != 0);
}

// program kapanırken ayrılan belleği geri verir
void modul1BellekTemizle() {
    while (head != NULL) {
        BookNode* p = head;
        head = head->next;
        delete p;
    }
    tail = NULL;

    if (announcementHead != NULL) {
        AnnouncementNode* p = announcementHead->next;
        while (p != announcementHead) {
            AnnouncementNode* sonraki = p->next;
            delete p;
            p = sonraki;
        }
        delete announcementHead;
        announcementHead = NULL;
    }
}