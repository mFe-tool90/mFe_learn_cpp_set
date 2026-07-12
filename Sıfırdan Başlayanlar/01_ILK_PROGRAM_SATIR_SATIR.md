# 01 — İlk C++ Programını Satır Satır Anlama

Önce şu programı yaz:

    #include <iostream>

    int main() {
        std::cout << "Merhaba dunya!\n";
        return 0;
    }

Şimdi hiçbir satırı “öyle gerekiyor” diyerek geçmeden inceleyelim.

## #include <iostream>

Programın ekrana yazı yazabilmesi için standart kütüphanedeki giriş/çıkış araçlarının bildirimlerine ihtiyacı vardır. iostream bu araçları sağlayan başlıktır. # işaretiyle başlayan include, derleme öncesi çalışan preprocessor tarafından ele alınır.

Bunu bir alet kutusunu çalışma masasına getirmek gibi düşünebilirsin. Çekiç kullanacaksan önce alet kutusundan erişilebilir hale getirirsin.

## int main()

İşletim sistemi programı başlattığında main fonksiyonuna girer. C++ programının başlangıç noktası budur. int, fonksiyonun sonunda işletim sistemine bir tam sayı döndüreceğini söyler.

Parantezler fonksiyonun parametrelerini içerir. Şimdilik boş olduğu için dışarıdan doğrudan parametre almıyoruz. Süslü parantezler fonksiyonun gövdesini sınırlar.

## std::cout

cout, “character output” olarak düşünülebilir ve standart çıktıya veri yollar. std, cout'un C++ standart kütüphanesine ait isim alanıdır. :: işareti “std isim alanının içindeki cout” anlamına gelir.

<< operatörü sağındaki veriyi çıktı akışına gönderir:

    std::cout << "Bir" << " " << "Iki" << '\n';

## Metin ve karakter

Çift tırnak içindeki ifade string literal, yani metindir:

    "Merhaba"

Tek tırnak tek bir karakter içindir:

    'A'

'\n' yeni satır karakteridir. Ekranda n harfi göstermez; imleci sonraki satıra geçirir.

## Noktalı virgül

Birçok C++ ifadesi ; ile biter. Türkçedeki nokta gibi bir talimatın tamamlandığını bildirir. Şu satır hatalıdır:

    std::cout << "Merhaba"

Derleyici genellikle bir sonraki satırı gösterse bile gerçek sorun önceki satırdaki eksik noktalı virgül olabilir.

## return 0

main fonksiyonunun 0 döndürmesi genellikle programın başarılı tamamlandığını bildirir. Sıfır dışı değerler hata veya özel bir çıkış durumunu gösterebilir.

## Yorum satırları

Yorumlar derlenmez, insanlara açıklama verir:

    // Tek satırlık yorum

    /* Birden
       fazla satır */

Yorum “kod ne yapıyor”u tekrar etmek yerine “neden böyle yapıldı”yı açıklarsa daha faydalıdır.

## Derleme sırasında ne olur?

1. Preprocessor include ve koşullu derleme komutlarını işler.
2. Compiler kaynak kodu kontrol edip nesne koduna çevirir.
3. Linker kullandığın kütüphane parçalarını birleştirir.
4. Çalıştırılabilir dosya oluşur.

Compiler error ile linker error aynı şey değildir. “expected ;” genellikle derleme, “unresolved external symbol” çoğunlukla bağlama aşaması sorunudur.

## Deneyler

1. Mesajı kendi adınla değiştir.
2. Üç ayrı cout satırı yaz.
3. \n karakterini kaldır ve sonucu gözle.
4. Bir noktalı virgülü kaldırıp hata mesajını oku.
5. return 0 yerine return 5 yaz; terminalde çıkış kodunu incele.

## Kaynak

Microsoft'un C++ konsol uygulaması eğitimi: https://learn.microsoft.com/cpp/get-started/tutorial-console-cpp

