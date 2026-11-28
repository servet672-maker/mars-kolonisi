#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int saglik, enerji, oksijen, su, yedekParca, modulHasari;
int kilitMuhurlu = 0;
int gun = 1, turSayaci = 0;
int zorluk;
int kurtarmaGeldi = 0;

void sinirla(int *deger, int alt, int ust)
{
    if (*deger < alt) {
        *deger = alt;
    }
    if (*deger > ust) {
        *deger = ust;
    }
}

void durumuGoster(void)
{
    printf("\n--- DURUM RAPORU ---\n");
    printf("Gun: %d | Tur: %d\n", gun, turSayaci);
    printf("Saglik: %d/100 | Enerji: %d/100 | Oksijen: %d/100\n",
           saglik, enerji, oksijen);
    printf("Su: %d | Yedek parca: %d | Modul hasari: %d/100\n",
           su, yedekParca, modulHasari);
    printf("Hava kilidi: %s\n", kilitMuhurlu ? "Muhurlu" : "Acik");

    if (oksijen < 25) {
        printf("UYARI: Oksijen kritik seviyede!\n");
    }
    if (saglik < 30) {
        printf("UYARI: Saglik kritik seviyede!\n");
    }
    if (enerji < 20) {
        printf("UYARI: Enerji kritik seviyede!\n");
    }
    if (modulHasari > 70) {
        printf("UYARI: Modul hasari cok yuksek!\n");
    }
    if (su < 3) {
        printf("UYARI: Su stogu az!\n");
    }

    if (oksijen >= 25 && saglik >= 30 && enerji >= 20 &&
        modulHasari <= 70 && su >= 3) {
        printf("TUM SISTEMLER NORMAL.\n");
    }
}

int kesif(void)
{
    int zar, esikSu, esikParca, yaralanmaZari, yaralanmaEsigi;

    if (enerji < 15) {
        printf("Kesif icin en az 15 enerji gerekir. Komut iptal edildi.\n");
        return 0;
    }
    if (oksijen < 10) {
        printf("Kesif icin en az 10 oksijen gerekir. Komut iptal edildi.\n");
        return 0;
    }

    enerji -= 15;
    oksijen -= 10;

    if (enerji > 40 && oksijen > 30) {
        esikSu = (zorluk == 1) ? 45 : (zorluk == 2 ? 35 : 25);
        esikParca = 75;
    } else {
        esikSu = (zorluk == 1) ? 30 : (zorluk == 2 ? 22 : 15);
        esikParca = 60;
    }

    zar = rand() % 100;
    printf("Kesif zari: %d / Su esigi: %d / Parca esigi: %d", zar, esikSu, esikParca);
    if (zar < esikSu) {
        su += 4;
        printf(" -> SU BULUNDU (+4)\n");
    } else if (zar < esikParca) {
        yedekParca += 1;
        printf(" -> YEDEK PARCA BULUNDU (+1)\n");
    } else {
        printf(" -> ELI BOS DONULDU\n");
    }

    yaralanmaZari = rand() % 100;
    yaralanmaEsigi = 10;
    printf("Yaralanma zari: %d / Esik: %d", yaralanmaZari, yaralanmaEsigi);
    if (yaralanmaZari < yaralanmaEsigi || modulHasari > 70) {
        saglik -= (zorluk == 3) ? 15 : 10;
        printf(" -> YARALANDIN\n");
    } else {
        printf(" -> YARALANMA YOK\n");
    }
    return 1;
}

