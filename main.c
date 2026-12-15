#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Malzeme sayisi ve suyun ozgul isi degeri.
#define N 8
#define C_SU 4186.0

// Giris tamponunda kalan karakterleri temizler.
void temizle(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
    }
}

// Kullanicidan gecerli bir sayi alir. Pozitif istenirse mutlak degerini alir.
double oku(const char *mesaj, int pozitif) {
    double x;
    while (1) {
        printf("%s", mesaj);
        if (scanf("%lf", &x) == 1 && isfinite(x)) {
            temizle();
            return pozitif ? (x < 0 ? -x : x) : x;
        }
        if (feof(stdin)) {
            exit(0);
        }
        temizle();
        puts("Hatali sayi, tekrar giriniz.");
    }
}

// Bolme islemlerinde sifir girilmesini engeller.
double sifirsiz(const char *mesaj) {
    double x;
    do {
        x = oku(mesaj, 1);
        if (x == 0) {
            puts("Deger sifir olamaz.");
        }
    } while (x == 0);
    return x;
}

// Sonuclar arasindaki en buyuk ve en kucuk degerin indisini bulur.
void enBuyukEnKucuk(const double *sonuclar, int n, int *maxIndis, int *minIndis) {
    *maxIndis = *minIndis = 0;
    for (int i = 1; i < n; i++) {
        if (*(sonuclar + i) > *(sonuclar + *maxIndis)) {
            *maxIndis = i;
        }
        if (*(sonuclar + i) < *(sonuclar + *minIndis)) {
            *minIndis = i;
        }
    }
}

// En yuksek ve en dusuk sonucu malzeme adiyla ekrana yazdirir.
void karsilastir(const char **ad, const double *s, const char *birim) {
    int enBuyuk, enKucuk;
    enBuyukEnKucuk(s, N, &enBuyuk, &enKucuk);
    puts("----------------------------------------");
    printf("En yuksek: %s (%.2f %s)\n", *(ad + enBuyuk), *(s + enBuyuk), birim);
    printf("En dusuk : %s (%.2f %s)\n", *(ad + enKucuk), *(s + enKucuk), birim);
}

// Isi miktarini hesaplar: Q = m * c * Delta T.
int isiMiktari(const char **ad, const double *c, const double *m, const double *dt) {
    // Her malzemenin sonucunu saklamak icin dinamik bellek ayirir.
    double *sonuc = malloc(N * sizeof(double));
    if (sonuc == NULL) {
        puts("Bellek ayrilamadi.");
        return 0;
    }
    // Sekiz malzeme icin ayni formulu uygular.
    for (int i = 0; i < N; i++) {
        *(sonuc + i) = *m * *(c + i) * *dt;
    }
    for (int i = 0; i < N; i++) {
        printf("%-12s : Q = %.2f J", *(ad + i), *(sonuc + i));
        puts("");
    }
    if (*dt < 0) {
        puts("Cisim isi verdi.");
    }
    else if (*dt > 0) {
        puts("Cisim isi aldi.");
    }
    else {
        puts("Isi degisimi yok.");
    }
    karsilastir(ad, sonuc, "J");
    // Islem bitince ayrilan bellegi serbest birakir.
    free(sonuc);
    return 1;
}

// Sicaklik degisimini hesaplar: Delta T = Q / (m * c).
int sicaklik(const char **ad, const double *c, const double *q, const double *m) {
    double *sonuc = malloc(N * sizeof(double));
    if (sonuc == NULL) {
        puts("Bellek ayrilamadi.");
        return 0;
    }
    for (int i = 0; i < N; i++) {
        *(sonuc + i) = *q / (*m * *(c + i));
    }
    for (int i = 0; i < N; i++) {
        printf("%-12s : Delta T = %.2f C", *(ad + i), *(sonuc + i));
        puts("");
    }
    puts("Ozgul isisi kucuk olan malzemenin sicakligi daha fazla degisir.");
    karsilastir(ad, sonuc, "C");
    free(sonuc);
    return 1;
}

