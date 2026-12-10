/*
 * ALGORITMALAR VE PROGRAMLAMA - PROJE ODEVI
 * Isil Deney Simulasyonu
 * Dil: C
 *
 * Not: Ogrenci bilgilerini program acilisinda giriniz.
 * Tum deneyler, malzeme verileri ve hesaplamalar proje dokumanina gore hazirlanmistir.
 */

#include <stdio.h>
#include <stdlib.h>

#define MALZEME_SAYISI 8
#define SU_OZGUL_ISI 4186.0

const char *malzemeler[MALZEME_SAYISI] = {
    "Aluminyum", "Bakir", "Demir", "Gumus",
    "Altin", "Kursun", "Titanyum", "Cam"
};

const double ozgulIsi[MALZEME_SAYISI] = {
    900.0, 385.0, 450.0, 235.0, 129.0, 128.0, 523.0, 840.0
};

const double ozkutle[MALZEME_SAYISI] = {
    2700.0, 8960.0, 7870.0, 10490.0,
    19300.0, 11340.0, 4510.0, 2500.0
};

const double genlesmeKatsayisi[MALZEME_SAYISI] = {
    23e-6, 17e-6, 12e-6, 19e-6,
    14e-6, 29e-6, 8.6e-6, 9e-6
};

const double isiIletkenligi[MALZEME_SAYISI] = {
    237.0, 401.0, 80.0, 429.0, 318.0, 35.0, 22.0, 1.0
};

/* Sayisal girdiyi guvenli sekilde okur. */
double sayiOku(const char *mesaj)
{
    double deger;
    int sonuc;
    int karakter;

    while (1) {
        printf("%s", mesaj);
        sonuc = scanf("%lf", &deger);

        if (sonuc == 1) {
            return deger;
        }

        if (sonuc == EOF) {
            printf("\nGirdi sonlandirildi.\n");
            exit(EXIT_FAILURE);
        }

        printf("Hatali giris! Lutfen sayisal bir deger giriniz.\n");
        while ((karakter = getchar()) != '\n' && karakter != EOF) {
            /* Gecersiz satiri temizle. */
        }
    }
}

/* Negatif fiziksel buyuklukleri ternary operator ile pozitife cevirir. */
double negatifOlmayanOku(const char *mesaj)
{
    double deger = sayiOku(mesaj);
    deger = (deger < 0.0) ? -deger : deger;
    return deger;
}

/* Sifirdan buyuk bir deger istenir. */
double sifirdanBuyukOku(const char *mesaj)
{
    double deger;

    do {
        deger = negatifOlmayanOku(mesaj);
        if (deger == 0.0) {
            printf("Bu deger sifir olamaz. Lutfen tekrar giriniz.\n");
        }
    } while (deger == 0.0);

    return deger;
}

/* En buyuk ve en kucuk sonucu ortak fonksiyonla bulur. */
void enBuyukEnKucuk(const double *sonuclar, int n,
                    int *maxIndis, int *minIndis)
{
    int i;

    *maxIndis = 0;
    *minIndis = 0;

    for (i = 1; i < n; i++) {
        if (*(sonuclar + i) > *(sonuclar + *maxIndis)) {
            *maxIndis = i;
        }
        if (*(sonuclar + i) < *(sonuclar + *minIndis)) {
            *minIndis = i;
        }
    }
}

/* Her deneyin basinda deney tutanagi basligini yazdirir. */
void tutanakYaz(const char *ad, const char *sicilNo,
                int deneyNo, const char *deneyAdi)
{
    printf("\n========== DENEY TUTANAGI ==========\n");
    printf("Muhendis : %s\n", ad);
    printf("Sicil No : %s\n", sicilNo);
    printf("Deney %d : %s\n", deneyNo, deneyAdi);
    printf("------------------------------------\n");
}

/* Her deneyde kullanilan sonuc dizisini ayirir. */
double *sonucDizisiAyir(void)
{
    double *sonuclar = (double *)malloc(MALZEME_SAYISI * sizeof(double));

    if (sonuclar == NULL) {
        printf("HATA: Bellek ayirma basarisiz!\n");
    }

    return sonuclar;
}

