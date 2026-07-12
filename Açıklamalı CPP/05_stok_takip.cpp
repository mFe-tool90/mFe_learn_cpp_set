#include <cstdint>
#include <iostream>
#include <string>
#include <unordered_map>

struct Urun {
    int kod{};
    std::string ad;
    std::int64_t fiyatKurus{};
    int stok{};
};

class Stok {
public:
    bool ekle(Urun urun) {
        if (urun.kod <= 0 || urun.ad.empty() || urun.fiyatKurus < 0 || urun.stok < 0) {
            return false;
        }

        // emplace hem iterator hem eklenip eklenmediğini döndürür.
        const auto [iterator, eklendi] = urunler_.emplace(urun.kod, std::move(urun));
        (void)iterator; // Bu örnekte iterator kullanılmıyor.
        return eklendi;
    }

    bool sat(int kod, int adet) {
        auto iterator = urunler_.find(kod);
        if (iterator == urunler_.end() || adet <= 0 || iterator->second.stok < adet) {
            return false;
        }
        iterator->second.stok -= adet;
        return true;
    }

    void listele() const {
        for (const auto& [kod, urun] : urunler_) {
            std::cout << kod << " | " << urun.ad << " | "
                      << urun.fiyatKurus / 100.0 << " TL | stok: " << urun.stok << '\n';
        }
    }

private:
    std::unordered_map<int, Urun> urunler_;
};

int main() {
    Stok stok;
    stok.ekle({1001, "Klavye", 125'000, 10});
    stok.ekle({1002, "Fare", 75'000, 20});
    stok.ekle({1003, "Monitor", 850'000, 5});

    if (!stok.sat(1001, 2)) {
        std::cout << "Satis yapilamadi.\n";
    }

    stok.listele();
}

