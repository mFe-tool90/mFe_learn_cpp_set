# 17 — Dosyalar, filesystem ve Serialization

Program belleğindeki veri program kapanınca kaybolur. Dosyalar yapılandırma, kayıt ve rapor için kalıcılık sağlar. Dosya formatı yalnız yazma biçimi değil, gelecekte okuyabilme sözleşmesidir.

## Metin dosyası yazmak ve okumak

    #include <fstream>
    #include <string>

    void kaydet(const std::filesystem::path& yol,
                const std::vector<std::string>& satirlar)
    {
        std::ofstream dosya{yol};
        if (!dosya) {
            throw std::runtime_error("Dosya yazmak icin acilamadi");
        }

        for (const auto& satir : satirlar) {
            dosya << satir << '\n';
        }

        if (!dosya) {
            throw std::runtime_error("Dosya yazilirken hata olustu");
        }
    }

Dosyanın açılması kadar yazma sonrasındaki akış durumunu da kontrol et. Disk dolabilir veya bağlantılı depolama kesilebilir.

Okuma:

    std::ifstream dosya{yol};
    std::string satir;
    while (std::getline(dosya, satir)) {
        satiriIsle(satir);
    }
    if (!dosya.eof()) {
        throw std::runtime_error("Okuma tamamlanamadi");
    }

while (!dosya.eof()) kalıbı yanlıştır; EOF ancak başarısız okuma denemesinden sonra anlaşılır. Okuma işlemini doğrudan koşul yap.

## filesystem

    namespace fs = std::filesystem;

    if (fs::exists(yol) && fs::is_regular_file(yol)) {
        std::cout << fs::file_size(yol) << '\n';
    }

    for (const auto& girdi : fs::directory_iterator{klasor}) {
        std::cout << girdi.path().filename().string() << '\n';
    }

Yolları string birleştirmeyle değil path / parca operatörüyle kur. Kullanıcıdan alınan yolu güvenlik açısından hedef kök dışına çıkma, sembolik bağlantı ve izinler bakımından ayrıca değerlendir.

## Serialization tasarımı

Basit CSV öğreticidir ama virgül, tırnak ve yeni satır kaçış kuralları vardır. Kendi yarım parserını üretmeden format tanımı yap:

- Dosya sürümü nedir?
- Eksik veya bilinmeyen alan ne olacak?
- Sayısal biçim ve yerel ayar nasıl?
- Maksimum dosya ve alan uzunluğu nedir?
- Bozuk kayıt nasıl raporlanır?

İnsan tarafından düzenlenecek yapılandırmada JSON/TOML gibi formatlar ve olgun kütüphane düşünülebilir. Güvenilmeyen binary veriyi ham struct belleği olarak okuyup yazma; padding, endian, sürüm ve güvenlik sorunları çıkar.

## Güvenli kaydetme

Önemli dosyayı doğrudan ezmek yerine geçici dosyaya yazıp başarıyla kapandıktan sonra atomik değiştirme stratejisi değerlendir. Yedek ve sürüm göçü planı ekle. Kayıt yüklerken veriyi doğrulamadan oyun/iş nesnelerine uygulama.

## Sık yapılan hatalar

- Dosya açma ve yazma sonucunu kontrol etmemek.
- Sabit Windows ters eğik çizgileriyle çapraz platform yolu bozmak.
- eof döngüsüyle son satırı iki kez işlemek.
- Kullanıcı yoluyla klasör dışına yazmaya izin vermek.
- Sınıf belleğini doğrudan binary dump edip gelecekte okunacağını varsaymak.

## Alıştırmalar

1. Satır numarası ekleyen dosya kopyalama aracı yaz.
2. Bir klasörde uzantıya göre dosya sayan rapor üret.
3. Öğrenci verisini sürüm alanı bulunan metin biçiminde kaydet/yükle.
4. Bozuk üç kayıt örneği oluşturup anlaşılır hata raporları tasarla.

Sonraki ders: [CMake, Git, test ve kalite](18_CMAKE_GIT_TEST_KALITE.md).
