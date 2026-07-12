# 14 — Kopyalama, Taşıma ve Rule of Zero

C++ nesneleri değer olarak kopyalayabilir veya kaynaklarını başka nesneye taşıyabilir. Bu davranışlar doğru tasarlanmadığında iki kez silme, sızıntı ve beklenmedik maliyet doğar.

## Kopya ve taşıma

    std::string a{"uzun bir metin"};
    std::string b = a;              // b bağımsız kopya
    std::string c = std::move(a);   // kaynak c'ye aktarılabilir

std::move kendi başına veri taşımaz; ifadeyi taşınabilir olarak işaretler. Gerçek işi hedef türün move constructor veya move assignment işlevi yapar. Taşınmış nesne geçerli ama içeriği belirtilmemiş durumda kalır; yeniden değer atayabilir veya yok edebilirsin, eski içeriğine güvenme.

## Özel üye fonksiyonlar

Derleyici uygun olduğunda şunları üretebilir:

- Default constructor
- Destructor
- Copy constructor
- Copy assignment
- Move constructor
- Move assignment

Bir sınıf ham kaynağı doğrudan yönetiyorsa bunların bir kısmını özel yazmak diğerlerini de düşünmeyi gerektirir; buna Rule of Five denir. Fakat daha iyi hedef Rule of Zero'dur: Kaynağı vector, string, unique_ptr gibi doğru RAII üyelerine ver ve bu beş işlevin hiçbirini elle yazma.

    class Belge {
    public:
        Belge(std::string baslik, std::vector<std::string> satirlar)
            : baslik_{std::move(baslik)},
              satirlar_{std::move(satirlar)}
        {}

    private:
        std::string baslik_;
        std::vector<std::string> satirlar_;
    };

Belge'nin üyeleri kendi kopyalama ve taşımalarını doğru yönetir.

## Kopyalamayı yasaklamak

Kaynak tek sahipli olmalıysa kopyayı açıkça silebilirsin:

    class Baglanti {
    public:
        Baglanti(const Baglanti&) = delete;
        Baglanti& operator=(const Baglanti&) = delete;

        Baglanti(Baglanti&&) noexcept = default;
        Baglanti& operator=(Baglanti&&) noexcept = default;
    };

Move işleminin noexcept olması, vector gibi containerların yeniden yerleşimde güvenle taşımayı seçmesine yardım eder.

## Değer kategorilerine kısa bakış

İsimli ve kalıcı nesne çoğunlukla lvalue, geçici sonuç rvalue olarak düşünülür. T&& her zaman “rvalue reference” gibi davranmaz; template tür çıkarımında forwarding reference olabilir. Bu ileri ayrıntıyı ezberlemek yerine önce sahipliğin neden taşındığını anla.

## Return value

Yerel nesneyi değerle döndürmek genellikle verimlidir:

    std::vector<int> uret()
    {
        std::vector<int> sonuc{1, 2, 3};
        return sonuc;
    }

Derleyici kopyayı kaldırabilir (copy elision) veya taşıma kullanabilir. std::move(sonuc) yazmak bazı dönüş optimizasyonlarını engelleyebileceği için çoğunlukla gereksizdir.

## Sık yapılan hatalar

- Her yerde std::move kullanınca programın hızlanacağını sanmak.
- Taşınmış nesnenin eski değerini okumak.
- Ham pointer üyesini yüzeysel kopyalayıp iki sahip üretmek.
- Destructor yazınca move üretiminin etkilenebileceğini unutmak.
- const nesneyi taşımaya çalışmak; taşıma çoğunlukla kaynağı değiştirmelidir.

## Alıştırmalar

1. string ve vector üyeli sınıfın kopya ve taşıma davranışlarını log ile gözle.
2. unique_ptr üyeli sınıfın neden kopyalanmadığını açıkla.
3. Kopyalanamayan ama taşınabilen DosyaSahibi arayüzü tasarla.
4. Ham dinamik dizi yöneten eski sınıfı vector kullanarak Rule of Zero'ya geçir.

Sonraki ders: [Template, generic programlama ve concepts](15_TEMPLATE_CONCEPTS_GENERIC.md).
