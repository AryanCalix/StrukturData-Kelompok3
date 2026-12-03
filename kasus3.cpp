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
  cout << "\n--- TAMBAH DATA ---\n";

  if (jumlahData >= KAPASITAS) {
    cout << "Array penuh, data tidak dapat ditambah.\n";
    return;
  }

  Mahasiswa m;
  m.nim = bacaInt("NIM       : ");

  if (cariLinear(m.nim) != -1) {
    cout << "NIM sudah ada, data tidak ditambahkan.\n";
    return;
  }

  cout << "Nama      : ";
  getline(cin, m.nama);
  if (m.nama.empty()) {
    cout << "Nama tidak boleh kosong, data tidak ditambahkan.\n";
    return;
  }

  m.ipk = bacaFloat("IPK       : ");
  if (m.ipk < 0.0f || m.ipk > 4.0f) {
    cout << "IPK harus antara 0.00 - 4.00, data tidak ditambahkan.\n";
    return;
  }

  m.angkatan = bacaInt("Angkatan  : ");

  dataMhs[jumlahData] = m;
  jumlahData++;
  sudahUrut = false;

  cout << "Data berhasil ditambahkan.\n";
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
  for (int i = 1; i < jumlahData; i++) {
    Mahasiswa kunci = dataMhs[i];
    int j = i - 1;
    while (j >= 0 && dataMhs[j].nim > kunci.nim) {
      dataMhs[j + 1] = dataMhs[j];
      j--;
    }
    dataMhs[j + 1] = kunci;
  }
  sudahUrut = true;
}

// --- binarySearchNim(): iteratif ---
int binarySearchNim(int cari) {
  int kiri = 0;
  int kanan = jumlahData - 1;

  while (kiri <= kanan) {
    int mid = (kiri + kanan) / 2;
    if (dataMhs[mid].nim == cari) {
      return mid;
    } else if (dataMhs[mid].nim < cari) {
      kiri = mid + 1;
    } else {
      kanan = mid - 1;
    }
  }
  return -1;
}

// --- submenuSortingSearching() ---
void submenuSortingSearching() {
  int pilihan;
  do {
    cout << "\n--- SORTING DAN SEARCHING ---\n";
    cout << "1. Urutkan data (Insertion Sort)\n";
    cout << "2. Cari data berdasarkan NIM (Binary Search)\n";
    cout << "0. Kembali\n";
    pilihan = bacaInt("Pilihan: ");

    switch (pilihan) {
    case 1:
      insertionSortNim();
      tampilkanData();
      break;
    case 2: {
      if (!sudahUrut) {
        cout << "Data belum diurutkan\n";
        break;
      }
      int nimCari = bacaInt("Masukkan NIM: ");
      int idx = binarySearchNim(nimCari);
      if (idx == -1) {
        cout << "NIM tidak ditemukan\n";
      } else {
        cout << idx << "\n";               // BARIS 1: indeks
        cout << dataMhs[idx].nama << "\n"; // BARIS 2: nama
        cout << fixed << setprecision(2) << dataMhs[idx].ipk
             << "\n";                          // BARIS 3: IPK
        cout << dataMhs[idx].angkatan << "\n"; // BARIS 4: angkatan
      }
      break;
    }
    case 0:
      break;
    default:
      cout << "Pilihan tidak valid.\n";
    }
  } while (pilihan != 0);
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
  int pilihan;
  do {
    tampilkanMenuUtama();
    pilihan = bacaInt("Pilih menu: ");

    switch (pilihan) {
    case 1:
      tampilkanData();
      break;
    case 2:
      submenuSortingSearching();
      break;
    case 3:
      submenuStack();
      break;
    case 4:
      tambahData();
      break;
    case 0:
      cout << "Program selesai\n";
      break;
    default:
      cout << "Menu tidak valid.\n";
    }
  } while (pilihan != 0);

  return 0;
}