// Ekrana yazı yazabilmek ve kullanıcıdan veri alabilmek için iostream.
#include <iostream>

// Metin tutan std::string türü için string başlığı.
#include <string>

// Program işletim sistemi tarafından buradan başlatılır.
int main() {
    // string türünde, adı "Misafir" olan bir değişken oluşturuyoruz.
    std::string ad{"Misafir"};

    // int yalnız tam sayı tutar. {} değişkeni güvenli biçimde başlatır.
    int yas{0};

    // Kullanıcıya ne girmesi gerektiğini söylüyoruz.
    std::cout << "Adin nedir? ";

    // getline boşluk içeren adı da tamamen okur.
    std::getline(std::cin, ad);

    std::cout << "Yasin kac? ";

    // >> operatörü klavyeden gelen değeri yas değişkenine aktarır.
    if (!(std::cin >> yas)) {
        // Kullanıcı sayı girmediyse hata akışına mesaj yazıp 1 ile çıkıyoruz.
        std::cerr << "Yas bir sayi olmali.\n";
        return 1;
    }

    // if karar verir. Koşul doğruysa ilk, yanlışsa else bloğu çalışır.
    if (yas >= 18) {
        std::cout << "Merhaba " << ad << ", yetiskinsin.\n";
    } else {
        std::cout << "Merhaba " << ad << ", 18 yasindan kucuksun.\n";
    }

    // Sıfır, programın başarıyla tamamlandığını bildirir.
    return 0;
}

