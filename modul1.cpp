#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <limits>
#include <iomanip>

using namespace std;

struct Kitap {
    int kitapID;
    string kitapAdi;
    string yazarAdi;
    int sayfaSayisi;
    Kitap* next;
    Kitap* prev;

    Kitap(int id, const string& ad, const string& yazar, int sayfa)
        : kitapID(id), kitapAdi(ad), yazarAdi(yazar), sayfaSayisi(sayfa), next(nullptr), prev(nullptr) {
    }
};

class KitapKatalogu {
private:
    Kitap* head;
    Kitap* tail;

    void temizle() {
        Kitap* current = head;
        while (current != nullptr) {
            Kitap* sonraki = current->next;
            delete current;
            current = sonraki;
        }
        head = tail = nullptr;
    }

public:
    KitapKatalogu() : head(nullptr), tail(nullptr) {}
    ~KitapKatalogu() { temizle(); }

    void basaEkle(int id, const string& ad, const string& yazar, int sayfa) {
        Kitap* yeni = new Kitap(id, ad, yazar, sayfa);
        if (head == nullptr) {
            head = tail = yeni;
        }
        else {
            yeni->next = head;
            head->prev = yeni;
            head = yeni;
        }
        cout << "[OK] Kitap basa eklendi (ID: " << id << ").\n";
    }

    void sonaEkle(int id, const string& ad, const string& yazar, int sayfa) {
        Kitap* yeni = new Kitap(id, ad, yazar, sayfa);
        if (tail == nullptr) {
            head = tail = yeni;
        }
        else {
            tail->next = yeni;
            yeni->prev = tail;
            tail = yeni;
        }
        cout << "[OK] Kitap sona eklendi (ID: " << id << ").\n";
    }

    bool onceEkle(int hedefID, int id, const string& ad, const string& yazar, int sayfa) {
        if (head == nullptr) {
            cout << "[HATA] Liste bos, hedef ID bulunamadi.\n";
            return false;
        }

        Kitap* current = head;
        while (current != nullptr && current->kitapID != hedefID) {
            current = current->next;
        }

        if (current == nullptr) {
            cout << "[HATA] " << hedefID << " ID'li kitap bulunamadi.\n";
            return false;
        }

        if (current == head) {
            basaEkle(id, ad, yazar, sayfa);
            return true;
        }

        Kitap* yeni = new Kitap(id, ad, yazar, sayfa);
        yeni->prev = current->prev;
        yeni->next = current;
        current->prev->next = yeni;
        current->prev = yeni;

        cout << "[OK] Kitap (ID: " << id << "), ID=" << hedefID << " kitabindan once eklendi.\n";
        return true;
    }

    bool idIleSil(int id) {
        if (head == nullptr) {
            cout << "[HATA] Liste bos.\n";
            return false;
        }

        Kitap* current = head;
        while (current != nullptr && current->kitapID != id) {
            current = current->next;
        }

        if (current == nullptr) {
            cout << "[HATA] " << id << " ID'li kitap bulunamadi.\n";
            return false;
        }

        if (head == tail) {
            head = tail = nullptr;
        }
        else if (current == head) {
            head = head->next;
            head->prev = nullptr;
        }
        else if (current == tail) {
            tail = tail->prev;
            tail->next = nullptr;
        }
        else {
            current->prev->next = current->next;
            current->next->prev = current->prev;
        }

        delete current;
        cout << "[OK] " << id << " ID'li kitap silindi.\n";
        return true;
    }

    void ileriListele() const {
        if (head == nullptr) {
            cout << "Katalog bos.\n";
            return;
        }
        cout << "\n--- KITAP KATALOGU (BASTAN SONA / NEXT) ---\n";
        Kitap* current = head;
        while (current != nullptr) {
            cout << "ID: " << current->kitapID
                << " | Ad: " << current->kitapAdi
                << " | Yazar: " << current->yazarAdi
                << " | Sayfa: " << current->sayfaSayisi << "\n";
            current = current->next;
        }
    }

    void geriListele() const {
        if (tail == nullptr) {
            cout << "Katalog bos.\n";
            return;
        }
        cout << "\n--- KITAP KATALOGU (SONDAN BASA / PREV) ---\n";
        Kitap* current = tail;
        while (current != nullptr) {
            cout << "ID: " << current->kitapID
                << " | Ad: " << current->kitapAdi
                << " | Yazar: " << current->yazarAdi
                << " | Sayfa: " << current->sayfaSayisi << "\n";
            current = current->prev;
        }
    }

