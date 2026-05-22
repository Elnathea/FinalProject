#include <iostream>
#include <cstdio>
using namespace std;

//  STRUCT NODE (Linked List)
struct Node {
    int    nomorKamar;
    char   tipeKamar[32];
    int    harga;
    char   status[16];       // "Kosong" atau "Terisi"
    char   namaPenyewa[64];
    Node*  next;
};


//  STRUCT FLAT — untuk disimpan ke file binary
struct DataKamar {
    int  nomorKamar;
    char tipeKamar[32];
    int  harga;
    char status[16];
    char namaPenyewa[64];
};

// Head = kamar pertama | Tail = kamar terakhir
Node* head = NULL;
Node* tail = NULL;

const char* NAMA_FILE = "data_kamar.bin";

//  UTILITAS
void bersihkanLayar() {
    system("cls");
}

void pauseLayar() {
    cout << "\n  [Tekan ENTER untuk lanjut...]";
    cin.ignore();
    cin.get();
}

void garis(char c = '-', int n = 44) {
    cout << "  ";
    for (int i = 0; i < n; i++) cout << c;
    cout << "\n";
}

void headerKotak(const char* judul) {
    bersihkanLayar();
    garis('=');
    cout << "  " << judul << "\n";
    garis('=');
}

// Salin string ke char array
void salinStr(char* tujuan, const char* sumber, int maks) {
    int i = 0;
    while (i < maks - 1 && sumber[i] != '\0') {
        tujuan[i] = sumber[i];
        i++;
    }
    tujuan[i] = '\0';
}

// Bandingkan dua char array
bool samaStr(const char* a, const char* b) {
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0') {
        if (a[i] != b[i]) return false;
        i++;
    }
    return a[i] == b[i];
}

// Ubah huruf ke kecil
char hurufKecil(char c) {
    if (c >= 'A' && c <= 'Z') return c + 32;
    return c;
}

// Bandingkan dua char array tanpa peduli huruf besar/kecil
bool samaStrCaseInsensitive(const char* a, const char* b) {
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0') {
        if (hurufKecil(a[i]) != hurufKecil(b[i])) return false;
        i++;
    }
    return a[i] == b[i];
}

// Normalkan tipe: huruf pertama kapital, sisanya kecil
void normalisasiTipe(char* tipe) {
    if (tipe[0] == '\0') return;
    // Huruf pertama kapital
    if (tipe[0] >= 'a' && tipe[0] <= 'z') tipe[0] -= 32;
    // Sisanya kecil
    for (int i = 1; tipe[i] != '\0'; i++) {
        tipe[i] = hurufKecil(tipe[i]);
    }
}

// Kosongkan char array
void kosongkanStr(char* s, int ukuran) {
    for (int i = 0; i < ukuran; i++) s[i] = '\0';
}

//  VALIDASI TIPE KAMAR
bool tipeValid(const char* tipe) {
    return samaStrCaseInsensitive(tipe, "standard") ||
           samaStrCaseInsensitive(tipe, "deluxe")   ||
           samaStrCaseInsensitive(tipe, "suite")     ||
           samaStrCaseInsensitive(tipe, "vip");
}

//  FILE HANDLING — stdio.h / cstdio
//  fopen / fwrite / fread / fclose
void simpanKeFile() {
    FILE* file = fopen(NAMA_FILE, "wb");
    if (file == NULL) {
        cout << "  [!] Gagal menyimpan data!\n";
        return;
    }

    Node* tmp = head;
    while (tmp != NULL) {
        DataKamar dk;
        kosongkanStr(dk.tipeKamar,   32);
        kosongkanStr(dk.status,      16);
        kosongkanStr(dk.namaPenyewa, 64);

        dk.nomorKamar = tmp->nomorKamar;
        dk.harga      = tmp->harga;
        salinStr(dk.tipeKamar,   tmp->tipeKamar,   32);
        salinStr(dk.status,      tmp->status,      16);
        salinStr(dk.namaPenyewa, tmp->namaPenyewa, 64);

        fwrite(&dk, sizeof(DataKamar), 1, file);
        tmp = tmp->next;
    }

    fclose(file);
}

