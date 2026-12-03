// KASUS 3 - DATA MAHASISWA
// Mata Kuliah : Struktur Data
// Kelompok    : 3
//
// Pembagian   :
// -Aliefail Fahrezi Abura(AryanCalix):
//  struct data global, prototype, fungsi bantu, cariLinear,
//  dan Soal 5 (stack + submenu stack)
//
// -Raisa -> Soal 1 (tampilkanData) & Soal 3 (tampilkanMenuUtama)
// -Iput  -> Soal 2 (tambahData) & Soal 3 (main)
// -Indra -> Soal 4 (insertion sort, binary search, submenu)

#include <iomanip>
#include <iostream>
#include <limits>
#include <string>
using namespace std;

// ============================================================
// ===== STRUCT & DATA GLOBAL ===== (Alief)
// ============================================================
const int KAPASITAS = 20;
const int KAPASITAS_STACK = 3;

struct Mahasiswa {
  int nim;
  string nama;
  float ipk;
  int angkatan;
};

Mahasiswa dataMhs[KAPASITAS] = {{230045, "Rina Amelia", 3.62f, 2023},
                                {230012, "Budi Santoso", 3.15f, 2023},
                                {230078, "Siti Nurhaliza", 3.88f, 2023},
                                {230031, "Andi Pratama", 2.95f, 2023},
                                {230066, "Dewi Lestari", 3.47f, 2023},
                                {230020, "Fajar Ramadhan", 3.70f, 2023},
                                {230054, "Gita Puspita", 3.25f, 2023},
                                {230003, "Hendra Wijaya", 3.05f, 2023}};

int jumlahData = 8;
bool sudahUrut = false;

Mahasiswa stackMhs[KAPASITAS_STACK];
int top = -1;

// ============================================================
// ===== PROTOTYPE FUNGSI ===== (Alief)
// ============================================================
// Fungsi bantu
int bacaInt(const string &prompt);
float bacaFloat(const string &prompt);
int cariLinear(int nim);

// Soal 1
void tampilkanData();

// Soal 2
void tambahData();

// Soal 3
void tampilkanMenuUtama();

// Soal 4 (sorting & searching)
void insertionSortNim();
int binarySearchNim(int cari);
void submenuSortingSearching();

// Soal 5 (stack)
bool push(const Mahasiswa &m);
bool pop(Mahasiswa &keluar);
bool peek(Mahasiswa &atas);
void tampilkanStack();
void submenuStack();

// ============================================================
// ===== FUNGSI BANTU (INPUT AMAN & cariLinear) ===== (Alief)
// ============================================================
int bacaInt(const string &prompt) {
  int nilai;
  cout << prompt;
  while (!(cin >> nilai)) {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Input harus berupa angka. Coba lagi: ";
  }
  cin.ignore(numeric_limits<streamsize>::max(), '\n');
  return nilai;
}

float bacaFloat(const string &prompt) {
  float nilai;
  cout << prompt;
  while (!(cin >> nilai)) {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Input harus berupa angka. Coba lagi: ";
  }
  cin.ignore(numeric_limits<streamsize>::max(), '\n');
  return nilai;
}

// Pencarian linear pada array utama. Dipakai stack (push) dan
// tambahData() untuk mengambil record / cek NIM tanpa bergantung
// pada status terurut atau belum. Mengembalikan indeks, atau -1.
int cariLinear(int nim) {
  for (int i = 0; i < jumlahData; i++) {
    if (dataMhs[i].nim == nim) {
      return i;
    }
  }
  return -1;
}

// ============================================================
// ===== SOAL 1: tampilkanData() ===== (Raisa)
// ============================================================
void tampilkanData() {
  cout << "\n"
       << left << setw(5) << "No" << setw(10) << "NIM" << setw(20)
       << "Nama Mahasiswa" << setw(8) << "IPK" << setw(10) << "Angkatan"
       << "\n";
  cout << string(53, '-') << "\n";

  for (int i = 0; i < jumlahData; i++) {
    cout << left << setw(5) << (i + 1) << setw(10) << dataMhs[i].nim << setw(20)
         << dataMhs[i].nama << setw(8) << fixed << setprecision(2)
         << dataMhs[i].ipk << setw(10) << dataMhs[i].angkatan << "\n";
  }
  cout << string(53, '-') << "\n";
}

// ============================================================
// ===== SOAL 2: tambahData() ===== (Iput)
// ============================================================
void tambahData() {
  // TODO (Iput): tambah satu data Mahasiswa ke array utama
  // (cek kapasitas, set sudahUrut = false setelah data masuk)
}

