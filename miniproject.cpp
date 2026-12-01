#include <iostream>
using namespace std;

const int JUMLAH_PINJAMAN = 2;
const int JUMLAH_BUKU = 4;

struct Buku {
    string ID;
    string JUDUL;
    string PENGARANG;
    string PENERBIT;
    string PEMINJAM;
};

struct Siswa {
    string ID;
    string NAMA;
};

Buku daftarBuku[JUMLAH_BUKU] = {
    {"01", "Judul1", "Pengarang1", "Penerbit1", ""},
    {"02", "Judul2", "Pengarang2", "Penerbit2", "007"},
    {"03", "Judul3", "Pengarang3", "Penerbit3", "Siswa_lain"},
    {"04", "Judul4", "Pengarang4", "Penerbit4", "007"}
};

Siswa siswaAktif = {"007", "Siswa 007"};    

int cariBuku (string ID) {
    for (int i = 0; i < JUMLAH_BUKU; i++) {
        if (daftarBuku[i].ID == ID) {
            return i;
        }
    }
    return -1;
}

int hitungPinjamanSiswa (string ID_Siswa) {
    int jumlah = 0;
    for (int i = 0; i < JUMLAH_BUKU; i++) {
        if (daftarBuku[i].PEMINJAM == ID_Siswa) {
            jumlah++;
        }
    }
    return jumlah;
}

void tampilkanMenu() {
    cout << "\nPilihan menu:\n";
    cout << "1. Lihat tabel ('T')\n";
    cout << "2. Lihat pinjaman saya ('S')\n";
    cout << "3. Pinjam buku ('P')\n";
    cout << "4. Kembalikan buku ('K')\n";
    cout << "5. Keluar ('L')\n";
    cout << "Your input: ";
}

void tampilkanTabelBuku() {
    cout << "\nID | JUDUL  | PENGARANG   | PENERBIT   | TERSEDIA\n";
    cout << "----------------------------------------------------\n";

    for (int i = 0; i < JUMLAH_BUKU; i++) {
        cout << daftarBuku[i].ID << " | "
             << daftarBuku[i].JUDUL << " | "
             << daftarBuku[i].PENGARANG << " | "
             << daftarBuku[i].PENERBIT << " | "
             << (daftarBuku[i].PEMINJAM.empty() ? "1" : "0")
             << '\n';
    }
}

void tampilkanPinjamanSaya() {
    cout << "\nNomor siswa " << siswaAktif.ID
         << " (" << siswaAktif.NAMA
         << ") sedang meminjam buku ";

    bool adaPinjaman = false;

    for (int i = 0; i < JUMLAH_BUKU; i++) {
        if (daftarBuku[i].PEMINJAM == siswaAktif.ID) {
            if (adaPinjaman) cout << ", ";
            cout << daftarBuku[i].ID;
            adaPinjaman = true;
        }
    }

    if (!adaPinjaman) cout << "tidak ada";
    cout << '\n';
}

void pinjamBuku() {
    if (hitungPinjamanSiswa(siswaAktif.ID) >= JUMLAH_PINJAMAN) {
        cout << "\nMohon maaf, siswa " << siswaAktif.ID
             << " sudah meminjam maksimal "
             << JUMLAH_PINJAMAN << " buku.\n";
        return;
    }

    string id;
    cout << "\nTulis ID buku yang akan dipinjam:\n";
    cout << "Your input: ";
    cin >> id;

    int indeks = cariBuku(id);

    if (indeks == -1) {
        cout << "\nMohon maaf buku " << id
             << " tidak ada di dalam daftar.\n";
        return;
    }

    if (!daftarBuku[indeks].PEMINJAM.empty()) {
        cout << "\nMohon maaf buku " << id
             << " sedang dipinjam oleh siswa lain.\n";
        return;
    }

    daftarBuku[indeks].PEMINJAM = siswaAktif.ID;

    cout << "\nSiswa " << siswaAktif.ID
         << " telah berhasil meminjam buku "
         << id << '\n';
}

void kembalikanBuku() {
    string id;

    cout << "\nTulis ID buku yang akan dikembalikan:\n";
    cout << "Your input: ";
    cin >> id;

    int indeks = cariBuku(id);

    if (indeks == -1) {
        cout << "\nMohon maaf buku " << id
             << " tidak ada di dalam daftar.\n";
        return;
    }

    if (daftarBuku[indeks].PEMINJAM != siswaAktif.ID) {
        cout << "\nBuku " << id
             << " tidak tercatat sebagai pinjaman siswa "
             << siswaAktif.ID << ".\n";
        return;
    }

    daftarBuku[indeks].PEMINJAM = "";

    cout << "\nSiswa " << siswaAktif.ID
         << " telah berhasil mengembalikan buku "
         << id << '\n';
}

int main() {
    char pilihan;

    do {
        tampilkanMenu();
        cin >> pilihan;

        switch (pilihan) {
            case 'T':
                tampilkanTabelBuku();
                break;
            case 'S':
                tampilkanPinjamanSaya();
                break;
            case 'P':
                pinjamBuku();
                break;
            case 'K':
                kembalikanBuku();
                break;
            case 'L':
                cout << "\nTerima kasih telah menggunakan program ini.\n";
                break;
            default:
                cout << "\nPilihan tidak valid. Silakan coba lagi.\n";
        }
    } while (pilihan != 'L');

    return 0;
}

