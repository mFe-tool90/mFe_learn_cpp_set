# 03 — if, Döngü ve Fonksiyonları Birlikte Öğrenme

Bu üç konu ayrı ayrı öğrenilir ama gerçek programlarda birlikte kullanılır:

- if karar verir.
- Döngü bir işi tekrarlar.
- Fonksiyon bir işi isimlendirip tekrar kullanılabilir hale getirir.

## if ile karar

    if (yas >= 18) {
        std::cout << "Yetiskin\n";
    } else {
        std::cout << "18 yasindan kucuk\n";
    }

Parantez içi true ise ilk blok, false ise else bloğu çalışır.

Karşılaştırmalar:

- == eşit mi?
- != eşit değil mi?
- < ve > küçük/büyük mü?
- <= ve >= küçük-eşit/büyük-eşit mi?
- && iki koşul da doğru mu?
- || koşullardan en az biri doğru mu?
- ! sonucu tersine çevirir

En sık hata = ile == işaretlerini karıştırmaktır.

## while ile tekrar

    int sayac{1};
    while (sayac <= 5) {
        std::cout << sayac << '\n';
        ++sayac;
    }

sayac artırılmazsa koşul hep doğru kalabilir ve sonsuz döngü oluşur.

## for ile sayılı tekrar

    for (int i{0}; i < 5; ++i) {
        std::cout << i << '\n';
    }

for satırında başlangıç, devam koşulu ve her tur sonundaki değişiklik birlikte görülür.

## Fonksiyonla işi isimlendirme

    bool ciftMi(int sayi) {
        return sayi % 2 == 0;
    }

    int main() {
        for (int i{1}; i <= 10; ++i) {
            if (ciftMi(i)) {
                std::cout << i << " cifttir\n";
            }
        }
    }

Bu örnekte üç konu karıştı:

1. for, 1'den 10'a kadar tekrar ediyor.
2. ciftMi fonksiyonu her sayıyı kontrol ediyor.
3. if yalnız true dönen sayıları yazdırıyor.

## Parametre ve dönüş değeri

ciftMi(int sayi) içindeki sayi parametredir; fonksiyonun aldığı girdidir. bool ise dönüş türüdür. return ile true veya false döner.

Fonksiyon void ise değer döndürmek zorunda değildir:

    void cizgiCiz(int uzunluk) {
        for (int i{0}; i < uzunluk; ++i) std::cout << '-';
        std::cout << '\n';
    }

## Menü örüntüsü

Birçok konsol programı şu yapıyı kullanır:

    bool devam{true};
    while (devam) {
        // Menüyü göster
        // Seçimi oku
        // if veya switch ile işlem yap
        // 0 seçildiyse devam = false yap
    }

Burada while programı açık tutar, if/switch seçimi işler, fonksiyonlar menü işlemlerini temiz tutar.

## Mini proje: Not ortalaması

1. Kullanıcıdan kaç not gireceğini al.
2. for döngüsüyle notları oku.
3. Her notun 0–100 aralığında olduğunu if ile kontrol et.
4. Toplamı tut.
5. Ortalama fonksiyonuyla sonucu hesapla.
6. HarfNotu fonksiyonuyla sonucu A–F aralığına çevir.

Bu projede değişken, girdi, if, for ve fonksiyon aynı anda kullanılır.

## Alıştırmalar

1. 1–100 arasındaki 3'e bölünen sayıları yazdır.
2. Kullanıcı doğru PIN'i girene kadar en fazla üç kez sor.
3. Bir sayının asal olup olmadığını fonksiyonla kontrol et.
4. Menü tabanlı dört işlem programı yaz.
5. Hatalı menü seçiminde yeniden soran döngü oluştur.

