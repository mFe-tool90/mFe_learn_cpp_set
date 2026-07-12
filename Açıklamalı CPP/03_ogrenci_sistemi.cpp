#include <algorithm>
#include <iostream>
#include <numeric>
#include <string>
#include <vector>

// Bir öğrenciye ait alanları tek türde topluyoruz.
struct Ogrenci {
    int numara{};
    std::string ad;
    std::vector<int> notlar;
};

// Listeyi değiştirmediğimiz için öğrenciyi const referansla alıyoruz.
double ortalama(const Ogrenci& ogrenci) {
    if (ogrenci.notlar.empty()) return 0.0;

    // accumulate bütün notları 0'dan başlayarak toplar.
    const int toplam = std::accumulate(
        ogrenci.notlar.begin(), ogrenci.notlar.end(), 0);

    // static_cast tam sayı bölmesi yerine ondalıklı bölme sağlar.
    return static_cast<double>(toplam) / ogrenci.notlar.size();
}

void listele(const std::vector<Ogrenci>& ogrenciler) {
    for (const Ogrenci& ogrenci : ogrenciler) {
        std::cout << ogrenci.numara << " - " << ogrenci.ad
                  << " - Ortalama: " << ortalama(ogrenci) << '\n';
    }
}

// Bulunursa vector içindeki öğrencinin adresini, bulunmazsa nullptr döndürür.
Ogrenci* bul(std::vector<Ogrenci>& ogrenciler, int numara) {
    for (Ogrenci& ogrenci : ogrenciler) {
        if (ogrenci.numara == numara) return &ogrenci;
    }
    return nullptr;
}

int main() {
    std::vector<Ogrenci> ogrenciler{
        {102, "Mert", {60, 75, 80}},
        {101, "Zeynep", {95, 90, 100}},
        {103, "Deniz", {45, 55, 50}}
    };

    std::cout << "Numaraya gore siralanmadan once:\n";
    listele(ogrenciler);

    std::ranges::sort(ogrenciler, {}, &Ogrenci::numara);
    std::cout << "\nSiralandiktan sonra:\n";
    listele(ogrenciler);

    if (Ogrenci* bulunan = bul(ogrenciler, 102)) {
        bulunan->notlar.push_back(100);
        std::cout << "\nMert'in yeni ortalamasi: " << ortalama(*bulunan) << '\n';
    }
}

