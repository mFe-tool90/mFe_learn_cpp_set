# 04 — Koşullar ve Karar Verme

Programın farklı durumlarda farklı davranmasını if, else if, else ve switch ile kurarsın. İyi bir koşul ağacı yalnız doğru sonucu vermez; sınırların ne olduğunu da okuyucuya belli eder.

## if zinciri

    #include <iostream>

    int main()
    {
        int notu{};
        std::cout << "Not (0-100): ";

        if (!(std::cin >> notu) || notu < 0 || notu > 100) {
            std::cerr << "Gecersiz not.\n";
            return 1;
        }

        if (notu >= 85) {
            std::cout << "Pekiyi\n";
        } else if (notu >= 70) {
            std::cout << "Iyi\n";
        } else if (notu >= 50) {
            std::cout << "Gecti\n";
        } else {
            std::cout << "Kaldi\n";
        }
    }

Koşullar yukarıdan aşağı değerlendirilir ve ilk doğru dal çalışır. Bu nedenle notu >= 50 dalını en başa koyarsan 90 alan kişi de oraya girer. Sınırları küçük bir tabloyla önceden yazmak mantık hatasını azaltır.

## Erken dönüş ile girintiyi azaltmak

Geçersiz durumları başta bitirmek, ana akışı düz tutar:

    double bol(double sayi, double bolen)
    {
        if (bolen == 0.0) {
            throw std::invalid_argument("Bolen sifir olamaz");
        }
        return sayi / bolen;
    }

Her hatayı exception yapmak zorunda değilsin; burada önemli fikir, geçersiz ön koşulu işin başında denetlemektir.

## switch ne zaman?

Tek bir integral veya enum değerine göre sabit seçenekler varsa switch okunaklıdır:

    enum class Komut { baslat = 1, ayarlar = 2, cikis = 3 };

    switch (komut) {
        case Komut::baslat:
            oyunuBaslat();
            break;
        case Komut::ayarlar:
            ayarlariAc();
            break;
        case Komut::cikis:
            break;
    }

break unutulursa akış sonraki case'e düşer. Bilinçli düşüşte C++17 [[fallthrough]] niteliği kullanılabilir. enum class, rastgele sayılar yerine isimlendirilmiş durumlar sunar.

## Bool ifadeyi sade tut

    if (aktif == true)   // gereksiz karşılaştırma
    if (aktif)           // doğrudan ve açık

Olumsuz koşullar üst üste geldiğinde De Morgan kuralları kafa karıştırabilir. Anlamlı ara değişkenler kullan:

    const bool erisimVar = girisYapmis && yetkili;
    if (!erisimVar) { ... }

## Sık yapılan hatalar

- Aralıkta uç değerlerden birini unutmak.
- Bağımsız olması gereken iki if yerine yanlışlıkla else if kullanmak.
- Süslü parantezi tek satırda kaldırıp sonradan ikinci satır eklemek.
- Kayan noktalı değeri doğrudan eşitlikle dallandırmak.
- Kullanıcıdan gelen menü sayısını enum'a çevirip geçerliliğini kontrol etmemek.

## Alıştırmalar

1. Yaş ve öğrenci durumuna göre bilet fiyatı hesapla.
2. Üç sayının en büyüğünü bul; eşitlikleri de ele al.
3. Yılın artık yıl olup olmadığını kurallarıyla hesapla.
4. enum class kullanan dört seçenekli hesap makinesi menüsü yap.

Sonraki ders: [Döngüler ve kontrollü tekrar](05_DONGULER_VE_KONTROLLU_TEKRAR.md).
