#include <iostream>
#include <fstream>
using namespace std;


//  STRUCT & POINTER
struct Balita {
    int id;
    char nik[20];
    char nama[50];
    int usia;    
    float beratBadan;
    char namaIbu[50];
    Balita* next;   
};

// BST
struct BSTNode {
    float beratBadan;
    char nama[50];
    int id;
    BSTNode* kiri;
    BSTNode* kanan;
};

struct QueueNode {
    int idBalita;
    char namaBalita[50];
    QueueNode* next;
};

struct StackNode {
    char aksi[100];
    Balita dataCadangan;
    StackNode* next;
};

struct HashNode {
    char nik[20];
    char nama[50];
    int idBalita;
    HashNode* next;
};

struct GraphNode {
    int id;
    char namaTempat[60];
    GraphNode* next;
};

struct GraphEdge {
    int dari;
    int ke;
    int jarak; // km
    GraphEdge* next;
};

//  GLOBAL VARIABEL
const int HASH_SIZE = 10;
Balita*     headLinkedList = nullptr;
BSTNode*    rootBST        = nullptr;
QueueNode*  frontQueue     = nullptr;
QueueNode*  rearQueue      = nullptr;
StackNode*  topStack       = nullptr;
HashNode*   hashTable[HASH_SIZE];
GraphNode*  headGraph      = nullptr;
GraphEdge*  headEdge       = nullptr;

int idCounter = 1;
void simpanKeFile(const char* filename);

//  UTILITAS
void copyStr(char* dest, const char* src) {
    int i = 0;
    while (src[i] != '\0') { dest[i] = src[i]; i++; }
    dest[i] = '\0';
}

int strLen(const char* s) {
    int i = 0;
    while (s[i] != '\0') i++;
    return i;
}

bool strSama(const char* a, const char* b) {
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0') {
        if (a[i] != b[i]) return false;
        i++;
    }
    return a[i] == '\0' && b[i] == '\0';
}

// Bandingkan string (untuk sorting nama): return <0, 0, >0
int strBanding(const char* a, const char* b) {
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0') {
        if (a[i] < b[i]) return -1;
        if (a[i] > b[i]) return  1;
        i++;
    }
    if (a[i] == '\0' && b[i] == '\0') return 0;
    if (a[i] == '\0') return -1;
    return 1;
}

// Hitung jumlah node linked list
int hitungLinkedList() {
    int c = 0;
    Balita* tmp = headLinkedList;
    while (tmp) { c++; tmp = tmp->next; }
    return c;
}

//  HASH TABLE (NIK)
void initHashTable() {
    for (int i = 0; i < HASH_SIZE; i++)
        hashTable[i] = nullptr;
}

int hashFunc(const char* nik) {
    int sum = 0;
    for (int i = 0; nik[i] != '\0'; i++)
        sum += (int)nik[i];
    return sum % HASH_SIZE;
}

void hashInsert(const char* nik, const char* nama, int id) {
    int idx = hashFunc(nik);
    HashNode* node = new HashNode;
    copyStr(node->nik, nik);
    copyStr(node->nama, nama);
    node->idBalita = id;
    node->next = hashTable[idx];
    hashTable[idx] = node;
}

HashNode* hashCari(const char* nik) {
    int idx = hashFunc(nik);
    HashNode* tmp = hashTable[idx];
    while (tmp) {
        if (strSama(tmp->nik, nik)) return tmp;
        tmp = tmp->next;
    }
    return nullptr;
}

void hashHapus(const char* nik) {
    int idx = hashFunc(nik);
    HashNode* tmp = hashTable[idx];
    HashNode* prev = nullptr;
    while (tmp) {
        if (strSama(tmp->nik, nik)) {
            if (prev) prev->next = tmp->next;
            else hashTable[idx] = tmp->next;
            delete tmp;
            return;
        }
        prev = tmp;
        tmp = tmp->next;
    }
}   