void sonucOzetYaz(const double *sonuclar, const char *birim)
{
    int maxIndis, minIndis;

    enBuyukEnKucuk(sonuclar, MALZEME_SAYISI, &maxIndis, &minIndis);

    printf("------------------------------------\n");
    printf("En yuksek : %s (%.2f %s)\n",
           *(malzemeler + maxIndis), *(sonuclar + maxIndis), birim);
    printf("En dusuk  : %s (%.2f %s)\n",
           *(malzemeler + minIndis), *(sonuclar + minIndis), birim);
}

/* 1. Isi Miktari: Q = m * c * DeltaT */
int isiMiktariDeneyi(const char *ad, const char *sicilNo, int deneyNo,
                     const char **isimler, const double *c)
{
    double m = negatifOlmayanOku("Kutle (kg): ");
    double deltaT = sayiOku("Sicaklik degisimi (C): ");
    double *sonuclar = sonucDizisiAyir();
    int i;

    if (sonuclar == NULL) return 0;

    tutanakYaz(ad, sicilNo, deneyNo, "Isi Miktari Deneyi");
    printf("Girdiler: m = %.2f kg, DeltaT = %.2f C\n", m, deltaT);

    for (i = 0; i < MALZEME_SAYISI; i++) {
        *(sonuclar + i) = m * (*(c + i)) * deltaT;
        printf("%-12s : Q = %12.2f J", *(isimler + i), *(sonuclar + i));
        if (deltaT < 0.0) printf(" (Cisim isi verdi)");
        else if (deltaT > 0.0) printf(" (Cisim isi aldi)");
        else printf(" (Isi degisimi yok)");
        printf("\n");
    }

    sonucOzetYaz(sonuclar, "J");
    free(sonuclar);
    return 1;
}

/* 2. Sicaklik Degisimi: DeltaT = Q / (m * c) */
int sicaklikDegisimiDeneyi(const char *ad, const char *sicilNo, int deneyNo,
                           const char **isimler, const double *c)
{
    double q = sayiOku("Verilen isi miktari (J): ");
    double m = sifirdanBuyukOku("Kutle (kg, sifirdan buyuk): ");
    double *sonuclar = sonucDizisiAyir();
    int i;

    if (sonuclar == NULL) return 0;

    tutanakYaz(ad, sicilNo, deneyNo, "Sicaklik Degisimi Deneyi");
    printf("Girdiler: Q = %.2f J, m = %.2f kg\n", q, m);

    for (i = 0; i < MALZEME_SAYISI; i++) {
        *(sonuclar + i) = q / (m * (*(c + i)));
        printf("%-12s : DeltaT = %12.2f C\n",
               *(isimler + i), *(sonuclar + i));
    }

    sonucOzetYaz(sonuclar, "C");
    free(sonuclar);
    return 1;
}

/* 3. Kutle Olcumu: m = rho * V */
int kutleOlcumDeneyi(const char *ad, const char *sicilNo, int deneyNo,
                     const char **isimler, const double *rho)
{
    double hacim = negatifOlmayanOku("Numune hacmi (m^3): ");
    double *sonuclar = sonucDizisiAyir();
    int i;

    if (sonuclar == NULL) return 0;

    tutanakYaz(ad, sicilNo, deneyNo, "Kutle Olcum Deneyi");
    printf("Girdi: V = %.2f m^3\n", hacim);

    for (i = 0; i < MALZEME_SAYISI; i++) {
        *(sonuclar + i) = (*(rho + i)) * hacim;
        printf("%-12s : m = %12.2f kg\n",
               *(isimler + i), *(sonuclar + i));
    }

    sonucOzetYaz(sonuclar, "kg");
    free(sonuclar);
    return 1;
}

