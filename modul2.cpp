#include <iostream>
#include <string>
#include <limits>

using namespace std;

struct StackNode {
    string islemAciklama;
    StackNode* next;

    StackNode(const string& aciklama) : islemAciklama(aciklama), next(nullptr) {}
};

struct QueueNode {
    string ogrenciNo;
    string adSoyad;
    string talepEdilenKitap;
    QueueNode* next;

    QueueNode(const string& no, const string& ad, const string& kitap)
        : ogrenciNo(no), adSoyad(ad), talepEdilenKitap(kitap), next(nullptr) {}
};

class YiginVeKuyrukYonetici {
private:
    StackNode* topNode;
    QueueNode* frontNode;
    QueueNode* rearNode;

    void bellegiTemizle() {
        while (topNode != nullptr) {
            StackNode* sil = topNode;
            topNode = topNode->next;
            delete sil;
        }

        while (frontNode != nullptr) {
            QueueNode* sil = frontNode;
            frontNode = frontNode->next;
            delete sil;
        }
        rearNode = nullptr;
    }

public:
    YiginVeKuyrukYonetici() : topNode(nullptr), frontNode(nullptr), rearNode(nullptr) {}

    ~YiginVeKuyrukYonetici() {
        bellegiTemizle();
    }

    void push(const string& aciklama) {
        StackNode* yeni = new StackNode(aciklama);
        yeni->next = topNode;
        topNode = yeni;
        cout << "[OK] Stack Push: " << aciklama << "\n";
    }

    bool pop(string& cikarilan) {
        if (topNode == nullptr) {
            cout << "[UYARI] Islem gecmisi yigini (Stack) bos.\n";
            return false;
        }
        StackNode* sil = topNode;
        cikarilan = sil->islemAciklama;
        topNode = topNode->next;
        delete sil;
        cout << "[OK] Stack Pop (Geri Alindi): " << cikarilan << "\n";
        return true;
    }

    bool peek(string& enUst) const {
        if (topNode == nullptr) {
            cout << "[UYARI] Yiginda (Stack) gosterilecek kayit yok.\n";
            return false;
        }
        enUst = topNode->islemAciklama;
        cout << "[STACK PEEK/TOP] En ust islem: " << enUst << "\n";
        return true;
    }

    void stackListele() const {
        if (topNode == nullptr) {
            cout << "[BILGI] Islem gecmisi yigini (Stack) bos.\n";
            return;
        }
        cout << "\n--- ISLEM GECMISI YIGINI (STACK - LIFO) ---\n";
        StackNode* curr = topNode;
        int sira = 1;
        while (curr != nullptr) {
            cout << sira++ << ". " << curr->islemAciklama << "\n";
            curr = curr->next;
        }
    }

    void enqueue(const string& no, const string& adSoyad, const string& kitap) {
        QueueNode* yeni = new QueueNode(no, adSoyad, kitap);
        if (rearNode == nullptr) {
            frontNode = rearNode = yeni;
        } else {
            rearNode->next = yeni;
            rearNode = yeni;
        }
        cout << "[OK] Kuyruga eklendi (Enqueue): " << adSoyad << " -> " << kitap << "\n";
    }

    bool dequeue() {
        if (frontNode == nullptr) {
            cout << "[UYARI] Odunc bekleme kuyrugu (Queue) bos.\n";
            return false;
        }
        QueueNode* sil = frontNode;
        cout << "[OK] Siradaki ogrenciye hizmet verildi (Dequeue): "
             << sil->ogrenciNo << " | " << sil->adSoyad << " | Kitap: " << sil->talepEdilenKitap << "\n";
        frontNode = frontNode->next;
        if (frontNode == nullptr) {
            rearNode = nullptr;
        }
        delete sil;
        return true;
    }

    void queueListeleFIFO() const {
        if (frontNode == nullptr) {
            cout << "[BILGI] Bekleyen ogrenci kuyrugu (Queue) bos.\n";
            return;
        }
        cout << "\n--- ODUNC BEKLEME KUYRUGU (QUEUE - FIFO) ---\n";
        QueueNode* curr = frontNode;
        int sira = 1;
        while (curr != nullptr) {
            cout << sira++ << ". No: " << curr->ogrenciNo
                 << " | Ad Soyad: " << curr->adSoyad
                 << " | Kitap: " << curr->talepEdilenKitap << "\n";
            curr = curr->next;
        }
    }

    void temizle() {
        bellegiTemizle();
        cout << "[OK] Stack ve Queue bellegi temizlendi.\n";
    }
};

void modul2Menu() {
    static YiginVeKuyrukYonetici yonetici;
    int secim;

    do {
        cout << "\n--- MODUL 2: YIGIN (STACK) VE KUYRUK (QUEUE) ISLEMLERI ---\n";
        cout << "1. Islem gecmisine ekle (Stack Push)\n";
        cout << "2. Son islemi geri al (Stack Pop)\n";
        cout << "3. En ust islemi gor (Stack Peek)\n";
        cout << "4. Islem gecmisini listele (Stack)\n";
        cout << "5. Odunc kuyruguna ogrenci ekle (Queue Enqueue)\n";
        cout << "6. Siradaki ogrenciye hizmet ver (Queue Dequeue)\n";
        cout << "7. Odunc bekleme kuyrugunu listele (Queue FIFO)\n";
        cout << "8. Yigin ve kuyrugu temizle\n";
        cout << "0. Ana menuye don\n";
        cout << "Seciminiz: ";

        if (!(cin >> secim)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Gecersiz giris. Lutfen sayi girin.\n";
            secim = -1;
            continue;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch (secim) {
            case 1: {
                string aciklama;
                cout << "Islem aciklamasi: ";
                getline(cin, aciklama);
                if (!aciklama.empty()) {
                    yonetici.push(aciklama);
                } else {
                    cout << "Islem aciklamasi bos olamaz.\n";
                }
                break;
            }
            case 2: {
                string cikarilan;
                yonetici.pop(cikarilan);
                break;
            }
            case 3: {
                string enUst;
                yonetici.peek(enUst);
                break;
            }
            case 4:
                yonetici.stackListele();
                break;
            case 5: {
                string no, adSoyad, kitap;
                cout << "Ogrenci No: ";
                getline(cin, no);
                cout << "Ad Soyad: ";
                getline(cin, adSoyad);
                cout << "Talep edilen kitap: ";
                getline(cin, kitap);
                if (!no.empty() && !adSoyad.empty() && !kitap.empty()) {
                    yonetici.enqueue(no, adSoyad, kitap);
                } else {
                    cout << "Ogrenci no, ad soyad ve kitap alanlari bos olamaz.\n";
                }
                break;
            }
            case 6:
                yonetici.dequeue();
                break;
            case 7:
                yonetici.queueListeleFIFO();
                break;
            case 8:
                yonetici.temizle();
                break;
            case 0:
                cout << "Ana menuye donuluyor.\n";
                break;
            default:
                cout << "Gecersiz secim.\n";
                break;
        }
    } while (secim != 0);
}
