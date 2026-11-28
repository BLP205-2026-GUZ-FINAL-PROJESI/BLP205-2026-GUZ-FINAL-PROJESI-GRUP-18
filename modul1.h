#ifndef MODUL1_H
#define MODUL1_H

#include <string>
#include <vector>

struct Kitap {
    int id;
    std::string ad;
    std::string yazar;
    int sayfa;
};

// Ana menuden cagrilacak fonksiyon
void modul1Menu();

// Modul 3'un kitaplari diziye aktarabilmesi icin
std::vector<Kitap> kitaplariDiziyeAktar();

// Program kapanirken dinamik bellegi temizlemek icin
void modul1BellekTemizle();

#endif