// Ozkutle ve hacimden kutleyi hesaplar: m = rho * V.
int kutle(const char **ad, const double *rho, const double *v) {
    double *sonuc = malloc(N * sizeof(double));
    if (sonuc == NULL) {
        puts("Bellek ayrilamadi.");
        return 0;
    }
    for (int i = 0; i < N; i++) {
        *(sonuc + i) = *(rho + i) * *v;
    }
    for (int i = 0; i < N; i++) {
        printf("%-12s : m = %.2f kg", *(ad + i), *(sonuc + i));
        puts("");
    }
    puts("Ayni hacimde ozkutlesi buyuk olan daha agirdir.");
    karsilastir(ad, sonuc, "kg");
    free(sonuc);
    return 1;
}

// Isi sigasini hesaplar: C = rho * V * c.
int isiSigasi(const char **ad, const double *rho, const double *c, const double *v) {
    double *sonuc = malloc(N * sizeof(double));
    if (sonuc == NULL) {
        puts("Bellek ayrilamadi.");
        return 0;
    }
    for (int i = 0; i < N; i++) {
        *(sonuc + i) = *(rho + i) * *v * *(c + i);
    }
    for (int i = 0; i < N; i++) {
        printf("%-12s : C = %.2f J/K", *(ad + i), *(sonuc + i));
        puts("");
    }
    puts("Isi sigasi buyuk olan numune icin daha fazla enerji gerekir.");
    karsilastir(ad, sonuc, "J/K");
    free(sonuc);
    return 1;
}

// Boyca uzamayi hesaplar ve sonucu milimetreye cevirir.
int boyca(const char **ad, const double *alpha, const double *l, const double *dt) {
    double *sonuc = malloc(N * sizeof(double));
    if (sonuc == NULL) {
        puts("Bellek ayrilamadi.");
        return 0;
    }
    for (int i = 0; i < N; i++) {
        *(sonuc + i) = *l * *(alpha + i) * *dt * 1000;
    }
    for (int i = 0; i < N; i++) {
        printf("%-12s : Delta L = %.2f mm", *(ad + i), *(sonuc + i));
        printf(" | L = %.6f m", *l + *(sonuc + i) / 1000);
        puts("");
    }
    puts("Pozitif degisim uzama, negatif degisim kisalmadir.");
    karsilastir(ad, sonuc, "mm");
    free(sonuc);
    return 1;
}

// Hacimce genlesmeyi hesaplar (beta = 3 * alpha). Sonuc cm^3 cinsindendir.
int hacimce(const char **ad, const double *alpha, const double *v, const double *dt) {
    double *sonuc = malloc(N * sizeof(double));
    if (sonuc == NULL) {
        puts("Bellek ayrilamadi.");
        return 0;
    }
    for (int i = 0; i < N; i++) {
        *(sonuc + i) = *v * 3 * *(alpha + i) * *dt * 1000000;
    }
    for (int i = 0; i < N; i++) {
        printf("%-12s : Delta V = %.2f cm^3", *(ad + i), *(sonuc + i));
        puts("");
    }
    puts("Pozitif degisim genlesme, negatif degisim buzulmedir.");
    karsilastir(ad, sonuc, "cm^3");
    free(sonuc);
    return 1;
}

// Isi iletim gucunu hesaplar: P = k * A * (T1 - T2) / d.
int iletim(const char **ad, const double *k, const double *a, const double *d, const double *t1, const double *t2) {
    double *sonuc = malloc(N * sizeof(double));
    if (sonuc == NULL) {
        puts("Bellek ayrilamadi.");
        return 0;
    }
    for (int i = 0; i < N; i++) {
        *(sonuc + i) = *(k + i) * *a * (*t1 - *t2) / *d;
    }
    for (int i = 0; i < N; i++) {
        printf("%-12s : P = %.2f W", *(ad + i), *(sonuc + i));
        puts("");
    }
    puts("Isinin akis yonu sicaklik farkinin isaretine baglidir.");
    karsilastir(ad, sonuc, "W");
    free(sonuc);
    return 1;
}