/* 4. Isi Sigasi: C = rho * V * c */
int isiSigasiDeneyi(const char *ad, const char *sicilNo, int deneyNo,
                    const char **isimler, const double *rho,
                    const double *c)
{
    double hacim = negatifOlmayanOku("Numune hacmi (m^3): ");
    double *sonuclar = sonucDizisiAyir();
    int i;

    if (sonuclar == NULL) return 0;

    tutanakYaz(ad, sicilNo, deneyNo, "Isi Sigasi Deneyi");
    printf("Girdi: V = %.2f m^3\n", hacim);

    for (i = 0; i < MALZEME_SAYISI; i++) {
        *(sonuclar + i) = (*(rho + i)) * hacim * (*(c + i));
        printf("%-12s : C = %12.2f J/K\n",
               *(isimler + i), *(sonuclar + i));
    }

    sonucOzetYaz(sonuclar, "J/K");
    free(sonuclar);
    return 1;
}

/* 5. Boyca Uzama: DeltaL = L0 * alpha * DeltaT */
int boycaUzamaDeneyi(const char *ad, const char *sicilNo, int deneyNo,
                     const char **isimler, const double *alpha)
{
    double l0 = negatifOlmayanOku("Cubugun ilk boyu (m): ");
    double deltaT = sayiOku("Sicaklik degisimi (C): ");
    double *sonuclar = sonucDizisiAyir();
    int i;

    if (sonuclar == NULL) return 0;

    tutanakYaz(ad, sicilNo, deneyNo, "Boyca Uzama Deneyi");
    printf("Girdiler: L0 = %.2f m, DeltaT = %.2f C\n", l0, deltaT);

    for (i = 0; i < MALZEME_SAYISI; i++) {
        double deltaL = l0 * (*(alpha + i)) * deltaT;
        double sonBoy = l0 + deltaL;
        *(sonuclar + i) = deltaL * 1000.0;
        printf("%-12s : DeltaL = %10.2f mm, L = %.6f m\n",
               *(isimler + i), *(sonuclar + i), sonBoy);
    }

    sonucOzetYaz(sonuclar, "mm");
    free(sonuclar);
    return 1;
}

/* 6. Hacimce Genlesme: DeltaV = V0 * 3 * alpha * DeltaT */
int hacimceGenlesmeDeneyi(const char *ad, const char *sicilNo, int deneyNo,
                           const char **isimler, const double *alpha)
{
    double v0 = negatifOlmayanOku("Ilk hacim (m^3): ");
    double deltaT = sayiOku("Sicaklik degisimi (C): ");
    double *sonuclar = sonucDizisiAyir();
    int i;

    if (sonuclar == NULL) return 0;

    tutanakYaz(ad, sicilNo, deneyNo, "Hacimce Genlesme Deneyi");
    printf("Girdiler: V0 = %.2f m^3, DeltaT = %.2f C\n", v0, deltaT);

    for (i = 0; i < MALZEME_SAYISI; i++) {
        double deltaV = v0 * (3.0 * (*(alpha + i))) * deltaT;
        *(sonuclar + i) = deltaV * 1000000.0;
        printf("%-12s : DeltaV = %12.2f cm^3\n",
               *(isimler + i), *(sonuclar + i));
    }

    sonucOzetYaz(sonuclar, "cm^3");
    free(sonuclar);
    return 1;
}

/* 7. Isi Iletimi: P = k * A * (T1 - T2) / d */
int isiIletimiDeneyi(const char *ad, const char *sicilNo, int deneyNo,
                     const char **isimler, const double *k)
{
    double alan = negatifOlmayanOku("Levha alani (m^2): ");
    double kalinlik = sifirdanBuyukOku("Levha kalinligi (m, sifirdan buyuk): ");
    double t1 = sayiOku("Sicak taraf sicakligi T1 (C): ");
    double t2 = sayiOku("Soguk taraf sicakligi T2 (C): ");
    double *sonuclar = sonucDizisiAyir();
    int i;

    if (sonuclar == NULL) return 0;

    tutanakYaz(ad, sicilNo, deneyNo, "Isi Iletimi Deneyi");
    printf("Girdiler: A = %.2f m^2, d = %.2f m, T1 = %.2f C, T2 = %.2f C\n",
           alan, kalinlik, t1, t2);

    for (i = 0; i < MALZEME_SAYISI; i++) {
        *(sonuclar + i) = (*(k + i)) * alan * (t1 - t2) / kalinlik;
        printf("%-12s : P = %12.2f W\n",
               *(isimler + i), *(sonuclar + i));
    }

    sonucOzetYaz(sonuclar, "W");
    free(sonuclar);
    return 1;
}

