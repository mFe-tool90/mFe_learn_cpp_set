# 12 — Kalıtım, Çok Biçimlilik ve Composition

Kalıtım, bir türün başka bir türün yerine gerçekten kullanılabildiği “bir ...dır” ilişkisini modelleyebilir. Composition ise bir nesnenin başka nesneleri içermesi, yani “bir ...a sahiptir” ilişkisidir. Çoğu kod paylaşımı ihtiyacında composition daha esnek başlangıçtır.

## Runtime polymorphism

    class Sekil {
    public:
        virtual ~Sekil() = default;
        [[nodiscard]] virtual double alan() const = 0;
    };

    class Daire final : public Sekil {
    public:
        explicit Daire(double r) : yaricap_{r} {}

        double alan() const override
        {
            return 3.141592653589793 * yaricap_ * yaricap_;
        }

    private:
        double yaricap_;
    };

    double toplamAlan(const std::vector<std::unique_ptr<Sekil>>& sekiller)
    {
        double toplam{};
        for (const auto& sekil : sekiller) {
            toplam += sekil->alan();
        }
        return toplam;
    }

Pure virtual fonksiyon, taban sınıfı soyut yapar. override, imzanın gerçekten tabandaki fonksiyonu ezdiğini derleyiciye kontrol ettirir. Polymorphic tabanın destructorı virtual olmalıdır; aksi halde taban pointer üzerinden silme tanımsız davranış doğurabilir.

## Slicing

Türetilmiş nesneyi değer olarak taban değişkene kopyalamak ek kısmı keser:

    Daire d{2.0};
    Sekil s = d; // Sekil soyutsa zaten derlenmez; somut tabanda slicing olurdu

Polymorphic nesneleri referans veya smart pointer üzerinden kullan. Container içinde değer polymorphism gerekiyorsa std::variant veya özel value-semantics tasarımı değerlendirilebilir.

## Composition örneği

Bir araba motor “değildir”; motora “sahiptir”:

    class Motor {
    public:
        void calistir();
    };

    class Araba {
    public:
        explicit Araba(Motor motor) : motor_{std::move(motor)} {}
        void calistir() { motor_.calistir(); }
    private:
        Motor motor_;
    };

Motor arayüzünü constructor ile vermek testte sahte uygulama kullanmayı kolaylaştırır. Derin kalıtım ağacı yerine küçük bileşenleri birleştirmek değişimi yerelleştirir.

## Liskov düşüncesi

Türetilmiş tür, tabanın beklediği sözleşmeyi bozmamalıdır. Taban “alan her zaman negatif değildir” diyorsa türetilmiş sınıf negatif döndürmemeli. Türetilmiş fonksiyon tabanın kabul ettiği girdileri keyfî olarak reddederse yerine geçebilirlik bozulur.

## Runtime mı variant mı?

Tür kümesi sonradan eklentilerle genişleyecek ve ortak arayüz baskınsa virtual yaklaşım uygundur. Tür kümesi kapalı, yapılacak işlemler sık değişiyorsa std::variant ve std::visit değer semantiğiyle iyi seçenek olabilir. Tek doğru yoktur; değişim eksenini seçersin.

## Sık yapılan hatalar

- Yalnız kod tekrarını azaltmak için public inheritance kullanmak.
- Taban destructorını virtual yapmamak.
- override yazmayıp küçük imza hatasıyla yeni fonksiyon oluşturmak.
- Constructor içinde virtual çağrının türetilmiş davranacağını sanmak.
- Devasa “BaseManager” hiyerarşisi kurmak.

## Alıştırmalar

1. Dikdörtgen ve daireyi Sekil arayüzü altında topla.
2. Aynı örneği std::variant ile kurup iki yaklaşımı karşılaştır.
3. Oyun karakterini kalıtım yerine Can, Hareket ve Envanter bileşenleriyle modelle.
4. Bir ödeme arayüzüne test sahte nesnesi enjekte et.

Sonraki ders: [Pointer, bellek ve smart pointer](13_POINTER_BELLEK_SMART_POINTER.md).
