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

void modul1BellekTemizle();

// kitap listesini vector olarak döndürür diğer modüller bunu kullanır
std::vector<Kitap> kitaplariDiziyeAktar();
#endif