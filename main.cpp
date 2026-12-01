
#include <iostream>
#include <limits>
#include <cstdlib>

#include "modul1.h"
#include "modul2.h"
#include "modul3.h"
#include "modul4.h"

using namespace std;

int main() {
    int secim = -1;

    // Modul 4 icin kampus nesnesi
    KampusGrafi kampus;

    do {
        system("cls");

        cout << "\n===============================================\n";
        cout << " KAMPUS KUTUPHANESI VE OGRENCI HIZMETLERI\n";
        cout << "===============================================\n";
        cout << "1. Modul 1: Bagli Listeler ve Dosya Islemleri\n";
        cout << "2. Modul 2: Arama, Siralama, Kuyruk ve Yigin\n";
        cout << "3. Modul 3: Siralama ve Arama Algoritmalari\n";
        cout << "4. Modul 4: Graf ve Kampus Rota Analizi\n";
        cout << "0. Cikis\n";
        cout << "===============================================\n";
        cout << "Seciminiz: ";

        if (!(cin >> secim)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            cout << "\nHatali giris! Lutfen sayi giriniz.\n";
            system("pause");
            continue;
        }

        switch (secim) {
            case 1:
                modul1Menu();
                break;

            case 2:
                modul2Menu();
                break;

            case 3:
                modul3Menu();
                break;

            case 4:
                kampus.altMenuCalistir();
                break;

            case 0:
                cout << "\nProgram kapatiliyor...\n";
                break;

            default:
                cout << "\nGecersiz secim! Tekrar deneyiniz.\n";
                system("pause");
                break;
        }

    } while (secim != 0);

    // Dinamik bellek temizligi
    modul1BellekTemizle();
    modul2BellekTemizle();

    return 0;
}
