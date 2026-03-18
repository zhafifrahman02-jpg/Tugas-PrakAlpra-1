#include <iostream>
#include <fstream>
#include <iomanip>
#include <cstring>
#include <cstdlib>
using namespace std;

struct Roti {
    int id;
    char nama[67];
    int harga;
    int stok;
};

struct Invoice {
    char namaRoti[67];
    int harga;
    int jumlah;
    int total;
};

struct Transaksi {
    char namaRoti[67];
    int harga;
    int jumlah;
    int total;
};

string namafile  = "roti.txt";
string filetrx   = "transaksi.txt";
Invoice invoiceterakhir;
bool adainvoice  = false;

void garis()  { cout << "==============================" << endl; }
void garis2() { cout << "------------------------------" << endl; }

void bacasemuadata(Roti arr[], int &n) {
    FILE *f = fopen(namafile.c_str(), "r");
    n = 0;
    if (!f) return;
    while (fscanf(f, "%d|%66[^|]|%d|%d\n", &arr[n].id, arr[n].nama, &arr[n].harga, &arr[n].stok) == 4)
        n++;
    fclose(f);
}

void simpansemuadata(Roti arr[], int n) {
    FILE *f = fopen(namafile.c_str(), "w");
    if (!f) { cout << "Gagal membuka file!" << endl; return; }
    for (int i = 0; i < n; i++)
        fprintf(f, "%d|%s|%d|%d\n", arr[i].id, arr[i].nama, arr[i].harga, arr[i].stok);
    fclose(f);
}

void simpantransaksi(Transaksi t) {
    FILE *f = fopen(filetrx.c_str(), "a");
    if (!f) return;
    fprintf(f, "%s|%d|%d|%d\n", t.namaRoti, t.harga, t.jumlah, t.total);
    fclose(f);
}

void bubbleS(Roti arr[], int n) {
    for (int i = 0; i < n - 1; i++)
        for (int j = 0; j < n - i - 1; j++)
            if (arr[j].harga > arr[j + 1].harga)
                swap(arr[j], arr[j + 1]);
}

void quickS(Roti arr[], int awal, int akhir) {
    int low = awal, high = akhir;
    int pivot = arr[(awal + akhir) / 2].harga;
    do {
        while (arr[low].harga > pivot)  low++;
        while (arr[high].harga < pivot) high--;
        if (low <= high) {
            swap(arr[low], arr[high]);
            low++; high--;
        }
    } while (low <= high);
    if (awal < high) quickS(arr, awal, high);
    if (low < akhir) quickS(arr, low, akhir);
}

void bubbleSnama(Roti arr[], int n) {
    for (int i = 0; i < n - 1; i++)
        for (int j = 0; j < n - i - 1; j++)
            if (strcmp(arr[j].nama, arr[j + 1].nama) > 0)
                swap(arr[j], arr[j + 1]);
}

void tampilkandata(Roti arr[], int n) {
    for (int i = 0; i < n; i++) {
        garis2();
        cout << left << setw(12) << "ID Roti"    << ": " << arr[i].id    << endl;
        cout << left << setw(12) << "Nama Roti"  << ": " << arr[i].nama  << endl;
        cout << left << setw(12) << "Harga Roti" << ": Rp " << arr[i].harga << endl;
        cout << left << setw(12) << "Stok Roti"  << ": " << arr[i].stok  << endl;
    }
    garis2();
}

void sequentialsearch(Roti arr[], int n, const char *cari) {
    bool ketemu = false;
    for (int i = 0; i < n; i++) {
        if (strcmp(arr[i].nama, cari) == 0) {
            garis();
            cout << "Roti ditemukan!" << endl;
            garis2();
            cout << left << setw(8) << "Nama"  << ": " << arr[i].nama  << endl;
            cout << left << setw(8) << "Harga" << ": Rp " << arr[i].harga << endl;
            cout << left << setw(8) << "Stok"  << ": " << arr[i].stok  << endl;
            garis();
            ketemu = true;
            break;
        }
    }
    if (!ketemu) cout << "Roti tidak ditemukan." << endl;
}

