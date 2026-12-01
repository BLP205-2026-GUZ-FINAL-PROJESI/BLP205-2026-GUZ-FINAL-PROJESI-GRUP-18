
#include "modul4.h"
#include <iostream>
#include <iomanip>
#include <limits>
#include <vector>
#include <queue>
#include <stack>
#include <algorithm>

using namespace std;

// Girilen bina seciminin 1 ile MAX_BINA arasinda olup olmadigini kontrol eder
bool KampusGrafi::gecerliBinaMi(int secim) const {
    return (secim >= 1 && secim <= MAX_BINA);
}

// Yapici fonksiyon: Ornek kampüs modelindeki 6 birimi ve aralarindaki mesafeleri yukler
KampusGrafi::KampusGrafi() {
    // Kampus dugumlerinin (birimlerinin) isim atamalari
    binalar[0] = "Merkez Kutuphane";
    binalar[1] = "MYO Bilgisayar Lab.";
    binalar[2] = "Muhendislik Binasi";
    binalar[3] = "Ogrenci Isleri";
    binalar[4] = "Yemekhane ve Sosyal Alan";
    binalar[5] = "Konferans Salonu";

    // Baslangicta tum hucreleri 0 yap (0: dogrudan yol/baglanti yok anlamina gelir)
    for (int i = 0; i < MAX_BINA; i++) {
        for (int j = 0; j < MAX_BINA; j++) {
            komsulukMatrisi[i][j] = 0;
        }
    }

    // Kampus birimleri arasindaki cift yonlu yurume mesafelerinin (metre) tanimlanmasi
    baglantiEkle(0, 1, 120); // Merkez Kutuphane <-> MYO Bilgisayar Lab. (120m)
    baglantiEkle(0, 3, 90);  // Merkez Kutuphane <-> Ogrenci Isleri (90m)
    baglantiEkle(1, 2, 150); // MYO Bilgisayar Lab. <-> Muhendislik Binasi (150m)
    baglantiEkle(1, 4, 180); // MYO Bilgisayar Lab. <-> Yemekhane ve Sosyal Alan (180m)
    baglantiEkle(2, 3, 140); // Muhendislik Binasi <-> Ogrenci Isleri (140m)
    baglantiEkle(2, 5, 210); // Muhendislik Binasi <-> Konferans Salonu (210m)
    baglantiEkle(3, 4, 110); // Ogrenci Isleri <-> Yemekhane ve Sosyal Alan (110m)
    baglantiEkle(4, 5, 160); // Yemekhane ve Sosyal Alan <-> Konferans Salonu (160m)
}

// Graf yonsuz oldugu icin u-v ve v-u hucrelerine ayni mesafe degerini yazar
void KampusGrafi::baglantiEkle(int u, int v, int mesafe) {
    if (u >= 0 && u < MAX_BINA && v >= 0 && v < MAX_BINA && mesafe > 0) {
        komsulukMatrisi[u][v] = mesafe;
        komsulukMatrisi[v][u] = mesafe;
    }
}

// Kullanicinin bina numarasini kolay secebilmesi icin tum birimleri listeler
void KampusGrafi::binalariListele() const {
    cout << "\n--- Kampus Birimleri ---\n";
    for (int i = 0; i < MAX_BINA; i++) {
        cout << (i + 1) << ". " << binalar[i] << "\n";
    }
}

// 2 boyutlu komsuluk matrisini hizali bir tablo halinde konsola yazdirir
void KampusGrafi::komsulukMatrisiniYazdir() const {
    cout << "\n=== KAMPUS KOMSULUK MATRISI (Mesafe: metre, 0: baglanti yok) ===\n\n";

    // Tablo sutun basliklarini yazdir (B1, B2, ..., B6)
    cout << left << setw(28) << "Birim";
    for (int j = 0; j < MAX_BINA; j++) {
        cout << right << setw(6) << ("B" + to_string(j + 1));
    }
    cout << "\n";
    cout << string(28 + MAX_BINA * 6, '-') << "\n";

    // Matris satirlarini birim adi ve mesafe degerleriyle yazdir
    for (int i = 0; i < MAX_BINA; i++) {
        string etiket = to_string(i + 1) + ". " + binalar[i];
        if (etiket.length() > 27) {
            etiket = etiket.substr(0, 27); // Tablo hizasinin bozulmamasi icin uzun isimleri kirp
        }
        cout << left << setw(28) << etiket;
        for (int j = 0; j < MAX_BINA; j++) {
            cout << right << setw(6) << komsulukMatrisi[i][j];
        }
        cout << "\n";
    }

    binalariListele();
}

