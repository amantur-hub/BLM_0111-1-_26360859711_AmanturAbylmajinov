#include <stdio.h>
#include <stdlib.h>

#define C_SU 4186.0

// Paralel malzeme dizileri: indis 0 Aluminyum, indis 7 Cam.
// Hepsinin sirasi ayni olmali, yoksa yanlis malzemeye yanlis deger gider.
const char *malzeme[8] = {"Aluminyum", "Bakir", "Demir", "Gumus",
                            "Altin", "Kursun", "Titanyum", "Cam"};
// osgul isi (J/kg*C)
const double c[8] = {900, 385, 450, 235, 129, 128, 523, 840};
// yogunluk (kg/m^3)
const double rho[8] = {2700, 8960, 7870, 10490, 19300, 11340, 4510, 2500};
// boyca genlesme katsayisi (1/C)
const double alfa[8] = {23e-6, 17e-6, 12e-6, 19e-6, 14e-6, 29e-6, 8.6e-6, 9e-6};
// isi iletim katsayisi (W/m*C)
const double k[8] = {237, 401, 80, 429, 318, 35, 22, 1.0};

// Kullanicidan sayi okur. Sayi girmezse tekrar sorar.
double oku(char *mesaj) {
    double x;
    while (1) {
        printf("%s", mesaj);
        if ((scanf("%lf", &x)) == 1)
            return x;
        printf("Hatali giris. Sayisal deger giriniz.\n");
    }
}

//Kutle, uzunluk, alan, hacim, kalinlik ve guc negatif olamaz.
// NEgatif sayiyi pozitife ceviriyor.
double pozitifYap(double x) { return (x < 0) ? -x : x; }

// sifirIzinli = 1 ise 0 kabul edilir, 0 ise sıfır girilirse tekrar sorulur.
// Kutle, kalinlik, guc sifir olmamali.
double pozitifOku(const char *mesaj, int sifirIzinli) {
    double x = pozitifYap(oku(mesaj));
    while (x == 0 && !sifirIzinli) {
        printf("Bu deger sifir olamaz. Yeniden giriniz.\n");
        x = pozitifYap(oku(mesaj));
    }
    return x;
}

// dizideki en buyuk ve en kucuk degerin indisini bulur (pointer ile geri donduruyor)
void enBuyukEnKucuk(const double *sonuc, int n, int *maxI, int *minI) {
    int i;
    *maxI = *minI = 0;
    // basta ilk eleman hem max hem de min kabul edilir.
    for (i = 1; i < n; i++) {
        if (*(sonuc + i) > *(sonuc + *maxI))
            *maxI = i;
        if (*(sonuc + i) < *(sonuc + *minI))
            *minI = i;
    }
}
//8 malzemenin sonucunu yazdirir, sonra en yuksek ve en dusugu gosterir.
void listele(const double *sonuc, const char *etiket, const char *birim) {
    int i, maxI, minI;
    for (i = 0; i < 8; i++)
        printf("%-12s: %s = %.2f %s\n", *(malzeme + i), etiket, *(sonuc + i), birim);
    enBuyukEnKucuk(sonuc, 8, &maxI, &minI);
    printf("En yuksek: %s (%.2f %s)\n", *(malzeme + maxI), *(sonuc + maxI), birim);
    printf("En dusuk : %s (%.2f %s)\n", *(malzeme + minI), *(sonuc + minI), birim);
}
// 1) Q = m*c*deltaT
void isiMiktari() {
    double m = pozitifOku("Kutle (kg): ",1);
    double dT = oku("Sicaklik degisimi (C): ");
    double *s = (double *) malloc(8*sizeof(double));
    int i;
    for ( i=0; i<8; i++)
        *(s+i) = m * (*(c+i)) * dT;
    printf("--- ISI MIKTARI ---\n");
    listele(s,"Q","J");
    if (dT < 0)
        printf("Yorum: Cisim isi verdi.\n");
    else if (dT > 0)
        printf("Yorum: Cisim isi aldi.\n");
    //malloc basarisiz bellek ayramadigi durumda durdurur.
    if (s==NULL) {
        printf("Bellek ayrilmadi!\n");
        return;
    }
    free(s);
    // is bitince bellegi geri veriyor.
}