//  LINKED LIST 
void tambahBalita(const char* nik, const char* nama, int usia,
                  float berat, const char* namaIbu) {
    if (hashCari(nik)) { //cek dupli nik
        cout << "[!] NIK sudah terdaftar!\n"; 
        return;
    }

    Balita* baru = new Balita;
    baru->id = idCounter++;
    copyStr(baru->nik, nik);
    copyStr(baru->nama, nama);
    baru->usia = usia;
    baru->beratBadan = berat;
    copyStr(baru->namaIbu, namaIbu);
    baru->next = nullptr;

    if (!headLinkedList) {
        headLinkedList = baru;
    } else {
        Balita* tmp = headLinkedList;
        while (tmp->next) tmp = tmp->next;
        tmp->next = baru;
    }

    hashInsert(nik, nama, baru->id);

    StackNode* s = new StackNode;
    copyStr(s->aksi, "TAMBAH");
    s->dataCadangan = *baru;
    s->dataCadangan.next = nullptr;
    s->next = topStack;
    topStack = s;

    cout << "[+] Balita berhasil ditambahkan. ID: " << baru->id << "\n";
    simpanKeFile("posyandu.txt"); 
}

void tampilSemuaBalita() {
    if (!headLinkedList) {
        cout << "[i] Data balita kosong.\n";
        return;
    }
    cout << "\n--- DAFTAR BALITA ---\n";
    cout << "ID  | NIK   | Nama             | Usia  | Berat | Ibu\n";
    cout << "----|-------|------------------|-------|-------|--------\n";
    Balita* tmp = headLinkedList;
    while (tmp) {
        cout << tmp->id;
        // padding ID
        int idLen = 0; int tmpId = tmp->id;
        do { idLen++; tmpId /= 10; } while (tmpId > 0);
        for (int i = idLen; i < 4; i++) cout << " ";
        cout << "| ";

        cout << tmp->nik;
        int nikLen = strLen(tmp->nik);
        for (int i = nikLen; i < 6; i++) cout << " ";
        cout << "| ";

        cout << tmp->nama;
        int namaLen = strLen(tmp->nama);
        for (int i = namaLen; i < 17; i++) cout << " ";
        cout << "| ";

        cout << tmp->usia << "bln";
        int usiaLen = 0; int tmpUsia = tmp->usia;
        do { usiaLen++; tmpUsia /= 10; } while (tmpUsia > 0);
        for (int i = usiaLen + 3; i < 6; i++) cout << " ";
        cout << "| ";

        cout << tmp->beratBadan << "kg";
        cout << "  | ";

        cout << tmp->namaIbu << "\n";
        tmp = tmp->next;
    }
}

Balita* cariBalitaByID(int id) {
    Balita* tmp = headLinkedList;
    while (tmp) {
        if (tmp->id == id) return tmp;
        tmp = tmp->next;
    }
    return nullptr;
}
void updateBalita(const char* nik, const char* nama) {
    HashNode* h = hashCari(nik);
    if (!h) { cout << "[!] NIK tidak ditemukan.\n"; return; }

    Balita* b = cariBalitaByID(h->idBalita);
    if (!b || !strSama(b->nama, nama)) {
        cout << "[!] NIK dan Nama tidak cocok.\n"; return;
    }

    StackNode* s = new StackNode;
    copyStr(s->aksi, "UPDATE");
    s->dataCadangan = *b;
    s->dataCadangan.next = nullptr;
    s->next = topStack;
    topStack = s;

    char nikBaru[20], namaBaru[50], namaIbuBaru[50];
    int usiaBaru; float beratBaru;

    cout << "NIK baru       : "; cin.getline(nikBaru, 20);
    cout << "Nama baru      : "; cin.getline(namaBaru, 50);
    cout << "Usia baru (bln): "; cin >> usiaBaru; cin.ignore();
    cout << "Berat baru (kg): "; cin >> beratBaru; cin.ignore();
    cout << "Nama Ibu baru  : "; cin.getline(namaIbuBaru, 50);

    if (!strSama(b->nik, nikBaru)) {
        hashHapus(b->nik);
        hashInsert(nikBaru, namaBaru, b->id);
    }

    copyStr(b->nik, nikBaru);
    copyStr(b->nama, namaBaru);
    b->usia = usiaBaru;
    b->beratBadan = beratBaru;
    copyStr(b->namaIbu, namaIbuBaru);

    cout << "[+] Data berhasil diperbarui.\n";
    simpanKeFile("posyandu.txt");
}

