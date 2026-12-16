#include <iostream>
#include <fstream>   // file
#include <string>
#include <cmath>     // ceil
#include <ctime>     // waktu
using namespace std;

const int MAKS = 50;        // maksimal laporan
const int JML_JENIS = 5;
const int JML_TIM = 5;
const int JML_BANTUAN = 3;
const int MEDIS = 3;        // indeks tim medis

const string JENIS[JML_JENIS] = {"Banjir", "Kebakaran", "Gempa", "Longsor", "Puting Beliung"};
const string STATUS[3] = {"Menunggu", "Ditangani", "Selesai"};
const string BANTUAN[JML_BANTUAN] = {"Makanan", "Obat", "Tenda"};

// ================= STRUCT =================
struct Tim {
    string nama;
    int personel;
    bool siaga;
};

struct Laporan {
    int id, jenis;
    string lokasi;
    int skala, terjebak, luka, pengungsi;
    int skor, status;
    time_t waktu;
    Tim *timUtama;      // pointer ke tim yang ditugaskan
    Tim *timMedis;
};

// ================= DATA (ARRAY) =================
Laporan laporan[MAKS];
int jumlah = 0;

Tim tim[JML_TIM] = {
    {"SAR Air", 12, true},      // 0: banjir
    {"Pemadam", 15, true},      // 1: kebakaran
    {"SAR Darat", 14, true},    // 2: gempa dan longsor
    {"Medis", 8, true},         // 3: korban luka
    {"Relawan", 16, true}       // 4: puting beliung
};

int stok[JML_BANTUAN] = {1000, 50, 80};

// ================= INPUT =================
int bacaAngka(const string &pesan, int minimal, int maksimal) {
    string teks;
    while (true) {
        cout << pesan;
        if (!getline(cin, teks)) return minimal;

        int nilai = 0, digit = 0;
        for (int i = 0; i < (int)teks.length(); i++) {
            if (teks[i] >= '0' && teks[i] <= '9' && digit < 6) {
                nilai = nilai * 10 + (teks[i] - '0');
                digit++;
            } else if (teks[i] != '\r') {
                digit = 0;
                break;
            }
        }
        if (digit > 0 && nilai >= minimal && nilai <= maksimal) return nilai;
        cout << "  Masukkan angka " << minimal << " - " << maksimal << ".\n";
    }
}

// ================= FILE =================
string formatWaktu(time_t w) {
    char buffer[20];
    strftime(buffer, sizeof(buffer), "%d-%m-%Y %H:%M", localtime(&w));
    return buffer;
}

void catatRiwayat(const string &aksi, const Laporan *l) {
    ofstream file("riwayat.txt", ios::app);
    file << "[" << formatWaktu(time(0)) << "] " << aksi << " #" << l->id
         << " " << JENIS[l->jenis] << " di " << l->lokasi << "\n";
}

void tampilkanRiwayat() {
    ifstream file("riwayat.txt");
    if (!file) {
        cout << "Belum ada riwayat.\n";
        return;
    }
    string baris;
    while (getline(file, baris)) cout << baris << "\n";
}

// ================= PRIORITAS =================
int hitungSkor(const Laporan *l) {
    int skor = l->skala * 5 + l->terjebak * 4 + l->luka * 2 + l->pengungsi / 10;
    if (skor > 100) skor = 100;
    return skor;
}

string prioritas(int skor) {
    if (skor >= 70) return "KRITIS";
    else if (skor >= 50) return "TINGGI";
    else if (skor >= 30) return "SEDANG";
    else return "RENDAH";
}

// ================= REKURSIF =================
// selection sort rekursif: skor tertinggi di depan
void urutkan(Laporan *antrean[], int awal, int n) {
    if (awal >= n - 1) return;
    int maks = awal;
    for (int i = awal + 1; i < n; i++)
        if (antrean[i]->skor > antrean[maks]->skor) maks = i;
    Laporan *sementara = antrean[awal];
    antrean[awal] = antrean[maks];
    antrean[maks] = sementara;
    urutkan(antrean, awal + 1, n);
}

int totalPengungsi(int n) {
    if (n == 0) return 0;
    return laporan[n - 1].pengungsi + totalPengungsi(n - 1);
}

