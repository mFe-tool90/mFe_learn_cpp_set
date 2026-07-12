# 06 — Pointer ve Referans: Korkmadan Öğren

Pointer başlangıçta zor görünür çünkü değerin kendisi yerine bellekteki yerinden söz eder.

## Ev adresi benzetmesi

Bir evin içinde “42” yazdığını düşün. Evin kendisi değerdir. Sokağın adresi ise o eve nasıl ulaşacağını söyler. Pointer, bir nesnenin bellek adresini tutar.

    int sayi{42};
    int* adres{&sayi};

- sayi değerin kendisidir.
- &sayi sayının adresidir.
- int* tam sayı adresi tutabilen pointer türüdür.
- adres pointer değişkeninin adıdır.

## Dereference

Pointer'ın gösterdiği değere * ile erişilir:

    std::cout << *adres; // 42
    *adres = 100;        // sayi artık 100

Tanımda int* “pointer türü”, kullanımda *adres “gösterilen değere git” anlamındadır.

## nullptr

Pointer hiçbir nesneyi göstermeyebilir:

    int* adres{nullptr};

nullptr dereference edilmez:

    if (adres != nullptr) {
        std::cout << *adres;
    }

## Referans

Referans var olan değişkenin ikinci ismidir:

    int puan{50};
    int& takmaAd{puan};
    takmaAd += 10; // puan da 60 olur

Referans tanımlanırken bir nesneye bağlanmalı ve normal kullanımda başka nesneye yeniden bağlanmaz.

## Fonksiyonlarda değer ve referans

    void artirDegerle(int x) { ++x; }
    void artirReferansla(int& x) { ++x; }

İlk fonksiyon kopyayı artırır; çağıranın değeri değişmez. İkincisi asıl değişkeni artırır.

Sadece okuyacaksan büyük nesneyi const referansla al:

    void yazdir(const std::string& metin) {
        std::cout << metin;
    }

## Sahiplik nedir?

Bir dinamik nesneyi kimin yok edeceği belli olmalıdır. Modern C++'ta çıplak new/delete yazmak yerine çoğunlukla değer semantiği, vector ve unique_ptr kullanılır:

    auto oyuncu = std::make_unique<Oyuncu>();

unique_ptr nesnenin tek sahibidir. Scope bitince nesneyi otomatik yok eder. Microsoft'un modern C++ pointer rehberleri de ham pointer yerine sahiplik araçlarını ve standart kütüphane çözümlerini tercih etmeyi önerir.

## Dangling pointer

Pointer'ın gösterdiği nesne yok olursa pointer adres taşımaya devam edebilir ama adres artık geçerli nesne içermez:

    int* yanlis() {
        int yerel{5};
        return &yerel;
    }

Fonksiyon bitince yerel yok olur; dönen pointer dangling olur.

## Ne zaman ne kullanılır?

- Basit değer aktarımı: değer
- Var olan nesneyi değiştirme: T&
- Büyük nesneyi yalnız okuma: const T&
- Değer bulunmayabilir ve sahiplik yok: pointer veya optional/reference wrapper tasarımı
- Tek dinamik sahiplik: unique_ptr
- Gerçek ortak sahiplik: shared_ptr
- Ardışık dizi görünümü: span

## Kaynaklar

- Microsoft pointer açıklaması: https://learn.microsoft.com/cpp/cpp/pointers-cpp
- Microsoft akıllı pointer açıklaması: https://learn.microsoft.com/cpp/cpp/smart-pointers-modern-cpp