void hapusBalita(int id) {
    Balita* tmp = headLinkedList;
    Balita* prev = nullptr;
    while (tmp) {
        if (tmp->id == id) {
            StackNode* s = new StackNode;
            copyStr(s->aksi, "HAPUS");
            s->dataCadangan = *tmp;
            s->dataCadangan.next = nullptr;
            s->next = topStack;
            topStack = s;

            hashHapus(tmp->nik);
            if (prev) prev->next = tmp->next;
            else headLinkedList = tmp->next;
            delete tmp;
            cout << "[+] Balita dihapus.\n";
            simpanKeFile("posyandu.txt");
            return;
        }
        prev = tmp;
        tmp = tmp->next;
    }
    cout << "[!] ID tidak ditemukan.\n";
}

//  QUEUE (Antrian Pemeriksaan)
void enqueue(int idBalita, const char* nama) {
    QueueNode* node = new QueueNode;
    node->idBalita = idBalita;
    copyStr(node->namaBalita, nama);
    node->next = nullptr;
    if (!rearQueue) { frontQueue = rearQueue = node; }
    else { rearQueue->next = node; rearQueue = node; }
    cout << "[+] " << nama << " masuk antrian.\n";
}

void dequeue() {
    if (!frontQueue) { cout << "[!] Antrian kosong.\n"; return; }
    QueueNode* tmp = frontQueue;
    cout << "[>] Memanggil: " << tmp->namaBalita
         << " (ID:" << tmp->idBalita << ")\n";
    frontQueue = frontQueue->next;
    if (!frontQueue) rearQueue = nullptr;
    delete tmp;
}

void tampilQueue() {
    if (!frontQueue) { cout << "[i] Antrian kosong.\n"; return; }
    cout << "Antrian: ";
    QueueNode* tmp = frontQueue;
    while (tmp) { cout << tmp->namaBalita << " -> "; tmp = tmp->next; }
    cout << "END\n";
}


//  STACK (Riwayat & Undo)
void tampilStack() {
    if (!topStack) { cout << "[i] Riwayat kosong.\n"; return; }
    cout << "\n--- RIWAYAT AKSI ---\n";
    StackNode* tmp = topStack;
    int no = 1;
    while (tmp) {
        cout << no++ << ". [" << tmp->aksi << "] Balita: "
             << tmp->dataCadangan.nama << " (ID:" << tmp->dataCadangan.id << ")\n";
        tmp = tmp->next;
    }
}

void undoAksi() {
    if (!topStack) { cout << "[!] Tidak ada aksi untuk di-undo.\n"; return; }
    StackNode* top = topStack;
    cout << "[<] Undo aksi: " << top->aksi
         << " -> Balita: " << top->dataCadangan.nama << "\n";

    if (strSama(top->aksi, "HAPUS")) {
        Balita* baru = new Balita;
        *baru = top->dataCadangan;
        baru->next = headLinkedList;
        headLinkedList = baru;
        hashInsert(baru->nik, baru->nama, baru->id);
        cout << "[+] Data dipulihkan.\n";
    } else if (strSama(top->aksi, "UPDATE")) {
        Balita* b = cariBalitaByID(top->dataCadangan.id);
        if (b) { b->usia = top->dataCadangan.usia; b->beratBadan = top->dataCadangan.beratBadan; }
        cout << "[+] Update di-undo.\n";
    } else {
        cout << "[i] Undo TAMBAH: hapus data terbaru.\n";
        hapusBalita(top->dataCadangan.id);
        if (topStack && strSama(topStack->aksi, "HAPUS")) {
            StackNode* ex = topStack;
            topStack = topStack->next;
            delete ex;
        }
    }

    topStack = top->next;
    delete top;
}