// ================= PROSES =================
void tambahLaporan(int jenis, const string &lokasi, int skala,
                   int terjebak, int luka, int pengungsi) {
    if (jumlah >= MAKS) {
        cout << "Data laporan penuh.\n";
        return;
    }
    Laporan *l = &laporan[jumlah];
    l->id = jumlah + 1;
    l->jenis = jenis;
    l->lokasi = lokasi;
    l->skala = skala;
    l->terjebak = terjebak;
    l->luka = luka;
    l->pengungsi = pengungsi;
    l->skor = hitungSkor(l);
    l->status = 0;
    l->waktu = time(0);
    l->timUtama = 0;
    l->timMedis = 0;
    jumlah++;

    catatRiwayat("MASUK", l);
    cout << "Laporan #" << l->id << " tercatat, prioritas " << prioritas(l->skor) << ".\n";
}

void inputLaporan() {
    for (int i = 0; i < JML_JENIS; i++)
        cout << "  " << i + 1 << ". " << JENIS[i] << "\n";
    int jenis = bacaAngka("Jenis bencana: ", 1, JML_JENIS) - 1;

    string lokasi;
    cout << "Lokasi: ";
    getline(cin, lokasi);

    int skala     = bacaAngka("Skala kerusakan (1-10): ", 1, 10);
    int terjebak  = bacaAngka("Korban terjebak: ", 0, 10000);
    int luka      = bacaAngka("Korban luka: ", 0, 10000);
    int pengungsi = bacaAngka("Jumlah pengungsi: ", 0, 100000);
    if (cin) tambahLaporan(jenis, lokasi, skala, terjebak, luka, pengungsi);
}

void tampilkanSatu(ostream &out, const Laporan *l) {
    out << "\n#" << l->id << " " << JENIS[l->jenis] << " - " << l->lokasi << "\n"
        << "   Waktu     : " << formatWaktu(l->waktu) << "\n"
        << "   Korban    : " << l->terjebak << " terjebak, " << l->luka
        << " luka, " << l->pengungsi << " pengungsi\n"
        << "   Prioritas : " << prioritas(l->skor) << " (skor " << l->skor << ")\n"
        << "   Status    : " << STATUS[l->status] << "\n"
        << "   Tim       : " << (l->timUtama ? l->timUtama->nama : "-");
    if (l->timMedis) out << " + " << l->timMedis->nama;
    out << "\n";
}

void tampilkanSemua() {
    if (jumlah == 0) cout << "Belum ada laporan.\n";
    for (int i = 0; i < jumlah; i++)
        tampilkanSatu(cout, &laporan[i]);
}

void kirimBantuan(const Laporan *l) {
    int butuh[JML_BANTUAN] = {l->pengungsi * 3, l->luka, (int)ceil(l->pengungsi / 5.0)};
    for (int i = 0; i < JML_BANTUAN; i++) {
        int kirim = butuh[i] < stok[i] ? butuh[i] : stok[i];
        stok[i] -= kirim;
        cout << "   " << BANTUAN[i] << ": " << kirim << " dari " << butuh[i] << "\n";
    }
}

void tanganiLaporan() {
    Laporan *antrean[MAKS];
    int n = 0;
    for (int i = 0; i < jumlah; i++)
        if (laporan[i].status == 0) antrean[n++] = &laporan[i];

    if (n == 0) {
        cout << "Tidak ada laporan yang menunggu.\n";
        return;
    }
    urutkan(antrean, 0, n);

    for (int i = 0; i < n; i++) {
        Laporan *l = antrean[i];
        // banjir 0, kebakaran 1, gempa & longsor 2, puting beliung 4
        const int PETA_TIM[JML_JENIS] = {0, 1, 2, 2, 4};
        Tim *t = &tim[PETA_TIM[l->jenis]];

        cout << "\nLaporan #" << l->id << " (" << prioritas(l->skor) << ")\n";
        if (!t->siaga) {
            cout << "   Tim " << t->nama << " sedang bertugas, laporan menunggu.\n";
            continue;
        }
        t->siaga = false;
        l->timUtama = t;
        cout << "   Tim " << t->nama << " diberangkatkan (" << t->personel << " orang)\n";

        if (l->luka > 0) {
            if (tim[MEDIS].siaga) {
                tim[MEDIS].siaga = false;
                l->timMedis = &tim[MEDIS];
                cout << "   Tim Medis ikut diberangkatkan\n";
            } else {
                cout << "   Tim Medis belum tersedia\n";
            }
        }
        kirimBantuan(l);
        l->status = 1;
        catatRiwayat("DITANGANI", l);
    }
}