// Isiticinin gerekli sureyi hesaplamasi: t = m * c * Delta T / guc.
int isitici(const char **ad, const double *c, const double *m, const double *dt, const double *guc) {
    double *sonuc = malloc(N * sizeof(double));
    if (sonuc == NULL) {
        puts("Bellek ayrilamadi.");
        return 0;
    }
    for (int i = 0; i < N; i++) {
        *(sonuc + i) = *m * *(c + i) * *dt / *guc;
    }
    for (int i = 0; i < N; i++) {
        printf("%-12s : t = %.2f s", *(ad + i), *(sonuc + i));
        // Toplam saniyeyi dakika ve kalan saniye olarak da gosterir.
        printf(" | %.0f dakika : %05.2f saniye", floor(*(sonuc + i) / 60), fmod(*(sonuc + i), 60));
        puts("");
    }
    puts("Sure, gerekli enerji ile dogru orantilidir.");
    karsilastir(ad, sonuc, "s");
    free(sonuc);
    return 1;
}

// Isi kaybi olmadigi varsayimiyla su ve malzemenin denge sicakligini hesaplar.
int denge(const char **ad, const double *c, const double *m1, const double *t1, const double *m2, const double *t2) {
    double *sonuc = malloc(N * sizeof(double));
    if (sonuc == NULL) {
        puts("Bellek ayrilamadi.");
        return 0;
    }
    for (int i = 0; i < N; i++) {
        *(sonuc + i) = (*m1 * *(c + i) * *t1 + *m2 * C_SU * *t2) / (*m1 * *(c + i) + *m2 * C_SU);
    }
    for (int i = 0; i < N; i++) {
        printf("%-12s : T_son = %.2f C", *(ad + i), *(sonuc + i));
        puts("");
    }
    if (*t1 == *t2 || *m1 == 0 || *m2 == 0) {
        puts("Isi alisverisi olmadi.");
    }
    else if (*t1 > *t2) {
        puts("Malzeme isi verdi, su isi aldi.");
    }
    else {
        puts("Su isi verdi, malzeme isi aldi.");
    }
    karsilastir(ad, sonuc, "C");
    free(sonuc);
    return 1;
}

