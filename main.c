#include <stdio.h>

#define MAX 50
#define SATIR_BLOK 6 /* Gantt satirindaki en fazla blok sayisi */

/*
 * Yazan: Dogukan Nizam
 * Aciklama: Gantt semasina bir blok ([P1 0-5] veya [BOS 8-12]) yazar, satir basina
 * en fazla SATIR_BLOK blok basar ve bir onceki surecten farkli surec gelince baglam
 * degisimi sayacini arttirir. sifirla == 1 ise static sayaclari ve baglam sayacini sifirlar.
 */
void gantt_ekle(int p_no, int baslangic, int bitis, int sifirla, int *baglam_sayaci) {
    static int satir_blok = 0;
    static int son_surec = -1;

    if (sifirla == 1) {
        satir_blok = 0;
        son_surec = -1;
        *baglam_sayaci = 0;
        return;
    }

    if (p_no == 0) {
        printf("[BOS %d-%d] ", baslangic, bitis);
    } else {
        printf("[P%d %d-%d] ", p_no, baslangic, bitis);
        if (son_surec != -1 && son_surec != p_no) {
            (*baglam_sayaci)++;
        }
        son_surec = p_no;
    }

    satir_blok++;
    if (satir_blok == SATIR_BLOK) {
        printf("\n");
        satir_blok = 0;
    }
}

/*
 * Yazan: Dogukan Nizam
 * Aciklama: Bekleme ve donus surelerinin ortalamasini hesaplar; iki sonucu da
 * pointer parametrelerle (ort_bekleme, ort_donus) cagiran tarafa dondurur.
 */
void ortalamalar(int bekleme[], int donus[], int n, float *ort_bekleme, float *ort_donus) {
    int i;
    int toplam_bekleme = 0;
    int toplam_donus = 0;

    for (i = 0; i < n; i++) {
        toplam_bekleme += bekleme[i];
        toplam_donus += donus[i];
    }

    *ort_bekleme = (float)toplam_bekleme / n;
    *ort_donus = (float)toplam_donus / n;
}

/*
 * Yazan: Alperen Ceylan
 * Aciklama: Surec sonuc tablosunu (surec numarasi sirasiyla) ve ortalama bekleme,
 * ortalama donus ile baglam degisimi ozetini ekrana yazar.
 */
void sonuc_yazdir(int surec_no[], int gelis[], int cpu[], int bitis[], int donus[], int bekleme[], int n, float ort_bek, float ort_don, int baglam) {
    int i;
    printf("\nSurec\tGelis\tCPU\tBitis\tDonus\tBekleme\n");
    for (i = 0; i < n; i++) {
        printf("P%d\t%d\t%d\t%d\t%d\t%d\n", surec_no[i], gelis[i], cpu[i], bitis[i], donus[i], bekleme[i]);
    }
    printf("Ortalama Bekleme: %.2f | Ortalama Donus: %.2f | Baglam Degisimi: %d\n", ort_bek, ort_don, baglam);
}

/*
 * Yazan: Alperen Ceylan
 * Aciklama: Surecleri gelis zamanina gore siralar (esitlikte kucuk surec no once gelir),
 * kesintisiz calistirir, bos sureleri ve surec metriklerini hesaplar.
 */
void fcfs_calistir(int surec_no[], int gelis[], int cpu[], int n, int bitis[], int donus[], int bekleme[], int *baglam) {
    int i, j, temp;
    int saat = 0;
    int baslangic, gercek_indeks;

    // 1. Orijinal dizileri korumak icin lokal kopya diziler olusturuyoruz.
    int k_no[MAX], k_gelis[MAX], k_cpu[MAX];
    for (i = 0; i < n; i++) {
        k_no[i] = surec_no[i];
        k_gelis[i] = gelis[i];
        k_cpu[i] = cpu[i];
    }

    // 2. Gelis zamanina gore kucukten buyuge siraliyoruz. (Bubble Sort)
    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - i - 1; j++) {
            // Gelis zamani buyukse VEYA gelis zamanlari esit ama surec numarasi buyukse yer degistiriyoruz.
            if (k_gelis[j] > k_gelis[j + 1] || (k_gelis[j] == k_gelis[j + 1] && k_no[j] > k_no[j + 1])) {
                
                // Paralel dizilerde veri tutarliligini korumak icin ucunu birden degistiriyoruz:
                temp = k_gelis[j];
                k_gelis[j] = k_gelis[j + 1];
                k_gelis[j + 1] = temp;

                temp = k_no[j];
                k_no[j] = k_no[j + 1];
                k_no[j + 1] = temp;

                temp = k_cpu[j];
                k_cpu[j] = k_cpu[j + 1];
                k_cpu[j + 1] = temp;
            }
        }
    }

    // 3. Siradaki surecleri tek tek ve kesintisiz calistirir.
    for (i = 0; i < n; i++) {
        // Eger siradaki surec henuz gelmediyse islemci bosta bekler
        if (saat < k_gelis[i]) {
            gantt_ekle(0, saat, k_gelis[i], 0, baglam); // [BOS ...] blogu ekler.
            saat = k_gelis[i];
        }

        baslangic = saat;
        saat += k_cpu[i]; // Surec kesintisiz sonuna kadar calisir.

        // Gantt semasina surec blogunu ekler.
        gantt_ekle(k_no[i], baslangic, saat, 0, baglam);

        // Sonuclari P1, P2, P3... sirasini bozmamak icin gercek indeksine kaydeder.
        gercek_indeks = k_no[i] - 1;
        bitis[gercek_indeks] = saat;
        donus[gercek_indeks] = bitis[gercek_indeks] - k_gelis[i];
        bekleme[gercek_indeks] = donus[gercek_indeks] - k_cpu[i];
    }
}

