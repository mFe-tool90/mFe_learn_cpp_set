#include <iostream>
#include <memory>
#include <string>
#include <vector>

class Oyuncu {
public:
    explicit Oyuncu(std::string ad) : ad_{std::move(ad)} {
        std::cout << ad_ << " olusturuldu.\n";
    }

    ~Oyuncu() {
        std::cout << ad_ << " yok edildi.\n";
    }

    const std::string& ad() const noexcept { return ad_; }
    void puanEkle(int miktar) { puan_ += miktar; }
    int puan() const noexcept { return puan_; }

private:
    std::string ad_;
    int puan_{};
};

// Referans sayesinde asıl oyuncunun puanı değişir.
void gorevTamamla(Oyuncu& oyuncu) {
    oyuncu.puanEkle(100);
}

int main() {
    // unique_ptr dinamik oluşturulan oyuncunun tek sahibidir.
    auto oyuncu = std::make_unique<Oyuncu>("Ada");

    // Pointer gibi -> ile üye fonksiyona erişilir.
    gorevTamamla(*oyuncu);
    std::cout << oyuncu->ad() << " puan: " << oyuncu->puan() << '\n';

    // Birden fazla unique_ptr vector içinde tutulabilir.
    std::vector<std::unique_ptr<Oyuncu>> takim;
    takim.push_back(std::move(oyuncu));
    takim.push_back(std::make_unique<Oyuncu>("Bora"));

    // oyuncu taşındığı için artık boştur.
    if (!oyuncu) std::cout << "Sahiplik takima tasindi.\n";

    for (const auto& uye : takim) {
        std::cout << "Takim uyesi: " << uye->ad() << '\n';
    }

    // main bitince vector ve içindeki unique_ptr'lar yok edilir.
    // unique_ptr destructor'ları Oyuncu nesnelerini otomatik temizler.
}

