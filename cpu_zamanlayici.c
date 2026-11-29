/*
 * Algoritma ve Programlama - Grup Odevi
 * CPU Surec Zamanlayici Simulasyonu (FCFS, SJF, Round Robin)
 *
 * Kurallar: yalnizca stdio.h, struct yok, malloc/free yok.
 * Listedeki global degiskenler (sadece Gantt kaydi ve sayaclar):
 *   ganttSurec[], ganttBas[], ganttBit[], ganttSayisi, baglamSayisi, sonSurec
 *
 * Grup uyeleri (isimleri kendinize gore degistirin):
 * Mehdi Tunçer
 * Fatih Can Aydın
 *   main, raporla, baslikYaz -> birlikte yazildi
 */
#include <stdio.h>

#define MAX 10          /* en fazla surec sayisi                    */
#define MAXBLOK 1000    /* Gantt semasinda en fazla blok sayisi     */
#define BLOK_SATIR 6    /* Gantt'ta bir satirdaki en fazla blok     */

/* ---------------- GLOBAL DEGISKENLER (izin verilen liste) ---------------- */
int ganttSurec[MAXBLOK];  /* blok kimligi: surec no (1..n), bos ise -1  */
int ganttBas[MAXBLOK];    /* blogun baslangic zamani                    */
int ganttBit[MAXBLOK];    /* blogun bitis zamani                        */
int ganttSayisi = 0;      /* Gantt'taki blok sayisi                     */
int baglamSayisi = 0;     /* baglam degisimi sayaci                     */
int sonSurec = -1;        /* en son calisan surecin no'su (-1: yok)     */

/* ------------------------------------------------------------------------ */
/* Yazan: Mehdi Tunçer
 * Iki tamsayinin degerini adresleri uzerinden degistirir (pointer ile
 * by-reference aktarim; degerle aktarimda takas cagiran tarafa yansimazdi). */
void takas(int *a, int *b)
{
    int gecici = *a;
    *a = *b;
    *b = gecici;
}

/* Yazan: Mehdi Tunçer
 * Global degiskenleri ve Gantt sayaclarini sifirlar. Her algoritmadan
 * once cagrilir; boylece onceki algoritmanin kaydi sonrakine karismaz. */
void sistemiSifirla(void)
{
    ganttSayisi = 0;
    baglamSayisi = 0;
    sonSurec = -1;
}

/* Yazan: Mehdi Tunçer
 * Gantt'a bir blok ekler. surec = -1 ise bos blogudur. Surec blogu, bir
 * onceki surec blogundan farkliysa baglam degisimi sayacini 1 artirir
 * (ilk surec ve bos bloklari sayilmaz, ayni surec art arda sayilmaz). */
void ganttEkle(int surec, int bas, int bit)
{
    if (ganttSayisi >= MAXBLOK)
        return;
    ganttSurec[ganttSayisi] = surec;
    ganttBas[ganttSayisi] = bas;
    ganttBit[ganttSayisi] = bit;
    ganttSayisi++;

    if (surec != -1) {
        if (sonSurec != -1 && sonSurec != surec)
            baglamSayisi++;
        sonSurec = surec;
    }
}

/* Yazan: Mehdi Tunçer
 * Surec numaralarini (indeks) gelis zamanina gore siralayip sira[] dizisine
 * yazar; gelis esitse numarasi kucuk olan once gelir. gelis[] dizisine
 * DOKUNMAZ: paralel dizilerin (gelis, cpu, ...) tutarliligi bozulmaz. */
void gelisSirala(int gelis[], int n, int sira[])
{
    int i, j;
    for (i = 0; i < n; i++)
        sira[i] = i;
    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - 1 - i; j++) {
            if (gelis[sira[j]] > gelis[sira[j + 1]] ||
                (gelis[sira[j]] == gelis[sira[j + 1]] && sira[j] > sira[j + 1]))
                takas(&sira[j], &sira[j + 1]);
        }
    }
}