//  BST (Berdasarkan Berat Badan) — Rekursif
BSTNode* bstInsertRekursif(BSTNode* root, float berat,
                            const char* nama, int id) {
    if (!root) {
        BSTNode* node = new BSTNode;
        node->beratBadan = berat;
        copyStr(node->nama, nama);
        node->id = id;
        node->kiri = node->kanan = nullptr;
        return node;
    }
    if (berat < root->beratBadan)
        root->kiri = bstInsertRekursif(root->kiri, berat, nama, id);
    else
        root->kanan = bstInsertRekursif(root->kanan, berat, nama, id);
    return root;
}

// Inorder traversal (rekursif) — hasil terurut ascending berat
void bstInorder(BSTNode* root) {
    if (!root) return;
    bstInorder(root->kiri);
    cout << "  [" << root->id << "] " << root->nama
         << " -> " << root->beratBadan << " kg\n";
    bstInorder(root->kanan);
}

// Cari range berat badan (rekursif)
void bstCariRange(BSTNode* root, float minB, float maxB) {
    if (!root) return;
    if (root->beratBadan > minB) bstCariRange(root->kiri, minB, maxB);
    if (root->beratBadan >= minB && root->beratBadan <= maxB)
        cout << "  [" << root->id << "] " << root->nama
             << " -> " << root->beratBadan << " kg\n";
    if (root->beratBadan < maxB) bstCariRange(root->kanan, minB, maxB);
}

void rebuildBST() {
    rootBST = nullptr;
    Balita* tmp = headLinkedList;
    while (tmp) {
        rootBST = bstInsertRekursif(rootBST, tmp->beratBadan, tmp->nama, tmp->id);
        tmp = tmp->next;
    }
}

//  SORTING
void bubbleSortNama() {
    int n = hitungLinkedList();
    if (n == 0) return;
    Balita** arr = new Balita*[n];
    Balita* tmp = headLinkedList;
    for (int i=0; i<n; i++) { arr[i]=tmp; tmp=tmp->next; }

    for (int i=0; i<n-1; i++)
        for (int j=0; j<n-1-i; j++)
            if (strBanding(arr[j]->nama, arr[j+1]->nama) > 0) {
                Balita* sw=arr[j]; arr[j]=arr[j+1]; arr[j+1]=sw;
            }

    headLinkedList = arr[0];
    for (int i=0; i<n-1; i++) arr[i]->next = arr[i+1];
    arr[n-1]->next = nullptr;
    delete[] arr;
    cout << "[+] Diurutkan by nama (Bubble Sort).\n";
}

void selectionSortBerat() {
    int n = hitungLinkedList();
    if (n == 0) return;
    Balita** arr = new Balita*[n];
    Balita* tmp = headLinkedList;
    for (int i=0; i<n; i++) { arr[i]=tmp; tmp=tmp->next; }

    for (int i=0; i<n-1; i++) {
        int min=i;
        for (int j=i+1; j<n; j++)
            if (arr[j]->beratBadan < arr[min]->beratBadan) min=j;
        if (min!=i) { Balita* sw=arr[i]; arr[i]=arr[min]; arr[min]=sw; }
    }

    headLinkedList = arr[0];
    for (int i=0; i<n-1; i++) arr[i]->next = arr[i+1];
    arr[n-1]->next = nullptr;
    delete[] arr;
    cout << "[+] Diurutkan by berat (Selection Sort).\n";
}

