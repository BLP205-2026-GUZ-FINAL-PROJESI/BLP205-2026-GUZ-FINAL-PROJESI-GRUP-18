#ifndef MODUL2_H
#define MODUL2_H

#include <string>

struct IslemDugumu {
    std::string islemAciklamasi;
    IslemDugumu* sonraki;
};

class IslemYigini {
private:
    IslemDugumu* tepe;

public:
    IslemYigini();
    ~IslemYigini();

    bool bosMu() const;
    void push(const std::string& aciklama);
    bool pop(std::string& cikarilanAciklamasi);
    bool peek(std::string& enUstAciklama) const;
    void listele() const;
    void temizle();
};

struct OgrenciDugumu {
    std::string ogrenciNo;
    std::string adSoyad;
    std::string talepEdilenKitap;
    OgrenciDugumu* sonraki;
};

class OduncKuyrugu {
private:
    OgrenciDugumu* on;
    OgrenciDugumu* arka;

public:
    OduncKuyrugu();
    ~OduncKuyrugu();

    bool bosMu() const;
    void enqueue(const std::string& ogrenciNo,
                 const std::string& adSoyad,
                 const std::string& talepEdilenKitap);
    bool dequeue(OgrenciDugumu& cikarilanOgrenci);
    void listele() const;
    void temizle();
};

void modul2OrnekVeriYukle(IslemYigini& yigin, OduncKuyrugu& kuyruk);
void modul2MenuCalistir(IslemYigini& yigin, OduncKuyrugu& kuyruk);

#endif
