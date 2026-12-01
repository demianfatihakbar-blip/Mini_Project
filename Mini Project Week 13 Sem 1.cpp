#include <iostream>
#include <vector>
#include <string>
using namespace std;

struct Buku {
    string id;
    string judul;
    string pengarang;
    string penerbit;
    bool tersedia;
};

struct Siswa {
    string nomor;
    vector<string> pinjaman;
};

const int BATAS_PINJAM = 2;

int cariBuku(const vector<Buku>& daftar, const string& id) {
    for (int i = 0; i < (int)daftar.size(); i++) {
        if (daftar[i].id == id) {
            return i;
        }
    }
    return -1;
}

void tampilkanMenu() {
    cout << "Pilihan menu:" << endl;
    cout << "    1. Lihat tabel ('T')" << endl;
    cout << "    2. Lihat pinjaman saya ('S')" << endl;
    cout << "    3. Pinjam buku ('P')" << endl;
    cout << "    4. Kembalikan buku ('K')" << endl;
    cout << "    5. Keluar ('L')" << endl;
}

void tampilkanTabel(const vector<Buku>& daftar) {
    cout << "ID | JUDUL  | PENGARANG  | PENERBIT  | TERSEDIA" << endl;
    cout << "-----------------------------------------------" << endl;
    for (int i = 0; i < (int)daftar.size(); i++) {
        cout << daftar[i].id << " | "
             << daftar[i].judul << " | "
             << daftar[i].pengarang << " | "
             << daftar[i].penerbit << " | "
             << daftar[i].tersedia << endl;
    }
    cout << endl;
}

void lihatPinjaman(const Siswa& siswa) {
    if (siswa.pinjaman.empty()) {
        cout << "Nomor siswa " << siswa.nomor << " tidak sedang meminjam buku" << endl;
        return;
    }
    cout << "Nomor siswa " << siswa.nomor << " sedang meminjam buku ";
    for (int i = 0; i < (int)siswa.pinjaman.size(); i++) {
        cout << siswa.pinjaman[i];
        if (i < (int)siswa.pinjaman.size() - 1) {
            cout << ", ";
        }
    }
    cout << endl;
}

void pinjamBuku(vector<Buku>& daftar, Siswa& siswa) {
    if ((int)siswa.pinjaman.size() >= BATAS_PINJAM) {
        throw string("Anda sudah meminjam 2 buku, tidak bisa meminjam lagi");
    }

    string id;
    cout << "Tulis ID buku yang akan dipinjam:" << endl;
    cout << "Your input: ";
    cin >> id;

    int idx = cariBuku(daftar, id);
    if (idx == -1) {
        throw string("Mohon maaf buku " + id + " tidak ada di dalam daftar");
    }
    if (daftar[idx].tersedia == false) {
        throw string("Mohon maaf buku sedang dipinjam.");
    }

    daftar[idx].tersedia = false;
    siswa.pinjaman.push_back(id);
    cout << "Siswa " << siswa.nomor << " telah berhasil meminjam buku " << id << endl;
}

void kembalikanBuku(vector<Buku>& daftar, Siswa& siswa) {
    string id;
    cout << "Tulis ID buku yang akan dikembalikan:" << endl;
    cout << "Your input: ";
    cin >> id;

    int idx = cariBuku(daftar, id);
    if (idx == -1) {
        throw string("Mohon maaf buku " + id + " tidak ada di dalam daftar");
    }

    int posisi = -1;
    for (int i = 0; i < (int)siswa.pinjaman.size(); i++) {
        if (siswa.pinjaman[i] == id) {
            posisi = i;
        }
    }
    if (posisi == -1) {
        throw string("Buku " + id + " tidak sedang Anda pinjam");
    }

    daftar[idx].tersedia = true;
    siswa.pinjaman.erase(siswa.pinjaman.begin() + posisi);
    cout << "Siswa " << siswa.nomor << " telah berhasil mengembalikan buku " << id << endl;
}

int main() {
    vector<Buku> daftar = {
        {"01", "judul1", "pengarang1", "penerbit1", true},
        {"02", "judul2", "pengarang2", "penerbit2", false},
        {"03", "judul3", "pengarang3", "penerbit3", false},
        {"04", "judul4", "pengarang4", "penerbit4", false}
    };

    Siswa siswa;
    siswa.nomor = "007";
    siswa.pinjaman.push_back("02");
    siswa.pinjaman.push_back("04");

    cout << "Selamat datang di perpustakaan sekolah!" << endl;

    bool jalan = true;
    while (jalan) {
        tampilkanMenu();
        cout << "Your input: ";

        string input;
        if (!(cin >> input)) {
            break;
        }

        char pilihan = '?';
        if (input.size() == 1) {
            pilihan = input[0];
        }

        try {
            if (pilihan == 'T') {
                tampilkanTabel(daftar);
            } else if (pilihan == 'S') {
                lihatPinjaman(siswa);
                cout << endl;
            } else if (pilihan == 'P') {
                pinjamBuku(daftar, siswa);
                cout << endl;
            } else if (pilihan == 'K') {
                kembalikanBuku(daftar, siswa);
                cout << endl;
            } else if (pilihan == 'L') {
                cout << "Program ditutup" << endl << endl;
                cout << "Terima kasih" << endl;
                jalan = false;
            } else {
                throw string("Input tidak ada di pilihan menu");
            }
        } catch (string pesan) {
            cout << pesan << endl << endl;
        }
    }

    return 0;
}
