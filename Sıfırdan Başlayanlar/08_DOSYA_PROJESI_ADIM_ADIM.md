# 08 — Dosyaya Kayıt Yapan Proje Adım Adım

Bu derste değişken, string, vector, struct, fonksiyon, döngü, if ve dosya işlemlerini tek projede birleştireceğiz.

## Hedef

Program kullanıcıdan görev alacak, listeleyecek ve program kapanmadan dosyaya kaydedecek.

## 1. Veri modeli

    struct Gorev {
        int id{};
        std::string baslik;
        bool tamamlandi{};
    };

Neden üç ayrı vector yerine tek struct vector'ü? Çünkü bir görevin id, başlık ve tamamlanma durumu birlikte hareket etmelidir.

## 2. Bellekte liste

    std::vector<Gorev> gorevler;

Program çalışırken görevler burada tutulur. Program kapanınca RAM temizleneceği için ayrıca dosyaya kaydetmek gerekir.

## 3. Ekleme fonksiyonu

    void gorevEkle(std::vector<Gorev>& gorevler, std::string baslik) {
        int yeniId = gorevler.empty() ? 1 : gorevler.back().id + 1;
        gorevler.push_back({yeniId, std::move(baslik), false});
    }

vector referansla alınır çünkü asıl liste değiştirilecek. Başlık sahipliği yeni göreve aktarılacağı için move kullanılmıştır; başlangıçta move satırını normal baslik ile de yazabilirsin.

## 4. Listeleme

    void listele(const std::vector<Gorev>& gorevler) {
        for (const auto& gorev : gorevler) {
            std::cout << gorev.id << " ["
                      << (gorev.tamamlandi ? 'X' : ' ')
                      << "] " << gorev.baslik << '\n';
        }
    }

const referans fonksiyonun listeyi değiştirmeyeceğini anlatır. ?: koşullu operatördür; koşula göre iki değerden birini seçer.

## 5. Dosyaya kaydetme

    void kaydet(const std::vector<Gorev>& gorevler) {
        std::ofstream dosya{"gorevler.txt"};
        if (!dosya) throw std::runtime_error{"Dosya acilamadi"};

        for (const auto& gorev : gorevler) {
            dosya << gorev.id << ' '
                  << gorev.tamamlandi << ' '
                  << std::quoted(gorev.baslik) << '\n';
        }
    }

quoted, içinde boşluk olan başlığı tırnaklı biçimde yazmayı kolaylaştırır. Bunun için iomanip gerekir.

## 6. Dosyadan yükleme

    std::vector<Gorev> yukle() {
        std::vector<Gorev> sonuc;
        std::ifstream dosya{"gorevler.txt"};
        if (!dosya) return sonuc;

        Gorev gorev;
        while (dosya >> gorev.id >> gorev.tamamlandi >> std::quoted(gorev.baslik)) {
            sonuc.push_back(gorev);
        }
        return sonuc;
    }

Dosya yoksa ilk çalıştırma kabul edilerek boş liste dönülür. Dosya var ama bozuksa nasıl davranılacağı gerçek projede açıkça belirlenmelidir.

## 7. Menü

while döngüsü programı açık tutar. switch seçilen işlemi çağırır. Her büyük işi ayrı fonksiyona bölmek main'i okunur tutar.

## Bu projede karışan konular

- struct ile model
- vector ile koleksiyon
- referans ve const
- string ve quoted
- if ile hata kontrolü
- while/switch menüsü
- fonksiyonlara ayırma
- fstream ile kalıcılık
- exception ile hata iletme

Tam çalışan benzer örnek, Projeler/01_Konsol_Not_Defteri klasöründedir.

