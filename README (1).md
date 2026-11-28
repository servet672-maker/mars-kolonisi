# Mars Kolonisi Yaşam Destek Simülatörü

C ile hazırlanmış, tek karakterli komutlarla çalışan metin tabanlı hayatta kalma simülasyonu. Oyuncu, kurtarma ekibi gelene kadar 15. günü tamamlamaya çalışır.

## Gereksinimler

- C derleyicisi (GCC, MinGW veya Dev-C++ gibi)
- `mars_kolonisi.c`

## Derleme ve çalıştırma

GCC yüklüyse terminalde:

```bash
gcc mars_kolonisi.c -o mars_kolonisi
./mars_kolonisi
```

Windows Komut İstemi'nde derleme:

```text
gcc mars_kolonisi.c -o mars_kolonisi.exe
mars_kolonisi.exe
```

## Komutlar

| Tuş | İşlev |
| --- | --- |
| G | Keşif |
| O | Su kullanarak oksijen üretme |
| T | Modül tamiri |
| D | Durum raporu |
| U | Dinlenme |
| K | Kum fırtınası |
| H | Hava kilidi şifresi |
| Q | Oyundan çıkış |

Komutlar büyük ve küçük harfle kullanılabilir. K, N veya Z ile zorluk seçilir.

## Oyun kuralları

- Kolay, Normal ve Zor seviyelerinin başlangıç kaynakları ile fırtına süreleri farklıdır.
- Geçerli ve tur harcayan her komuttan sonra tur sayacı artar. Her üçüncü tur yeni bir gün başlatır ve oksijen tüketilir.
- Durum raporu ve tanımsız komut tur harcamaz.
- Sağlık ya da oksijen sıfırlanırsa oyun kaybedilir. 45. tur sonunda 15. gün tamamlanırsa kurtarma ekibi gelir.
- Sonuç ekranında son kaynaklar, tur sayısı ve puan gösterilir.

## Kullanılan C yapıları

Programda değişkenler, fonksiyonlar, `if / else if / else`, `switch / case`, mantıksal ve aritmetik operatörler, `for`, `do-while`, `break`, `continue`, `rand()` ve `srand()` kullanılmıştır. Ayrıntılı açıklama teslim raporundadır.
