# 09 — Hata Ayıklama, Hata Yönetimi ve Exception

Hata ayıklama rastgele satır değiştirmek değil, bir hipotezi kanıtlarla sınamaktır. Önce beklenen ve gerçek davranışı yaz, sorunu tekrarlanabilir hale getir, sonra en küçük hatalı bölgeyi bul.

## Üç hata sınıfı

1. Derleme hatası: Sözdizimi veya tür kuralları bozulmuştur.
2. Çalışma zamanı hatası: Program çalışırken geçersiz erişim, exception veya kaynak sorunu yaşar.
3. Mantık hatası: Program çalışır ama yanlış sonuç verir.

Derleyicinin ilk hata mesajından başla. Sonraki onlarca mesaj ilk hatanın devamı olabilir.

## Debugger ile yöntem

- Breakpoint koy: Program o satırdan önce dursun.
- Step over: Fonksiyona girmeden satırı çalıştır.
- Step into: Çağrılan fonksiyonun içine gir.
- Call stack: Buraya hangi çağrı zinciriyle geldin?
- Watch: Kritik değişken hangi turda beklenmedik oluyor?

Hata “burada patladı” ile “burada doğdu” aynı yer olmayabilir. Geçersiz pointer daha önce üretilip daha sonra kullanılabilir.

## assert ve sözleşmeler

    #include <cassert>

    double ortalama(const std::vector<int>& degerler)
    {
        assert(!degerler.empty());
        // ...
    }

assert programcı hatası sayılan ve normal çalışmada daima doğru olması gereken iç varsayımlar içindir. Release derlemede kapatılabilir. Kullanıcının yanlış girişi için assert kullanma; girdiyi doğrula ve anlaşılır hata üret.

## Exception ne zaman?

Exception, çağrının normal sonucunu üretemediğini üst katmana bildirir:

    double kok(double x)
    {
        if (x < 0.0) {
            throw std::domain_error("Negatif sayinin gercek karekoku yok");
        }
        return std::sqrt(x);
    }

    try {
        std::cout << kok(girdi);
    } catch (const std::exception& hata) {
        std::cerr << hata.what() << '\n';
    }

Exception'ı const referansla yakalamak kopyalamayı ve slicing'i önler. Her fonksiyonda yakalayıp aynı exception'ı anlamsızca tekrar atma; hatayı çözebilen veya kullanıcıya çevirebilen sınırda yakala.

Beklenen ve sık başarısızlıklar için std::optional, hata kodu veya C++23 std::expected daha uygun olabilir. Örneğin arama sonucunun bulunmaması çoğu sistemde olağan durumdur.

## Kaynaklar ve stack unwinding

Exception sırasında yerel nesnelerin destructorları çalışır. Dosya, kilit ve bellek gibi kaynakları RAII nesnesine bağlamak bu yüzden önemlidir. Ham new aldıktan sonra arada exception oluşursa delete'e ulaşılamayabilir; vector ve smart pointer bunu engeller.

## Sık yapılan hatalar

- catch (...) ile hatayı sessizce yutmak.
- Exception'ı akış kontrolü için her döngü turunda kullanmak.
- Log'a bağlam koymadan yalnız “hata oldu” yazmak.
- Debugger açmadan yüzlerce cout eklemek ve sonra temizlememek.
- Undefined behavior bulunan programa yalnız try-catch ekleyerek düzeleceğini sanmak.

## Alıştırmalar

1. Boş liste ortalamasını optional ile ifade et.
2. Hatalı dosya yolunu exception ve hata kodu yaklaşımıyla ayrı ayrı modelle.
3. Bilerek sınır dışı erişim oluştur, debugger ve mümkünse AddressSanitizer ile incele.
4. Bir hata raporu şablonu yaz: ortam, adımlar, beklenen, gerçek, en küçük örnek.

Sonraki ders: [struct, enum ve tip tasarımı](10_STRUCT_ENUM_TIP_TASARIMI.md).
