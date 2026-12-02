#include <iostream>
#include <string>
using namespace std;
struct StackNode 
{
    string val;
    StackNode*next;
};
void push(StackNode*& top,string val)
{
StackNode* yeni =new StackNode;
yeni->val=val;
yeni->next=top;
top=yeni;
}//En usttekini siler ,bellegi bosaltir.
void pop(StackNode*& top)
{
    if(top==nullptr){
        return;
    }
    StackNode*gecici=top;//silecegimiz dugumu önce tutuyoruz ki yeni tepe gelince bozulmasin.
    top=top->next;//yeni tepeyi bir asagi cektik.
    delete gecici;//tuttugumuz eski dugumu ramden sildik.
}
void peek(StackNode*& top)//En usttekini silmeden sadece gösterir.
{
    if(top==nullptr){
        cout<<"Yigin bos."<<endl;
        return;
    }
    cout<<"En ustteki islem:"<<top->val<<endl;//yigin bozulmadan en usttekine bakıyoruz.
}
void yiginListele(StackNode*&top)//yigindaki tum kayitlari bastan sona yazar.
{
    if(top==nullptr){
        cout<<"Yigin bos."<<endl;
        return;
    }
    StackNode* gecici=top;//en ustteki degismesin diye gecici isaretci tutuyoruz.
    int sira=1;
    while(gecici !=nullptr)
    {
        cout<<sira<<"."<<gecici->val<<endl;
        gecici=gecici->next;// bir sonraki dugume gecer.
        sira++; //sira numarasini bir arttirir.
    }
}
//kuyruk dugumu:odunc bekleyen ogrencileri ve kitap bilgilerini tutar.
struct QueueNode
{
    string ogrenciNo;
    string adSoyad;
    string kitapAdi;
    QueueNode*next;
};
//Kuyruga yeni ogrenci ve kitap talebi eklemek icin
void enqueue(QueueNode*& on,QueueNode*& arka, string ogrenciNo,string adSoyad,string kitapAdi)
{
    QueueNode* yeni=new QueueNode;//yeni dugum olusturur.
    yeni->ogrenciNo=ogrenciNo;//ogrenci numarasini dugume yazar.
    yeni->adSoyad=adSoyad;//ad soyad bilgilerini dugume yazar.
    yeni->kitapAdi=kitapAdi;//talep edilen kitap adini dugume yazar.
    yeni->next=nullptr;//sonda olacagi icin bos gosterir.
    if(arka==nullptr){
        on=yeni;
        arka=yeni;
        return;
    }
    arka->next=yeni;//en arkadaki dugumu yeniye baglar.
    arka =yeni;//yeni dugumu en arka yapar.
}
//kuyrugun onunden kayit cikarir ve bellegi bosaltir
void dequeue(QueueNode*& on, QueueNode*& arka)
{
    if(on==nullptr){
        cout<<"Kuyruk bos."<<endl;
        return;

    }
    QueueNode* gecici =on;//silinecek on dugumu tutuyoruz
    on=on->next;
    if(on==nullptr){
        arka=nullptr;
    }
    delete gecici;//eski on dugumu ramden siliyoruz.
}
//kuyruktaki tum kayitlari onden arkaya listeler.
void kuyrukListele(QueueNode*on)
{
    if(on==nullptr)//kuyruk bossa uyari verecek.
    {
        cout<<"Kuyruk bos"<<endl;
        return;

    }
    QueueNode* gecici=on;
    int sira=1;
    while(gecici !=nullptr)
    {
        cout<<sira<<"."<<gecici->ogrenciNo<<endl;
        cout<<"Ad Soyad:"<<gecici->adSoyad<<endl;
        cout<<"Kitap:"<<gecici->kitapAdi<<endl;
        gecici=gecici->next;//bir sonraki dugume gecer.
        sira++;//sira numarasini bir arttirir.
    }
}
void modul2Menu(StackNode*& top, QueueNode*& on, QueueNode*& arka)
{
    int secim;
    string ogrenciNo, adSoyad, kitapAdi;

    do {
        cout << "\n--- MODUL 2: YIGIN (STACK) & KUYRUK (QUEUE) ---" << endl;
        cout << "1. Odunc Sirasina Ogrenci Ekle (Enqueue)" << endl;
        cout << "2. Siradaki Ogrenciye Kitap Ver (Dequeue + Push)" << endl;
        cout << "3. Bekleyen Ogrenci Kuyrugunu Listele (FIFO)" << endl;
        cout << "4. Islem Gecmisi Yiginini Goruntule (LIFO)" << endl;
        cout << "5. En Son Yapilan Islemi Gor (Peek)" << endl;
        cout << "6. Son Islemi Geri Al (Pop)" << endl;
        cout << "0. Cikis" << endl;
        cout << "Seciminiz: ";
        cin >> secim;
        cin.ignore();

        if (secim == 1) {
            cout << "Ogrenci No: ";
            getline(cin, ogrenciNo);
            cout << "Ad Soyad: ";
            getline(cin, adSoyad);
            cout << "Talep Edilen Kitap: ";
            getline(cin, kitapAdi);
            enqueue(on, arka, ogrenciNo, adSoyad, kitapAdi);
            cout << "Kayit kuyruga eklendi." << endl;
        }
        else if (secim == 2) {
            if (on == nullptr) {
                cout << "Kuyruk bos, verilecek kitap talebi yok." << endl;
            } else {
                string kayit = "Kitap Verildi -> No: " + on->ogrenciNo + " | " + on->adSoyad + " (" + on->kitapAdi + ")";
                dequeue(on, arka);
                push(top, kayit);
                cout << "Islem tamamlandi ve gecmise kaydedildi." << endl;
            }
        }
        else if (secim == 3) {
            kuyrukListele(on);
        }
        else if (secim == 4) {
            yiginListele(top);
        }
        else if (secim == 5) {
            peek(top);
        }
        else if (secim == 6) {
            if (top == nullptr) {
                cout << "Yigin bos, geri alinacak islem yok." << endl;
            } else {
                pop(top);
                cout << "En son islem yigindan cikarildi." << endl;
            }
        }
        else if (secim == 0) {
            cout << "Menuden cikiliyor." << endl;
        }
        else{
            cout<<"Gecersiz secim Lutfen tekrar deneyin."<<endl;
        }

    } while (secim != 0);
}

int main()
{
    StackNode*top=nullptr;
    QueueNode*on=nullptr;//bos kuyruk baslatir.
    QueueNode*arka=nullptr;//bos kuyruk sonunu baslatir.

    enqueue(on,arka,"101","Ali Yilmaz","Suc ve Ceza");//ilk kayit kuyruga girer.
    enqueue(on,arka,"102","Mehmet Yilmaz","kurk mantolu madonna");//ikinci kayit arkadan girer.
    enqueue(on,arka,"103","Cem Yilmaz","Nutuk");//ucuncu kayit arkadan girer.
    modul2Menu(top,on,arka);
    while (top!=nullptr)
    {
        StackNode*silStack=top;
        top=top->next;
        delete silStack;
    }
    while(on !=nullptr)
    {
        QueueNode*silkuyruk=on;
        on=on->next;
        delete silkuyruk;
    }
    arka=nullptr;

    return 0;
}