// ============================================================
// ===== SOAL 3: tampilkanMenuUtama() ===== (Raisa)
// ============================================================
void tampilkanMenuUtama() {
  cout << "\n===== MENU DATA MAHASISWA =====\n";
  cout << "1. Tampilkan data\n";
  cout << "2. Sorting dan Searching\n";
  cout << "3. Stack\n";
  cout << "4. Tambah data\n";
  cout << "0. Keluar\n";
}

// ============================================================
// ===== SOAL 4: SORTING & SEARCHING ===== (Indra)
// ============================================================
void insertionSortNim() {
  // TODO (Indra): insertion sort NIM terkecil ke terbesar
  // (set sudahUrut = true setelah selesai)
}

// --- binarySearchNim(): iteratif ---
int binarySearchNim(int cari) {
  // TODO (Indra): binary search iteratif, mid = (kiri + kanan) / 2
  // kembalikan indeks, atau -1 jika tidak ditemukan
  (void)cari;
  return -1;
}

// --- submenuSortingSearching() ---
void submenuSortingSearching() {
  // TODO (Indra): submenu sorting & searching sesuai soal
}

// ============================================================
// ===== SOAL 5: OPERASI STACK (push, pop, peek, tampilkan) ===== (Alief)
// ============================================================
bool push(const Mahasiswa &m) {
  if (top >= KAPASITAS_STACK - 1) {
    return false;
  }
  top++;
  stackMhs[top] = m;
  return true;
}

// pop: false jika stack kosong (underflow dicegah)
bool pop(Mahasiswa &keluar) {
  if (top < 0) {
    return false;
  }
  keluar = stackMhs[top];
  top--;
  return true;
}

// peek: lihat data teratas tanpa mengeluarkan
bool peek(Mahasiswa &atas) {
  if (top < 0) {
    return false;
  }
  atas = stackMhs[top];
  return true;
}

// tampilkan dari top ke bottom
void tampilkanStack() {
  if (top < 0) {
    cout << "Stack kosong\n";
    return;
  }

  cout << "\nIsi stack (top ke bottom):\n";
  cout << left << setw(10) << "NIM" << setw(20) << "Nama Mahasiswa" << setw(8)
       << "IPK" << setw(10) << "Angkatan" << "\n";
  cout << string(48, '-') << "\n";

  for (int i = top; i >= 0; i--) {
    cout << left << setw(10) << stackMhs[i].nim << setw(20) << stackMhs[i].nama
         << setw(8) << fixed << setprecision(2) << stackMhs[i].ipk << setw(10)
         << stackMhs[i].angkatan << "\n";
  }
}

// ============================================================
// ===== SOAL 5: SUBMENU STACK ===== (Alief)
// ============================================================
void submenuStack() {
  int pilihan;
  do {
    cout << "\n--- STACK ---\n";
    cout << "1. Push (input NIM)\n";
    cout << "2. Pop\n";
    cout << "3. Peek\n";
    cout << "4. Tampilkan stack\n";
    cout << "0. Kembali\n";
    pilihan = bacaInt("Pilihan: ");

    switch (pilihan) {
    case 1: {
      int nim = bacaInt("Masukkan NIM: ");
      int idx = cariLinear(nim); // ambil record dari array utama
      if (idx == -1) {
        cout << "Data tidak ditemukan\n";
      } else if (push(dataMhs[idx])) {
        cout << "Push berhasil: " << dataMhs[idx].nim << " - "
             << dataMhs[idx].nama << "\n";
      } else {
        cout << "Stack penuh\n";
      }
      break;
    }
    case 2: {
      Mahasiswa keluar;
      if (pop(keluar)) {
        cout << "Pop: " << keluar.nim << " - " << keluar.nama << "\n";
      } else {
        cout << "Stack kosong\n";
      }
      break;
    }
    case 3: {
      Mahasiswa atas;
      if (peek(atas)) {
        cout << "Top: " << atas.nim << " - " << atas.nama << "\n";
      } else {
        cout << "Stack kosong\n";
      }
      break;
    }
    case 4:
      tampilkanStack();
      break;
    case 0:
      break;
    default:
      cout << "Pilihan tidak valid.\n";
    }
  } while (pilihan != 0);
}

// ============================================================
// ===== SOAL 3: main() ===== (Iput)
// ============================================================
int main() {
  // TODO (Iput): loop menu utama sampai pilih 0
  // 1 -> tampilkanData(), 2 -> submenuSortingSearching(),
  // 3 -> submenuStack(), 4 -> tambahData(),
  // 0 -> cetak "Program selesai"
  return 0;
}