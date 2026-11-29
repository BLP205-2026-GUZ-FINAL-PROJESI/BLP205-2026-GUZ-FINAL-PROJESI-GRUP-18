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

public:
    YiginVeKuyrukYonetici() : topNode(nullptr), frontNode(nullptr), rearNode(nullptr) {}

    ~YiginVeKuyrukYonetici() {
        temizle();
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
        string tmp;
        while (topNode != nullptr) {
            pop(tmp);
        }
        while (frontNode != nullptr) {
            dequeue();
        }
    }
};
