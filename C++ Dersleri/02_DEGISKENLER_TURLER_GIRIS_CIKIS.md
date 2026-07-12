# 02 — Değişkenler, Veri Türleri ve Giriş/Çıkış

## Temel fikir

Değişken, bellekte tuttuğun bir değere verdiğin anlamlı isimdir. Tür ise o değerin nasıl yorumlanacağını ve üzerinde hangi işlemlerin yapılabileceğini belirler.

Yaygın temel türler:

| Tür | Örnek | Amaç |
|---|---|---|
| int | 42 | Tam sayılar |
| double | 3.14 | Ondalıklı hesaplar |
| bool | true | Doğru/yanlış |
| char | 'A' | Tek karakter |
| std::string | "Ankara" | Metin |

Türlerin kesin byte boyutu platforma göre değişebilir. Sabit genişlik gerektiğinde cstdint başlığındaki std::int32_t gibi türler incelenmelidir.

## Değer oluşturmak ve kullanmak

    #include <iostream>
    #include <string>

    int main()
    {
        std::string ad;
        int yas = 0;

        std::cout << "Adin nedir? ";
        std::getline(std::cin, ad);

        std::cout << "Yasin kac? ";
        if (!(std::cin >> yas)) {
            std::cerr << "Yas bir tam sayi olmali.\n";
            return 1;
        }

        std::cout << "Merhaba " << ad
                  << ", gelecek yil " << yas + 1
                  << " yasinda olacaksin.\n";
    }

std::cin standart girdiden okur. std::cerr hata mesajları için ayrı bir çıktı akışıdır. Kullanıcı sayı yerine metin yazarsa okuma başarısız olur; örnek bu durumu kontrol eder.

## Başlatma neden önemlidir?

Yerel temel tür değişkenini başlatmadan okumak tanımsız davranıştır:

    int puan;              // henüz anlamlı değeri yok
    int can{100};          // önerilen süslü parantezli başlatma
    double oran{0.75};

Süslü parantezli başlatma, veri kaybına yol açan bazı daraltıcı dönüşümleri derleme aşamasında yakalar:

    int yanlis{3.9};       // derleme hatası: kesir kaybolacaktı

## Metin girişindeki tuzak

Önce operator >> ile sayı, ardından getline ile metin okursan tamponda kalan yeni satır getline tarafından boş metin olarak alınabilir. Çözüm, satır tabanlı giriş kullanmak veya geçişte std::ws ile boşluğu tüketmektir:

    std::getline(std::cin >> std::ws, ad);

Gerçek uygulamada kullanıcı girdisini metin olarak alıp ayrıca dönüştürmek daha kontrollü hata mesajları sağlayabilir.

## İsimlendirme

toplamFiyat veya toplam_fiyat gibi niyeti anlatan tutarlı isimler kullan. x kısa matematik formülünde anlaşılabilir; müşteri bakiyesinde değildir. Bir değişkeni kullanıldığı yere yakın oluşturmak, geçersiz durumda kalma süresini azaltır.

## Sık yapılan hatalar

- int ile 5 / 2 işleminin 2.5 vereceğini sanmak; iki operand da int ise sonuç 2 olur.
- Para değerini düşünmeden double ile modellemek; yuvarlama politikası gerekebilir.
- Kullanıcı girdisine koşulsuz güvenmek.
- Bir karakter için çift tırnak, metin için tek tırnak kullanmak.
- Başlatılmamış değeri ekrana yazdırmak.

## Alıştırmalar

1. Dikdörtgen genişliği ve yüksekliği alıp alan ve çevre hesapla.
2. Saniye olarak alınan süreyi saat, dakika, saniyeye çevir.
3. Celsius değerini Fahrenheit'a dönüştür; giriş hatasını kontrol et.
4. Ad, şehir ve meslek bilgisini tam satır olarak alıp tek cümlede birleştir.

Sonraki ders: [Operatörler, dönüşümler ve const](03_OPERATORLER_DONUSUMLER_CONST.md).