// BFS (Genislik Oncelikli Arama): Kuyruk (FIFO) yapisi kullanarak katman katman gezinir
void KampusGrafi::bfsGezin(int baslangicNo) const {
    if (!gecerliBinaMi(baslangicNo)) {
        cout << "[!] Hatali bina numarasi! Lutfen 1-" << MAX_BINA << " arasi bir deger girin.\n";
        return;
    }

    int baslangic = baslangicNo - 1;               // 1-tabanli secimi 0-tabanli dizi indisine cevir
    bool ziyaretEdildi[MAX_BINA] = {false};        // Dugumlerin tekrar ziyaret edilmesini onler
    queue<int> kuyruk;                             // BFS sirasini tutan FIFO kuyruk yapisi

    // Baslangic dugumunu isaretle ve kuyruga ekle
    ziyaretEdildi[baslangic] = true;
    kuyruk.push(baslangic);

    cout << "\n=== BFS GEZINMESI (Baslangic: " << binalar[baslangic] << ") ===\n";
    int adim = 1;

    // Kuyruk bosalana kadar komsu dugumleri sirayla gez
    while (!kuyruk.empty()) {
        int aktif = kuyruk.front();
        kuyruk.pop();

        cout << adim++ << ". Adim -> " << binalar[aktif] << " (Bina " << (aktif + 1) << ")\n";

        // Aktif dugume dogrudan bagli ve henuz ziyaret edilmemis komsulari kuyruga ekle
        for (int komsu = 0; komsu < MAX_BINA; komsu++) {
            if (komsulukMatrisi[aktif][komsu] > 0 && !ziyaretEdildi[komsu]) {
                ziyaretEdildi[komsu] = true;
                kuyruk.push(komsu);
            }
        }
    }
}

// DFS (Derinlik Oncelikli Arama): Yigin (LIFO) yapisi kullanarak dallarda derinlemesine ilerler
void KampusGrafi::dfsGezin(int baslangicNo) const {
    if (!gecerliBinaMi(baslangicNo)) {
        cout << "[!] Hatali bina numarasi! Lutfen 1-" << MAX_BINA << " arasi bir deger girin.\n";
        return;
    }

    int baslangic = baslangicNo - 1;               // 1-tabanli secimi 0-tabanli dizi indisine cevir
    bool ziyaretEdildi[MAX_BINA] = {false};        // Ziyaret edilen dugumleri takip eder
    stack<int> yigin;                              // DFS sirasini tutan LIFO yigin yapisi

    yigin.push(baslangic);

    cout << "\n=== DFS GEZINMESI (Baslangic: " << binalar[baslangic] << ") ===\n";
    int adim = 1;

    while (!yigin.empty()) {
        int aktif = yigin.top();
        yigin.pop();

        // Dugum daha once ziyaret edildiyse atla
        if (ziyaretEdildi[aktif]) {
            continue;
        }

        ziyaretEdildi[aktif] = true;
        cout << adim++ << ". Adim -> " << binalar[aktif] << " (Bina " << (aktif + 1) << ")\n";

        // Yigin LIFO calistigi icin kucuk indisli komsunun once cikmasi adina tersten push edilir
        for (int komsu = MAX_BINA - 1; komsu >= 0; komsu--) {
            if (komsulukMatrisi[aktif][komsu] > 0 && !ziyaretEdildi[komsu]) {
                yigin.push(komsu);
            }
        }
    }
}