    void katalogAnalizi(int sayfaEsigi) const {
        if (head == nullptr) {
            cout << "Analiz icin katalogda kitap bulunmuyor.\n";
            return;
        }

        int toplamKitap = 0;
        long long toplamSayfa = 0;
        Kitap* minKitap = head;
        Kitap* maxKitap = head;

        Kitap* current = head;
        while (current != nullptr) {
            toplamKitap++;
            toplamSayfa += current->sayfaSayisi;

            if (current->sayfaSayisi < minKitap->sayfaSayisi) {
                minKitap = current;
            }
            if (current->sayfaSayisi > maxKitap->sayfaSayisi) {
                maxKitap = current;
            }
            current = current->next;
        }

        double ortalamaSayfa = static_cast<double>(toplamSayfa) / toplamKitap;

        cout << "\n--- KATALOG ANALIZI ---\n";
        cout << "Toplam Kitap Sayisi   : " << toplamKitap << "\n";
        cout << "Toplam Sayfa Sayisi   : " << toplamSayfa << "\n";
        cout << "Ortalama Sayfa Sayisi : " << fixed << setprecision(2) << ortalamaSayfa << "\n";
        cout << "En Az Sayfali Kitap   : " << minKitap->kitapAdi << " (" << minKitap->sayfaSayisi << " sayfa, ID: " << minKitap->kitapID << ")\n";
        cout << "En Cok Sayfali Kitap  : " << maxKitap->kitapAdi << " (" << maxKitap->sayfaSayisi << " sayfa, ID: " << maxKitap->kitapID << ")\n";

        cout << "\n--- SAYFA ESIIGINI (" << sayfaEsigi << ") ASAN KITAPLAR ---\n";
        bool esigiAsanVarMi = false;
        current = head;
        while (current != nullptr) {
            if (current->sayfaSayisi > sayfaEsigi) {
                cout << "ID: " << current->kitapID
                    << " | Ad: " << current->kitapAdi
                    << " | Yazar: " << current->yazarAdi
                    << " | Sayfa: " << current->sayfaSayisi << "\n";
                esigiAsanVarMi = true;
            }
            current = current->next;
        }
        if (!esigiAsanVarMi) {
            cout << sayfaEsigi << " sayfa esigini asan kitap bulunamadi.\n";
        }
    }

    void dosyayaYazVeOku(const string& dosyaAdi = "katalog.txt") const {
        ofstream yazDosya(dosyaAdi);
        if (!yazDosya.is_open()) {
            cout << "[HATA] Dosya yazmak icin acilamadi: " << dosyaAdi << "\n";
            return;
        }

        Kitap* current = head;
        while (current != nullptr) {
            yazDosya << current->kitapID << "|"
                << current->kitapAdi << "|"
                << current->yazarAdi << "|"
                << current->sayfaSayisi << "\n";
            current = current->next;
        }
        yazDosya.close();
        cout << "\n[OK] Katalog '" << dosyaAdi << "' dosyasina ('|' ayracli) yazildi.\n";

        ifstream okuDosya(dosyaAdi);
        if (!okuDosya.is_open()) {
            cout << "[HATA] Dosya okumak icin acilamadi: " << dosyaAdi << "\n";
            return;
        }

        cout << "\n--- DOSYADAN OKUNAN KAYIT SATIRLARI (" << dosyaAdi << ") ---\n";
        string satir;
        int satirNo = 1;
        while (getline(okuDosya, satir)) {
            if (satir.empty()) continue;

            stringstream ss(satir);
            string idStr, ad, yazar, sayfaStr;

            getline(ss, idStr, '|');
            getline(ss, ad, '|');
            getline(ss, yazar, '|');
            getline(ss, sayfaStr, '|');

            cout << satirNo++ << ". Satir -> ID: " << idStr
                << " | Kitap Adi: " << ad
                << " | Yazar: " << yazar
                << " | Sayfa: " << sayfaStr << "\n";
        }
        okuDosya.close();
    }
};

struct Duyuru {
    int id;
    string baslik;
    Duyuru* next;

    Duyuru(int duyuruID, const string& duyuruBaslik)
        : id(duyuruID), baslik(duyuruBaslik), next(nullptr) {
    }
};

class DuyuruListesi {
private:
    Duyuru* head;

    void temizle() {
        if (head == nullptr) return;
        Duyuru* current = head->next;
        while (current != head) {
            Duyuru* sonraki = current->next;
            delete current;
            current = sonraki;
        }
        delete head;
        head = nullptr;
    }

public:
    DuyuruListesi() : head(nullptr) {}
    ~DuyuruListesi() { temizle(); }