void binarysearch(Roti arr[], int n, const char *cari) {
    Roti tmp[100];
    for (int i = 0; i < n; i++) tmp[i] = arr[i];
    bubbleSnama(tmp, n);

    int awal = 0, akhir = n - 1;
    bool ketemu = false;
    while (awal <= akhir) {
        int tengah = (awal + akhir) / 2;
        int cmp = strcmp(tmp[tengah].nama, cari);
        if (cmp == 0) {
            garis();
            cout << "Roti ditemukan!" << endl;
            garis2();
            cout << left << setw(8) << "Nama"  << ": " << tmp[tengah].nama  << endl;
            cout << left << setw(8) << "Harga" << ": Rp " << tmp[tengah].harga << endl;
            cout << left << setw(8) << "Stok"  << ": " << tmp[tengah].stok  << endl;
            garis();
            ketemu = true;
            break;
        } else if (cmp < 0)
            awal = tengah + 1;
        else
            akhir = tengah - 1;
    }
    if (!ketemu) cout << "Roti tidak ditemukan." << endl;
}

void menulihatroti() {
    Roti arr[100];
    int n;
    bacasemuadata(arr, n);
    cout << "Jumlah data roti: " << n << endl;
    if (n == 0) { cout << "Belum ada data roti." << endl; return; }

    cout << "Pilih Metode Lihat:" << endl;
    cout << "1. Ascending  (harga termurah)" << endl;
    cout << "2. Descending (harga termahal)" << endl;
    cout << "Masukkan metode: ";
    int metode; cin >> metode;

    if (metode == 1)
        bubbleS(arr, n);
    else if (metode == 2)
        quickS(arr, 0, n - 1);
    else { cout << "Metode tidak valid!" << endl; return; }

    tampilkandata(arr, n);
    cout << "Press any key to continue . . .";
    cin.ignore(); cin.get();
}

void tambahroti() {
    int jumlah;
    cout << "Masukkan jumlah data roti: ";
    cin >> jumlah;
    if (jumlah <= 0) { cout << "Jumlah tidak valid!" << endl; return; }

    Roti lama[100];
    int nLama;
    bacasemuadata(lama, nLama);
    int idTerakhir = (nLama > 0) ? lama[nLama - 1].id : 0;

    FILE *f = fopen(namafile.c_str(), "a");
    if (!f) { cout << "Gagal membuka file!" << endl; return; }

    for (int i = 0; i < jumlah; i++) {
        Roti *r = new Roti;
        r->id = idTerakhir + i + 1;
        cout << "\nID Roti : " << r->id << endl;
        cout << "Nama Roti  : "; cin >> r->nama;
        cout << "Harga Roti : "; cin >> r->harga;
        cout << "Stok Roti  : "; cin >> r->stok;
        fprintf(f, "%d|%s|%d|%d\n", r->id, r->nama, r->harga, r->stok);
        delete r;
    }

    fclose(f);
    cout << "\nData telah tersimpan" << endl;
    char jawab;
    cout << "Kembali ke menu? (y/n)"; cin >> jawab;
    if (jawab != 'y' && jawab != 'Y') exit(0);
}

void editroti() {
    Roti arr[100];
    int n;
    bacasemuadata(arr, n);
    cout << "Jumlah data roti: " << n << endl;
    if (n == 0) { cout << "Belum ada data roti." << endl; return; }

    int idCari;
    cout << "Masukkan ID roti yang mau di edit: ";
    cin >> idCari;

    int idx = -1;
    for (int i = 0; i < n; i++)
        if (arr[i].id == idCari) { idx = i; break; }

    if (idx == -1) { cout << "Data tidak ditemukan!" << endl; return; }

    cout << "Data ditemukan!" << endl;
    garis();
    cout << "         Data Lama:" << endl;
    garis();
    cout << left << setw(12) << "Nama Roti"  << ": " << arr[idx].nama   << endl;
    cout << left << setw(12) << "Harga Roti" << ": Rp " << arr[idx].harga << endl;
    cout << left << setw(12) << "Stok Roti"  << ": " << arr[idx].stok   << endl;
    garis();
    cout << "         Data Baru:" << endl;
    garis();
    cout << "Nama Roti  : "; cin >> arr[idx].nama;
    cout << "Harga Roti : "; cin >> arr[idx].harga;
    cout << "Stok Roti  : "; cin >> arr[idx].stok;

    simpansemuadata(arr, n);
    cout << "\nData roti berhasil diperbarui" << endl;
    cout << "Press any key to continue . . .";
    cin.ignore(); cin.get();
}