void muatDariFile() {
    FILE* file = fopen(NAMA_FILE, "rb");
    if (file == NULL) return;  // File belum ada, skip

    DataKamar dk;
    while (fread(&dk, sizeof(DataKamar), 1, file) == 1) {
        Node* baru   = new Node();
        baru->next   = NULL;
        baru->nomorKamar = dk.nomorKamar;
        baru->harga      = dk.harga;
        salinStr(baru->tipeKamar,   dk.tipeKamar,   32);
        salinStr(baru->status,      dk.status,      16);
        salinStr(baru->namaPenyewa, dk.namaPenyewa, 64);

        if (head == NULL) {
            head = tail = baru;
        } else {
            tail->next = baru;
            tail = baru;
        }
    }

    fclose(file);
    cout << "  [OK] Data dimuat dari " << NAMA_FILE << "\n";
}

//  LOGIN
bool login() {
    char user[32], pass[32];
    int percobaan = 0;

    while (percobaan < 3) {
        bersihkanLayar();
        cout << "\n";
        garis('=');
        cout << "    SISTEM RESERVASI HOTEL\n";
        garis('=');
        cout << "  Sisa percobaan : " << (3 - percobaan) << "\n";
        garis();
        cout << "  Username : "; cin >> user;
        cout << "  Password : "; cin >> pass;

        if (samaStr(user, "admin") && samaStr(pass, "hotel123")) {
            cout << "\n  Login berhasil! Selamat datang.\n";
            cin.ignore();
            cin.get();
            return true;
        }

        percobaan++;
        cout << "\n  [!] Username / password salah!\n";
        if (percobaan < 3) {
            cin.ignore();
            cin.get();
        }
    }

    bersihkanLayar();
    cout << "\n  Terlalu banyak percobaan gagal. Program ditutup.\n\n";
    return false;
}

//  CREATE — Tambah Kamar (Insert at Tail)
bool nomorSudahAda(int nomor) {
    Node* tmp = head;
    while (tmp != NULL) {
        if (tmp->nomorKamar == nomor) return true;
        tmp = tmp->next;
    }
    return false;
}

void tambahKamar() {
    headerKotak("TAMBAH KAMAR BARU");

    Node* baru = new Node();
    baru->next = NULL;

    // --- Nomor Kamar ---
    cout << "  Nomor Kamar   : ";
    cin  >> baru->nomorKamar;

    if (baru->nomorKamar <= 0) {
        cout << "\n  [!] Nomor kamar harus angka positif!\n";
        delete baru;
        pauseLayar();
        return;
    }
    if (nomorSudahAda(baru->nomorKamar)) {
        cout << "\n  [!] Nomor kamar " << baru->nomorKamar << " sudah ada!\n";
        delete baru;
        pauseLayar();
        return;
    }

    // --- Tipe Kamar ---
    cin.ignore();
    cout << "  Tipe Kamar\n";
    cout << "  (Standard / Deluxe / Suite / VIP)\n";
    cout << "  > ";
    while (true) {
        cin.getline(baru->tipeKamar, 32);
        if (tipeValid(baru->tipeKamar)) break;
        cout << "  [!] Tidak valid! Pilih: Standard/Deluxe/Suite/VIP\n  > ";
    }
    normalisasiTipe(baru->tipeKamar);

    // --- Harga ---
    cout << "  Harga/Malam   : Rp ";
    cin  >> baru->harga;
    if (baru->harga <= 0) {
        cout << "\n  [!] Harga harus angka positif!\n";
        delete baru;
        cin.ignore();
        pauseLayar();
        return;
    }

    salinStr(baru->status,      "Kosong", 16);
    salinStr(baru->namaPenyewa, "-",      64);

    // Sambung ke Linked List
    if (head == NULL) {
        head = tail = baru;
    } else {
        tail->next = baru;
        tail = baru;
    }

    simpanKeFile();
    cout << "\n  [OK] Kamar " << baru->nomorKamar << " berhasil ditambahkan!\n";
    cin.ignore();
    pauseLayar();
}

//  READ — Tampilkan Semua Kamar (Traversal)
void tampilkanKamar() {
    headerKotak("DAFTAR KAMAR HOTEL");

    if (head == NULL) {
        cout << "  (Belum ada data kamar)\n";
        pauseLayar();
        return;
    }

    Node* tmp = head;
    int urut = 1;
    while (tmp != NULL) {
        garis('-', 42);
        cout << "  [" << urut << "] Kamar No. " << tmp->nomorKamar << "\n";
        cout << "      Tipe    : " << tmp->tipeKamar  << "\n";
        cout << "      Harga   : Rp " << tmp->harga   << "/malam\n";
        cout << "      Status  : " << tmp->status     << "\n";
        if (samaStr(tmp->status, "Terisi"))
            cout << "      Penyewa : " << tmp->namaPenyewa << "\n";
        tmp = tmp->next;
        urut++;
    }
    garis('=', 42);
    pauseLayar();
}

