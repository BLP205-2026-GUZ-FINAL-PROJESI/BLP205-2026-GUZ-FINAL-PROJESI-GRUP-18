#ifndef MODUL2_H // Başlık koruması başlangıcı: bu dosyanın aynı derlemede birden fazla kez eklenmesini önler
#define MODUL2_H // MODUL2_H makrosunu tanımlar

#include "modul1.h" // Kitap yapısını ve Modül 1'deki fonksiyon bildirimlerini (örneğin kitaplariDiziyeAktar) kullanmak için eklenir
#include <string>   // std::string metin tipi için standart kütüphane
#include <vector>   // std::vector dinamik dizi yapısı için standart kütüphane

void modul2Menu(); // Modül 2'nin kullanıcıya sunulan alt menüsünü açan fonksiyon

void kitapAraIdVeyaAd(const std::vector<Kitap>& kitaplar); // Verilen kitap listesinde kimlik numarasına (ID) veya kitap adına göre arama yapar
void kitaplariSayfayaGoreSirala(std::vector<Kitap> kitaplar, bool artan = true); // Kitapları sayfa sayısına göre artan (varsayılan) veya azalan sıralar
void kitaplariAdaGoreSirala(std::vector<Kitap> kitaplar); // Kitapları alfabetik olarak (A-Z) kitap adına göre sıralar
void oduncIstegiEkle(); // Geçerli bir kitap kimlik numarası (ID) ve öğrenci adıyla yeni ödünç isteğini kuyruğa (ilk giren ilk çıkar) ekler
void oduncIstegiIsle(); // Kuyruğun başındaki (en eski) ödünç isteğini alır, işler ve bellekten siler
void oduncKuyrugunuListele(); // Bekleyen tüm ödünç isteklerini sırasıyla ekrana yazdırır
void sonIslemleriGoster(); // Yapılan son işlemleri yığın (son giren ilk çıkar) mantığıyla listeler
void modul2BellekTemizle(); // Kuyruk ve yığın için dinamik olarak ayrılan tüm düğümleri serbest bırakır (bellek sızıntısını önler)

#endif // Başlık koruması bitişi
