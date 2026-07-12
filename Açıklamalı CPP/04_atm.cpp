#include <iostream>
#include <limits>
#include <stdexcept>
#include <vector>

class Hesap {
public:
    explicit Hesap(double ilkBakiye) : bakiye_{ilkBakiye} {
        if (ilkBakiye < 0) throw std::invalid_argument{"Bakiye negatif olamaz"};
    }

    bool paraYatir(double miktar) {
        if (miktar <= 0) return false;
        bakiye_ += miktar;
        gecmis_.push_back(miktar);
        return true;
    }

    bool paraCek(double miktar) {
        if (miktar <= 0 || miktar > bakiye_) return false;
        bakiye_ -= miktar;
        gecmis_.push_back(-miktar);
        return true;
    }

    double bakiye() const noexcept { return bakiye_; }

    void gecmisYazdir() const {
        for (double islem : gecmis_) {
            std::cout << (islem >= 0 ? "Yatirma: " : "Cekme: ") << islem << '\n';
        }
    }

private:
    double bakiye_{};
    std::vector<double> gecmis_;
};

int sayiOku(const char* mesaj) {
    for (;;) {
        std::cout << mesaj;
        int deger{};
        if (std::cin >> deger) return deger;
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Lutfen tam sayi gir.\n";
    }
}

double miktarOku() {
    std::cout << "Miktar: ";
    double miktar{};
    if (!(std::cin >> miktar)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return -1;
    }
    return miktar;
}

int main() {
    Hesap hesap{1000.0};
    bool devam{true};

    while (devam) {
        std::cout << "\n1 Bakiye | 2 Yatir | 3 Cek | 4 Gecmis | 0 Cikis\n";
        switch (sayiOku("Secim: ")) {
        case 1:
            std::cout << "Bakiye: " << hesap.bakiye() << '\n';
            break;
        case 2:
            if (!hesap.paraYatir(miktarOku())) std::cout << "Gecersiz miktar.\n";
            break;
        case 3:
            if (!hesap.paraCek(miktarOku())) std::cout << "Miktar gecersiz veya bakiye yetersiz.\n";
            break;
        case 4:
            hesap.gecmisYazdir();
            break;
        case 0:
            devam = false;
            break;
        default:
            std::cout << "Gecersiz secim.\n";
        }
    }
}

