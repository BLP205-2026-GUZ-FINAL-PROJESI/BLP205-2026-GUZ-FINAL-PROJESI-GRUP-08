#include <iostream>
#include <string>
#include <vector>

using namespace std;

// Modul 1 ile ortak kullanilabilecek ornek kitap kaydi
struct Kitap {
    int id;
    string ad;
    string yazar;
    int sayfaSayisi;
};

// Cift yonlu bagli liste dugumu (Modul 1 ile uyumlu ornek yapi)
struct KitapDugumu {
    Kitap veri;
    KitapDugumu* next;
    KitapDugumu* prev;
};

// Siralama ve arama istatistiklerini tutan basit yapi
struct SiralamaSonucu {
    int karsilastirma;
    int degisim; // Bubble ve Quick Sort icin takas, Insertion Sort icin kaydirma sayisi
};

// Bagli listedeki kitaplari diziye (vector) kopyalar
vector<Kitap> listedenDiziyeAktar(KitapDugumu* head) {
    vector<Kitap> dizi;
    KitapDugumu* simdiki = head;

    while (simdiki != nullptr) {
        dizi.push_back(simdiki->veri);
        simdiki = simdiki->next;
    }

    return dizi;
}

// Kitap listesini ekrana yazdirir
void kitaplariYazdir(const vector<Kitap>& dizi) {
    for (size_t i = 0; i < dizi.size(); i++) {
        cout << "  ID: " << dizi[i].id
             << " | Sayfa: " << dizi[i].sayfaSayisi
             << " | Ad: " << dizi[i].ad
             << " | Yazar: " << dizi[i].yazar << "\n";
    }
}

// 1. Bubble Sort: Sayfa sayisina gore kucukten buyuge siralar
// Karsilastirma ve takas sayilarini raporlar
SiralamaSonucu bubbleSortSayfa(vector<Kitap>& dizi) {
    SiralamaSonucu sonuc = {0, 0};
    int n = static_cast<int>(dizi.size());

    if (n <= 1) {
        return sonuc;
    }

    for (int i = 0; i < n - 1; i++) {
        bool takasOldu = false;

        for (int j = 0; j < n - i - 1; j++) {
            sonuc.karsilastirma++;
            if (dizi[j].sayfaSayisi > dizi[j + 1].sayfaSayisi) {
                Kitap gecici = dizi[j];
                dizi[j] = dizi[j + 1];
                dizi[j + 1] = gecici;

                sonuc.degisim++;
                takasOldu = true;
            }
        }

        // Erken cikis: siralama zaten tamamlandiysa durur
        if (!takasOldu) {
            break;
        }
    }

    return sonuc;
}

// 2. Insertion Sort: Sayfa sayisina gore kucukten buyuge siralar
// Karsilastirma ve kaydirma sayilarini raporlar
SiralamaSonucu insertionSortSayfa(vector<Kitap>& dizi) {
    SiralamaSonucu sonuc = {0, 0};
    int n = static_cast<int>(dizi.size());

    for (int i = 1; i < n; i++) {
        Kitap anahtar = dizi[i];
        int j = i - 1;

        while (j >= 0) {
            sonuc.karsilastirma++;
            if (dizi[j].sayfaSayisi > anahtar.sayfaSayisi) {
                dizi[j + 1] = dizi[j];
                sonuc.degisim++; // Kaydirma sayisi
                j--;
            } else {
                break;
            }
        }

        dizi[j + 1] = anahtar;
    }

    return sonuc;
}

// Quick Sort icin yardimci bolumleme (partition) fonksiyonu - ID'ye gore
int partitionId(vector<Kitap>& dizi, int sol, int sag, SiralamaSonucu& sonuc) {
    int pivotId = dizi[sag].id;
    int i = sol - 1;

    for (int j = sol; j < sag; j++) {
        sonuc.karsilastirma++;
        if (dizi[j].id <= pivotId) {
            i++;
            if (i != j) {
                Kitap gecici = dizi[i];
                dizi[i] = dizi[j];
                dizi[j] = gecici;
                sonuc.degisim++; // Takas sayisi
            }
        }
    }

    if (i + 1 != sag) {
        Kitap gecici = dizi[i + 1];
        dizi[i + 1] = dizi[sag];
        dizi[sag] = gecici;
        sonuc.degisim++; // Pivot takasi
    }

    return i + 1;
}

// 3. Quick Sort: Kitap ID degerine gore kucukten buyuge siralar
void quickSortId(vector<Kitap>& dizi, int sol, int sag, SiralamaSonucu& sonuc) {
    if (sol < sag) {
        int pivotIndeks = partitionId(dizi, sol, sag, sonuc);
        quickSortId(dizi, sol, pivotIndeks - 1, sonuc);
        quickSortId(dizi, pivotIndeks + 1, sag, sonuc);
    }
}

// 4. Binary Search: ID'ye gore siralanmis dizide arama yapar
// Bulunan indeksi ve adim sayisini disariya aktarir
int binarySearchId(const vector<Kitap>& siraliDizi, int arananId, int& adimSayisi) {
    int sol = 0;
    int sag = static_cast<int>(siraliDizi.size()) - 1;
    adimSayisi = 0;

    while (sol <= sag) {
        adimSayisi++;
        int orta = sol + (sag - sol) / 2;

        if (siraliDizi[orta].id == arananId) {
            return orta;
        } else if (siraliDizi[orta].id < arananId) {
            sol = orta + 1;
        } else {
            sag = orta - 1;
        }
    }

    return -1; // Bulunamadi
}