/*
 * Yazan: Dogukan Nizam
 * Aciklama: Kesintisiz SJF algoritmasini uygular. Islemci bosaldiginda
 * gelmis ve bitmemis sureclerden CPU suresi en kisa olani secer.
 */
void sjf_calistir(int surec_no[], int gelis[], int cpu[], int n, int bitis[], int donus[], int bekleme[], int *baglam) {
    int i, secilen, baslangic, en_erken;
    int saat = 0;
    int biten_sayisi = 0;
    int tamamlanan[MAX];

    // Baslangicta hicbir surec tamamlanmadi. (0: bitmedi, 1: bitti)
    for (i = 0; i < n; i++) {
        tamamlanan[i] = 0;
    }

    // Tum surecler bitene kadar dongu devam eder.
    while (biten_sayisi < n) {
        secilen = -1;

        // O anki saate kadar gelmis ve bitmemis surecler arasindan en kisasini arar.
        for (i = 0; i < n; i++) {
            if (tamamlanan[i] == 0 && gelis[i] <= saat) {
                if (secilen == -1) {
                    secilen = i;
                } else {
                    // 1. Kriter: CPU suresi daha kisa mi?
                    // 2. Kriter (esitse): Gelis zamani daha erken mi?
                    // 3. Kriter (o da esitse): Surec numarasi daha kucuk mu?
                    if (cpu[i] < cpu[secilen] ||
                       (cpu[i] == cpu[secilen] && gelis[i] < gelis[secilen]) ||
                       (cpu[i] == cpu[secilen] && gelis[i] == gelis[secilen] && surec_no[i] < surec_no[secilen])) {
                        secilen = i;
                    }
                }
            }
        }

        // Eger o an kapida bekleyen hicbir surec yoksa islemci bosta kalir.
        if (secilen == -1) {
            en_erken = -1;
            for (i = 0; i < n; i++) {
                if (tamamlanan[i] == 0) {
                    if (en_erken == -1 || gelis[i] < en_erken) {
                        en_erken = gelis[i];
                    }
                }
            }
            gantt_ekle(0, saat, en_erken, 0, baglam); // [BOS ...] blogu ekle.
            saat = en_erken;
        } else {
            // Secilen sureci kesintisiz sonuna kadar calistirir.
            baslangic = saat;
            saat += cpu[secilen];

            gantt_ekle(surec_no[secilen], baslangic, saat, 0, baglam);

            // Sonuclari kaydet ve sureci tamamlandi olarak isaretler.
            bitis[secilen] = saat;
            donus[secilen] = bitis[secilen] - gelis[secilen];
            bekleme[secilen] = donus[secilen] - cpu[secilen];

            tamamlanan[secilen] = 1;
            biten_sayisi++;
        }
    }
}


/*
 * Yazan: Alperen Ceylan
 * Aciklama: Tur tabanli Round Robin algoritmasini uygular. P1'den Pn'ye
 * dairesel olarak dolasir, her sureci en fazla quantum suresi kadar calistirir.
 */
