# C++ Terimleri Sözlüğü

## A–D

- ABI: Derlenmiş parçaların ikili düzeyde nasıl konuştuğunu belirleyen kurallar; isim biçimleme, çağrı düzeni ve veri yerleşimi gibi konuları içerir.
- Abstract class: En az bir pure virtual fonksiyonu bulunan, doğrudan nesnesi oluşturulamayan sınıf.
- Address: Bir bellek konumunu tanımlayan değer.
- Algorithm: Bir problemi sonlu ve açık adımlarla çözme yöntemi; STL'de sort ve find gibi hazır fonksiyonlar da bu adla anılır.
- Allocation: Bir nesne veya veri için bellek ayırma işlemi.
- Argument: Fonksiyon çağrılırken parametreye gönderilen gerçek değer.
- Array: Sabit sayıda aynı tür elemanı ardışık tutan yapı.
- Assertion: Programcı varsayımını geliştirme sırasında kontrol eden ifade; kullanıcı girdisi doğrulaması değildir.
- Atomic: Diğer thread'lerin yarım göremediği, veri yarışı oluşturmadan yapılan tekil işlem modeli.
- Auto: Türün initializer'dan çıkarılmasını isteyen anahtar kelime.
- Binary: İkili; 0 ve 1 tabanı veya metin olmayan dosya biçimi bağlamında kullanılır.
- Bit: Bilginin 0/1 değerli en küçük birimi.
- Buffer: Veri aktarımı sırasında geçici depolama alanı.
- Build: Kaynak kodu ve varlıkları çalışabilir ürüne dönüştüren süreç.
- Cache: Pahalı erişimi azaltmak için verinin daha hızlı yerde geçici tutulması.
- Cast: Bir değeri başka tür olarak dönüştürme veya yorumlama işlemi.
- Class: Veri ve davranışı kurallı bir tür altında birleştiren yapı.
- Compiler: Kaynak kodu nesne/makine koduna çevirip dil kurallarını kontrol eden araç.
- Compile-time: Program çalışmadan, derleme sırasında gerçekleşen aşama.
- Concept: Template parametresinin karşılaması gereken koşulu adlandıran C++20 özelliği.
- const: Bir isim üzerinden değişikliğe izin verilmediğini anlatan niteleyici.
- constexpr: Değer veya fonksiyonun uygun koşullarda derleme zamanında değerlendirilebilmesini sağlar.
- Constructor: Nesne kurulurken çalışan özel üye fonksiyon.
- Container: Bir grup nesneyi saklayan vector, map ve set gibi standart kütüphane türü.
- Copy: Bir nesnenin değerinden bağımsız yeni nesne oluşturma işlemi.
- Coroutine: Çalışması askıya alınıp devam ettirilebilen fonksiyon altyapısı.
- Data race: Thread'lerin aynı belleğe senkronizasyonsuz eriştiği ve en az birinin yazdığı tanımsız davranış durumu.
- Deadlock: Thread'lerin birbirinin bırakacağı kaynağı sonsuza dek beklemesi.
- Declaration: Bir ismin ve türün varlığını derleyiciye bildirme.
- Definition: Bir varlığın gerçek gövdesini veya depolamasını sağlayan tanım.
- Dependency: Bir bileşenin çalışmak için ihtiyaç duyduğu başka bileşen.
- Dereference: Pointer'ın gösterdiği nesneye * veya -> ile erişme.
- Destructor: Nesne ömrü biterken kaynak temizliği yapan özel üye fonksiyon.
- Dynamic allocation: Çalışma zamanında serbest depolama alanından bellek alma.

## E–L

- Encapsulation: Veriyi ve kurallarını kontrollü bir arayüz arkasında birleştirme.
- Enum class: İsimli seçenek kümesini tür güvenli biçimde tanımlar.
- Exception: Normal akışı kesip hata bilgisini çağrı zincirinde yukarı taşıyan mekanizma.
- Expression: Değer üreten veya yan etki yapan sözdizimsel ifade.
- Forward declaration: Tam tanımı vermeden bir tür/fonksiyonun varlığını bildirme.
- Function: İsimlendirilmiş, parametre alabilen ve değer döndürebilen kod parçası.
- Function overload: Aynı isimde farklı parametre listelerine sahip fonksiyonlar.
- Generic programming: Algoritmayı belirli tür yerine gereksinimlere göre yazma yaklaşımı.
- Header: Bildirim ve template tanımlarının paylaşımında kullanılan başlık dosyası.
- Heap/free store: Dinamik ömürlü nesneler için kullanılan bellek alanı modeli.
- Include guard: Header'ın aynı translation unit'e birden çok kez eklenmesini engeller.
- Inheritance: Bir türün başka türün arayüz/davranışını devralması.
- Inline: ODR ve fonksiyon tanım paylaşımı kurallarıyla ilişkili anahtar kelime; “kesin hızlı çalışır” demek değildir.
- Instance/object: Bir class veya türden oluşturulmuş gerçek nesne.
- Iterator: Bir container veya aralık içinde konumu ve ilerlemeyi temsil eden nesne.
- Lambda: İsimsiz, yerinde tanımlanan çağrılabilir nesne sözdizimi.
- Library: Yeniden kullanılabilir kod, başlık ve derlenmiş bileşen koleksiyonu.
- Lifetime: Bir nesnenin oluşturulup kullanılabilir olduğu zaman aralığı.
- Linker: Nesne dosyaları ve kütüphaneleri birleştirip executable/library oluşturan araç.
- Lvalue: Kimliği ve adreslenebilir kalıcı konumu olan ifade kategorisinin temel türü.

