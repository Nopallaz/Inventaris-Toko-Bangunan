#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <conio.h>

#define MAKS 500

struct item {
    int kelompok;
    char nama[50];
    char deskripsi[100];
    long harga;
};

struct item data[MAKS];
int jumlah = 0;

char *klm[5] = {"Semen", "Cat", "Keramik", "Sanitasi", "ELektronik"};
char *menu[5] = {"(T)ambah Data", "(U)bah Data", "(H)apus Data", "Tampi(l)kan Data", "(K)eluar"};
char hotkey[5] = {'T', 'U', 'H', 'L', 'K'};

void muatdata() {
    FILE *f = fopen("data.txt", "r");
    jumlah = 0;
    if (f == NULL) return;
    while(fscanf(f, "%d|%49[^|]|%99[^|]|%ld\n", &data[jumlah].kelompok, data[jumlah].nama, data[jumlah].deskripsi, &data[jumlah].harga) == 4)
    jumlah++;
    fclose(f);
}

void simpandata() {
    int i;
    FILE *f = fopen("data.txt", "w");
    for(i = 0; i < jumlah; i++)
    fprintf(f, "%d|%s|%s|%ld\n", data[i].kelompok, data[i].nama, data[i].deskripsi, data[i].harga);
    fclose(f);
}

void tampildata() {
    int k, i;
    for(k = 0; k < 5; k++) {
        printf("\n-- %s --\n", klm[k]);
        for(i = 0; i < jumlah; i++) 
        if (data[i].kelompok == k)
        printf("%d. %s | %s | Rp%ld\n", i + 1, data[i].nama, data[i].deskripsi, data[i].harga);
    }
}

void tambahdata() {
    system("cls");
    printf("Kelompok (1. Semen, 2. Cat, 3. Keramik, 4. Sanitasi, 5. Elektronik (Ketik Nomornya)): ");
    scanf("%d", &data[jumlah].kelompok);
    data[jumlah].kelompok--;
    printf("Nama: "); scanf(" %[^\n]", data[jumlah].nama);
    printf("Deskripsi: "); scanf(" %[^\n]", data[jumlah].deskripsi);
    printf("Harga: "); scanf("%ld", &data[jumlah].harga);
    jumlah++;
    simpandata();
    printf("Data Ditambahkan.\n");
    printf("Tekan tombol apapun untuk kembali...");
    getch();
}

void ubahdata() {
    int no;
    system("cls");
    tampildata();
    printf("\nNomor yang diubah: ");
    scanf("%d", &no);
    if(no < 1 || no > jumlah) {
        printf("Nomor salah!\n");
        printf("Tekan tombol apapun untuk kembali..."); 
        getch();
        return;
    }
    no--;
    printf("Nama baru: "); scanf(" %[^\n]", data[no].nama);
    printf("Deskripsi baru: "); scanf(" %[^\n]", data[no].deskripsi);
    printf("Harga baru: "); scanf("%ld", &data[no].harga);
    simpandata();
    printf("Data diubah.\n");
    printf("Tekan tombol apapun untuk kembali...");
    getch();
}

void hapusdata() {
    int no, i;
    system("cls");
    tampildata();
    printf("\nNomor yang dihapus: ");
    scanf("%d", &no);
    if(no < 1 || no > jumlah) {
        printf("Nomor salah!\n"); 
        printf("Tekan tombol apapun untuk kembali...");
        getch();
        return;
    }
    for(i = no - 1; i < jumlah - 1; i++)
    data[i] = data[i + 1];
    jumlah--;
    simpandata();
    printf("Data dihapus.\n");
    printf("Tekan tombol apapun untuk kembali...");
    getch();
}

int pilihmenu() {
    int pilih = 0, i, c;
    while(1) {
        system("cls");
        printf("--- TOKO BANGUNAN ---\n\n");
        for(i = 0; i < 5; i++) {
            if(i == pilih) printf(" >> %s\n", menu[i]);
            else printf("    %s\n", menu[i]);
        }
        c = getch();
        if(c == 224) {
        c = getch();
        if(c == 72) pilih = (pilih + 4) % 5;
        if(c == 80) pilih = (pilih + 1) % 5;
        } else if (c == 13) {
            return pilih;
        } else {
            for(i = 0; i < 5; i++)
                if(toupper(c) == hotkey[i]) return i;
        }
    }
}

int main() {
    int p;
    muatdata();
    while(1) {
        p = pilihmenu();
        if(p == 0) tambahdata();
        else if(p == 1) ubahdata();
        else if(p == 2) hapusdata();
        else if(p == 3) {
            system("cls");
            tampildata();
            printf("\nTekan tombol apapun untuk kembali...");
            getch();
        }
        else break;
    }
    return 0;
}