# 19 — Veri Yapıları, Algoritmalar ve Karmaşıklık

Doğru sonuç yeterli değildir; veri büyüdüğünde ne olacağını da bilmelisin. Big-O gösterimi, işlem sayısının girdi boyutuyla nasıl büyüdüğünü yaklaşık anlatır.

## Yaygın büyüme sınıfları

| Karmaşıklık | Örnek fikir |
|---|---|
| O(1) | vector içinde bilinen indekse erişim |
| O(log n) | dengeli ağaçta arama |
| O(n) | bütün elemanları bir kez gezme |
| O(n log n) | genel karşılaştırmalı sıralama |
| O(n²) | tüm eleman çiftlerini karşılaştırma |

Sabit katsayılar ve donanım etkileri Big-O'da görünmez. Küçük veride O(n²) çözüm daha basit ve yeterli olabilir. Önce doğruluk, sonra ölçüm, sonra gerekli optimizasyon.

## Veri yapısı erişim desenidir

Bir telefon rehberinde ada göre sık arama yapıyorsan:

    std::unordered_map<std::string, Telefon> rehber;

ortalama O(1) erişim sunabilir. Sıralı çıktı ve aralık sorguları gerekiyorsa std::map'in O(log n) ağaç yapısı daha uygun olabilir. Eklemeden çok ardışık geziyorsan vector, bellek yerelliği sayesinde teorik avantajın ötesinde güçlüdür.

## Stack ve queue

Stack son giren ilk çıkar:

    std::stack<Komut> geriAl;
    geriAl.push(yeniKomut);
    geriAl.top().geriAl();
    geriAl.pop();

Queue ilk giren ilk çıkar; görev sırası ve genişlik öncelikli aramada kullanılır. priority_queue en yüksek öncelikli öğeyi seçer.

## Arama ve sıralama

Sıralı vector üzerinde binary_search veya lower_bound O(log n) arama sağlar, ama sıralılığı koruma maliyeti vardır:

    std::ranges::sort(sayilar);
    bool var = std::ranges::binary_search(sayilar, aranan);

Sıralı olmayan veride binary search kullanmak mantık hatasıdır.

## Grafik düşüncesi

Şehirler düğüm, yollar kenar olarak modellenebilir. Komşuluk listesi seyrek grafikte yaygındır:

    using Dugum = int;
    std::vector<std::vector<Dugum>> komsular;

BFS en az kenarlı yolu, ağırlıksız grafikte bulabilir. Dijkstra negatif olmayan ağırlıklarda en kısa yol içindir. Algoritmanın ön koşullarını bilmeden uygulamak doğru görünen yanlış sonuç üretir.

## Ölçüm

std::chrono ile süre ölçerken:

- Release derleme kullan.
- Veriyi her yaklaşım için aynı hazırla.
- Tek ölçüm yerine birçok tekrar ve dağılım kullan.
- I/O süresini algoritma süresinden ayır.
- Derleyicinin kullanılmayan sonucu kaldırmadığından emin ol.

## Sık yapılan hatalar

- İç içe iki döngünün her zaman O(n²) olduğunu sanmak; sınırlar önemlidir.
- unordered_map'in kötü hash veya saldırgan girdide daima O(1) olduğunu varsaymak.
- list seçimini “ortadan silme O(1)” diyerek yapmak; önce düğümü bulma ve cache maliyeti vardır.
- Ölçmeden mikro optimizasyon yapmak.
- Algoritma ön koşulunu test etmemek.

## Alıştırmalar

1. Aynı üyelik kontrolünü vector ve unordered_set ile farklı boyutlarda ölç.
2. Parantezlerin dengeli olup olmadığını stack ile doğrula.
3. Basit görev kuyruğunu queue ile kur.
4. Izgarada BFS ile başlangıçtan hedefe en kısa yolu bul.

Sonraki ders: [Thread, mutex, async ve atomic](20_THREAD_MUTEX_ASYNC_ATOMIC.md).
