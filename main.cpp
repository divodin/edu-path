#include <iostream>
#include <string>
using namespace std;


 
struct Materi;
// cetakan panah penghubung antar graph 
struct  Edge
{
    Materi* tujuan;
    Edge* next;
};

// cetakan data materi
struct Materi
{
    string id;
    string topik; // payung untuk topik
    string judul;
    string konten;
    bool statusSelesai;
    int inDegree ; // jumlah untuk syarat berapa materi yang harus dipelajari 
    Edge* daftarLanjutan; // untuk graph 
    Materi* next ; // pointer yang digunakan untuk kemateri selanjutnya 

    // constructor: otomatis berjalan saat membuat materi baru 
    Materi (string _id, string _topik,string _judul, string _konten){
        id = _id;
        topik = _topik;
        judul = _judul;
        konten = _konten;
        statusSelesai = false;
        inDegree = 0;
        daftarLanjutan = nullptr;
        next = nullptr;
    }
};


// Pembungkus pointer Materi (dipakai bersama oleh Queue & Stack)
struct PointerNode {
    Materi* data;
    PointerNode* next;
};

// berfungsi untuk pointer awal dari linked list 
Materi* headMateri = nullptr; // untuk  linked list
PointerNode* frontQueue = nullptr;  // Queue Depan
PointerNode* rearQueue = nullptr;   // Queue Belakang
PointerNode* topStack = nullptr;    // Stack Puncak (Riwayat Terakhir)


// function linkedd list 



// function untuk menampilkan semua materi (traversal linked list)
void tampilkanSemuaMateri(){
    cout << "--- DAFTAR MATERI ---\n";
    Materi* temp = headMateri;
    while (temp != nullptr)
    {
        cout <<"["<<temp->id<<"]" << temp->judul <<"| status: "<< (temp->statusSelesai ? "Selesai" : "Belum") << "\n";
        temp = temp->next;
    }
    
}
// function tambah materi 

//  function untuk mencari materi yang ada (Linear Search )
Materi* cariMateri(string keyword){
    Materi* temp = headMateri;
    while (temp != nullptr){
        if (temp->id == keyword || temp->judul == keyword)
        {
            return temp; // jika ketemu maka alamat node nya akan dikembalikan
        }
        temp  = temp->next;
        
    }
    return nullptr;
}

// fungsi menambahkan materi ke ujung paling belakang linked list 

void tambahMateri (string id,string topik, string judul, string konten){
    Materi* baru = new Materi(id, topik, judul, konten);
    if (headMateri == nullptr){
        headMateri = baru ; // jika rak masih kosong maka isi dengan materi baru ini 
    } else {
        Materi* temp = headMateri;
        while( temp -> next != nullptr){
            temp = temp -> next; // menjalankan terus sampai kepada node paling akhir
        }
        temp -> next = baru; // sambungkan ke yang palng belakang
    }
}
//  kumpulan function untuk graph dan queue