/* 8. Isitici Suresi: t = m * c * DeltaT / P */
int isiticiSuresiDeneyi(const char *ad, const char *sicilNo, int deneyNo,
                        const char **isimler, const double *c)
{
    double m = negatifOlmayanOku("Cismin kutlesi (kg): ");
    double deltaT;
    double guc;

    do {
        deltaT = sayiOku("Istenen sicaklik artisi DeltaT (C, negatif olamaz): ");
        if (deltaT < 0.0) printf("Isitici sogutma yapamaz. DeltaT negatif olamaz.\n");
    } while (deltaT < 0.0);

    guc = sifirdanBuyukOku("Isiticinin gucu P (W, sifirdan buyuk): ");

    {
        double *sonuclar = sonucDizisiAyir();
        int i;

        if (sonuclar == NULL) return 0;

        tutanakYaz(ad, sicilNo, deneyNo, "Isitici Suresi Deneyi");
        printf("Girdiler: m = %.2f kg, DeltaT = %.2f C, P = %.2f W\n",
               m, deltaT, guc);

        for (i = 0; i < MALZEME_SAYISI; i++) {
            double sure = m * (*(c + i)) * deltaT / guc;
            int dakika = (int)(sure / 60.0);
            double saniye = sure - (dakika * 60.0);
            *(sonuclar + i) = sure;
            printf("%-12s : t = %12.2f s (%d dakika : %.2f saniye)\n",
                   *(isimler + i), sure, dakika, saniye);
        }

        sonucOzetYaz(sonuclar, "s");
        free(sonuclar);
    }

    return 1;
}

/* 9. Isil Denge:
 * Tson = (m1*c*T1 + m2*csu*T2) / (m1*c + m2*csu)
 */
int isilDengeDeneyi(const char *ad, const char *sicilNo, int deneyNo,
                    const char **isimler, const double *c)
{
    double m1, t1, m2, t2;
    double *sonuclar;
    int i;

    while (1) {
        m1 = negatifOlmayanOku("Malzeme kutlesi m1 (kg): ");
        t1 = sayiOku("Malzemenin ilk sicakligi T1 (C): ");
        m2 = negatifOlmayanOku("Suyun kutlesi m2 (kg): ");
        t2 = sayiOku("Suyun ilk sicakligi T2 (C): ");

        if (m1 == 0.0 && m2 == 0.0) {
            printf("m1 ve m2 ayni anda sifir olamaz. Degerleri tekrar giriniz.\n");
        } else {
            break;
        }
    }

    sonuclar = sonucDizisiAyir();
    if (sonuclar == NULL) return 0;

    tutanakYaz(ad, sicilNo, deneyNo, "Isil Denge (Kalorimetre) Deneyi");
    printf("Girdiler: m1 = %.2f kg, T1 = %.2f C, m2 = %.2f kg, T2 = %.2f C\n",
           m1, t1, m2, t2);

    for (i = 0; i < MALZEME_SAYISI; i++) {
        double pay = m1 * (*(c + i)) * t1 + m2 * SU_OZGUL_ISI * t2;
        double payda = m1 * (*(c + i)) + m2 * SU_OZGUL_ISI;
        *(sonuclar + i) = pay / payda;

        printf("%-12s : Tson = %12.2f C | ",
               *(isimler + i), *(sonuclar + i));

        if (t1 > t2) {
            printf("Malzeme isi verdi, su isi aldi\n");
        } else if (t1 < t2) {
            printf("Malzeme isi aldi, su isi verdi\n");
        } else {
            printf("Isi alisverisi olmadi\n");
        }
    }

    sonucOzetYaz(sonuclar, "C");
    free(sonuclar);
    return 1;
}