//  SEARCHING (Linear Search berdasarkan nama)
void linearSearchNama(const char* keyword) {
    bool ditemukan = false;
    Balita* tmp = headLinkedList;
    cout << "\n--- HASIL PENCARIAN: \"" << keyword << "\" ---\n";
    while (tmp) {
        // Cek apakah keyword ada di nama (substring sederhana)
        const char* n = tmp->nama;
        int kLen = strLen(keyword);
        int nLen = strLen(n);
        for (int i = 0; i <= nLen - kLen; i++) {
            bool cocok = true;
            for (int j = 0; j < kLen; j++) {
                char c1 = n[i+j];
                char c2 = keyword[j];
                if (c1 >= 'A' && c1 <= 'Z') c1 += 32;
                if (c2 >= 'A' && c2 <= 'Z') c2 += 32;
                if (c1 != c2) { cocok = false; break; }
            }
            if (cocok) {
                cout << "  ID:" << tmp->id << " | " << tmp->nama
                     << " | " << tmp->beratBadan << "kg | Ibu: " << tmp->namaIbu << "\n";
                ditemukan = true;
                break;
            }
        }
        tmp = tmp->next;
    }
    if (!ditemukan) cout << "  Tidak ditemukan.\n";
}


//  GRAPH (Rujukan Pusat Kesehatan)
void tambahTempatKesehatan(int id, const char* nama) {
    GraphNode* node = new GraphNode;
    node->id = id;
    copyStr(node->namaTempat, nama);
    node->next = headGraph;
    headGraph = node;
}

void tambahRujukan(int dari, int ke, int jarak) {
    GraphEdge* edge = new GraphEdge;
    edge->dari = dari;
    edge->ke   = ke;
    edge->jarak = jarak;
    edge->next = headEdge;
    headEdge = edge;
}

void tampilGraph() {
    cout << "\n--- JARINGAN RUJUKAN KESEHATAN ---\n";
    GraphNode* n = headGraph;
    while (n) {
        cout << "[" << n->id << "] " << n->namaTempat << "\n";
        n = n->next;
    }
    cout << "\nKoneksi Rujukan:\n";
    GraphEdge* e = headEdge;
    while (e) {
        GraphNode* a = headGraph;
        GraphNode* b = headGraph;
        while (a && a->id != e->dari) a = a->next;
        while (b && b->id != e->ke)   b = b->next;
        if (a && b)
            cout << "  " << a->namaTempat << " --> " << b->namaTempat
                 << " (" << e->jarak << " km)\n";
        e = e->next;
    }
}

// BFS sederhana pada graph — rekursif (DFS)
void dfsRekursif(int nodeId, bool* visited, int total) {
    visited[nodeId] = true;
    GraphNode* n = headGraph;
    while (n && n->id != nodeId) n = n->next;
    if (n) cout << "  -> " << n->namaTempat << "\n";

    GraphEdge* e = headEdge;
    while (e) {
        if (e->dari == nodeId && !visited[e->ke])
            dfsRekursif(e->ke, visited, total);
        e = e->next;
    }
}

void jalankanDFS(int startId) {
    const int MAX = 20;
    bool visited[MAX] = {};
    cout << "\n[DFS dari node " << startId << "]\n";
    dfsRekursif(startId, visited, MAX);
}


//  FILE I/O (fstream)

void simpanKeFile(const char* filename) {
    ofstream f(filename);
    if (!f.is_open()) { cout << "[!] Gagal membuka file.\n"; return; }
    Balita* tmp = headLinkedList;
    while (tmp) {
        f << tmp->id << "," << tmp->nik << "," << tmp->nama
          << "," << tmp->usia << "," << tmp->beratBadan
          << "," << tmp->namaIbu << "\n";
        tmp = tmp->next;
    }
    f.close();
    cout << "[+] Data tersimpan ke " << filename << "\n";
}

