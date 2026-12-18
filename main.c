#include <stdio.h>

#define MAX_PROGRAM 100

int main(void) {
    long kapasite = 0;
    long kullanilan = 0;
    long ram[MAX_PROGRAM];
    int programSayisi = 0;
    int secim = 0;

    do {
        printf("RAM kapasitesini MB olarak girin (pozitif tamsayi): ");

        if (scanf("%ld", &kapasite) != 1) {
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF) {}
            printf("Gecersiz giris! Lutfen sayi girin.\n");
            kapasite = 0;
        }
        else if (kapasite <= 0) {
            printf("Kapasite 0'dan buyuk olmalidir.\n");
        }

    } while (kapasite <= 0);

    do {
        printf("\n--- RAM YONETIM SISTEMI ---\n");
        printf("1. Programa RAM ayir\n");
        printf("2. Program sil\n");
        printf("3. Kullanilan RAM miktarini goster\n");
        printf("4. Bos RAM miktarini goster\n");
        printf("5. RAM kullanim yuzdesini hesapla\n");
        printf("6. Bellekteki programlari listele\n");
        printf("7. RAM doluluk durumunu goster\n");
        printf("8. Cikis\n");
        printf("Seciminiz: ");

        if (scanf("%d", &secim) != 1) {
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF) {}
            printf("Hatali giris! Lutfen 1-8 arasinda bir sayi girin.\n");
            secim = 0;
            continue;
        }

        switch (secim) {

            case 1: {
                long miktar = 0;

                if (programSayisi >= MAX_PROGRAM) {
                    printf("Daha fazla program eklenemez (maksimum %d).\n", MAX_PROGRAM);
                    break;
                }

                printf("Ayrilacak RAM miktarini girin: ");

                if (scanf("%ld", &miktar) != 1) {
                    int ch;
                    while ((ch = getchar()) != '\n' && ch != EOF) {}
                    printf("Gecersiz giris!\n");
                    break;
                }

                if (miktar <= 0) {
                    printf("Gecersiz RAM miktari!\n");
                }
                else if (miktar > kapasite - kullanilan) {
                    printf("Yeterli bos RAM yok! Bos alan: %ld MB\n",
                           kapasite - kullanilan);
                }
                else {
                    ram[programSayisi] = miktar;
                    programSayisi++;
                    kullanilan += miktar;
                    printf("RAM basariyla ayrildi.\n");
                }
                break;
            }

            case 2: {
                int silinecek = 0;

                if (programSayisi == 0) {
                    printf("Silinecek program yok.\n");
                }
                else {
                    printf("\nSilinecek program numarasini girin (1-%d): ",
                           programSayisi);

                    if (scanf("%d", &silinecek) != 1) {
                        int ch;
                        while ((ch = getchar()) != '\n' && ch != EOF) {}
                        printf("Gecersiz giris!\n");
                        break;
                    }

                    if (silinecek < 1 || silinecek > programSayisi) {
                        printf("Gecersiz program numarasi!\n");
                    }
                    else {
                        kullanilan -= ram[silinecek - 1];

                        for (int i = silinecek - 1;
                             i < programSayisi - 1; i++) {
                            ram[i] = ram[i + 1];
                        }

                        programSayisi--;
                        printf("Program silindi.\n");
                    }
                }
                break;
            }

            case 3:
                printf("Kullanilan RAM: %ld MB\n", kullanilan);
                break;

            case 4:
                printf("Bos RAM: %ld MB\n", kapasite - kullanilan);
                break;

            case 5:
                printf("RAM kullanim yuzdesi: %.2f%%\n",
                       ((double)kullanilan / (double)kapasite) * 100.0);
                break;

            case 6:
                if (programSayisi == 0) {
                    printf("Bellekte program bulunmuyor.\n");
                }
                else {
                    for (int i = 0; i < programSayisi; i++) {
                        printf("%d. Program: %ld MB\n", i + 1, ram[i]);
                    }
                }
                break;

            case 7:
                if (kullanilan == kapasite) {
                    printf("UYARI: RAM tamamen dolu!\n");
                }
                else {
                    printf("RAM dolu degil. Bos alan: %ld MB\n",
                           kapasite - kullanilan);
                }
                break;

            case 8:
                printf("Programdan cikiliyor...\n");
                break;

            default:
                printf("Hatali secim yaptiniz!\n");
        }

    } while (secim != 8);

    return 0;
}