// 2) deltaT = Q/(m*c)
void sicaklikDegisimi() {
    double Q = oku("Verilen isi (J): ");
    double m = pozitifOku("Kutle (kg): ",0);
    double *s = (double *) malloc(8*sizeof(double));
    int i;
    for ( i=0; i<8; i++)
        *(s+i) = Q / (m * (*(c+i)));
    printf("--- SICAKLIK DEGISIMI ---\n");
    listele(s,"DeltaT","C");
    //malloc basarisiz bellek ayramadigi durumda durdurur.
    if (s==NULL) {
        printf("Bellek ayrilmadi!\n");
        return;
    }
    free(s);
}

// 3) m = rho*V
void kutleOlcumu() {
    double V = pozitifOku("Hacim (m^3): ",1);
    double *s = (double *) malloc(8*sizeof(double));
    int i;
    for ( i=0; i<8; i++)
        *(s+i) = (*(rho+i)) * V;
    printf("--- KUTLE OLCUMU ---\n");
    listele(s,"m","kg");
    //malloc basarisiz bellek ayramadigi durumda durdurur.
    if (s==NULL) {
        printf("Bellek ayrilmadi!\n");
        return;
    }
    free(s);
}

// 4) C = rho*V*c
void isiSigasi() {
    double V = pozitifOku("Hacim (m^3): ",1);
    double *s = (double *) malloc(8*sizeof(double));
    int i;
    for (i=0; i<8; i++)
        *(s+i) = (*(rho+i)) * V * (*(c+i));
    printf("--- ISI SIGASI ---\n");
    listele(s,"C","J/K");
    //malloc basarisiz bellek ayramadigi durumda durdurur.
    if (s==NULL) {
        printf("Bellek ayrilmadi!\n");
        return;
    }
    free(s);
}

// 5) deltaL=L0*alfa*deltaT; sonuç dizisi mm tutar.
void boycaUzama() {
    double L0 = pozitifOku("Ilk boy (m): ",1);
    double dT = oku("Sicaklik degisimi (C): ");
    double *s = (double *) malloc(8*sizeof(double));
    printf("--- BOYCA UZAMA ---\n");
    int i, maxI, minI;
    for (i=0; i<8; i++) {
        double dLm = L0 * (*(alfa+i)) * dT;
        *(s+i) = dLm * 1000.0;
        printf("%-12s: DeltaL = %.2f mm, Son boy = %.6f m\n", *(malzeme+i), *(s+i), L0+dLm);
    }
    enBuyukEnKucuk(s,8,&maxI,&minI);
    printf("En yuksek uzama: %s (%.2f mm)\n",*(malzeme+maxI),*(s+maxI));
    printf("En dusuk uzama : %s (%.2f mm)\n",*(malzeme+minI),*(s+minI));
    //malloc basarisiz bellek ayramadigi durumda durdurur.
    if (s==NULL) {
        printf("Bellek ayrilmadi!\n");
        return;
    }
    free(s);
}

// 6) deltaV=V0*(3*alfa)*deltaT; m^3 -> cm^3
void hacimGenlesmesi() {
    double V0 = pozitifOku("Ilk hacim (m^3): ",1);
    double dT = oku("Sicaklik degisimi (C): ");
    double *s = (double *) malloc(8*sizeof(double));
    for (int i=0; i<8; i++)
        *(s+i) = V0 * 3.0 * (*(alfa+i)) * dT * 1e6;
    printf("--- HACIMCE GENLESME ---\n");
    listele(s,"DeltaV","cm^3");
    //malloc basarisiz bellek ayramadigi durumda durdurur.
    if (s==NULL) {
        printf("Bellek ayrilmadi!\n");
        return;
    }
    free(s);
}

// 7) P=k*A*(T1-T2)/d
void isiIletimi() {
    double A=pozitifOku("Levha alani (m^2): ",1);
    double d=pozitifOku("Levha kalinligi (m): ",0);
    double T1=oku("Sicak taraf sicakligi (C): ");
    double T2=oku("Soguk taraf sicakligi (C): ");
    double *s = (double *) malloc(8*sizeof(double));
    for (int i=0; i<8; i++)
        *(s+i)=(*(k+i))*A*(T1-T2)/d;
    printf("--- ISI ILETIMI ---\n");
    listele(s,"P","W");
    //malloc basarisiz bellek ayramadigi durumda durdurur.
    if (s==NULL) {
        printf("Bellek ayrilmadi!\n");
        return;
    }
    free(s);
}

