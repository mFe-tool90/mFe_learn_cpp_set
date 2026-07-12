# 11 — Sınıflar, Nesneler ve RAII

Class, veri ile o verinin kurallarını koruyan davranışları bir araya getirir. Erişim denetimi sayesinde nesnenin geçersiz duruma sokulmasını zorlaştırırsın.

## Geçerli durum kuran sınıf

    class BankaHesabi {
    public:
        explicit BankaHesabi(std::int64_t ilkKurus)
            : bakiyeKurus_{ilkKurus}
        {
            if (ilkKurus < 0) {
                throw std::invalid_argument("Ilk bakiye negatif olamaz");
            }
        }

        void yatir(std::int64_t kurus)
        {
            if (kurus <= 0) {
                throw std::invalid_argument("Miktar pozitif olmali");
            }
            bakiyeKurus_ += kurus;
        }

        bool cek(std::int64_t kurus)
        {
            if (kurus <= 0 || kurus > bakiyeKurus_) {
                return false;
            }
            bakiyeKurus_ -= kurus;
            return true;
        }

        [[nodiscard]] std::int64_t bakiye() const
        {
            return bakiyeKurus_;
        }

    private:
        std::int64_t bakiyeKurus_{};
    };

Constructor nesneyi geçerli başlangıç durumuna getirir. explicit, tek parametreli constructorın istemsiz tür dönüşümü olarak kullanılmasını önler. const üye fonksiyon nesnenin gözlenebilir durumunu değiştirmeyeceğine söz verir. [[nodiscard]], önemli dönüş değerinin unutulmasına karşı uyarı isteğidir.

## Encapsulation yalnız private demek değildir

Amaç alanları saklamak değil, invariantı tek noktadan korumaktır. Her private alan için koşulsuz setter eklemek kapsüllemeyi boşa çıkarır:

    hesap.setBakiye(-500); // iş kuralı çöktü

Bunun yerine yatir ve cek gibi alan dilini kullanan işlemler sun.

## RAII: kaynak yaşamını nesne yaşamına bağlamak

Resource Acquisition Is Initialization yaklaşımında kaynak constructor sırasında edinilir, destructor sırasında bırakılır. std::fstream dosyayı, std::lock_guard kilidi, std::vector belleği bu biçimde yönetir.

    void raporOku(const std::filesystem::path& yol)
    {
        std::ifstream dosya{yol};
        if (!dosya) {
            throw std::runtime_error("Dosya acilamadi");
        }
        // Fonksiyon hangi yoldan biterse bitsin dosya kapanır.
    }

Destructorı elle çağırmazsın. Nesne kapsamdan çıktığında otomatik çalışır. Bu, erken return ve exception yollarında kaynak sızıntısını önler.

## Başlık ve kaynak ayrımı

Class bildirimi .hpp dosyasına, uzun üye fonksiyon tanımları .cpp dosyasına alınabilir. Başlık gerekli include guard veya pragma once içermelidir. Üye başlangıç listesi, constructor gövdesindeki atamadan önce alanları doğrudan kurar.

## Sık yapılan hatalar

- Constructorın nesneyi yarı geçerli bırakması.
- Her alanı public yapmak veya mekanik getter/setter üretmek.
- Destructor içinde exception fırlatmak.
- Üye başlangıç sırasının listede değil, sınıftaki bildirim sırasında olduğunu bilmemek.
- Sahiplik gerekmeyen sınıfa ham pointer destructorı yazmak.

## Alıştırmalar

1. Kapasite sınırı olan Sepet sınıfı oluştur.
2. Sicaklik sınıfında mutlak sıfır altını engelle.
3. Bir ScopeTimer RAII sınıfı yaz; constructor zamanı alsın, destructor süreyi yazsın.
4. BankaHesabi için para çekme ve hatalı yatırma test senaryoları yaz.

Sonraki ders: [Kalıtım, polymorphism ve composition](12_KALITIM_POLIMORFIZM_COMPOSITION.md).