/* Yazan: Fatih Can Aydın
 * Bitmemis (kalan > 0) surecler arasindaki en erken gelis zamanini dondurur.
 * Hic bitmemis surec yoksa -1 dondurur. */
int enErkenGelis(int gelis[], int kalan[], int n)
{
    int i, en = -1;
    for (i = 0; i < n; i++) {
        if (kalan[i] > 0 && (en == -1 || gelis[i] < en))
            en = gelis[i];
    }
    return en;
}

/* ------------------------------ ALGORITMALAR ------------------------------ */

/* Yazan: Fatih Can Aydın
 * FCFS: surecleri gelis sirasiyla, kesintisiz calistirir. CPU bossa saati
 * bir sonraki gelise ilerletir ve bos blogu ekler. Bitis zamanlarini
 * bitis[] dizisine yazar (dizi adresle gectigi icin main'deki dizi dolar). */
void fcfs(int gelis[], int cpu[], int n, int bitis[])
{
    int sira[MAX];
    int saat = 0, k, i;

    gelisSirala(gelis, n, sira);
    for (k = 0; k < n; k++) {
        i = sira[k];
        if (saat < gelis[i]) {
            ganttEkle(-1, saat, gelis[i]);
            saat = gelis[i];
        }
        ganttEkle(i + 1, saat, saat + cpu[i]);
        saat += cpu[i];
        bitis[i] = saat;
    }
}

/* Yazan: Fatih Can Aydın
 * SJF (kesintisiz): CPU bosaldiginda gelmis ve bitmemis surecler arasindan
 * CPU suresi en kisa olani secer (esitlikte erken gelis, o da esitse kucuk
 * numara) ve sonuna kadar calistirir. Kimse gelmediyse bos blogu ekler.
 * cpu[] degismesin diye kalan sure ayri bir dizide (kalan[]) tutulur. */
void sjf(int gelis[], int cpu[], int n, int bitis[])
{
    int kalan[MAX];
    int saat = 0, biten = 0, i, sec, yeni;

    for (i = 0; i < n; i++)
        kalan[i] = cpu[i];

    while (biten < n) {
        sec = -1;
        for (i = 0; i < n; i++) {
            if (kalan[i] > 0 && gelis[i] <= saat) {
                if (sec == -1 || cpu[i] < cpu[sec] ||
                    (cpu[i] == cpu[sec] && gelis[i] < gelis[sec]))
                    sec = i;
            }
        }
        if (sec == -1) {                       /* kimse gelmedi: bosta */
            yeni = enErkenGelis(gelis, kalan, n);
            ganttEkle(-1, saat, yeni);
            saat = yeni;
        } else {
            ganttEkle(sec + 1, saat, saat + cpu[sec]);
            saat += cpu[sec];
            kalan[sec] = 0;
            bitis[sec] = saat;
            biten++;
        }
    }
}

/* Yazan: Fatih Can Aydın
 * Round Robin: P1..Pn dairesel dolasilir; sirasi gelen surec gelmis ve
 * bitmemisse en fazla q kadar calisir, degilse atlanir. Bir turda hic
 * surec calismadiysa bos kurali uygulanir (saat en erken gelise gider) ve
 * yeni tur P1'den baslar. */
void roundRobin(int gelis[], int cpu[], int n, int q, int bitis[])
{
    int kalan[MAX];
    int saat = 0, biten = 0, i, sure, calisti, yeni;

    for (i = 0; i < n; i++)
        kalan[i] = cpu[i];

    while (biten < n) {
        calisti = 0;
        for (i = 0; i < n; i++) {
            if (kalan[i] > 0 && gelis[i] <= saat) {
                sure = (kalan[i] < q) ? kalan[i] : q;
                ganttEkle(i + 1, saat, saat + sure);
                saat += sure;
                kalan[i] -= sure;
                calisti = 1;
                if (kalan[i] == 0) {
                    bitis[i] = saat;
                    biten++;
                }
            }
        }
        if (calisti == 0 && biten < n) {       /* tum tur bosa gecti  */
            yeni = enErkenGelis(gelis, kalan, n);
            ganttEkle(-1, saat, yeni);
            saat = yeni;
        }
    }
}