// 8) t=m*c*deltaT/P
void isiticiSuresi() {
    double m=pozitifOku("Kutle (kg): ",1), dT;
    do {
        dT=oku("Sicaklik artisi deltaT (C, negatif olamaz): ");
         if (dT<0)
             printf("Isitici sogutma yapamaz. Yeniden giriniz.\n");
    } while (dT<0);
    double P=pozitifOku("Isitici gucu (W): ",0);
    double *s = (double *) malloc(8*sizeof(double));
    int i, maxI, minI;
    printf("--- ISITICI SURESI ---\n");
    for (i=0; i<8; i++) {
        *(s+i)=m*(*(c+i))*dT/P;
        printf("%-12s: %.2f s (%d dakika : %.2f saniye)\n",*(malzeme+i),*(s+i),(int)(*(s+i)/60.0),(*(s+i))-((int)(*(s+i)/60.0))*60.0);
    }
    enBuyukEnKucuk(s,8,&maxI,&minI);
    printf("En uzun sure: %s (%.2f s)\n",*(malzeme+maxI),*(s+maxI));
    printf("En kisa sure: %s (%.2f s)\n",*(malzeme+minI),*(s+minI));
    //malloc basarisiz bellek ayramadigi durumda durdurur.
    if (s==NULL) {
        printf("Bellek ayrilmadi!\n");
        return;
    }
    free(s);
}

// 9) Malzeme-su enerji dengesi; her malzeme için Tson hesaplanır.
void isilDenge() {
    double m1=pozitifOku("Malzeme kutlesi m1 (kg): ",1);
    double T1=oku("Malzeme sicakligi T1 (C): ");
    double m2=pozitifOku("Su kutlesi m2 (kg): ",1);
    double T2=oku("Su sicakligi T2 (C): ");
    int i;
    while (m1==0 && m2==0) {
        printf("Iki kutle ayni anda sifir olamaz. Yeniden giriniz.\n");
        m1 = pozitifOku("Malzeme kutlesi m1 (kg): ",1);
        m2 = pozitifOku("Su kutlesi m2 (kg): ",1);
    }
    double *s = (double *) malloc(8*sizeof(double));

    //Verilen isi = alinan isi denkleminden:
    for (i=0; i<8; i++) {
        double pay=m1*(*(c+i))*T1 + m2*C_SU*T2;
        double payda=m1*(*(c+i)) + m2*C_SU;
        *(s+i)=pay/payda;
    }
    printf("--- ISIL DENGE (KALORIMETRE) ---\n");
    listele(s,"Tson","C");
    if (T1>T2)
        printf("Yorum: Malzeme isi verdi, su isi aldi.\n");
    else if (T1<T2)
        printf("Yorum: Malzeme isi aldi, su isi verdi.\n");
    else
        printf("Yorum: Isi alisverisi olmadi.\n");
    //malloc yapamazsa.
    if (s==NULL) {
        printf("Bellek ayrilmadi!\n");
        return;
    }
    free(s);
}

// Ana deney menusu, butun secimlere bakabilirsiniz.
void menu() {
    printf("\n=========DENEY MENUSU=========\n");
    printf("1. Isi miktari    ||   2. Sicaklik degisimi\n");
    printf("3. Kutle olcumu   ||   4. Isi sigasi\n");
    printf("5. Boyca uzama    ||   6. Hacimce genlesme\n");
    printf("7. Isi iletimi    ||   8. Isitici suresi\n");
    printf("9. Isil denge     ||   0. Cikis\n");
    printf("Hangisini sectiniz: ");
}

int main() {
    char ad[100], sicil[50]; int secim, adet=0, ok;
    //basta muhedis bilgileri almak icin.
    printf("Muhendis adi soyadi: ");
    scanf("%s", ad);
    printf("Laboratuvar sicil numarasi: ");
    scanf("%s",sicil);
    printf("\n=========DENEY TUTANAGI=========\n");
    printf("Muhendis: %s\nSicil No: %s\n",ad,sicil);
    
    while (1) {
        menu();
        ok = scanf("%d",&secim);
        if (ok != 1) {
            printf("Hatali secim. Tam sayi giriniz.\n");
            continue;
        }
        if (secim==0) {
            printf("Oturum bitti. Yapilan deney sayisi: %d\n",adet);
            break;
        }
        switch (secim) {
            case 1:
                isiMiktari(); break;
            case 2:
                sicaklikDegisimi(); break;
            case 3:
                kutleOlcumu(); break;
            case 4:
                isiSigasi(); break;
            case 5:
                boycaUzama(); break;
            case 6:
                hacimGenlesmesi(); break;
            case 7:
                isiIletimi(); break;
            case 8:
                isiticiSuresi(); break;
            case 9:
                isilDenge(); break;
            default:
                printf("Menu disi secim! 0-9 arasinda seciniz.");
                continue;
        }
        adet++;
    }
    return 0;
}