//  SEARCHING — Cari Node berdasar Nomor Kamar
Node* cariNode(int nomor) {
    Node* tmp = head;
    while (tmp != NULL) {
        if (tmp->nomorKamar == nomor) return tmp;
        tmp = tmp->next;
    }
    return NULL;
}

void cariKamar() {
    headerKotak("CARI KAMAR");

    int nomor;
    cout << "  Nomor Kamar : ";
    cin  >> nomor;

    Node* hasil = cariNode(nomor);
    if (hasil != NULL) {
        garis();
        cout << "  [DITEMUKAN]\n";
        cout << "  Nomor   : " << hasil->nomorKamar  << "\n";
        cout << "  Tipe    : " << hasil->tipeKamar   << "\n";
        cout << "  Harga   : Rp " << hasil->harga    << "/malam\n";
        cout << "  Status  : " << hasil->status      << "\n";
        if (samaStr(hasil->status, "Terisi"))
            cout << "  Penyewa : " << hasil->namaPenyewa << "\n";
    } else {
        cout << "\n  [!] Kamar " << nomor << " tidak ditemukan.\n";
    }
    cin.ignore();
    pauseLayar();
}

//  UPDATE — Check-in
void checkIn() {
    headerKotak("CHECK-IN TAMU");

    int nomor;
    cout << "  Nomor Kamar : ";
    cin  >> nomor;

    Node* target = cariNode(nomor);
    if (target == NULL) {
        cout << "\n  [!] Kamar " << nomor << " tidak ditemukan.\n";
        cin.ignore();
        pauseLayar();
        return;
    }
    if (samaStr(target->status, "Terisi")) {
        cout << "\n  [!] Kamar sudah ditempati oleh: " << target->namaPenyewa << "\n";
        cin.ignore();
        pauseLayar();
        return;
    }

    cin.ignore();
    cout << "  Nama Penyewa : ";
    cin.getline(target->namaPenyewa, 64);
    salinStr(target->status, "Terisi", 16);

    simpanKeFile();
    cout << "\n  [OK] Check-in berhasil! Selamat menginap, "
         << target->namaPenyewa << "!\n";
    pauseLayar();
}

//  UPDATE — Check-out
void checkOut() {
    headerKotak("CHECK-OUT TAMU");

    int nomor;
    cout << "  Nomor Kamar : ";
    cin  >> nomor;

    Node* target = cariNode(nomor);
    if (target == NULL) {
        cout << "\n  [!] Kamar " << nomor << " tidak ditemukan.\n";
        cin.ignore();
        pauseLayar();
        return;
    }
    if (samaStr(target->status, "Kosong")) {
        cout << "\n  [!] Kamar " << nomor << " tidak sedang ditempati.\n";
        cin.ignore();
        pauseLayar();
        return;
    }

    cout << "\n  [OK] Check-out untuk " << target->namaPenyewa << " berhasil!\n";
    salinStr(target->status, "Kosong", 16);
    salinStr(target->namaPenyewa, "-", 64);

    simpanKeFile();
    cout << "       Kamar " << nomor << " kini kosong kembali.\n";
    cin.ignore();
    pauseLayar();
}

//  SORTING — Bubble Sort (swap data antar Node)
// Tukar semua isi data antara dua Node
void tukarNode(Node* a, Node* b) {
    // Tukar integer
    int tmpInt;
    tmpInt = a->nomorKamar; a->nomorKamar = b->nomorKamar; b->nomorKamar = tmpInt;
    tmpInt = a->harga; a->harga = b->harga; b->harga = tmpInt;

    // Tukar char array (perlu buffer sementara)
    char tmpStr[64];

    salinStr(tmpStr, a->tipeKamar, 32);
    salinStr(a->tipeKamar, b->tipeKamar, 32);
    salinStr(b->tipeKamar, tmpStr, 32);

    salinStr(tmpStr, a->status, 16);
    salinStr(a->status, b->status, 16);
    salinStr(b->status, tmpStr, 16);

    salinStr(tmpStr, a->namaPenyewa, 64);
    salinStr(a->namaPenyewa, b->namaPenyewa, 64);
    salinStr(b->namaPenyewa, tmpStr, 64);
}