int oksijenUret(void)
{
    int miktar, kullanilanSu, enerjiMaliyeti, uretilebilecek, kapasite, kapasiteIcinSu;

    if (su < 2) {
        printf("Oksijen uretmek icin en az 2 birim su gerekir.\n");
        return 0;
    }
    if (enerji < 5) {
        printf("Oksijen uretimi icin en az 5 enerji gerekir. Komut iptal edildi.\n");
        return 0;
    }

    printf("Kullanmak istediginiz su miktari: ");
    if (scanf("%d", &miktar) != 1) {
        printf("Gecersiz miktar girildi.\n");
        int karakter;
        do { karakter = getchar(); } while (karakter != '\n' && karakter != EOF);
        return 0;
    }
    if (miktar <= 0 || miktar > su) {
        printf("Miktar mevcut su miktarindan fazla veya gecersiz.\n");
        return 0;
    }

    /* Her 2 su 3 oksijen verir; tek su birimi depoda kalir. */
    kullanilanSu = miktar - (miktar % 2);
    kapasite = 100 - oksijen;
    kapasiteIcinSu = (kapasite / 3) * 2;
    if (kullanilanSu > kapasiteIcinSu) {
        kullanilanSu = kapasiteIcinSu;
    }
    enerjiMaliyeti = 5 + kullanilanSu / 2;
    if (kullanilanSu < 2) {
        printf("Uretim icin en az 2 kullanilabilir su gerekir.\n");
        return 0;
    }
    if (enerji < enerjiMaliyeti) {
        printf("Bu miktar icin enerji yetersiz. Komut iptal edildi.\n");
        return 0;
    }

    uretilebilecek = (kullanilanSu / 2) * 3;

    su -= kullanilanSu;
    enerji -= 5 + kullanilanSu / 2;
    oksijen += uretilebilecek;
    printf("%d birim su kullanildi, %d oksijen uretildi. Tek su birimi varsa depoda kaldi.\n",
           kullanilanSu, uretilebilecek);
    return 1;
}

int tamir(void)
{
    int parcaMaliyeti, onarim;

    if (yedekParca <= 0) {
        printf("Yedek parca olmadigi icin tamir yapilamiyor.\n");
        return 0;
    }
    if (enerji < 10) {
        printf("Tamir icin en az 10 enerji gerekir. Komut iptal edildi.\n");
        return 0;
    }
    if (modulHasari == 0) {
        printf("Modul hasarli degil.\n");
        return 0;
    }

    if (modulHasari <= 30) {
        parcaMaliyeti = 1;
        onarim = 25;
    } else if (modulHasari <= 70) {
        parcaMaliyeti = 2;
        onarim = 18;
    } else {
        parcaMaliyeti = 3;
        onarim = 12;
    }
    if (yedekParca < parcaMaliyeti) {
        printf("Bu hasar seviyesinde %d yedek parca gerekir.\n", parcaMaliyeti);
        return 0;
    }

    yedekParca -= parcaMaliyeti;
    enerji -= 10;
    if (onarim > modulHasari) onarim = modulHasari;
    modulHasari -= onarim;
    printf("Tamir tamamlandi. %d parca harcandi, hasar %d azaltildi.\n",
           parcaMaliyeti, onarim);
    return 1;
}

int dinlen(void)
{
    enerji += 25;
    if (oksijen < 20) {
        saglik -= 10;
        printf("Oksijen 20'nin altinda. Dinlenirken saglik 10 azaldi.\n");
    } else {
        if (saglik < 100) {
            saglik += 10;
        }
        printf("Dinlenmede saglik en fazla 10 artar.\n");
    }
    oksijen -= 5;
    printf("Enerji en fazla 25 artar; dinlenme sirasinda oksijen 5 azaldi.\n");
    return 1;
}