void hapusroti() {
    Roti arr[100];
    int n;
    bacasemuadata(arr, n);
    cout << "Jumlah data roti: " << n << endl;
    if (n == 0) { cout << "Belum ada data roti." << endl; return; }

    tampilkandata(arr, n);

    int idHapus;
    cout << "Masukkan ID roti yang mau dihapus: ";
    cin >> idHapus;

    int idx = -1;
    for (int i = 0; i < n; i++)
        if (arr[i].id == idHapus) { idx = i; break; }

    if (idx == -1) { cout << "Data tidak ditemukan!" << endl; return; }

    garis();
    cout << "Data yang akan dihapus:" << endl;
    cout << left << setw(12) << "Nama Roti"  << ": " << arr[idx].nama   << endl;
    cout << left << setw(12) << "Harga Roti" << ": Rp " << arr[idx].harga << endl;
    cout << left << setw(12) << "Stok Roti"  << ": " << arr[idx].stok   << endl;
    garis();

    char konfirm;
    cout << "Yakin ingin menghapus? (y/n): "; cin >> konfirm;
    if (konfirm != 'y' && konfirm != 'Y') {
        cout << "Penghapusan dibatalkan." << endl;
        return;
    }

    for (int i = idx; i < n - 1; i++)
        arr[i] = arr[i + 1];
    n--;

    simpansemuadata(arr, n);
    cout << "\nData roti berhasil dihapus." << endl;
    cout << "Press any key to continue . . .";
    cin.ignore(); cin.get();
}

void stokrendah() {
    Roti arr[100];
    int n;
    bacasemuadata(arr, n);
    if (n == 0) { cout << "Belum ada data roti." << endl; return; }

    int batas;
    cout << "Masukkan batas stok rendah: ";
    cin >> batas;

    bool ada = false;
    garis();
    cout << "Roti dengan stok <= " << batas << ":" << endl;
    garis2();
    for (int i = 0; i < n; i++) {
        if (arr[i].stok <= batas) {
            cout << left << setw(12) << "Nama Roti"  << ": " << arr[i].nama   << endl;
            cout << left << setw(12) << "Stok Roti"  << ": " << arr[i].stok   << endl;
            cout << left << setw(12) << "Harga Roti" << ": Rp " << arr[i].harga << endl;
            garis2();
            ada = true;
        }
    }
    if (!ada) cout << "Tidak ada roti dengan stok rendah." << endl;
    garis();
    cout << "Press any key to continue . . .";
    cin.ignore(); cin.get();
}

void lihatriwayattransaksi() {
    FILE *f = fopen(filetrx.c_str(), "r");
    if (!f) {
        cout << "Belum ada riwayat transaksi." << endl;
        cout << "Press any key to continue . . .";
        cin.ignore(); cin.get();
        return;
    }

    Transaksi t;
    int no = 1;
    garis();
    cout << "       RIWAYAT TRANSAKSI" << endl;
    garis();
    bool ada = false;
    while (fscanf(f, "%66[^|]|%d|%d|%d\n", t.namaRoti, &t.harga, &t.jumlah, &t.total) == 4) {
        cout << "No." << no++ << endl;
        garis2();
        cout << left << setw(10) << "Nama"   << ": " << t.namaRoti << endl;
        cout << left << setw(10) << "Harga"  << ": Rp " << t.harga  << endl;
        cout << left << setw(10) << "Jumlah" << ": " << t.jumlah   << endl;
        cout << left << setw(10) << "Total"  << ": Rp " << t.total  << endl;
        ada = true;
    }
    fclose(f);
    if (!ada) cout << "Belum ada riwayat transaksi." << endl;
    garis();
    cout << "Press any key to continue . . .";
    cin.ignore(); cin.get();
}