void menuYaz(void)
{
    printf("\n============== DENEY MENUSU ==============\n");
    printf("1. Isi Miktari Deneyi\n");
    printf("2. Sicaklik Degisimi Deneyi\n");
    printf("3. Kutle Olcum Deneyi\n");
    printf("4. Isi Sigasi Deneyi\n");
    printf("5. Boyca Uzama Deneyi\n");
    printf("6. Hacimce Genlesme Deneyi\n");
    printf("7. Isi Iletimi Deneyi\n");
    printf("8. Isitici Suresi Deneyi\n");
    printf("9. Isil Denge (Kalorimetre) Deneyi\n");
    printf("0. Cikis\n");
    printf("==========================================\n");
}

int main(void)
{
    char muhendisAdi[100];
    char sicilNo[50];
    int secim;
    int deneySayisi = 0;
    int karakter;

    printf("========== ISIL DENEY SIMULASYONU ==========\n");
    printf("Muhendisin adi ve soyadi: ");
    if (scanf(" %99[^\n]", muhendisAdi) != 1) {
        printf("Isim okunamadi.\n");
        return 1;
    }

    printf("Laboratuvar sicil numarasi: ");
    if (scanf(" %49s", sicilNo) != 1) {
        printf("Sicil numarasi okunamadi.\n");
        return 1;
    }

    while (1) {
        printf("\nMuhendis: %s | Sicil No: %s\n", muhendisAdi, sicilNo);
        menuYaz();
        printf("Deney seciminiz: ");

        if (scanf("%d", &secim) != 1) {
            printf("Hatali secim! Lutfen 0-9 arasinda tam sayi giriniz.\n");
            while ((karakter = getchar()) != '\n' && karakter != EOF) {
                /* Gecersiz satiri temizle. */
            }
            continue;
        }

        if (secim == 0) {
            printf("\n========== OTURUM OZETI ==========\n");
            printf("Muhendis       : %s\n", muhendisAdi);
            printf("Sicil No       : %s\n", sicilNo);
            printf("Tamamlanan deney sayisi: %d\n", deneySayisi);
            printf("Program sonlandirildi. Iyi calismalar.\n");
            break;
        }

        if (secim < 1 || secim > 9) {
            printf("Gecersiz secim! Lutfen 0-9 arasinda bir secim yapiniz.\n");
            continue;
        }

        switch (secim) {
            case 1:
                deneySayisi += isiMiktariDeneyi(muhendisAdi, sicilNo, secim,
                                                malzemeler, ozgulIsi);
                break;
            case 2:
                deneySayisi += sicaklikDegisimiDeneyi(muhendisAdi, sicilNo, secim,
                                                      malzemeler, ozgulIsi);
                break;
            case 3:
                deneySayisi += kutleOlcumDeneyi(muhendisAdi, sicilNo, secim,
                                                malzemeler, ozkutle);
                break;
            case 4:
                deneySayisi += isiSigasiDeneyi(muhendisAdi, sicilNo, secim,
                                               malzemeler, ozkutle, ozgulIsi);
                break;
            case 5:
                deneySayisi += boycaUzamaDeneyi(muhendisAdi, sicilNo, secim,
                                                malzemeler, genlesmeKatsayisi);
                break;
            case 6:
                deneySayisi += hacimceGenlesmeDeneyi(muhendisAdi, sicilNo, secim,
                                                     malzemeler, genlesmeKatsayisi);
                break;
            case 7:
                deneySayisi += isiIletimiDeneyi(muhendisAdi, sicilNo, secim,
                                                malzemeler, isiIletkenligi);
                break;
            case 8:
                deneySayisi += isiticiSuresiDeneyi(muhendisAdi, sicilNo, secim,
                                                   malzemeler, ozgulIsi);
                break;
            case 9:
                deneySayisi += isilDengeDeneyi(muhendisAdi, sicilNo, secim,
                                               malzemeler, ozgulIsi);
                break;
        }
    }

    return 0;
}