void selesaikanLaporan() {
    if (jumlah == 0) {
        cout << "Belum ada laporan.\n";
        return;
    }
    int id = bacaAngka("ID laporan yang selesai (0 = batal): ", 0, jumlah);
    if (id == 0) return;

    Laporan *l = &laporan[id - 1];
    if (l->status != 1) {
        cout << "Laporan ini tidak sedang ditangani.\n";
        return;
    }
    l->timUtama->siaga = true;
    if (l->timMedis) l->timMedis->siaga = true;
    l->status = 2;
    catatRiwayat("SELESAI", l);
    cout << "Laporan selesai, tim kembali siaga.\n";
}

void kelolaTimDanStok() {
    cout << "\n--- TIM PENYELAMAT ---\n";
    for (int i = 0; i < JML_TIM; i++)
        cout << i + 1 << ". " << tim[i].nama << " - " << tim[i].personel
             << " orang - " << (tim[i].siaga ? "Siaga" : "Bertugas") << "\n";
    cout << "--- STOK BANTUAN ---\n";
    for (int i = 0; i < JML_BANTUAN; i++)
        cout << i + 1 << ". " << BANTUAN[i] << ": " << stok[i] << "\n";

    cout << "\n1. Ubah personel tim\n2. Tambah stok\n0. Kembali\n";
    int pilih = bacaAngka("Pilih: ", 0, 2);
    if (pilih == 1) {
        int i = bacaAngka("Nomor tim: ", 1, JML_TIM) - 1;
        tim[i].personel = bacaAngka("Jumlah personel: ", 1, 500);
    } else if (pilih == 2) {
        int i = bacaAngka("Nomor bantuan: ", 1, JML_BANTUAN) - 1;
        stok[i] += bacaAngka("Jumlah tambahan: ", 0, 100000);
    }
}

void buatLaporan() {
    ofstream file("laporan_penanganan.txt");
    if (!file) {
        cout << "Gagal membuat file.\n";
        return;
    }
    file << "===== LAPORAN PENANGANAN BENCANA NEXUS =====\n"
         << "Total laporan   : " << jumlah << "\n"
         << "Total pengungsi : " << totalPengungsi(jumlah) << "\n";
    for (int i = 0; i < jumlah; i++)
        tampilkanSatu(file, &laporan[i]);
    cout << "Tersimpan di laporan_penanganan.txt\n";
}

void dataContoh() {
    tambahLaporan(0, "Kampung Melayu", 6, 4, 3, 120);
    tambahLaporan(1, "Pasar Baru", 7, 2, 5, 40);
    tambahLaporan(2, "Desa Sukamaju", 9, 11, 20, 200);
    tambahLaporan(3, "Bukit Cisarua", 5, 0, 1, 30);
}

// ================= MENU =================
int main() {
    int pilih;
    do {
        cout << "\n===== NEXUS - Posko Darurat Bencana =====\n"
             << "1. Input laporan\n"
             << "2. Status semua laporan\n"
             << "3. Tangani laporan (urut prioritas)\n"
             << "4. Selesaikan laporan\n"
             << "5. Tim penyelamat & stok bantuan\n"
             << "6. Buat laporan penanganan\n"
             << "7. Riwayat\n"
             << "8. Muat data contoh\n"
             << "0. Keluar\n";
        pilih = bacaAngka("Pilih menu: ", 0, 8);

        switch (pilih) {
            case 1: inputLaporan(); break;
            case 2: tampilkanSemua(); break;
            case 3: tanganiLaporan(); break;
            case 4: selesaikanLaporan(); break;
            case 5: kelolaTimDanStok(); break;
            case 6: buatLaporan(); break;
            case 7: tampilkanRiwayat(); break;
            case 8: dataContoh(); break;
        }
    } while (pilih != 0 && cin);

    cout << "Posko ditutup. Tetap siaga!\n";
    return 0;
}