void menuKaryawan() {
    int pilihan;
    do {
        system("cls");
        garis();
        cout << "         WELCOME BAKER!" << endl;
        garis();
        cout << "1. Tambah menu roti" << endl;
        cout << "2. Lihat menu roti" << endl;
        cout << "3. Edit menu roti" << endl;
        cout << "4. Hapus menu roti" << endl;
        cout << "5. Cek stok rendah" << endl;
        cout << "6. Riwayat transaksi" << endl;
        cout << "7. Logout" << endl;
        garis2();
        cout << "Masukkan menu: ";
        cin >> pilihan;

        switch (pilihan) {
            case 1: tambahroti();            break;
            case 2: menulihatroti();         break;
            case 3: editroti();              break;
            case 4: hapusroti();             break;
            case 5: stokrendah();            break;
            case 6: lihatriwayattransaksi(); break;
            case 7:
                garis();
                cout << "Terimakasih Baker, selamat beristirahat!" << endl;
                garis();
                cout << "Press any key to continue . . .";
                cin.ignore(); cin.get();
                break;
            default:
                cout << "Pilihan tidak valid! (1-7)" << endl;
        }
    } while (pilihan != 7);
}

bool loginKaryawan() {
    char user[20], pass[20];
    system("cls");
    garis();
    cout << "         Halo Karyawan!" << endl;
    cout << "  Silahkan login untuk melanjutkan" << endl;
    garis();
    cout << "Masukkan Username: "; cin >> user;
    cout << "Masukkan Password: "; cin >> pass;
    if (strcmp(user, "zhafif") == 0 && strcmp(pass, "170107") == 0)
        return true;
    cout << "Username atau password salah!" << endl;
    return false;
}

void cariroti() {
    Roti arr[100];
    int n;
    bacasemuadata(arr, n);
    cout << "Jumlah data roti: " << n << endl;
    if (n == 0) { cout << "Belum ada data roti." << endl; return; }

    int metode;
    cout << "Pilih Metode Pencarian:" << endl;
    cout << "1. Sequential" << endl;
    cout << "2. Binary" << endl;
    cout << "Masukkan metode: "; cin >> metode;

    char namaCari[67];
    cout << "Masukkan nama roti yang dicari: "; cin >> namaCari;

    if (metode == 1)
        sequentialsearch(arr, n, namaCari);
    else if (metode == 2)
        binarysearch(arr, n, namaCari);
    else { cout << "Metode tidak valid!" << endl; return; }

    char jawab;
    cout << "kembali ke menu?(y/n)"; cin >> jawab;
    if (jawab != 'y' && jawab != 'Y') exit(0);
}

void beliroti() {
    Roti arr[100];
    int n;
    bacasemuadata(arr, n);
    cout << "Jumlah data roti: " << n << endl;
    if (n == 0) { cout << "Belum ada data roti." << endl; return; }

    cout << "Pilih Metode Lihat:" << endl;
    cout << "1. Ascending  (harga termurah)" << endl;
    cout << "2. Descending (harga termahal)" << endl;
    cout << "Masukkan metode: ";
    int metode; cin >> metode;

    if (metode == 1)
        bubbleS(arr, n);
    else if (metode == 2)
        quickS(arr, 0, n - 1);
    else { cout << "Metode tidak valid!" << endl; return; }

    tampilkandata(arr, n);
    cout << "Press any key to continue . . .";
    cin.ignore(); cin.get();

    int idBeli, jumlahBeli;
    cout << "Masukkan ID roti yang ingin dibeli: "; cin >> idBeli;
    cout << "Masukkan jumlah beli: "; cin >> jumlahBeli;
    if (jumlahBeli <= 0) { cout << "Jumlah tidak valid!" << endl; return; }

    Roti asli[100]; int nAsli;
    bacasemuadata(asli, nAsli);

    int idx = -1;
    for (int i = 0; i < nAsli; i++)
        if (asli[i].id == idBeli) { idx = i; break; }

    if (idx == -1) { cout << "ID roti tidak ditemukan!" << endl; return; }
    if (asli[idx].stok < jumlahBeli) {
        cout << "Stok tidak mencukupi! Stok tersedia: " << asli[idx].stok << endl;
        return;
    }

    asli[idx].stok -= jumlahBeli;

    strcpy(invoiceterakhir.namaRoti, asli[idx].nama);
    invoiceterakhir.harga  = asli[idx].harga;
    invoiceterakhir.jumlah = jumlahBeli;
    invoiceterakhir.total  = asli[idx].harga * jumlahBeli;
    adainvoice = true;

    Transaksi t;
    strcpy(t.namaRoti, asli[idx].nama);
    t.harga  = invoiceterakhir.harga;
    t.jumlah = invoiceterakhir.jumlah;
    t.total  = invoiceterakhir.total;
    simpantransaksi(t);

    simpansemuadata(asli, nAsli);
    cout << "\nPembelian berhasil! Silakan pilih menu Invoice untuk mencetak struk." << endl;
    char jawab;
    cout << "kembali ke menu?(y/n)"; cin >> jawab;
    if (jawab != 'y' && jawab != 'Y') exit(0);
}