int kumFirtinasi(void)
{
    int sure, i, zar, hasarTuru;
    int hasarliTur = 0, toplamSaglikKaybi = 0, toplamOksijenKaybi = 0;
    int oncekiSaglik = saglik, oncekiOksijen = oksijen;

    if (enerji < 10) {
        printf("Firtina onlemi icin en az 10 enerji gerekir. Komut iptal edildi.\n");
        return 0;
    }
    enerji -= 10;
    sure = (zorluk == 1) ? 3 : (zorluk == 2 ? 5 : 7);
    printf("Kum firtinasi basladi. Beklenen sure: %d tur.\n", sure);

    for (i = 1; i <= sure; i++) {
        zar = rand() % 100;
        hasarTuru = (zar < 25) ? 1 : (zar < 50 ? 2 : (zar < 80 ? 3 : 4));
        printf("Firtina turu %d zari: %d / Esikler: 25, 50, 80\n", i, zar);

        if (hasarTuru == 2 && kilitMuhurlu == 1) {
            printf("Hava kilidi muhurlu; oksijen sizintisi bu tur atlandi.\n");
            continue;
        }

        if (hasarTuru == 1) {
            int kayip = (zorluk == 3) ? 12 : 8;
            if (i % 2 == 0) {
                kayip *= 2;
                printf("Cift tur: ruzgar siddetlendi, hasar iki katina cikti.\n");
            }
            saglik -= kayip;
            hasarliTur++;
            printf("Firtina yaralanmasi: saglik -%d.\n", kayip);
        } else if (hasarTuru == 2) {
            int kayip = 10;
            if (i % 2 == 0) {
                kayip *= 2;
                printf("Cift tur: ruzgar siddetlendi, sizinti iki katina cikti.\n");
            }
            oksijen -= kayip;
            hasarliTur++;
            printf("Oksijen sizintisi: oksijen -%d.\n", kayip);
        } else if (hasarTuru == 3) {
            int kayip = (zorluk == 3) ? 12 : 8;
            if (i % 2 == 0) {
                kayip *= 2;
                printf("Cift tur: ruzgar siddetlendi, modul hasari iki katina cikti.\n");
            }
            modulHasari += kayip;
            hasarliTur++;
            printf("Modul hasari +%d.\n", kayip);
        } else {
            printf("Istasyon bu tur firtinadan zarar gormedi.\n");
        }

        sinirla(&saglik, 0, 100);
        sinirla(&oksijen, 0, 100);
        sinirla(&modulHasari, 0, 100);
        if (saglik == 0 || oksijen == 0) {
            printf("Saglik veya oksijen sifira dustu; firtina erken sonlandirildi.\n");
            break;
        }
    }

    toplamSaglikKaybi = oncekiSaglik - saglik;
    toplamOksijenKaybi = oncekiOksijen - oksijen;
    printf("Firtina ozeti: hasar alinan tur %d, saglik kaybi %d, oksijen kaybi %d.\n",
           hasarliTur, toplamSaglikKaybi, toplamOksijenKaybi);
    return 1;
}

int havaKilidi(void)
{
    char sifre, giris;
    int deneme = 0;
    int dogru = 0;

    if (kilitMuhurlu == 1) {
        printf("Hava kilidi zaten muhurlu.\n");
        return 0;
    }
    if (enerji < 15) {
        printf("Uc olasi yanlis deneme icin en az 15 enerji gerekir. Komut iptal edildi.\n");
        return 0;
    }

    sifre = (char)('A' + (gun % 26));
    printf("Ipucu: Sifre, A harfinden bugunun gun sayisi kadar ileridedir.\n");
    do {
        printf("Tek harf giriniz (en fazla 3 deneme): ");
        if (scanf(" %c", &giris) != 1) return 0;
        if (giris >= 'a' && giris <= 'z') {
            giris = (char)(giris - 'a' + 'A');
        }
        if (giris < 'A' || giris > 'Z') {
            printf("A-Z araliginda harf giriniz.\n");
            continue;
        }
        deneme++;
        if (giris == sifre) {
            dogru = 1;
            kilitMuhurlu = 1;
            printf("Sifre dogru. Hava kilidi muhurlendi.\n");
        } else {
            enerji -= 5;
            sinirla(&enerji, 0, 100);
            printf("Sifre yanlis. Enerji 5 azaldi. ");
            if (giris < sifre) {
                printf("Daha ileri git.\n");
            } else {
                printf("Daha geri git.\n");
            }
        }
    } while (giris != sifre && deneme < 3);

    if (!dogru) {
        modulHasari += 20;
        printf("Uc deneme de basarisiz. Modul hasari 20 artti.\n");
    }
    return 1;
}