/* ------------------------- HESAP VE YAZDIRMA ------------------------- */

/* Yazan: Fatih Can Aydın
 * Her surec icin donus = bitis - gelis ve bekleme = donus - cpu hesaplar;
 * sonuclari donus[] ve bekleme[] dizilerine yazar. Bes dizi AYNI indeksle
 * es calisir (paralel diziler): i. eleman hep i. surece aittir. */
void sonuclariHesapla(int gelis[], int cpu[], int bitis[], int n,
                      int donus[], int bekleme[])
{
    int i;
    for (i = 0; i < n; i++) {
        donus[i] = bitis[i] - gelis[i];
        bekleme[i] = donus[i] - cpu[i];
    }
}

/* Yazan: Fatih Can Aydın
 * Ortalama bekleme ve ortalama donus suresini hesaplar. Tek return iki
 * deger tasiyamayacagi icin sonuclari ortBek ve ortDon POINTER
 * parametreleriyle cagirana verir (by-reference). */
void ortalamalar(int bekleme[], int donus[], int n,
                 double *ortBek, double *ortDon)
{
    int i, topBek = 0, topDon = 0;
    for (i = 0; i < n; i++) {
        topBek += bekleme[i];
        topDon += donus[i];
    }
    *ortBek = (double)topBek / n;
    *ortDon = (double)topDon / n;
}

/* Yazan: Mehdi Tunçer
 * Gantt semasini yazar: [P1 0-5], bos icin [BOS 18-20]; her satirda en
 * fazla BLOK_SATIR (6) blok bulunur. */
void ganttYaz(void)
{
    int i;
    for (i = 0; i < ganttSayisi; i++) {
        if (ganttSurec[i] == -1)
            printf("[BOS %d-%d]", ganttBas[i], ganttBit[i]);
        else
            printf("[P%d %d-%d]", ganttSurec[i], ganttBas[i], ganttBit[i]);

        if ((i + 1) % BLOK_SATIR == 0 || i == ganttSayisi - 1)
            printf("\n");
        else
            printf(" ");
    }
}

/* Yazan: Mehdi Tunçer
 * Sonuc tablosunu surec numarasi sirasiyla yazar. */
void tabloYaz(int gelis[], int cpu[], int bitis[], int donus[],
              int bekleme[], int n)
{
    int i;
    printf("%-6s %6s %6s %6s %7s %8s\n",
           "Surec", "Gelis", "CPU", "Bitis", "Donus", "Bekleme");
    for (i = 0; i < n; i++)
        printf("P%-5d %6d %6d %6d %7d %8d\n",
               i + 1, gelis[i], cpu[i], bitis[i], donus[i], bekleme[i]);
}

/* Yazan: Mehdi Tunçer
 * Ozeti yazar: ortalama bekleme, ortalama donus (2 basamak) ve global
 * sayactaki baglam degisimi sayisi. */
void ozetYaz(double ortBek, double ortDon)
{
    printf("Ortalama bekleme suresi : %.2f\n", ortBek);
    printf("Ortalama donus suresi   : %.2f\n", ortDon);
    printf("Baglam degisimi sayisi  : %d\n", baglamSayisi);
}

/* Yazan: Birlikte
 * Algoritma basligini yazar. static yerel degisken 'calismaNo' yalnizca bu
 * fonksiyonun icinde gorunur (kapsam: yerel) ama deger cagrilar arasinda
 * KORUNUR (omur: programin sonuna kadar). */
void baslikYaz(char ad[])
{
    static int calismaNo = 0;
    calismaNo++;
    printf("\n==================================================\n");
    printf("%d) %s\n", calismaNo, ad);
    printf("==================================================\n");
}

/* Yazan: Birlikte
 * Bir algoritmanin sonuclarini (Gantt, tablo, ozet) yazar ve ortalama
 * bekleme suresini ortBek pointer'i ile cagirana (karsilastirma icin) verir. */