## M–R

- Macro: Preprocessor tarafından metinsel olarak genişletilen tanım; tür güvenliği taşımaz.
- Memory leak: Ayrılan kaynağa erişim kaybolduğu halde kaynağın serbest bırakılmaması.
- Module: C++ ve Unreal bağlamında ayrı anlamları olan derleme/organizasyon birimi.
- Move: Kaynağın kopyalanması yerine sahipliğinin başka nesneye aktarılması.
- Mutex: Paylaşılan veriye aynı anda erişimi sınırlayan kilit.
- Namespace: İsimleri gruplandırıp çakışmayı azaltan kapsam.
- nullptr: Hiçbir nesneyi göstermeyen pointer değerinin tür güvenli yazımı.
- Object file: Derleyicinin ürettiği, linker'ın birleştirdiği ara ikili dosya.
- ODR: One Definition Rule; tanımların program genelinde izin verilen sayısını düzenler.
- Operator overload: Kullanıcı türü için operatör davranışını tanımlama.
- Ownership: Bir kaynağı kimin yaşamda tutup kimin serbest bırakacağı sorumluluğu.
- Parameter: Fonksiyon tanımındaki giriş değişkeni.
- Pointer: Bir nesnenin adresini tutabilen, null olabilen değişken.
- Polymorphism: Aynı arayüz üzerinden farklı somut davranışların çalışması.
- Preprocessor: Derleme öncesi include, macro ve koşullu derlemeyi işler.
- RAII: Kaynak ömrünü bir nesnenin ömrüne bağlayan C++ yaklaşımı.
- Reference: Var olan nesnenin takma adı; fonksiyon parametresinde kopyasız erişim için sık kullanılır.
- Reflection: Tür/özellik bilgisinin runtime veya araçlar tarafından incelenmesi; standart C++ ve Unreal uygulaması farklıdır.
- Runtime: Programın çalıştığı dönem.
- Rvalue: Geçici veya taşınmaya uygun değer kategorileriyle ilişkili ifade.

## S–Z

- Scope: Bir ismin görülebildiği kaynak kod bölgesi.
- Serialization: Nesne durumunu dosya/ağ için veri biçimine dönüştürme.
- Smart pointer: Sahiplik ve temizliği RAII ile yöneten unique_ptr/shared_ptr türleri.
- Stack: Fonksiyon çağrıları ve otomatik ömürlü yerel nesnelerle ilişkilendirilen bellek modeli; veri yapısı olarak LIFO anlamı da vardır.
- Standard library: Dil ile birlikte tanımlanan container, algoritma, I/O ve yardımcı araçlar bütünü.
- Statement: Bir işlem veya kontrol akışı birimi.
- Static analysis: Programı çalıştırmadan olası hataları kod üzerinden inceleme.
- Struct: Varsayılan erişimi public olan class benzeri kullanıcı tanımlı tür; basit veri modellerinde yaygındır.
- Template: Tür veya değer parametreleriyle generic kod üretme mekanizması.
- Thread: Bir süreç içindeki bağımsız yürütme akışı.
- Translation unit: Bir cpp dosyası ve include edilen içeriklerin preprocessing sonrası bütünü.
- Type: Değerin anlamını, işlemlerini ve temsilini belirleyen sınıflandırma.
- Undefined behavior: Standardın sonucu için hiçbir garanti vermediği durum.
- Unit test: Küçük bir kod biriminin davranışını otomatik doğrulayan test.
- Value semantics: Nesnenin bağımsız değer gibi kopyalanıp taşınabilmesi yaklaşımı.
- Vector: Dinamik boyutlu, ardışık depolamalı standart container.
- Virtual function: Türetilmiş sınıf davranışının taban arayüz üzerinden seçilmesini sağlayan fonksiyon.
- Warning: Derleyicinin olası hata veya şüpheli kod bildirimi; susturulmadan kök nedeni incelenmelidir.