void muatDariFile(const char* filename) {
    ifstream f(filename);
    if (!f.is_open()) return;
    streambuf* old = cout.rdbuf(nullptr);

    char line[300];
    while (f.getline(line, 300)) {
        char nik[20]={}, nama[50]={}, namaIbu[50]={};
        int usia=0; float berat=0;
        char* token[6]; int tc=0;
        char* p = line;

        // split by koma
        token[tc++] = p;
        while (*p && tc < 6) {
            if (*p == ',') { *p = '\0'; token[tc++] = p+1; }
            p++;
        }

        if (tc < 6) { cout.rdbuf(old); continue; }

        copyStr(nik,      token[1]);
        copyStr(nama,     token[2]);
        copyStr(namaIbu,  token[5]);

        // parse usia
        for (int i=0; token[3][i]; i++)
            usia = usia*10 + (token[3][i]-'0');

        // parse berat
        bool dec=false; float div=10;
        for (int i=0; token[4][i]; i++) {
            if (token[4][i]=='.') { dec=true; continue; }
            if (!dec) berat = berat*10 + (token[4][i]-'0');
            else { berat += (token[4][i]-'0')/div; div*=10; }
        }

        if (!hashCari(nik)) tambahBalita(nik, nama, usia, berat, namaIbu);
    }

    cout.rdbuf(old);
    f.close();
}

//  INISIALISASI DATA GRAPH
void initGraph() {
    tambahTempatKesehatan(1, "Posyandu Melati");
    tambahTempatKesehatan(2, "Puskesmas Kecamatan");
    tambahTempatKesehatan(3, "RSUD Kota");
    tambahTempatKesehatan(4, "RS Rujukan Provinsi");

    tambahRujukan(1, 2, 2);
    tambahRujukan(2, 3, 5);
    tambahRujukan(3, 4, 15);
    tambahRujukan(2, 4, 18);
}

//Menu utama
void printHeader() {
    cout << "\n  SISTEM MANAJEMEN POSYANDU\n";
}
void menuManajemenBalita() {
    int p;
    do {
        cout << "\n--- MANAJEMEN BALITA ---\n";
        cout << "1. Tambah Balita\n";
        cout << "2. Tampil Semua Balita\n";
        cout << "3. Update Balita\n";
        cout << "4. Hapus Balita\n";
        cout << "0. Kembali\n";
        cout << "Pilihan: "; cin >> p; cin.ignore();

        if (p == 1) {
            char nik[20], nama[50], namaIbu[50];
            int usia; float berat;
            cout << "NIK      : "; cin.getline(nik, 20);
            if (hashCari(nik)) { cout << "[!] NIK sudah terdaftar!\n"; continue; }
            cout << "Nama     : "; cin.getline(nama, 50);
            cout << "Usia (bln): "; cin >> usia; cin.ignore();
            cout << "Berat (kg): "; cin >> berat; cin.ignore();
            cout << "Nama Ibu : "; cin.getline(namaIbu, 50);
            tambahBalita(nik, nama, usia, berat, namaIbu);
        }
        else if (p == 2) tampilSemuaBalita();
        else if (p == 3) {
            char nik[20], nama[50];
            cout << "NIK balita  : "; cin.getline(nik, 20);
            cout << "Nama balita : "; cin.getline(nama, 50);
            updateBalita(nik, nama);
        }
        else if (p == 4) {
            char nik[20];
            cout << "NIK Balita: "; cin.getline(nik, 20);
            HashNode* h = hashCari(nik);
            if (h) hapusBalita(h->idBalita);
            else cout << "[!] NIK tidak ditemukan.\n";
        }
    } while (p != 0);
}

void menuAntrianRiwayat() {
    int p;
    do {
        cout << "\n--- ANTRIAN & RIWAYAT ---\n";
        cout << "1. Tambah ke Antrian Pemeriksaan\n";
        cout << "2. Panggil Antrian Berikutnya\n";
        cout << "3. Lihat Antrian\n";
        cout << "4. Lihat Riwayat Aksi\n";
        cout << "5. Undo Aksi Terakhir\n";
        cout << "0. Kembali\n";
        cout << "Pilihan: "; cin >> p; cin.ignore();

        if (p == 1) {
            char nik[20];
            cout << "NIK Balita: "; cin.getline(nik, 20);
            HashNode* h = hashCari(nik);
            if (h) enqueue(h->idBalita, h->nama);
            else cout << "[!] NIK tidak ditemukan.\n";
        }
        else if (p == 2) dequeue();
        else if (p == 3) tampilQueue();
        else if (p == 4) tampilStack();
        else if (p == 5) undoAksi();
    } while (p != 0);
}