int main(void)
{
    char komut;
    int secim;
    int komutGecerli;
    int turHarca;
    int oyunDevam = 1;
    int puan;

    srand((unsigned int)time(NULL));

    do {
        printf("Zorluk seciniz (K: Kolay, N: Normal, Z: Zor): ");
        if (scanf(" %c", &komut) != 1) return 0;
        if (komut >= 'a' && komut <= 'z') {
            komut = (char)(komut - 'a' + 'A');
        }
        switch (komut) {
            case 'k':
            case 'K': secim = 1; break;
            case 'N': secim = 2; break;
            case 'Z': secim = 3; break;
            default:
                secim = 0;
                printf("Gecersiz secim. K, N veya Z giriniz.\n");
        }
    } while (secim == 0);

    zorluk = secim;
    switch (zorluk) {
        case 1:
            saglik = 100; enerji = 90; oksijen = 90; su = 18;
            yedekParca = 5; modulHasari = 10;
            printf("Kolay seviye secildi.\n");
            break;
        case 2:
            saglik = 90; enerji = 75; oksijen = 75; su = 13;
            yedekParca = 4; modulHasari = 20;
            printf("Normal seviye secildi.\n");
            break;
        case 3:
            saglik = 80; enerji = 65; oksijen = 65; su = 9;
            yedekParca = 3; modulHasari = 30;
            printf("Zor seviye secildi.\n");
            break;
    }

    printf("Mars istasyonuna hos geldiniz. Kurtarma ekibi icin 15. gunu tamamlayin.\n");
    do {
        komutGecerli = 1;
        turHarca = 0;
        printf("\nKomutlar: G-Kesif O-Oksijen T-Tamir D-Durum U-Dinlen K-Firtina H-Kilit Q-Cikis\n");
        printf("Komutunuz: ");
        if (scanf(" %c", &komut) != 1) komut = 'Q';

        switch (komut) {
            case 'g':
            case 'G':
                turHarca = kesif();
                break;
            case 'o':
            case 'O':
                turHarca = oksijenUret();
                break;
            case 't':
            case 'T':
                turHarca = tamir();
                break;
            case 'D':
            case 'd':
                durumuGoster();
                break;
            case 'u':
            case 'U':
                turHarca = dinlen();
                break;
            case 'k':
            case 'K':
                turHarca = kumFirtinasi();
                break;
            case 'h':
            case 'H':
                turHarca = havaKilidi();
                break;
            case 'Q':
            case 'q':
                turSayaci++;
                printf("Oyundan cikis istendi.\n");
                oyunDevam = 0;
                break;
            default:
                printf("Tanimlanmayan komut. Tur harcanmadi.\n");
                komutGecerli = 0;
        }

        sinirla(&saglik, 0, 100);
        sinirla(&enerji, 0, 100);
        sinirla(&oksijen, 0, 100);
        sinirla(&modulHasari, 0, 100);
        if (su < 0) su = 0;
        if (yedekParca < 0) yedekParca = 0;

        if (komutGecerli && turHarca) {
            turSayaci++;
            if (turSayaci % 3 == 0 && turSayaci < 45 && saglik > 0 && oksijen > 0) {
                gun++;
                oksijen -= 8;
                printf("Yeni gun basladi: %d. gun. Oksijen 8 azaldi.\n", gun);
                if (modulHasari > 70) {
                    saglik -= 5;
                    printf("Modul hasari 70'in uzerinde: saglik 5 azaldi.\n");
                }
            }
        }

        sinirla(&saglik, 0, 100);
        sinirla(&enerji, 0, 100);
        sinirla(&oksijen, 0, 100);
        sinirla(&modulHasari, 0, 100);

        if (saglik == 0 || oksijen == 0) {
            printf("Saglik veya oksijen sifira dustu.\n");
            oyunDevam = 0;
        } else if (oyunDevam && turSayaci == 45) {
            kurtarmaGeldi = 1;
            printf("15. gun tamamlandi. Kurtarma ekibi istasyona ulasti!\n");
            oyunDevam = 0;
        }
    } while (oyunDevam);

    puan = (gun * 100) + saglik + oksijen - modulHasari;
    printf("\n========== SONUC RAPORU ==========\n");
    if (kurtarmaGeldi) {
        printf("Sonuc: KAZANDINIZ - Kurtarma ekibi geldi.\n");
    } else if (saglik == 0 || oksijen == 0) {
        printf("Sonuc: KAYBETTINIZ - Hayati kaynaklardan biri sifirlandi.\n");
    } else {
        printf("Sonuc: Oyundan cikildi.\n");
    }
    printf("Hayatta kalinan gun: %d\n", gun);
    printf("Toplam tur: %d\n", turSayaci);
    printf("Son durum - Saglik: %d, Enerji: %d, Oksijen: %d, Su: %d, Parca: %d, Hasar: %d\n",
           saglik, enerji, oksijen, su, yedekParca, modulHasari);
    printf("Hava kilidi: %s\n", kilitMuhurlu ? "Muhurlu" : "Acik");
    printf("Puan = (gun x 100) + saglik + oksijen - modul hasari\n");
    printf("Puan: %d\n", puan);
    return 0;
}