int main(void) {
    // Malzemeler ve fiziksel ozellikleri ayni sirayla dizilerde tutulur.
    const char *malzemeler[N] = {"Aluminyum", "Bakir", "Demir", "Gumus", "Altin", "Kursun", "Titanyum", "Cam"};
    // c: ozgul isi (J/kg K), rho: ozkutle (kg/m^3).
    double c[N] = {900, 385, 450, 235, 129, 128, 523, 840};
    double rho[N] = {2700, 8960, 7870, 10490, 19300, 11340, 4510, 2500};
    // alpha: boyca genlesme katsayisi (1/K), k: isi iletkenligi (W/m K).
    double alpha[N] = {23e-6, 17e-6, 12e-6, 19e-6, 14e-6, 29e-6, 8.6e-6, 9e-6};
    double k[N] = {237, 401, 80, 429, 318, 35, 22, 1};
    const char *deneyler[9] = {"Isi Miktari", "Sicaklik Degisimi", "Kutle Olcumu", "Isi Sigasi", "Boyca Uzama", "Hacimce Genlesme", "Isi Iletimi", "Isitici Suresi", "Isil Denge"};
    char muhendis[100], sicil[40];
    int secim, sayac = 0;
    // Deneylerde kullanilacak gecici giris degiskenleri.
    double a, b, d, e;
    // Oturum basinda muhendis bilgilerini alir.
    printf("Muhendis adi soyadi: ");
    if (!fgets(muhendis, sizeof muhendis, stdin)) {
        return 0;
    }
    printf("Laboratuvar sicil no: ");
    if (!fgets(sicil, sizeof sicil, stdin)) {
        return 0;
    }
    // Kullanici cikis yapana kadar deney menusunu tekrar gosterir.
    while (1) {
        puts("\n===== ISIL LABORATUVAR =====");
        for (int i = 0; i < 9; i++) {
            printf("%d. %s\n", i + 1, *(deneyler + i));
        }
        puts("0. Cikis");
        printf("Seciminiz: ");
        if (scanf("%d", &secim) != 1) {
            if (feof(stdin)) {
                break;
            }
            temizle();
            puts("Gecersiz secim.");
            continue;
        }
        temizle();
        if (secim == 0) {
            break;
        }
        if (secim < 1 || secim > 9) {
            puts("Gecersiz secim.");
            continue;
        }
        // Secilen deney icin tutanak basligini yazdirir.
        printf("\n========== DENEY TUTANAGI ==========\nMuhendis: %sSicil No: %sDeney %d: %s\n", muhendis, sicil, secim, *(deneyler + secim - 1));
        // Secime gore gerekli verileri alir ve ilgili fonksiyonu cagirir.
        switch (secim) {
            case 1:
                a = oku("Kutle (kg): ", 1);
                b = oku("Delta T (C): ", 0);
                // Fonksiyon basarili olursa 1 dondurur ve deney sayaci artar.
                sayac += isiMiktari(malzemeler, c, &a, &b);
                break;

            case 2:
                a = oku("Isi (J): ", 0);
                b = sifirsiz("Kutle (kg): ");
                sayac += sicaklik(malzemeler, c, &a, &b);
                break;

            case 3:
                a = oku("Hacim (m^3): ", 1);
                sayac += kutle(malzemeler, rho, &a);
                break;

            case 4:
                a = oku("Hacim (m^3): ", 1);
                sayac += isiSigasi(malzemeler, rho, c, &a);
                break;

            case 5:
                a = oku("Ilk boy (m): ", 1);
                b = oku("Delta T (C): ", 0);
                sayac += boyca(malzemeler, alpha, &a, &b);
                break;

            case 6:
                a = oku("Ilk hacim (m^3): ", 1);
                b = oku("Delta T (C): ", 0);
                sayac += hacimce(malzemeler, alpha, &a, &b);
                break;

            case 7:
                a = oku("Alan (m^2): ", 1);
                b = sifirsiz("Kalinlik (m): ");
                d = oku("T1 (C): ", 0);
                e = oku("T2 (C): ", 0);
                sayac += iletim(malzemeler, k, &a, &b, &d, &e);
                break;

            case 8:
                a = oku("Kutle (kg): ", 1);
                // Isitici sogutma yapamayacagi icin negatif sicaklik farkini kabul etmez.
                do {
                    b = oku("Delta T (C): ", 0);
                    if (b < 0) {
                        puts("Isitici sogutamaz.");
                    }
                } while (b < 0);
                d = sifirsiz("Guc (W): ");
                sayac += isitici(malzemeler, c, &a, &b, &d);
                break;

            case 9:
                // Denge hesabinda iki kutlenin ayni anda sifir olmasini engeller.
                do {
                    a = oku("Malzeme kutlesi (kg): ", 1);
                    b = oku("Su kutlesi (kg): ", 1);
                    if (a == 0 && b == 0) {
                        puts("Iki kutle birlikte sifir olamaz.");
                    }
                } while (a == 0 && b == 0);
                d = oku("Malzeme sicakligi (C): ", 0);
                e = oku("Su sicakligi (C): ", 0);
                sayac += denge(malzemeler, c, &a, &d, &b, &e);
                break;
        }
    }
    // Oturum sonunda basariyla tamamlanan deney sayisini gosterir.
    printf("\nOturum sona erdi. Yapilan deney sayisi: %d\n", sayac);
    return 0;
}
