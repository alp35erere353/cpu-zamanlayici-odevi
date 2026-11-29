# cpu-zamanlayici-odevi[README.md](https://github.com/user-attachments/files/35568512/README.md)
# CPU Süreç Zamanlayıcı Simülasyonu

Algoritma ve Programlama dersi grup ödevi (Proje Ödevi 2). Tek çekirdekli bir CPU'nun zamanlayıcısını C dilinde simüle eden bir programdır. Gerçek süreç çalıştırılmaz; zaman bir sayaçla ilerletilerek her şey hesaplanır.

## Grup Üyeleri

- Alperen Ceylan
- Doğukan Nizam
- (Üçüncü üyenin adı)

## Özellikler

Girilen süreç listesi aynı veriyle sırayla üç algoritmada çalıştırılır:

| Algoritma | Açıklama |
|-----------|----------|
| **FCFS** | Süreçler geliş zamanına göre sıralanır (eşitlikte küçük numara önce) ve kesintisiz çalışır. |
| **SJF (kesintisiz)** | CPU boşaldığında gelmiş ve bitmemiş süreçlerden CPU süresi en kısa olan seçilir. Eşitlikte geliş zamanı erken olan, o da eşitse küçük numaralı süreç seçilir. |
| **Round Robin** | Süreçler P1'den Pn'ye dairesel dolaşılır; her süreç en fazla *quantum* kadar çalışır. |

Her algoritma için program şunları yazdırır:

- Gantt şeması (`[P1 0-5]`, boşta için `[BOS 8-12]`, satırda en fazla 6 blok)
- Her süreç için geliş, CPU, bitiş, dönüş ve bekleme süreleri
- Ortalama bekleme, ortalama dönüş ve bağlam değişimi sayısı

Sonunda üç algoritmanın ortalama bekleme süreleri karşılaştırılır. Eşitlikte FCFS → SJF → Round Robin önceliği uygulanır.

## Terimler

- **Dönüş süresi** = Bitiş zamanı − Geliş zamanı
- **Bekleme süresi** = Dönüş süresi − CPU süresi
- **Bağlam değişimi**: CPU'nun bir süreci bırakıp farklı bir sürece geçmesi (ilk süreç ve boşta blokları sayılmaz)

## Derleme ve Çalıştırma

```bash
gcc main.c -o zamanlayici
./zamanlayici
```

Windows'ta: `gcc main.c -o zamanlayici.exe` ardından `zamanlayici.exe`

## Örnek Kullanım

Girdi:

```
Surec sayisini girin: 3
P1 gelis zamani ve CPU suresi: 0 5
P2 gelis zamani ve CPU suresi: 2 3
P3 gelis zamani ve CPU suresi: 12 2
Round Robin icin zaman dilimi (quantum): 2
```

Karşılaştırma bölümü çıktısı:

```
=== KARSILASTIRMA ===
Ortalama Bekleme -> FCFS: 1.00 | SJF: 1.00 | Round Robin: 1.67
En dusuk ortalama bekleme suresi: FCFS (1.00)
```

## Kod Yapısı

| Fonksiyon | Görevi | Yazan |
|-----------|--------|-------|
| `gantt_ekle` | Gantt bloğu yazar, bağlam değişimini sayar | Doğukan Nizam |
| `ortalamalar` | Ortalama bekleme ve dönüş süresini pointer parametrelerle döndürür | Doğukan Nizam |
| `sonuc_yazdir` | Sonuç tablosunu ve özeti yazar | Alperen Ceylan |
| `fcfs_calistir` | FCFS algoritması | Alperen Ceylan |
| `sjf_calistir` | SJF algoritması | Doğukan Nizam |
| `rr_calistir` | Round Robin algoritması | Alperen Ceylan |
| `main` | Girdi okuma, algoritmaları çalıştırma, karşılaştırma | Alperen Ceylan, Doğukan Nizam |

## Kısıtlar

Yalnızca `stdio.h` kullanılmıştır; `struct`, `malloc/free` ve global değişken kullanılmamıştır.
