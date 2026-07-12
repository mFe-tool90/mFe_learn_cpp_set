# 00 — Buradan Başla: Hiç Kod Yazmamış Biri İçin

Bu bölümde senden bilgisayar uzmanı olman beklenmiyor. “Değişken”, “derleyici”, “terminal” ve “fonksiyon” kelimelerini bilmiyor olabilirsin. Hepsini adım adım öğreneceğiz.

## Programlama nedir?

Programlama, bilgisayara yapılacak işi kesin ve sıralı talimatlarla anlatmaktır. Bir insana “çayı hazırla” diyebilirsin; insan eksik adımları tahmin eder. Bilgisayar ise suyun nereden geleceğini, ne kadar ısıtılacağını ve ne zaman duracağını bilmez. Programcı belirsiz bir isteği küçük ve kesin adımlara böler.

Örneğin “iki sayının büyüğünü söyle” görevi:

1. Birinci sayıyı al.
2. İkinci sayıyı al.
3. Birinci sayı ikinci sayıdan büyükse birinciyi göster.
4. İkinci büyükse ikinciyi göster.
5. Eşitlerse eşit olduklarını söyle.

Bu düşünme biçimine algoritmik düşünme denir.

## Kod, program ve uygulama farkı

- Kaynak kod: Senin yazdığın, insanların okuyabildiği metin.
- Derleyici: C++ kaynak kodunu bilgisayarın çalıştırabileceği makine koduna çeviren araç.
- Program: Derleme sonunda oluşan çalıştırılabilir dosya.
- Uygulama: Kullanıcıya bir iş sunan program veya programlar bütünü.
- Proje: Kod dosyaları, ayarlar, görseller, testler ve dokümanların tamamı.

C++ dosyaları çoğunlukla .cpp uzantılıdır. Başlık dosyaları .h veya .hpp olabilir. Windows'ta derleme sonunda genellikle .exe oluşur.

## IDE nedir?

IDE, kod yazma, derleme ve hata ayıklama araçlarını aynı yerde sunan programdır. Visual Studio bir IDE'dir. Visual Studio Code ise daha hafif bir editördür ve C++ derleyicisini ayrıca yapılandırman gerekir. Yeni başlayan biri için Windows'ta Visual Studio Community daha kolaydır.

## İlk kurulum kontrolü

Visual Studio Installer'ı aç. “Desktop development with C++ / C++ ile masaüstü geliştirme” seçili olmalı. Visual Studio'yu açınca:

1. Create a new project seç.
2. Dil filtresinden C++ seç.
3. Console App şablonunu seç.
4. Proje adına IlkProgram yaz.
5. Create düğmesine bas.
6. Ctrl+F5 ile çalıştır.

Console App, siyah terminal penceresinde çalışan programdır. Grafik arayüzden önce konsol programı öğrenmek, dilin temelini daha net görmeni sağlar.

## Bir ders nasıl çalışılmalı?

Her örnekte şu dört turu yap:

1. Oku: Kodun ne yapacağını tahmin et.
2. Yaz: Kodu kopyalamadan kendin yaz.
3. Çalıştır: Sonucu gözlemle.
4. Değiştir: Sayıları, koşulu veya mesajı değiştirip yeniden çalıştır.

Sadece video izlemek veya kodu kopyalamak öğrenmiş olmak değildir. Parmaklarınla yazman, hata yapman ve hatayı düzeltmen gerekir.

## Hata yapmak normaldir

Derleyici hatası “sen bu işi yapamazsın” demek değildir. Derleyici, yazdığın talimatın hangi kısmını anlayamadığını söyler. Profesyonel programcılar da her gün hata mesajı görür. Aradaki fark, hatayı sistemli okumayı öğrenmiş olmalarıdır.

## İlk hafta planı

- Gün 1: Kurulum ve ilk program
- Gün 2: Değişkenler ve kullanıcıdan veri alma
- Gün 3: if/else kararları
- Gün 4: for ve while döngüleri
- Gün 5: Fonksiyonlar
- Gün 6: Sayı tahmin mini projesi
- Gün 7: Tekrar, eksik tamamlama ve kodu açıklama

## Kendini sınama

Şunları kendi cümlenle cevaplayamıyorsan bu dosyayı bir kez daha oku:

1. Kaynak kod nedir?
2. Derleyici ne yapar?
3. .cpp ve .exe arasındaki fark nedir?
4. IDE neden kullanılır?
5. Bir programlama problemini küçük adımlara bölmek ne demektir?

## Kaynak

Microsoft'un Visual Studio ile C++ başlangıç sayfası: https://learn.microsoft.com/cpp/get-started/