// Secenek 1: Bubble Sort ve Insertion Sort karsilastirmasi
void bubbleVsInsertionCalistir(KitapDugumu* head) {
    vector<Kitap> anaDizi = listedenDiziyeAktar(head);

    if (anaDizi.empty()) {
        cout << "[!] Kitap listesi bos. Siralama yapilamadi.\n";
        return;
    }

    vector<Kitap> bubbleDizi = anaDizi;
    vector<Kitap> insertionDizi = anaDizi;

    SiralamaSonucu bubbleSonuc = bubbleSortSayfa(bubbleDizi);
    SiralamaSonucu insertionSonuc = insertionSortSayfa(insertionDizi);

    cout << "\n--- BUBBLE SORT (Sayfa Sayisina Gore) ---\n";
    kitaplariYazdir(bubbleDizi);
    cout << "Karsilastirma sayisi: " << bubbleSonuc.karsilastirma
         << " | Takas sayisi: " << bubbleSonuc.degisim << "\n";

    cout << "\n--- INSERTION SORT (Sayfa Sayisina Gore) ---\n";
    kitaplariYazdir(insertionDizi);
    cout << "Karsilastirma sayisi: " << insertionSonuc.karsilastirma
         << " | Kaydirma sayisi: " << insertionSonuc.degisim << "\n";
}

// Secenek 2: Quick Sort (ID'ye gore) ve Binary Search
void quickSortVeBinarySearchCalistir(KitapDugumu* head) {
    vector<Kitap> dizi = listedenDiziyeAktar(head);

    if (dizi.empty()) {
        cout << "[!] Kitap listesi bos. Siralama ve arama yapilamadi.\n";
        return;
    }

    SiralamaSonucu quickSonuc = {0, 0};
    quickSortId(dizi, 0, static_cast<int>(dizi.size()) - 1, quickSonuc);

    cout << "\n--- QUICK SORT (ID'ye Gore Sirali) ---\n";
    kitaplariYazdir(dizi);
    cout << "Karsilastirma sayisi: " << quickSonuc.karsilastirma
         << " | Takas sayisi: " << quickSonuc.degisim << "\n";

    int arananId = 0;
    cout << "\nAranacak Kitap ID girin: ";
    if (!(cin >> arananId)) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "[!] Gecersiz ID girisi.\n";
        return;
    }

    int adimSayisi = 0;
    int bulunanIndeks = binarySearchId(dizi, arananId, adimSayisi);

    cout << "Arama adim sayisi: " << adimSayisi << "\n";
    if (bulunanIndeks != -1) {
        cout << "[OK] Kitap bulundu! Indeks: " << bulunanIndeks
             << " | ID: " << dizi[bulunanIndeks].id
             << " | Ad: " << dizi[bulunanIndeks].ad
             << " | Sayfa: " << dizi[bulunanIndeks].sayfaSayisi << "\n";
    } else {
        cout << "[X] ID " << arananId << " ile eslesen kitap bulunamadi.\n";
    }
}

// Modul 3 alt menusu (Ana menuden cagrilabilir)
void modul3Menu(KitapDugumu* head) {
    int secim = -1;

    while (true) {
        cout << "\n[MODUL 3: SIRALAMA VE ARAMA ALGORITMALARI]\n";
        cout << "1. Bubble Sort vs Insertion Sort (Sayfa Sayisina Gore Karsilastirma)\n";
        cout << "2. Quick Sort (ID'ye Gore) ve Binary Search (Ikili Arama)\n";
        cout << "0. Ana Menuye Don\n";
        cout << "Alt Seciminiz: ";

        if (!(cin >> secim)) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "[!] Gecersiz secim. Lutfen sayi girin.\n";
            continue;
        }

        if (secim == 0) {
            cout << "Ana menuye donuluyor...\n";
            break;
        } else if (secim == 1) {
            bubbleVsInsertionCalistir(head);
        } else if (secim == 2) {
            quickSortVeBinarySearchCalistir(head);
        } else {
            cout << "[!] Gecersiz secim. 0-2 arasinda bir deger girin.\n";
        }
    }
}

// Bagimsiz test icin ornek veri olusturucu ve temizleyici
KitapDugumu* ornekListeOlustur() {
    vector<Kitap> ornekler = {
        {105, "Veri Yapilari", "M. Weiss", 420},
        {101, "Algoritmalara Giris", "T. Cormen", 650},
        {108, "C++ Temelleri", "S. Lippman", 280},
        {103, "Isletim Sistemleri", "A. Silberschatz", 510},
        {102, "Aglar ve Protokoller", "A. Tanenbaum", 340}
    };

    KitapDugumu* head = nullptr;
    KitapDugumu* tail = nullptr;

    for (size_t i = 0; i < ornekler.size(); i++) {
        KitapDugumu* yeni = new KitapDugumu{ornekler[i], nullptr, tail};
        if (head == nullptr) {
            head = yeni;
            tail = yeni;
        } else {
            tail->next = yeni;
            tail = yeni;
        }
    }

    return head;
}

void listeyiTemizle(KitapDugumu* head) {
    while (head != nullptr) {
        KitapDugumu* silinecek = head;
        head = head->next;
        delete silinecek;
    }
}

int main() {
    KitapDugumu* kitapListesi = ornekListeOlustur();
    modul3Menu(kitapListesi);
    listeyiTemizle(kitapListesi);
    return 0;
}