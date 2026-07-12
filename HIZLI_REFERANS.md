# C++ Hızlı Referans

## Güvenli varsayılanlar

- Standard: C++20 veya araçlar uygunsa C++23
- Koleksiyon: std::vector
- Metin: std::string; salt okunur geçici görünüm: std::string_view
- Sahiplik: değer semantiği veya std::unique_ptr
- Null: nullptr
- Dönüşüm: adlandırılmış cast
- Sabit: const/constexpr
- Döngü: range-for veya standard algoritma
- Kaynak yönetimi: RAII
- Build: target tabanlı CMake
- Uyarı: MSVC /W4 veya GCC/Clang -Wall -Wextra -Wpedantic

## Kod kontrolü

- Tüm değişkenler başlatıldı mı?
- Sınırlar kontrol edildi mi?
- Sahiplik belli mi?
- Referans/pointer gösterdiği nesneden uzun yaşıyor mu?
- Hata durumu kayboluyor mu?
- Exception halinde kaynak sızıyor mu?
- Thread'ler aynı veriye yarışmalı erişiyor mu?
- Girdi boyutları sınırlı mı?
- Testte sınır ve bozuk girdi var mı?
- İsimler ne yaptığını anlatıyor mu?

## Codex'e sorulabilecek incelemeler

- Bu kodda undefined behavior ihtimali var mı?
- Sahiplik ve nesne ömürlerini şemalaştır.
- Bu fonksiyon için sınır testleri yaz.
- CMake hedef bağımlılıklarını düzelt.
- Derleyici uyarısını bastırmadan kök nedenini çöz.
- Güvenilmeyen girdiye karşı güvenlik incelemesi yap.
- Bu tasarımı daha küçük bileşenlere ayır ama gereksiz soyutlama ekleme.

