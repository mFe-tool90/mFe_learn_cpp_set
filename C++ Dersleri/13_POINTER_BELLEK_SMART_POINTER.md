# 13 — Pointer, Bellek ve Akıllı Pointerlar

Pointer bir nesnenin bellek adresini tutar. Pointer öğrenmenin asıl amacı adres ezberlemek değil; **nesne yaşamı, sahiplik ve geçersiz erişim** ilişkisini anlamaktır.

## Adres ve dereference

    int can{100};
    int* canAdresi = &can;

    std::cout << *canAdresi << '\n';
    *canAdresi -= 20;

&can nesnenin adresini, *canAdresi o adresteki nesneyi ifade eder. nullptr hiçbir nesneyi göstermeyen özel değerdir:

    void hasarVer(int* hedef)
    {
        if (hedef == nullptr) {
            return;
        }
        *hedef -= 10;
    }

Parametre boş olamıyorsa pointer yerine referans daha açık olabilir. Pointer, yokluk anlamlı olduğunda veya yeniden başka nesneyi gösterecekse uygundur.

## Stack ve dinamik depolama

Yerel nesneler kapsamdan çıkınca otomatik yok edilir:

    void f()
    {
        std::string ad{"Ada"};
    } // ad yok edilir

new ile dinamik oluşturulan nesne delete edilene kadar yaşar. Fakat ham new/delete, exception ve çoklu çıkış yollarında sızıntıya açıktır. Modern uygulama kodunda sahiplik için önce değer semantiği ve standart containerları, gerekiyorsa smart pointerları kullan:

    auto oyuncu = std::make_unique<Oyuncu>("Ada");

std::unique_ptr tek sahipliği temsil eder. Kopyalanamaz, taşınabilir. Kapsamdan çıkınca nesneyi otomatik yok eder.

## shared_ptr ne zaman?

std::shared_ptr ortak sahipliği referans sayımıyla yönetir:

    auto veri = std::make_shared<Veri>();
    auto digerSahip = veri;

Son shared_ptr yok olduğunda nesne silinir. Bu kolaylık bedelsiz değildir: sahiplik belirsizleşebilir, sayaç maliyeti vardır ve döngüler sızıntı yaratır. A ile B birbirini shared_ptr ile tutarsa sayaçlar sıfıra inmez. Sahip olmayan geri bağlantıda std::weak_ptr kullanılabilir.

Kural: Sahiplik gerçekten ortak değilse shared_ptr kullanma. Birçok API yalnız gözlemci pointer veya referans alabilir.

## Dangling pointer

    int* hatali()
    {
        int yerel{42};
        return &yerel;
    }

Fonksiyon bitince yerel nesne yoktur; dönen adres sarkar. Vector yeniden bellek ayırdığında eleman pointerları da sarkabilir. Pointerın null olmaması, hâlâ geçerli olduğu anlamına gelmez.

## Sahiplik sözlüğü

- Değer: Nesne doğrudan bu kapsamın parçasıdır.
- unique_ptr: Tek ve aktarılabilir sahip.
- shared_ptr: Gerçek ortak yaşam süresi.
- weak_ptr: shared_ptr nesnesini sahiplenmeden gözlem.
- T&: Boş olmayan, sahip olmayan geçici erişim.
- T*: Boş olabilen, çoğunlukla sahip olmayan erişim.

Ham pointer bazı düşük seviyeli API'lerde normaldir; sorun pointerın kendisi değil, sahipliğin belirsizliğidir.

## Sık yapılan hatalar

- Aynı ham adresi iki kez delete etmek.
- delete sonrası pointerı kullanmak.
- Dizi için new[] alıp delete kullanmak.
- Her nesneyi shared_ptr yapmak.
- this pointerından bağımsız shared_ptr üretip iki kontrol bloğu oluşturmak.

## Alıştırmalar

1. unique_ptr ile farklı Sekil nesnelerini vector içinde sakla.
2. unique_ptr sahipliğini bir fonksiyona std::move ile aktar ve eski pointerın durumunu incele.
3. Parent-child ilişkisinde shared_ptr döngüsünü kurmadan weak_ptr ile geri bağlantı tasarla.
4. [Envanter mini projesinde](KURS_HARITASI.md) pointer gerekip gerekmediğini yazılı olarak savun.

Sonraki ders: [Kopyalama, taşıma ve Rule of Zero](14_COPY_MOVE_RULE_OF_ZERO.md).
