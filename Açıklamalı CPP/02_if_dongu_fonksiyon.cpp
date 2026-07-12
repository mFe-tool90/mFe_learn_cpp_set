#include <iostream>

// Bu fonksiyon aldığı sayının çift olup olmadığını bool olarak döndürür.
bool ciftMi(int sayi) {
    // Bir sayı 2'ye bölündüğünde kalan 0 ise çifttir.
    return sayi % 2 == 0;
}

// Başlangıç ve bitiş arasındaki çift sayıların toplamını hesaplar.
int ciftleriTopla(int baslangic, int bitis) {
    int toplam{0};

    // i, başlangıçtan bitişe kadar birer artar.
    for (int i{baslangic}; i <= bitis; ++i) {
        // Her turda ciftMi fonksiyonu çağrılır.
        if (ciftMi(i)) {
            toplam += i;
        }
    }

    return toplam;
}

int main() {
    int son{0};
    std::cout << "1'den kaca kadar bakalim? ";

    if (!(std::cin >> son) || son < 1) {
        std::cerr << "Pozitif bir tam sayi girmelisin.\n";
        return 1;
    }

    std::cout << "Cift sayilar: ";
    for (int sayi{1}; sayi <= son; ++sayi) {
        if (ciftMi(sayi)) {
            std::cout << sayi << ' ';
        }
    }

    std::cout << "\nToplam: " << ciftleriTopla(1, son) << '\n';
}