// function untuk menghubungkan syarat dimana asal harrus terpenuhi sebelum tujuan 
void tambahPrasyarat(string idAsal, string idTujuan){
    Materi* asal = cariMateri(idAsal);
    Materi* tujuan = cariMateri(idTujuan);

    if (asal == nullptr || tujuan == nullptr) return;

    // buat panah baru dari asal ke tujuan 
    Edge* panahBaru = new Edge{tujuan, asal->daftarLanjutan};
    asal -> daftarLanjutan = panahBaru;

    // tambah satu gembok pada mmateri tujuan 
    tujuan -> inDegree++;
    
}
// Memasukkan materi yang sudah tidak tergembok ke antrean rekomendasi
void enqueueRekomendasi(Materi* m) {
    PointerNode* baru = new PointerNode{m, nullptr};
    if (rearQueue == nullptr)
    {
        frontQueue = rearQueue = baru;
    } else {
        rearQueue->next = baru;
        rearQueue = baru;
    }
}
// menghapus materi spesifik dari antrean  
void hapusDariQueue(Materi* m){
    if (frontQueue == nullptr) return;
    PointerNode* curr = frontQueue;
    PointerNode* prev = nullptr;

    while (curr != nullptr)
    {
        if (curr->data == m)
        {
            if (prev == nullptr)
            {
                frontQueue = curr->next;
                if (frontQueue == nullptr) rearQueue = nullptr;
            } else {
                prev->next = curr->next;
                if (curr == rearQueue) rearQueue = prev;
            }
            delete curr;
            return;
        }
        prev = curr;
        curr = curr->next;
    }
}
//  menampilkan isi antrean rekomendasi saat ini
void tampilkanRekomendasi(){
    cout<< "--- ANTREAN REKOMENDASI BELAJAR ---\n";
    if (frontQueue == nullptr)
    {
        cout<<"(antrean kosong)\n";
        return;
    }
    PointerNode* temp = frontQueue;
    int nomor = 1;
    while (temp != nullptr)
    {
        cout<< nomor << ". [" << temp->data->id<<"] "<< temp->data->judul<<"\n";
        temp = temp->next;
        nomor++;
    }
}
// 4. operasi stack (baca riwayat)
// menaruh materi yang dibuka ke tumpukan paling atas 
void pushRiwayat(Materi* m){
    PointerNode* baru = new PointerNode{m, topStack};
    topStack = baru;
}
// pop: mengambil dan menghapus materi paling atas saat tombol back ditekan 
Materi* popRiwayat(){
    if(topStack == nullptr) return nullptr;
    PointerNode* hapus = topStack;
    Materi* data = hapus->data;
    topStack = topStack->next;
    delete hapus;
    return data;
}
void tampilkanRiwayat(){
    cout<< "-- riwayat materi yang dibuka ---\n";
    if (topStack == nullptr){
        cout<< "(Belum ada materi yang dibuka)\n";
        return;
    }
    PointerNode* temp = topStack;
    while (temp != nullptr){
        cout<< (temp == topStack ? "[TERAKHIR]" : "       ")
            << "[" << temp->data->id<< temp->data->judul<<"(" << temp->data->topik<<")\n";
            temp = temp->next;
    }
    
}
// logika dan selesaikan materi 
void bukaMateri(string id){
    Materi* m = cariMateri(id);
    if(m == nullptr){
        cout << "[Error] Materi tidak ditemukan.\n";
        return;
    }
    if (m->inDegree > 0 && !m->statusSelesai){
        cout << "[Terkunci] Selesaikan dulu " << m->inDegree << " materi prasyaratnya!\n";
        return;
    }
    // catat ke stack untuk riwayat setiap kali berhasil dibuka
    pushRiwayat(m);
    cout << "\n>>> MEMBACA: [" << m->id << "] " << m->judul << " (" << m->topik << ")\n";
    cout << "    Isi: " << m->konten << "\n";
}
// menamatkan materi dan membuka gembok materi lanjutannya (BFS)
void selesaikanMateri(string id){
    Materi* m = cariMateri(id);
    if (m == nullptr || m->statusSelesai) return;
    m->statusSelesai = true;
    hapusDariQueue(m); //keluarkan dari antrean karena sudah selesai 
    cout << "[Tamat] " << m->id << " (" << m->judul << ") selesai!\n";

    // cek semua materi lanjutan yang terhubung dengan materi ini 
    Edge* panah = m->daftarLanjutan;
    while (panah != nullptr)
    {
        Materi* lanjut = panah->tujuan;
        lanjut->inDegree--; //membuka 1 gembok 
        
        if (lanjut->inDegree == 0 )
        {
            enqueueRekomendasi(lanjut);
            cout<<" -> Materi terbuka & masuk antrean: ["<< lanjut->id<<"] " <<lanjut->judul<<"\n";
        }
        panah = panah->next;
    }
}
// ==========================================
// 6. PENGUJIAN TAHAP 4
// ==========================================
int main() {
    // Topik 1: C++ Dasar (Jalur Graph 1)
    tambahMateri("CPP-01", "C++ Dasar", "Variabel & Tipe Data", "Variabel menyimpan data di RAM...");
    tambahMateri("CPP-02", "C++ Dasar", "Percabangan", "If-else mengatur alur keputusan...");
    tambahPrasyarat("CPP-01", "CPP-02");

    // Topik 2: Web Dasar (Jalur Graph 2 - Mandiri, tidak terikat C++)
    tambahMateri("WEB-01", "Web Dasar", "Struktur HTML", "HTML membentuk kerangka halaman...");
    tambahMateri("WEB-02", "Web Dasar", "Styling CSS", "CSS mempercantik tampilan HTML...");
    tambahPrasyarat("WEB-01", "WEB-02");

    // Masukkan semua materi pembuka (inDegree == 0) ke Queue
    Materi* temp = headMateri;
    while (temp != nullptr) {
        if (temp->inDegree == 0) enqueueRekomendasi(temp);
        temp = temp->next;
    }

    // 1. Cek antrean awal (muncul CPP-01 dan WEB-01)
    tampilkanRekomendasi();

    // 2. Simulasi user membuka & menamatkan CPP-01, lalu membuka WEB-01
    bukaMateri("CPP-01");
    selesaikanMateri("CPP-01");
    bukaMateri("WEB-01");

    // 3. Cek antrean rekomendasi terbaru & riwayat Stack
    cout << "\n";
    tampilkanRekomendasi();
    cout << "\n";
    tampilkanRiwayat();

    // 4. Simulasi user menekan tombol "Kembali" (Pop Stack)
    cout << "\n[Tombol Back Ditekan]\n";
    Materi* ditutup = popRiwayat();
    cout << "Menutup: " << ditutup->judul << "\n";
    if (topStack != nullptr) {
        cout << "Sekarang kembali melihat: " << topStack->data->judul << "\n";
    }

    return 0;
}