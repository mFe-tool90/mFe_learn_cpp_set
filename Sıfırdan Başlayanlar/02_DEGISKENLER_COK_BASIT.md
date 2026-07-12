# 02 — Değişkenleri Çok Basit Anlatım

## Değişken nedir?

Değişken, program çalışırken bir değeri saklayan isimli alandır. Üzerinde “yas” etiketi olan bir kutunun içinde 18 sayısı olduğunu düşün:

    int yas = 18;

int kutunun yalnız tam sayı saklayacağını, yas kutunun adını, 18 başlangıç değerini anlatır.

## Temel türler

    int adet = 5;              // Tam sayı
    double fiyat = 19.95;      // Ondalıklı sayı
    char seviye = 'A';         // Tek karakter
    bool girisYapildi = true;  // Doğru veya yanlış
    std::string ad = "Ayse";   // Metin

string kullanmak için string başlığını eklemek iyi alışkanlıktır:

    #include <string>

## Neden tür var?

Bilgisayar bellekteki bitlerin sayı mı, karakter mi, adres mi olduğunu kendiliğinden bilemez. Tür; belleğin nasıl yorumlanacağını, hangi işlemlere izin verildiğini ve yaklaşık ne kadar yer gerekeceğini belirler.

    int sayi = 10;
    sayi = sayi + 5; // artık 15

    std::string metin = "10";
    metin = metin + "5"; // artık "105"

Aynı görünen 10 değeri sayıda ve metinde farklı davranır.

## Güvenli başlatma

Modern C++'ta süslü parantez kullanabilirsin:

    int yas{18};
    double oran{0.5};

Bu biçim bazı yanlış daraltma dönüşümlerini derleme sırasında yakalar:

    int sonuc{3.8}; // hata: ondalık bilgi kaybolacaktı

## Değeri değiştirmek

    int puan{10};
    puan = 20;
    puan += 5;  // 25
    puan -= 2;  // 23
    ++puan;     // 24

= işareti matematikteki eşitlikten çok “sağdaki değeri soldaki kutuya koy” anlamına gelir. Karşılaştırma için == kullanılır.

## const

Değişmemesi gereken değeri const yap:

    const double kdvOrani{0.20};

Sonradan kdvOrani = 0.10 yazarsan derleyici engeller. Bu, yanlışlıkla değişikliği önler ve niyeti açıklar.

## Kullanıcıdan veri almak

    int yas{};
    std::cout << "Yasin: ";
    std::cin >> yas;
    std::cout << "Girdigin yas: " << yas << '\n';

cin kullanıcının klavyeden yazdığı veriyi okur. Kullanıcı sayı yerine “abc” yazarsa okuma başarısız olur. İleride cin.fail kontrolünü ekleyeceğiz.

Boşluk içeren ad için getline kullan:

    std::string tamAd;
    std::getline(std::cin, tamAd);

cin >> ile getline art arda kullanıldığında girişte kalan yeni satır karakteri sorun çıkarabilir. std::getline(std::cin >> std::ws, tamAd) baştaki boşlukları temizleyebilir; fakat hangi boşlukları korumak istediğini düşün.

## Aritmetik

    int a{7};
    int b{2};
    std::cout << a + b; // 9
    std::cout << a - b; // 5
    std::cout << a * b; // 14
    std::cout << a / b; // 3, çünkü ikisi de int
    std::cout << a % b; // 1, bölümden kalan

Ondalıklı sonuç için en az bir taraf double olmalı:

    double sonuc = static_cast<double>(a) / b;

## Küçük proje: Dikdörtgen

Kullanıcıdan genişlik ve yükseklik al. Alanı ve çevreyi hesapla. Negatif değer girilirse şimdilik uyarı göster. Sonraki derste programın hesaplamayı durdurmasını sağlayacağız.

## Alıştırmalar

1. TL fiyat ve adet alıp toplamı hesapla.
2. Doğum yılı alıp yaklaşık yaşı hesapla.
3. Saniyeyi dakika ve kalan saniyeye ayır.
4. İki değişkenin değerini std::swap ile değiştir.
5. int bölme ile double bölme farkını ekrana yazdır.

