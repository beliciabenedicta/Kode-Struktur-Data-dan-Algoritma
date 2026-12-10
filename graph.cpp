#include <stdio.h>          
#define MAX 10             

int adj[MAX][MAX], warna[MAX]; // adjacency: tabel ketanggaan (1 = wilayah slg terhubung, 0 =wilyah tdk slg trhubung ); warna: nomor warna tiap wilayah
char wilayah[MAX][25], namaWarna[MAX + 1][20];   // menyimpan nama wilayah dan nama warna

int main() {
    int n, m, k, i, j, a, b, w, aman, dapat;   

    // --- Input wilayah ---
    printf("Jumlah wilayah (maks %d): ", MAX);
    scanf("%d", &n);                           // n = jumlah wilayah
    for (i = 0; i < n; i++) {
        printf("Wilayah ke-%d: ", i);
        scanf("%24s", wilayah[i]);             // simpan nama wilayah
    }

    // --- Input batas antar wilayah ---
    printf("\nJumlah batas: ");
    scanf("%d", &m);                           // m = jumlah batas
    for (i = 0; i < m; i++) {
        printf("Batas ke-%d (a b): ", i + 1);
        scanf("%d %d", &a, &b);
        adj[a][b] = adj[b][a] = 1;             // tandai a dan b berbatasan (1 = terhubung)
    }

    // --- Input warna ---
    printf("\nJumlah warna (maks %d): ", MAX);
    scanf("%d", &k);                           // k = jumlah warna
    for (i = 1; i <= k; i++) {
        printf("Warna ke-%d: ", i);
        scanf("%19s", namaWarna[i]);           // simpan nama warna
    }

    // --- Tampilkan tabel tetangga ---
    printf("\n=== MATRIKS KETETANGGAAN ===\n       ");
    for (j = 0; j < n; j++) printf("W%-3d", j);   // judul kolom
    printf("\n");
    for (i = 0; i < n; i++) {
        printf("W%-2d    ", i);                    // label baris
        for (j = 0; j < n; j++) printf("%-4d", adj[i][j]);   // isi tabel (0 atau 1)
        printf("(%s)\n", wilayah[i]);             // nama wilayah
    }

    // --- Proses pewarnaan (greedy) ---
    for (i = 0; i < n; i++) {                     // untuk setiap wilayah
        dapat = 0;                                // belum dapat warna
        for (w = 1; w <= k; w++) {                // coba warna 1 sampai k
            aman = 1;                             // anggap warna w aman
            for (j = 0; j < n; j++)
                if (adj[i][j] == 1 && warna[j] == w) aman = 0;   // tetangga sudah pakai warna w, berarti bentrok
            if (aman) { warna[i] = w; dapat = 1; break; }        // warna aman: simpan lalu berhenti mencoba
        }
        if (!dapat) {                             // tidak ada warna yang cocok
            printf("\nWarna kurang untuk %s.\n", wilayah[i]);
            return 0;                             // program berhenti
        }
    }

    // --- Tampilkan hasil ---
    printf("\n=== HASIL PEWARNAAN ===\n");
    for (i = 0; i < n; i++)
        printf("%-14s = %s\n", wilayah[i], namaWarna[warna[i]]);   // cetak: wilayah = warna
    return 0;
}
