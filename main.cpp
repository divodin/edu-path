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
    string judul;
    string konten;
    bool statusSelesai;
    int inDegree ; // jumlah untuk syarat berapa materi yang harus dipelajari 
    Edge* daftarLanjutan;
    Materi* next ; // pointer yang digunakan untuk kemateri selanjutnya 

    // constructor: otomatis berjalan saat membuat materi baru 
    Materi (string _id, string _judul, string _konten){
        id = _id;
        judul = _judul;
        konten = _konten;
        statusSelesai = false;
        inDegree = 0;
        daftarLanjutan = nullptr;
        next = nullptr;
    }
};


// cetakan node qeue
struct QueueNode {
    Materi* data;
    QueueNode* next;
};

// berfungsi untuk pointer awal dari linked list 
Materi* headMateri = nullptr; // untuk  linked list
QueueNode* frontQueue = nullptr; // untuk node awal queue
QueueNode* rearQueue = nullptr; // untuk queue akhir


// function linkedd list 

// fungsi menambahkan materi ke ujung paling belakang linked list 

void tambahMateri (string id, string judul, string konten){
    Materi* baru = new Materi(id, judul, konten);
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
    QueueNode* baru = new QueueNode{m, nullptr};
    if (rearQueue == nullptr)
    {
        frontQueue = rearQueue = baru;
    } else {
        rearQueue->next = baru;
        rearQueue = baru;
    }
}
// mengeluarkan materi paling depan dari antrean rekomendasi 
Materi* dequeueRekomendasi(){
    if (frontQueue == nullptr) return nullptr;

    QueueNode* hapus = frontQueue;
    Materi* hasil = hapus->data;
    frontQueue = frontQueue->next;

    if (frontQueue == nullptr)
    {
        rearQueue = nullptr;
    }
    delete hapus;
    return hasil;
    
}
//  menampilkan isi antrean rekomendasi saat ini
void tampilkanRekomendasi(){
    cout<< "--- ANTREAN REKOMENDASI BELAJAR ---\n";
    if (frontQueue == nullptr)
    {
        cout<<"(antrean kosong)\n";
        return;
    }
    QueueNode* temp = frontQueue;
    int nomor = 1;
    while (temp != nullptr)
    {
        cout<< nomor << ". [" << temp->data->id<<"] "<< temp->data->judul<<"\n";
        temp = temp->next;
        nomor++;
    }
}
// menamatkan materi dan membuka gembok materi lanjutannya (BFS)
void selesaikanMateri(string id){
    Materi* m = cariMateri(id);
    if (m == nullptr)
    {
        cout<<"materi tidak ditemukan\n";
        return;
        /* code */
    }
    if (m->inDegree > 0 )
    {
        cout<<"[Terkunci] selesaikan dulu "<<m->inDegree<<" materi prasyaratnya!\n";
        /* code */
        return;
    }
    
    m->statusSelesai = true;
    dequeueRekomendasi(); //keluarkan dari antrean karena sudah selesai 
    cout<<"\n[Sukses] Kamu menamatkan: ["<<m->id<<"] "<<m->judul<<"\n";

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
int main (){
    tambahMateri("M01", "Variabel & Tipe Data", "Isi M01...");
    tambahMateri("M02", "Percabangan", "Isi M02...");
    tambahMateri("M03", "Perulangan", "Isi M03...");
    tambahMateri("M04", "Array", "Isi M04...");

    tambahPrasyarat("M01", "M02");
    tambahPrasyarat("M01", "M03");
    tambahPrasyarat("M02", "M04");
    tambahPrasyarat("M03", "M04");
    tampilkanSemuaMateri();

    Materi* temp = headMateri;
    while (temp != nullptr) {
        if (temp->inDegree == 0) {
            enqueueRekomendasi(temp);
        }
        temp = temp->next;
    }
    // Tes Alur Belajar:
    cout << "Kondisi Awal:\n";
    tampilkanRekomendasi();

    // Coba paksa selesaikan M04 (pasti ditolak karena masih tergembok M02 & M03)
    cout << "\nCoba lompat ke M04:\n";
    selesaikanMateri("M04");

    // Selesaikan M01 -> otomatis M02 dan M03 masuk ke Queue!
    selesaikanMateri("M01");

    cout << "\nKondisi Setelah M01 Selesai:\n";
    tampilkanRekomendasi();

    return 0;
}