void rr_calistir(int surec_no[], int gelis[], int cpu[], int n, int quantum, int bitis[], int donus[], int bekleme[], int *baglam) {
    int i, baslangic, calisma, en_erken;
    int saat = 0;
    int biten_sayisi = 0;
    int turda_calisti;
    int kalan[MAX];

    // Orijinal cpu dizisini bozmamak icin kalan sureleri kopyaliyoruz
    for (i = 0; i < n; i++) {
        kalan[i] = cpu[i];
    }

    // Tum surecler bitene kadar turlar devam eder
    while (biten_sayisi < n) {
        turda_calisti = 0;

        // P1'den Pn'ye bir tam tur dolas
        for (i = 0; i < n; i++) {
            // Surec bitmemisse ve o anki saate kadar gelmisse calistir
            if (kalan[i] > 0 && gelis[i] <= saat) {
                turda_calisti = 1;
                baslangic = saat;

                // Kalan sure quantum'dan kucukse sadece kalani kadar calisir
                if (kalan[i] < quantum) {
                    calisma = kalan[i];
                } else {
                    calisma = quantum;
                }

                saat += calisma;
                kalan[i] -= calisma;

                gantt_ekle(surec_no[i], baslangic, saat, 0, baglam);

                // Surecin isi tamamen bittiyse sonuclarini kaydet
                if (kalan[i] == 0) {
                    bitis[i] = saat;
                    donus[i] = bitis[i] - gelis[i];
                    bekleme[i] = donus[i] - cpu[i];
                    biten_sayisi++;
                }
            }
        }

        // Eger tam bir turda hicbir surec calismadiysa islemci bosta kalmistir
        if (turda_calisti == 0 && biten_sayisi < n) {
            en_erken = -1;
            for (i = 0; i < n; i++) {
                if (kalan[i] > 0) {
                    if (en_erken == -1 || gelis[i] < en_erken) {
                        en_erken = gelis[i];
                    }
                }
            }
            gantt_ekle(0, saat, en_erken, 0, baglam); // [BOS ...] blogu ekle
            saat = en_erken;
        }
    }
}

/*
 * Yazan: Alperen Ceylan ve Dogukan Nizam
 * Aciklama: Surecleri klavyeden bir kez okur, ayni veriyi sirayla FCFS, SJF ve
 * Round Robin ile calistirir, sonuclari yazdirir ve ortalama bekleme surelerini karsilastirir.
 */
int main() {
    int i, n, quantum;
    int surec_no[MAX], gelis[MAX], cpu[MAX];
    int bitis[MAX], donus[MAX], bekleme[MAX];

    float ort_bek_fcfs, ort_don_fcfs;
    float ort_bek_sjf, ort_don_sjf;
    float ort_bek_rr, ort_don_rr;
    int baglam_fcfs, baglam_sjf, baglam_rr;

    printf("Surec sayisini girin: ");
    scanf("%d", &n);

    for (i = 0; i < n; i++) {
        surec_no[i] = i + 1;
        printf("P%d gelis zamani ve CPU suresi: ", i + 1);
        scanf("%d %d", &gelis[i], &cpu[i]);
    }

    printf("Round Robin icin zaman dilimi (quantum): ");
    scanf("%d", &quantum);

    printf("\n--- FCFS ---\n");
    gantt_ekle(0, 0, 0, 1, &baglam_fcfs); // Gantt ve baglam sayacini sifirlar.
    fcfs_calistir(surec_no, gelis, cpu, n, bitis, donus, bekleme, &baglam_fcfs);
    ortalamalar(bekleme, donus, n, &ort_bek_fcfs, &ort_don_fcfs);
    sonuc_yazdir(surec_no, gelis, cpu, bitis, donus, bekleme, n, ort_bek_fcfs, ort_don_fcfs, baglam_fcfs);
    
    printf("\n--- SJF ---\n");
    gantt_ekle(0, 0, 0, 1, &baglam_sjf); // Gantt ve baglam sayacini sifirlar.
    sjf_calistir(surec_no, gelis, cpu, n, bitis, donus, bekleme, &baglam_sjf);
    ortalamalar(bekleme, donus, n, &ort_bek_sjf, &ort_don_sjf);
    sonuc_yazdir(surec_no, gelis, cpu, bitis, donus, bekleme, n, ort_bek_sjf, ort_don_sjf, baglam_sjf);
    
    printf("\n--- ROUND ROBIN ---\n");
    gantt_ekle(0, 0, 0, 1, &baglam_rr); // Gantt ve baglam sayacini sifirlar.
    rr_calistir(surec_no, gelis, cpu, n, quantum, bitis, donus, bekleme, &baglam_rr);
    ortalamalar(bekleme, donus, n, &ort_bek_rr, &ort_don_rr);
    sonuc_yazdir(surec_no, gelis, cpu, bitis, donus, bekleme, n, ort_bek_rr, ort_don_rr, baglam_rr);

    // Uc algoritmanin karsilastirilmasi. (Esitlikte oncelik: FCFS -> SJF -> RR)
    printf("\n=== KARSILASTIRMA ===\n");
    printf("Ortalama Bekleme -> FCFS: %.2f | SJF: %.2f | Round Robin: %.2f\n",
           ort_bek_fcfs, ort_bek_sjf, ort_bek_rr);

    if (ort_bek_fcfs <= ort_bek_sjf && ort_bek_fcfs <= ort_bek_rr) {
        printf("En dusuk ortalama bekleme suresi: FCFS (%.2f)\n", ort_bek_fcfs);
    } else if (ort_bek_sjf <= ort_bek_rr) {
        printf("En dusuk ortalama bekleme suresi: SJF (%.2f)\n", ort_bek_sjf);
    } else {
        printf("En dusuk ortalama bekleme suresi: Round Robin (%.2f)\n", ort_bek_rr);
    }
    return 0;
}
