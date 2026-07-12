# 03 — Operatörler, Tür Dönüşümleri ve const

## Operatör bir davranışı anlatır

Aritmetik operatörler +, -, *, / ve %; karşılaştırmalar ==, !=, <, <=, >, >=; mantıksal operatörler ise &&, || ve ! biçimindedir. Atama için tek eşittir, karşılaştırma için çift eşittir kullanılır.

    int urunSayisi{3};
    double birimFiyat{24.50};
    double araToplam = urunSayisi * birimFiyat;
    bool ücretsizKargo = araToplam >= 100.0;

&& iki koşul da doğruysa, || en az biri doğruysa sonuç verir. Bu operatörler kısa devre yapar:

    if (bolen != 0 && sayi / bolen > 2) {
        // bolen sıfırsa ikinci ifade hiç çalışmaz
    }

Bu, yalnız performans özelliği değil; geçersiz işlemi engelleyen bir güvenlik aracıdır.

## Tam sayı bölmesi ve kalan

    int dakika{125};
    int saat = dakika / 60;       // 2
    int kalan = dakika % 60;      // 5

Ondalıklı sonuç istiyorsan operandlardan en az biri kayan noktalı olmalı:

    double ortalama = static_cast<double>(toplam) / adet;

static_cast, dönüşüm niyetini görünür yapar. C biçimi (int)deger yazımı farklı dönüşüm türlerini gizleyebildiği için modern C++ kodunda tercih edilmez.

## const ile söz vermek

Değer oluşturulduktan sonra değişmemeliyse const yaz:

    const double kdvOrani{0.20};
    const double toplam = araToplam * (1.0 + kdvOrani);

const, okuyucuya niyet anlatır ve yanlışlıkla değişikliği derleyiciye yakalatır. Derleme zamanında gerçekten sabit değerlendirilebilen durumlarda constexpr daha güçlüdür:

    constexpr int haftadakiGun{7};
    constexpr int gunlukSaat{24};
    constexpr int haftalikSaat = haftadakiGun * gunlukSaat;

## Artırma ve birleşik atama

sayac += 2 ifadesi sayac = sayac + 2 ile aynı amacı daha açık söyler. ++sayac bir artırır. Karmaşık ifadelerde artırma operatörünü başka işlemlerin içine gömmek okunabilirliği düşürür; ayrı satır kullan.

## Önceliğe güvenme

    double sonuc = (a + b) * c;

Parantez yalnız derleyiciye değil insana da sırayı anlatır. Özellikle bit işlemleri, karşılaştırma ve mantık operatörleri karıştığında açık parantez kullan.

## Sık yapılan hatalar

- if (puan = 100) yazarak karşılaştırma yerine atama yapmak.
- İşaretsiz sayıda sıfırdan bir çıkınca negatif beklemek; unsigned değer sarabilir.
- Kayan noktalı sayıları doğrudan == ile karşılaştırmak.
- Büyük int çarpımını sonuç double değişkenine atanacağı için güvenli sanmak; çarpma önce int olarak taşabilir.
- Dönüşümü hatayı saklamak için kullanmak.

## Mini örnek: indirim

    double fiyat{240.0};
    int adet{3};
    const bool topluAlim = adet >= 3;
    const double oran = topluAlim ? 0.10 : 0.0;
    const double sonuc = fiyat * adet * (1.0 - oran);

Ternary operatörü koşul ? doğru_değer : yanlış_değer biçimindedir. Kısa değer seçimi için uygundur; uzun iş akışını içine doldurma.

## Alıştırmalar

1. Üç sınav notunun ağırlıklı ortalamasını hesapla.
2. Bir sayının çift olup olmadığını % ile bul.
3. Sepet toplamına göre indirim ve ücretsiz kargo hesapla.
4. Büyük çarpım örneğinde std::int64_t kullanarak taşma riskini azalt.

Sonraki ders: [Koşullar ve karar verme](04_KOSULLAR_VE_KARAR_VERME.md).