// Dijkstra Algoritmasi: Baslangic dugumunden hedef dugume en kisa yurume rotasini hesaplar
void KampusGrafi::enKisaRotaBul(int baslangicNo, int hedefNo) const {
    if (!gecerliBinaMi(baslangicNo) || !gecerliBinaMi(hedefNo)) {
        cout << "[!] Hatali bina numarasi! Lutfen 1-" << MAX_BINA << " arasi degerler girin.\n";
        return;
    }

    int baslangic = baslangicNo - 1;
    int hedef = hedefNo - 1;

    int mesafe[MAX_BINA];          // Baslangictan her dugume olan en kisa mesafe tahmini
    int onceki[MAX_BINA];          // En kisa rotayi geri olusturmak icin onceki dugum kaydi
    bool kesinlesmis[MAX_BINA];    // En kisa mesafesi kesinlesen dugumlerin isareti

    // Baslangic degerlerini ata
    for (int i = 0; i < MAX_BINA; i++) {
        mesafe[i] = INF;
        onceki[i] = -1;
        kesinlesmis[i] = false;
    }

    mesafe[baslangic] = 0; // Baslangic noktasinin kendine uzakligi 0 metredir

    // Tum dugumler islenene kadar en yakin dugumu secip komsularini guncelle
    for (int iter = 0; iter < MAX_BINA; iter++) {
        int u = -1;
        int minMesafe = INF;

        // Henuz kesinlesmemis dugumler arasindan en kucuk mesafeli olani bul
        for (int i = 0; i < MAX_BINA; i++) {
            if (!kesinlesmis[i] && mesafe[i] < minMesafe) {
                minMesafe = mesafe[i];
                u = i;
            }
        }

        // Ulasilacak dugum kalmadiysa veya hedef dugume ulasildiysa donguyu sonlandir
        if (u == -1 || u == hedef) {
            break;
        }

        kesinlesmis[u] = true;

        // Secilen u dugumu uzerinden komsu v dugumune daha kisa yol varsa guncelle (Relaxation)
        for (int v = 0; v < MAX_BINA; v++) {
            int agirlik = komsulukMatrisi[u][v];
            if (!kesinlesmis[v] && agirlik > 0 && mesafe[u] != INF) {
                if (mesafe[u] + agirlik < mesafe[v]) {
                    mesafe[v] = mesafe[u] + agirlik;
                    onceki[v] = u;
                }
            }
        }
    }

    cout << "\n=== EN KISA KAMPUS ROTASI (DIJKSTRA) ===\n";
    cout << "Baslangic : " << binalar[baslangic] << "\n";
    cout << "Hedef     : " << binalar[hedef] << "\n";

    // Hedefe giden bir yol yoksa kullaniciyi bilgilendir
    if (mesafe[hedef] == INF) {
        cout << "Sonuc     : Bu iki birim arasinda ulasilabilir bir rota bulunamadi.\n";
        return;
    }

    // onceki[] dizisini kullanarak hedeften baslangica dogru rotayi topla ve ters cevir
    vector<int> rota;
    for (int adim = hedef; adim != -1; adim = onceki[adim]) {
        rota.push_back(adim);
    }
    reverse(rota.begin(), rota.end());

    // Toplam mesafeyi ve izlenen duraklari ekrana yazdir
    cout << "Toplam Mesafe: " << mesafe[hedef] << " metre\n";
    cout << "Izlenen Rota : ";
    for (size_t i = 0; i < rota.size(); i++) {
        cout << binalar[rota[i]];
        if (i + 1 < rota.size()) {
            cout << " -> ";
        }
    }
    cout << "\n";
}

// Modul 4 alt menusunu gosterir ve kullanici secimlerini ilgili fonksiyonlara yonlendirir
void KampusGrafi::altMenuCalistir() {
    int secim = -1;
    while (true) {
        cout << "\n[MODUL 4: GRAF (GRAPH) VERI YAPISI & KAMPUS ROTA ANALIZI]\n";
        cout << "1. Kampus Binalari Komsuluk Matrisini Goruntule (2B Dizi)\n";
        cout << "2. Graf BFS (Genislik Oncelikli Arama) Gezinmesi\n";
        cout << "3. Graf DFS (Derinlik Oncelikli Arama) Gezinmesi\n";
        cout << "4. Iki Kampus Binasi Arasi En Kisa Rota (Dijkstra Algoritmasi)\n";
        cout << "0. Ana Menuye Don\n";
        cout << "Alt Seciminiz: ";

        // Sayi disinda bir karakter girilirse cin hatasini temizle ve uyari ver
        if (!(cin >> secim)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "[!] Gecersiz giris! Lutfen sayi giriniz.\n";
            continue;
        }

        if (secim == 0) {
            cout << "Ana menuye donuluyor...\n";
            break;
        }

        int b1 = 0, b2 = 0;
        switch (secim) {
            case 1:
                komsulukMatrisiniYazdir();
                break;
            case 2:
                binalariListele();
                cout << "Baslangic bina no (1-" << MAX_BINA << "): ";
                if (cin >> b1) {
                    bfsGezin(b1);
                } else {
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    cout << "[!] Hatali giris!\n";
                }
                break;
            case 3:
                binalariListele();
                cout << "Baslangic bina no (1-" << MAX_BINA << "): ";
                if (cin >> b1) {
                    dfsGezin(b1);
                } else {
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    cout << "[!] Hatali giris!\n";
                }
                break;
            case 4:
                binalariListele();
                cout << "Baslangic bina no (1-" << MAX_BINA << "): ";
                if (!(cin >> b1)) {
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    cout << "[!] Hatali giris!\n";
                    break;
                }
                cout << "Hedef bina no (1-" << MAX_BINA << "): ";
                if (!(cin >> b2)) {
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    cout << "[!] Hatali giris!\n";
                    break;
                }
                enKisaRotaBul(b1, b2);
                break;
            default:
                cout << "[!] Gecersiz secim! 0-4 arasi bir deger girin.\n";
                break;
        }
    }
}