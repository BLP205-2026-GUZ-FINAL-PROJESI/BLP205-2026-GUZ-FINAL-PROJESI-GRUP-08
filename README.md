# BLP205-2026-GUZ-FINAL-PROJESI-GRUP-08
# BLP 205 - Kütüphane Otomasyonu

Bu proje, BLP 205 Veri Yapıları dersi kapsamında geliştirilmiş konsol tabanlı bir C++ uygulamasıdır. Dört modülden oluşan uygulama; bağlı listeler, yığın, kuyruk, sıralama/arama algoritmaları ve graf veri yapılarını kullanarak kütüphane ve kampüs işlemlerini yönetir.

## Modüller ve Kullanılan Veri Yapıları
* **Modül 1 (Bağlı Listeler & Dosya İşlemleri):** Çift yönlü bağlı liste ile kitap ekleme, silme, ileri/geri listeleme, istatistik analizi, dairesel bağlı liste ile duyuru panosu ve dosya okuma/yazma işlemleri (`ifstream` / `ofstream`).
* **Modül 2 (Yığın & Kuyruk — Eray Furkan):** Ödünç sırası yönetimi için Kuyruk (`Queue` - FIFO) ve işlem geçmişi takibi ile son işlemi geri alma için Yığın (`Stack` - LIFO) veri yapıları.
* **Modül 3 (Sıralama ve Arama Algoritmaları):** Sayfa sayısına göre `Bubble Sort` ve `Insertion Sort` karşılaştırması ile ID'ye göre `Quick Sort` ve `Binary Search` işlemleri.
* **Modül 4 (Graf Veri Yapısı & Kampüs Rota Analizi):** 2B komşuluk matrisi üzerinde `BFS`, `DFS` gezinmeleri ve `Dijkstra` algoritması ile iki kampüs binası arası en kısa rota hesaplama.

## Derleme ve Çalıştırma
g++ -std=c++11 main.cpp -o kutuphane
./kutuphane