void invoiceroti() {
    if (!adainvoice) {
        cout << "Belum ada transaksi pembelian." << endl;
        char jawab;
        cout << "kembali ke menu?(y/n)"; cin >> jawab;
        return;
    }
    garis();
    cout << "       STRUK PEMBELIAN" << endl;
    garis();
    cout << left << setw(12) << "Nama Roti" << ": " << invoiceterakhir.namaRoti << endl;
    cout << left << setw(12) << "Harga"     << ": Rp " << invoiceterakhir.harga  << endl;
    cout << left << setw(12) << "Jumlah"    << ": " << invoiceterakhir.jumlah   << endl;
    garis2();
    cout << left << setw(12) << "Total"     << ": Rp " << invoiceterakhir.total  << endl;
    garis();
    char jawab;
    cout << "kembali ke menu?(y/n)"; cin >> jawab;
    if (jawab != 'y' && jawab != 'Y') exit(0);
}

void menuPembeli() {
    int pilihan;
    do {
        system("cls");
        garis();
        cout << "         WELCOME BUYER!" << endl;
        garis();
        cout << "1. Cari roti" << endl;
        cout << "2. Beli roti" << endl;
        cout << "3. Invoice Roti" << endl;
        cout << "4. Logout" << endl;
        garis2();
        cout << "Masukkan menu: ";
        cin >> pilihan;

        switch (pilihan) {
            case 1: cariroti();    break;
            case 2: beliroti();    break;
            case 3: invoiceroti(); break;
            case 4:
                garis();
                cout << "Terimakasih telah berbelanja disini!" << endl;
                cout << "Semoga harimu menyenangkan :)" << endl;
                garis();
                cout << "Press any key to continue . . .";
                cin.ignore(); cin.get();
                break;
            default:
                cout << "Pilihan tidak valid! (1-4)" << endl;
        }
    } while (pilihan != 4);
}

int main() {
    int pilihan;
    do {
        system("cls");
        garis();
        cout << "     WARM LOAF BAKERY" << endl;
        cout << "     MANAGEMENT SYSTEM" << endl;
        garis();
        cout << "1. Masuk sebagai karyawan" << endl;
        cout << "2. Masuk sebagai pembeli" << endl;
        cout << "3. Keluar" << endl;
        garis2();
        cout << "Masukkan menu: ";
        cin >> pilihan;

        switch (pilihan) {
            case 1:
                if (loginKaryawan())
                    menuKaryawan();
                else {
                    cout << "Press any key to continue . . .";
                    cin.ignore(); cin.get();
                }
                break;
            case 2:
                menuPembeli();
                break;
            case 3:
                garis();
                cout << "Terimakasih! Sampai jumpa." << endl;
                garis();
                return 0;
            default:
                cout << "Pilihan tidak valid! (1-3)" << endl;
        }
    } while (true);

    return 0;
}
