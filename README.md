# CPU Süreç Zamanlayıcı Simülasyonu

Algoritma ve Programlama grup ödevi. C dilinde (yalnızca `stdio.h`, `struct` ve `malloc` yok) FCFS, SJF (kesintisiz) ve Round Robin zamanlama algoritmalarını simüle eder.

## Derleme ve çalıştırma

    gcc -Wall -std=c99 cpu_zamanlayici.c -o zamanlayici
    ./zamanlayici

## Girdi

Sırasıyla: süreç sayısı (1-10), zaman dilimi (quantum), ardından her süreç için `geliş_zamanı cpu_süresi`.

    5
    3
    0 5
    1 3
    2 8
    3 2
    20 4

## Çıktı

Her algoritma için Gantt şeması (satırda en fazla 6 blok), sonuç tablosu, ortalama bekleme/dönüş süresi ve bağlam değişimi sayısı; en sonda üç algoritmanın karşılaştırması.