void menuPencarian() {
    int p;
    do {
        cout << "\n--- PENCARIAN ---\n";
        cout << "1. Cari by Nama (Linear Search)\n";
        cout << "2. Cari by NIK  (Hash Table)\n";
        cout << "3. Cari by Berat Badan (BST)\n";
        cout << "0. Kembali\n";
        cout << "Pilihan: "; cin >> p; cin.ignore();

        if (p == 1) {
            char kw[50];
            cout << "Keyword nama: "; cin.getline(kw, 50);
            linearSearchNama(kw);
        }
        else if (p == 2) {
            char nik[20];
            cout << "Masukkan NIK: "; cin.getline(nik, 20);
            HashNode* h = hashCari(nik);
            if (h) cout << "Ditemukan: " << h->nama << " (ID:" << h->idBalita << ")\n";
            else   cout << "[!] NIK tidak ditemukan.\n";
        }
        else if (p == 3) {
            rebuildBST();
            int q;
            cout << "1. Tampil semua \n";
            cout << "2. Cari range berat\n";
            cout << "Pilihan: "; cin >> q; cin.ignore();
            if (q == 1) { cout << "\n--- BST Inorder ---\n"; bstInorder(rootBST); }
            else if (q == 2) {
                float a, b;
                cout << "Berat min: "; cin >> a;
                cout << "Berat max: "; cin >> b; cin.ignore();
                bstCariRange(rootBST, a, b);
            }
        }
    } while (p != 0);
}

void menuSorting() {
    int p;
    do {
        cout << "\n--- SORTING ---\n";
        cout << "1. Urutkan by Nama  (Bubble Sort)\n";
        cout << "2. Urutkan by Berat (Selection Sort)\n";
        cout << "0. Kembali\n";
        cout << "Pilihan: "; cin >> p; cin.ignore();

        if (p == 1) { bubbleSortNama();    tampilSemuaBalita(); }
        else if (p == 2) { selectionSortBerat(); tampilSemuaBalita(); }
    } while (p != 0);
}

void menuGraph() {
    int p;
    do {
        cout << "\n--- JARINGAN RUJUKAN ---\n";
        cout << "1. Lihat Jaringan Rujukan\n";
        cout << "2. Telusuri Jalur (DFS Rekursif)\n";
        cout << "0. Kembali\n";
        cout << "Pilihan: "; cin >> p; cin.ignore();

        if (p == 1) tampilGraph();
        else if (p == 2) {
            int start;
            cout << "Mulai dari node (1=Posyandu): "; cin >> start; cin.ignore();
            jalankanDFS(start);
        }
    } while (p != 0);
}

int main() {
    initHashTable();
    initGraph();
    muatDariFile("posyandu.txt");

    int pilihan;
    do {
        printHeader();
        cout << "1. Manajemen Balita\n";
        cout << "2. Antrian & Riwayat\n";
        cout << "3. Pencarian\n";
        cout << "4. Sorting\n";
        cout << "5. Jaringan Rujukan \n";
        cout << "0. Keluar\n";
        cout << "Pilihan: "; cin >> pilihan; cin.ignore();

        if      (pilihan == 1) menuManajemenBalita();
        else if (pilihan == 2) menuAntrianRiwayat();
        else if (pilihan == 3) menuPencarian();
        else if (pilihan == 4) menuSorting();
        else if (pilihan == 5) menuGraph();
        else if (pilihan != 0) cout << "[!] Pilihan tidak valid.\n";

    } while (pilihan != 0);

    cout << "Sampai jumpa!\n";
    return 0;
}