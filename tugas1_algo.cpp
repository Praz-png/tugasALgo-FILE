#include <iostream>
#include <stdio.h>
#include <string.h>

using namespace std;

struct Produk {
    char name[60];
    char category[30];
    double price;
    int stock;
    float rating;
};

Produk katalog[100];
int jumlahProduk = 0;

void simpanKeFile() {
    FILE *pointer = fopen("shopease_db.txt", "w");
    if (pointer == NULL) return;
    for (int i = 0; i < jumlahProduk; i++) {
        // Menggunakan format pipe | sebagai delimiter [cite: 27]
        fprintf(pointer, "%s|%s|%.01f|%d|%.1f\n", katalog[i].name, 
                katalog[i].category, katalog[i].price, katalog[i].stock, 
                katalog[i].rating);
    }
    fclose(pointer);
}

void loadDariFile() {
    FILE *pointer = fopen("shopease_db.txt", "r");
    if (pointer == NULL) return;
    jumlahProduk = 0;
    // Membaca semua karakter hingga bertemu tanda | [cite: 33]
    while (fscanf(pointer, " %[^|]|%[^|]|%lf|%d|%f\n", katalog[jumlahProduk].name, 
                  katalog[jumlahProduk].category, &katalog[jumlahProduk].price, 
                  &katalog[jumlahProduk].stock, &katalog[jumlahProduk].rating) != EOF) {
        jumlahProduk++;
    }
    fclose(pointer);
}

void bubbleSortNama() {
    for (int i = 0; i < jumlahProduk - 1; i++) {
        for (int j = 0; j < jumlahProduk - i - 1; j++) {
            if (strcmp(katalog[j].name, katalog[j + 1].name) > 0) {
                Produk temp = katalog[j];
                katalog[j] = katalog[j + 1];
                katalog[j + 1] = temp;
            }
        }
    }
}

void quickSortRating(int low, int high) {
    if (low < high) {
        float pivot = katalog[high].rating;
        int i = (low - 1);
        for (int j = low; j <= high - 1; j++) {
            if (katalog[j].rating > pivot) { // Descending untuk rating 
                i++;
                Produk temp = katalog[i];
                katalog[i] = katalog[j];
                katalog[j] = temp;
            }
        }
        Produk temp = katalog[i + 1];
        katalog[i + 1] = katalog[high];
        katalog[high] = temp;
        int pi = i + 1;
        quickSortRating(low, pi - 1);
        quickSortRating(pi + 1, high);
    }
}

int main() {
    loadDariFile();
    int pilihan;
    do {
        printf("\n=== SHOP-EASE MENU ===\n");
        printf("1. Tambah Produk Baru\n");
        printf("2. Tampilkan Daftar Produk\n");
        printf("3. Cari Produk\n");
        printf("4. Keluar dan Simpan\n");
        printf("Pilih: "); scanf("%d", &pilihan);

        if (pilihan == 1) {
            printf("Nama: "); scanf(" %[^\n]", katalog[jumlahProduk].name);
            printf("Kategori: "); scanf(" %[^\n]", katalog[jumlahProduk].category);
            printf("Harga: "); scanf("%lf", &katalog[jumlahProduk].price);
            printf("Stok: "); scanf("%d", &katalog[jumlahProduk].stock);
            printf("Rating: "); scanf("%f", &katalog[jumlahProduk].rating);
            jumlahProduk++;
            simpanKeFile();
            printf("Produk berhasil ditambahkan!\n");
        } 
        else if (pilihan == 2) {
            int mode;
            printf("1. Nama \n2. Rating \nPilih: ");
            scanf("%d", &mode);
            if (mode == 1) bubbleSortNama();
            else quickSortRating(0, jumlahProduk - 1);
            
            printf("\n%-20s | %-15s | %-10s | %-5s | %-5s\n", "Nama", "Kategori", "Harga", "Stok", "Rating");
            for (int i = 0; i < jumlahProduk; i++) {
                printf("%-20s | %-15s | Rp%-9.0f | %-5d | %-5.1f\n", 
                       katalog[i].name, katalog[i].category, katalog[i].price, katalog[i].stock, katalog[i].rating);
            }
        }
        else if (pilihan == 3) {
            char cari[60];
            printf("Cari Nama Produk: "); scanf(" %[^\n]", cari);
            int ketemu = 0;
            for (int i = 0; i < jumlahProduk; i++) {
                if (strcasecmp(katalog[i].name, cari) == 0) {
                    printf("Ditemukan! %s | Harga: %.0f | Stok: %d\n", katalog[i].name, katalog[i].price, katalog[i].stock);
                    ketemu = 1; break;
                }
            }
            if (!ketemu) printf("Produk tidak ditemukan!\n"); 
        }
    } while (pilihan != 4);

    simpanKeFile(); 
    printf("Program ditutup. Sampai jumpa!\n"); 
    return 0;
}