void raporla(char ad[], int gelis[], int cpu[], int bitis[], int n,
             double *ortBek)
{
    int donus[MAX], bekleme[MAX];
    double ortDon;

    sonuclariHesapla(gelis, cpu, bitis, n, donus, bekleme);
    ortalamalar(bekleme, donus, n, ortBek, &ortDon);

    baslikYaz(ad);
    printf("Gantt semasi:\n");
    ganttYaz();
    printf("\nSonuc tablosu:\n");
    tabloYaz(gelis, cpu, bitis, donus, bekleme, n);
    printf("\nOzet:\n");
    ozetYaz(*ortBek, ortDon);
}

/* Yazan: Mehdi Tunçer
 * Uc algoritmanin ortalama bekleme surelerini yan yana yazar ve en dusuk
 * olani belirtir. Esitlikte FCFS, SJF, Round Robin sirasiyla ilk olan secilir
 * (bu yuzden yalnizca kesin kucuk (<) karsilastirmasi kullanilir). */
void karsilastir(double bekFcfs, double bekSjf, double bekRr)
{
    char enIyi[20] = "FCFS";
    double en = bekFcfs;

    if (bekSjf < en) {
        en = bekSjf;
        enIyi[0] = 'S'; enIyi[1] = 'J'; enIyi[2] = 'F'; enIyi[3] = '\0';
    }
    if (bekRr < en) {
        en = bekRr;
        enIyi[0] = 'R'; enIyi[1] = 'R'; enIyi[2] = '\0';
    }

    printf("\n==================================================\n");
    printf("KARSILASTIRMA (ortalama bekleme suresi)\n");
    printf("==================================================\n");
    printf("FCFS : %.2f\n", bekFcfs);
    printf("SJF  : %.2f\n", bekSjf);
    printf("RR   : %.2f\n", bekRr);
    printf("En dusuk ortalama bekleme: %s (%.2f)\n", enIyi, en);
}

/* Yazan: Birlikte
 * Surecleri bir kez okur, ayni veriyi sirayla FCFS, SJF ve Round Robin ile
 * calistirir, her algoritmadan once sistemi sifirlar, sonunda karsilastirir. */
int main(void)
{
    int gelis[MAX], cpu[MAX], bitis[MAX];
    int n, q, i, toplam = 0;
    double bekFcfs, bekSjf, bekRr;

    printf("Surec sayisi (1-%d): ", MAX);
    if (scanf("%d", &n) != 1 || n < 1 || n > MAX) {
        printf("Gecersiz surec sayisi.\n");
        return 1;
    }
    printf("Zaman dilimi (quantum, >=1): ");
    if (scanf("%d", &q) != 1 || q < 1) {
        printf("Gecersiz zaman dilimi.\n");
        return 1;
    }
    for (i = 0; i < n; i++) {
        printf("P%d gelis zamani ve CPU suresi: ", i + 1);
        if (scanf("%d %d", &gelis[i], &cpu[i]) != 2 ||
            gelis[i] < 0 || cpu[i] < 1) {
            printf("Gecersiz giris.\n");
            return 1;
        }
        toplam += cpu[i];
    }
    if (toplam > 900) {
        printf("Toplam CPU suresi cok buyuk (en fazla 900).\n");
        return 1;
    }

    sistemiSifirla();
    fcfs(gelis, cpu, n, bitis);
    raporla("FCFS", gelis, cpu, bitis, n, &bekFcfs);

    sistemiSifirla();
    sjf(gelis, cpu, n, bitis);
    raporla("SJF (kesintisiz)", gelis, cpu, bitis, n, &bekSjf);

    sistemiSifirla();
    roundRobin(gelis, cpu, n, q, bitis);
    raporla("Round Robin", gelis, cpu, bitis, n, &bekRr);

    karsilastir(bekFcfs, bekSjf, bekRr);
    return 0;
}
