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


void modul1Menu();


std::vector<Kitap> kitaplariDiziyeAktar();


void modul1BellekTemizle();

#endif
