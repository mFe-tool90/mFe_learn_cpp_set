# 01 — Derleyici, Kaynak Kod ve İlk Program

## Öğreneceklerin

Bir C++ programının metin dosyasından çalışan uygulamaya nasıl dönüştüğünü, main fonksiyonunun görevini ve ilk derleme hatalarını okumayı öğreneceksin.

## Kod nasıl programa dönüşür?

Sen dosyaya insanın okuyabileceği C++ cümleleri yazarsın. Bu dosyaya **kaynak kod** denir ve genellikle .cpp uzantılıdır. Derleyici kaynak kodu denetler ve makinenin çalıştırabileceği nesne koduna çevirir. Linker, programının parçalarını ve kullandığın kütüphaneleri birleştirerek çalıştırılabilir dosyayı oluşturur.

Basitleştirilmiş akış:

    kaynak.cpp -> ön işleme -> derleme -> nesne dosyası -> linkleme -> program

Derleme hatası, programın henüz başlamadığı anlamına gelir. Çalışma zamanı hatası ise program başladıktan sonra ortaya çıkar. Mantık hatasında program çalışır ama yanlış sonuç üretir.

## İlk program

    #include <iostream>

    int main()
    {
        std::cout << "Merhaba, C++!\n";
        return 0;
    }

- include satırı, standart giriş/çıkış araçlarının bildirimlerini görünür yapar.
- main, işletim sisteminin programı başlattığı giriş noktasıdır.
- std::cout standart çıktıya, çoğunlukla terminale yazar.
- \n yeni satıra geçer.
- return 0 işletim sistemine programın başarıyla bittiğini bildirir.

Noktalı virgül C++ cümlesinin bittiğini belirtir. Süslü parantezler bir kod bloğunun sınırlarını çizer. Büyük-küçük harf önemlidir; main ile Main aynı isim değildir.

## İlk deney

Metni değiştirip iki satır yaz:

    std::cout << "Adim: Ada\n";
    std::cout << "Bugun C++ ogreniyorum.\n";

Sonra ikinci satırın noktalı virgülünü kaldır ve derle. Derleyici çoğu zaman hatayı fark ettiği yeri gösterir; gerçek sebep bir önceki satırda olabilir. Bu yüzden hata satırının çevresini de oku.

## Sık yapılan hatalar

- Dosyayı .txt olarak kaydetmek.
- Düz tırnak yerine kelime işlemcinin eğik tırnaklarını kullanmak.
- Bir hata mesajını okumadan rastgele kod değiştirmek.
- Derleme ve çalıştırmayı aynı şey sanmak; eski exe, yeni kod derlenemese bile hâlâ çalışabilir.
- using namespace std satırını zorunlu sanmak. Küçük örneklerde görünse de std:: öneki ismin nereden geldiğini açıklar.

## Alıştırmalar

1. Adını, hedefini ve bugünün tarihini üç ayrı satırda yazdır.
2. return değerini 5 yap. Programı terminalden çalıştırıp çıkış kodunu araştır.
3. Bilerek eksik tırnak, eksik parantez ve yanlış cout yaz; üç hata mesajını not et.
4. Derleme sürecini kendi cümlenle dört adımda anlat.

## Sonraki adım

[02 — Değişkenler, türler ve giriş/çıkış](02_DEGISKENLER_TURLER_GIRIS_CIKIS.md) dersinde program yalnız konuşmayacak; bilgiyi bellekte tutup kullanıcıdan veri alacak.