    void duyuruEkle(int id, const string& baslik) {
        Duyuru* yeni = new Duyuru(id, baslik);
        if (head == nullptr) {
            head = yeni;
            yeni->next = head;
        }
        else {
            Duyuru* tail = head;
            while (tail->next != head) {
                tail = tail->next;
            }
            tail->next = yeni;
            yeni->next = head;
        }
        cout << "[OK] Duyuru eklendi: [" << id << "] " << baslik << "\n";
    }

    void tamTurYazdir() const {
        if (head == nullptr) {
            cout << "Duyuru listesi bos.\n";
            return;
        }

        cout << "\n--- TEK YONLU DAIRESEL DUYURU LISTESI (TAM TUR) ---\n";
        Duyuru* current = head;
        do {
            cout << "Duyuru ID: " << current->id << " | Baslik: " << current->baslik << "\n";
            current = current->next;
        } while (current != head);
        cout << "(Baslangic dugumune [ID: " << head->id << "] geri donuldu.)\n";
    }
};

void tamponTemizle() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

int main() {
    KitapKatalogu katalog;
    DuyuruListesi duyurular;

    katalog.sonaEkle(101, "Veri Yapilari", "Ahmet Yilmaz", 320);
    katalog.sonaEkle(102, "Algoritmalar", "Zeynep Kaya", 450);
    katalog.basaEkle(100, "C++ Temelleri", "Mehmet Demir", 210);
    katalog.onceEkle(102, 105, "Isletim Sistemleri", "Elif Sahin", 510);

    duyurular.duyuruEkle(1, "Kutuphane hafta ici 22:00'ye kadar aciktir.");
    duyurular.duyuruEkle(2, "Yeni akademik kaynaklar sisteme eklendi.");
    duyurular.duyuruEkle(3, "Odunc kitap iade surelerini kontrol ediniz.");

    int secim;
    do {
        cout << "\n================ MODUL 1 MENU ================\n";
        cout << "1. Basa Kitap Ekle\n";
        cout << "2. Sona Kitap Ekle\n";
        cout << "3. Belirtilen ID'den Once Kitap Ekle\n";
        cout << "4. ID'ye Gore Kitap Sil\n";
        cout << "5. Ileri Listele (Bastan Sona - next)\n";
        cout << "6. Geri Listele (Sondan Basa - prev)\n";
        cout << "7. Katalog Analizi ve Sayfa Esigi Filtresi\n";
        cout << "8. Duyuru Ekle (Dairesel Liste)\n";
        cout << "9. Duyurulari Tam Tur Yazdir (Dairesel Liste)\n";
        cout << "10. Dosyaya Yaz ve Yeniden Okuyarak Goster\n";
        cout << "0. Cikis\n";
        cout << "Seciminiz: ";

        if (!(cin >> secim)) {
            cout << "[HATA] Lutfen gecerli bir sayi girin.\n";
            tamponTemizle();
            continue;
        }
        tamponTemizle();

        int id, hedefID, sayfa, esik;
        string ad, yazar, baslik;

        switch (secim) {
        case 1:
        case 2:
        case 3:
            if (secim == 3) {
                cout << "Hangi kitap ID'sinden once eklensin?: ";
                cin >> hedefID;
                tamponTemizle();
            }
            cout << "Kitap ID: ";
            cin >> id;
            tamponTemizle();
            cout << "Kitap Adi: ";
            getline(cin, ad);
            cout << "Yazar Adi: ";
            getline(cin, yazar);
            cout << "Sayfa Sayisi: ";
            cin >> sayfa;
            tamponTemizle();

            if (secim == 1) katalog.basaEkle(id, ad, yazar, sayfa);
            else if (secim == 2) katalog.sonaEkle(id, ad, yazar, sayfa);
            else katalog.onceEkle(hedefID, id, ad, yazar, sayfa);
            break;

        case 4:
            cout << "Silinecek Kitap ID: ";
            cin >> id;
            tamponTemizle();
            katalog.idIleSil(id);
            break;

        case 5:
            katalog.ileriListele();
            break;

        case 6:
            katalog.geriListele();
            break;

        case 7:
            cout << "Sayfa esigi degerini girin: ";
            cin >> esik;
            tamponTemizle();
            katalog.katalogAnalizi(esik);
            break;

        case 8:
            cout << "Duyuru ID: ";
            cin >> id;
            tamponTemizle();
            cout << "Duyuru Basligi: ";
            getline(cin, baslik);
            duyurular.duyuruEkle(id, baslik);
            break;

        case 9:
            duyurular.tamTurYazdir();
            break;

        case 10:
            katalog.dosyayaYazVeOku("katalog.txt");
            break;

        case 0:
            cout << "Programdan cikiliyor...\n";
            break;

        default:
            cout << "[HATA] Gecersiz secim.\n";
            break;
        }
    } while (secim != 0);

    return 0;
}