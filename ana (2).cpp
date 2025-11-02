/******************************************************************************

Welcome to GDB Online.
  GDB online is an online compiler and debugger tool for C, C++, Python, PHP, Ruby, 
  C#, OCaml, VB, Perl, Swift, Prolog, Javascript, Pascal, COBOL, HTML, CSS, JS
  Code, Compile, Run and Debug online from anywhere in world.

*******************************************************************************/

#include <iostream>
#include <string>
#include <cstdlib> // srand ve rand için
#include <ctime>   // srand için

using namespace std;


class SuperKahraman {
public:
    string isim;
    int can;
    int hasar;
    int vurusSayaci; 

    
    SuperKahraman(string ad, int baslangicCan, int baslangicHasar)
        : isim(ad), can(baslangicCan), hasar(baslangicHasar), vurusSayaci(0) {}

    
    void vur(SuperKahraman& hedef) {
        cout << isim << " vurdu! " << hedef.isim << " " << hasar << " hasar aldı." << endl;
        hedef.can -= hasar;
        vurusSayaci++;
        cout << hedef.isim << " Kalan Can: " << hedef.can << endl;
    }

    
     void superGucKullan(SuperKahraman& hedef) {
        cout << isim << " normal bir şekilde vurdu." << endl;
        vur(hedef); 
    }

    
    bool hayattaMi() const {
        return can > 0;
    }
};


class Baraka : public SuperKahraman {
private:
    const int GUC_LIMITI = 2; // 
public:
    Baraka() : SuperKahraman("Baraka", 1000, 100) {}

    
    void superGucKullan(SuperKahraman& hedef) override {
        
        if (vurusSayaci >= GUC_LIMITI) {
            cout << "--- BARAKA: Biçak Firtinasi! (Ekstra Hasar) ---" << endl;
            int gucHasari = hasar * 2; 
            hedef.can -= gucHasari;
            cout << hedef.isim << " " << gucHasari << " süper hasar aldı." << endl;
            cout << hedef.isim << " Kalan Can: " << hedef.can << endl;
            vurusSayaci = 0; // 
        } else {
           
            vur(hedef);
        }
    }

    
    bool superGucHazirMi() const {
        return vurusSayaci >= GUC_LIMITI;
    }
};


class NoobSaibot : public SuperKahraman {
private:
    const int GUC_LIMITI = 3; // Her 3 vuruşta bir süper güç
public:
    NoobSaibot() : SuperKahraman("Noob Saibot", 1000, 100) {}

    
    void superGucKullan(SuperKahraman& hedef) override {
        
        if (vurusSayaci >= GUC_LIMITI) {
            cout << "--- NOOB SAIBOT: Gölge Yansimasi! (Can Çalma) ---" << endl;
            int calmaMiktari = 150; 
            hedef.can -= calmaMiktari;
            can += calmaMiktari;
            cout << isim << " " << calmaMiktari << " can çaldı." << endl;
            cout << isim << " Kalan Can: " << can << endl;
            cout << hedef.isim << " Kalan Can: " << hedef.can << endl;
            vurusSayaci = 0; 
        } else {
           
            vur(hedef);
        }
    }

    
    bool superGucHazirMi() const {
        return vurusSayaci >= GUC_LIMITI;
    }
};


void savasiBaslat(SuperKahraman& oyuncu1, SuperKahraman& oyuncu2, const string& oyuncu1_komut, const string& oyuncu2_komut) {
    cout << "--- SAVAŞ BAŞLIYOR: " << oyuncu1.isim << " vs " << oyuncu2.isim << " ---" << endl;

    
    const char SUPER_GUC_KOMUTU = 's';

    
    SuperKahraman* siradaki = &oyuncu1;
    SuperKahraman* hedef = &oyuncu2;

    while (oyuncu1.hayattaMi() && oyuncu2.hayattaMi()) {
        cout << "\n--- Sıra: " << siradaki->isim << " ---" << endl;

        
        
        bool gucHazir = false;
        if (siradaki->isim == "Baraka") {
            gucHazir = static_cast<Baraka*>(siradaki)->superGucHazirMi();
        } else if (siradaki->isim == "Noob Saibot") {
            gucHazir = static_cast<NoobSaibot*>(siradaki)->superGucHazirMi();
        }

        if (gucHazir) {
            cout << "--- SÜPER GÜÇ HAZIR! ---" << endl;
        }

        cout << "Komut giriniz ('";

        
        char vurus_komutu;
        if (siradaki->isim == oyuncu1.isim) {
            vurus_komutu = (oyuncu1_komut == "b") ? 'b' : 'n';
        } else {
            vurus_komutu = (oyuncu2_komut == "b") ? 'b' : 'n';
        }

        cout << vurus_komutu << "' vurmak için, '" << SUPER_GUC_KOMUTU << "' süper güç için): ";

        char komut;
        cin >> komut;
        komut = tolower(komut); // Küçük harfe çevir

        if (komut == vurus_komutu) {
            siradaki->vur(*hedef);
        } else if (komut == SUPER_GUC_KOMUTU) {
            // Süper güç kullanma denemesi
            if (siradaki->isim == "Baraka") {
                static_cast<Baraka*>(siradaki)->superGucKullan(*hedef);
            } else if (siradaki->isim == "Noob Saibot") {
                static_cast<NoobSaibot*>(siradaki)->superGucKullan(*hedef);
            }
        } else {
            cout << "Geçersiz komut! Sıra kaybedildi." << endl;
        }

        // Oyunun bitip bitmediğini kontrol et
        if (!hedef->hayattaMi()) {
            cout << "\n*** " << siradaki->isim << " KAZANDI! ***" << endl;
            break;
        }

        // Sırayı değiştir
        if (siradaki == &oyuncu1) {
            siradaki = &oyuncu2;
            hedef = &oyuncu1;
        } else {
            siradaki = &oyuncu1;
            hedef = &oyuncu2;
        }
    }

    if (!oyuncu1.hayattaMi()) {
        cout << "\n*** " << oyuncu2.isim << " KAZANDI! ***" << endl;
    } else if (!oyuncu2.hayattaMi()) {
        cout << "\n*** " << oyuncu1.isim << " KAZANDI! ***" << endl;
    }
}

int main() {
    
   

    // Karakter seçimi
    cout << "--- Karakter Seçimi ---" << endl;
    cout << "1. Baraka" << endl;
    cout << "2. Noob Saibot" << endl;
    cout << "Hangi karakteri oynamak istersiniz? (1 veya 2): ";
    
    int secim;
    while (!(cin >> secim) || (secim != 1 && secim != 2)) {
        cout << "Geçersiz giriş. Lütfen 1 (Baraka) veya 2 (Noob Saibot) girin: ";
        cin.clear();
        cin.ignore(150