# Proje 2 — Dosya İndeksleyici

Verilen klasörü recursive gezer, dosya sayısını ve toplam boyutu hesaplar, uzantı istatistiği çıkarır ve isme göre arama yapar.

## Derleme ve kullanım

    cmake -S . -B build
    cmake --build build --config Release
    .\build\Release\dosya_indeksleyici.exe "C:\ornek\klasor" rapor

İkinci argüman isteğe bağlı dosya adı aramasıdır.

## Geliştirme görevleri

1. Son değiştirilme tarihine göre filtre ekle.
2. Büyük dosyaları sırala.
3. Sonucu CSV/JSON olarak kaydet.
4. Sembolik bağlantı döngülerini araştır ve politika belirle.
5. Paralel hash hesaplayıp duplicate dosyaları bul.