void urutkanKamar() {
    headerKotak("URUTKAN KAMAR");

    if (head == NULL || head->next == NULL) {
        cout << "  (Data kurang dari 2, tidak perlu diurutkan)\n";
        pauseLayar();
        return;
    }

    cout << "  Urutkan berdasarkan:\n";
    cout << "  1. Nomor Kamar (terkecil ke terbesar)\n";
    cout << "  2. Harga       (termurah ke termahal)\n";
    cout << "\n  Pilihan : ";
    int pilihan;
    cin >> pilihan;

    if (pilihan != 1 && pilihan != 2) {
        cout << "\n  [!] Pilihan tidak valid.\n";
        cin.ignore();
        pauseLayar();
        return;
    }

    bool adaTukar;
    do {
        adaTukar = false;
        Node* tmp = head;
        while (tmp->next != NULL) {
            bool perluTukar = false;
            if (pilihan == 1) perluTukar = tmp->nomorKamar > tmp->next->nomorKamar;
            if (pilihan == 2) perluTukar = tmp->harga      > tmp->next->harga;

            if (perluTukar) {
                tukarNode(tmp, tmp->next);
                adaTukar = true;
            }
            tmp = tmp->next;
        }
    } while (adaTukar);

    simpanKeFile();
    cout << "\n  [OK] Data berhasil diurutkan!\n";
    cin.ignore();
    pauseLayar();
}

//  DELETE — Hapus Kamar dari Linked List
void hapusKamar() {
    headerKotak("HAPUS KAMAR DARI SISTEM");

    if (head == NULL) {
        cout << "  (Tidak ada data untuk dihapus)\n";
        pauseLayar();
        return;
    }

    int nomor;
    cout << "  Nomor Kamar yang dihapus : ";
    cin  >> nomor;

    Node* curr = head;
    Node* prev = NULL;

    while (curr != NULL) {
        if (curr->nomorKamar == nomor) {
            if (prev == NULL) {
                // Menghapus HEAD
                head = curr->next;
                if (head == NULL) tail = NULL;
            } else {
                prev->next = curr->next;
                if (curr->next == NULL) tail = prev; // Menghapus TAIL
            }
            delete curr;
            simpanKeFile();
            cout << "\n  [OK] Kamar " << nomor << " berhasil dihapus.\n";
            cin.ignore();
            pauseLayar();
            return;
        }
        prev = curr;
        curr = curr->next;
    }

    cout << "\n  [!] Kamar " << nomor << " tidak ditemukan.\n";
    cin.ignore();
    pauseLayar();
}

//  MAIN MENU
void tampilkanMenu() {
    cout << "\n";
    garis('=');
    cout << "    SISTEM RESERVASI HOTEL\n";
    garis('=');
    cout << "   1. Tambah Kamar Baru\n";
    cout << "   2. Tampilkan Semua Kamar\n";
    cout << "   3. Cari Kamar\n";
    cout << "   4. Check-in Tamu\n";
    cout << "   5. Check-out Tamu\n";
    cout << "   6. Hapus Kamar\n";
    cout << "   7. Urutkan Kamar\n";
    cout << "   0. Keluar\n";
    garis();
    cout << "   Pilihan: ";
}

int main() {
    bersihkanLayar();
    muatDariFile();

    if (!login()) return 0;

    int pilihan;
    while (true) {
        bersihkanLayar();
        tampilkanMenu();
        cin >> pilihan;

        switch (pilihan) {
            case 1: tambahKamar();    break;
            case 2: tampilkanKamar(); break;
            case 3: cariKamar();      break;
            case 4: checkIn();        break;
            case 5: checkOut();       break;
            case 6: hapusKamar();     break;
            case 7: urutkanKamar();   break;
            case 0:
                bersihkanLayar();
                cout << "\n  Terima kasih! Program ditutup.\n\n";
                return 0;
            default:
                cout << "\n  [!] Pilihan tidak valid!\n";
                cin.ignore();
                pauseLayar();
        }
    }

    return 0;
}

