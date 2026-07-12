# Unreal Engine Terimleri Sözlüğü

Bu sözlük kısa başvuru içindir. Bir terimin “hangi durumda kullanıldığı” derslerdeki uygulamalarda gösterilir. Unreal sürekli geliştiği için tüm API isimlerini tek dosyada toplamak mümkün değildir; burada kurs boyunca karşılaşacağınız temel kavramlar bulunur.

## Proje ve Editor

**Engine:** Render, fizik, ses, girdi, ağ ve varlık yönetimi gibi çalışma sistemlerinin bütünü.

**Editor:** Engine'i kullanarak level, asset ve oyun sistemi oluşturduğunuz geliştirme uygulaması.

**Project:** `.uproject`, Source, Content ve Config gibi size ait dosyaların bütünü.

**Template:** Belirli türde projeye hızlı başlamak için örnek karakter, map ve ayar sağlayan başlangıç yapısı.

**Asset:** Content Browser'da yönetilen materyal, mesh, ses, Blueprint veya animasyon gibi kayıtlı içerik.

**Package:** Unreal'ın bir veya daha fazla nesneyi sakladığı veri kabı; `.uasset` ve `.umap` dosyaları paket örnekleridir.

**Level/Map:** Actor'ların yerleştirildiği oynanabilir dünya içeriği; dosya uzantısı `.umap`tir.

**Viewport:** Level'ı gördüğünüz ve düzenlediğiniz 3B/2B görünüm alanı.

**World Outliner:** Açık world/level içindeki Actor instance'larının hiyerarşik listesi.

**Details Panel:** Seçili nesnenin düzenlenebilir property'lerini gösteren panel.

**Content Browser/Drawer:** Proje asset'lerini oluşturma, arama, taşıma ve yönetme alanı.

**Transform:** Location, Rotation ve Scale birleşimi.

**Pivot:** Bir nesnenin döndürme ve ölçekleme referans noktası.

**Gizmo:** Viewport'ta Transform düzenlemek için kullanılan renkli eksen tutamaçları.

**PIE (Play In Editor):** Oyunu Editor içinde hızlı test etme modu.

**Standalone:** Oyunu ayrı pencere/süreç benzeri koşulda test etme modu; paketlenmiş build ile yine aynı değildir.

**Redirector:** Content Browser içinde taşınan/yeniden adlandırılan asset'in eski yolundan yeni yoluna geçici yönlendirme kaydı.

**Reference Viewer:** Asset'lerin birbirine olan referanslarını görselleştiren araç.

**World Partition:** Büyük dünyayı hücrelere bölüp gerekli bölümleri yüklemeye yardım eden sistem.

**One File Per Actor:** World Partition iş akışında Actor değişikliklerini ayrı dosyalara ayırarak ekip çakışmasını azaltan yapı.

## Nesne modeli ve programlama

**Class:** Nesnelerin veri ve davranış tarifidir.

**Instance:** Bir sınıftan üretilmiş somut nesnedir.

**UObject:** Reflection, serialization ve garbage collection destekli Unreal nesne tabanı.

**Actor:** World içine yerleştirilebilen veya spawn edilebilen nesne.

**Component:** Actor'a görsel, collision, ses veya davranış yeteneği ekleyen parça.

**Scene Component:** Transform hiyerarşisine katılabilen component.

**Root Component:** Actor'ın Transform hiyerarşisinin kökü.

**Pawn:** Controller tarafından possess edilebilen Actor.

**Character:** Capsule, Skeletal Mesh ve CharacterMovement sağlayan Pawn türü.

**Controller:** Pawn'ın karar veren tarafı; PlayerController veya AIController olabilir.

**Possess:** Controller'ın bir Pawn'ın kontrolünü alması.

**Spawn:** Runtime sırasında Actor instance'ı oluşturmak.

**Destroy:** Actor'ı world'den kaldırma isteği; ömür ve replication kuralları yine dikkate alınır.

**CDO (Class Default Object):** Bir Unreal sınıfının varsayılan property değerlerini taşıyan özel nesne.

**Reflection:** Sınıf/property/function bilgisinin Editor, Blueprint, serialization ve diğer Engine sistemlerince incelenebilmesi.

**Garbage Collection:** Artık erişilmeyen uygun UObject'ların bellekten temizlenmesi.

**Serialization:** Nesne durumunu kaydedilebilir/aktarılabilir veriye dönüştürme süreci.

**UHT (Unreal Header Tool):** Unreal makrolarını ve header metadata'sını işleyip generated kod üreten araç.

**UBT (Unreal Build Tool):** Unreal target ve modüllerinin nasıl derleneceğini yöneten build aracı.

**UAT (Unreal Automation Tool):** Build, cook, package ve otomasyon iş akışlarını çalıştıran araç seti.

**Module:** Kodun derleme ve yükleme sınırı; Runtime ve Editor gibi türleri olabilir.

**Plugin:** Etkinleştirilip kapatılabilen kod ve/veya içerik paketi; birden fazla modül içerebilir.

**Live Coding:** Çalışan Editor'de uygun C++ gövde değişikliklerini hızlı derleyip yükleyen sistem.

**Blueprint:** Node tabanlı görsel programlama sistemi ve bu sistemle oluşturulan sınıf asset'lerinin yaygın adı.

**Event Graph:** Blueprint runtime olay akışının yazıldığı grafik.

**Construction Script:** Actor oluşturulurken ve Editor'de bazı değişikliklerde çalışan kurulum grafiği.

**Function:** Parametre/dönüş değeri olabilen, anında tamamlanan yeniden kullanılabilir mantık birimi.

**Custom Event:** Event Graph akışını başlatan, latent işlem ve RPC özellikleri alabilen olay düğümü.

**Blueprint Interface:** Farklı sınıfların ortak mesaj sözleşmesini uygulamasını sağlayan yapı.

**Event Dispatcher/Delegate:** Yayıncının dinleyicileri doğrudan tanımadan değişim olayı yayınlaması.

**Cast:** Elinizdeki referansın belirli bir sınıf türü olup olmadığını çalışma anında kontrol etmek; nesne bulma yöntemi değildir.

**Hard Reference:** Hedef asset/sınıfı doğrudan bağımlılık zincirine alan referans.

**Soft Reference:** Hedefi yol/kimlik üzerinden işaretleyip gerektiğinde yüklemeye imkân veren referans.

**Data Asset:** Tasarım verilerini Unreal asset'i olarak saklayan UObject tabanlı veri varlığı.

**Data Table:** Aynı struct şemasındaki çok sayıda satırı tablo hâlinde saklayan asset.

## Gameplay Framework ve ağ

**GameMode:** Eşleşme kurallarını yöneten ve yalnız otoriter sunucuda bulunan sınıf.

**GameState:** Herkesin görmesi gereken ortak maç durumunun replicated taşıyıcısı.

**PlayerState:** Bir oyuncunun Pawn'dan bağımsız, ağda paylaşılacak maç bilgisi.

**GameInstance:** Uygulama ömrü boyunca yaşayan, level geçişlerinden etkilenmeyen yerel nesne.

**Subsystem:** Belirli bir Engine/GameInstance/World/LocalPlayer ömrüne bağlı servis genişletme deseni.

**Authority:** Bir Actor'ın oyun durumuna karar veren otoriter kopyası; çoğunlukla server.

**Client:** Sunucuya bağlanan ve yerel oyuncu girdisi/sunumu yapan süreç.

**Listen Server:** Bir oyuncunun da oynadığı sunucu süreci.

**Dedicated Server:** Görsel/yerel oyuncu olmadan yalnız otoriter simülasyon çalıştıran sunucu.

**Replication:** Server durumunun seçili client kopyalarına aktarılması.

**RPC:** Bir makineden diğer uygun makinedeki function çağrısını isteme mekanizması.

**RepNotify:** Replicated property client'ta güncellendiğinde bildirim function'ı çalıştırma deseni.

**Ownership:** Ağ bağlantısının hangi Actor zinciri üzerinden Server RPC gönderebileceğini etkileyen sahiplik ilişkisi.

**Relevancy:** Bir Actor güncellemesinin belirli client için gönderilmeye değer olup olmadığı.

**Dormancy:** Değişmeyen replicated Actor'ın ağ güncellemelerini geçici azaltma/durdurma hâli.

**Prediction:** Client'ın sunucu cevabını beklemeden yerel sonucu tahmin edip daha sonra uzlaştırması.

**Correction/Reconciliation:** Sunucu gerçeği ile client tahmini farklıysa yerel durumu düzeltme süreci.

## Girdi, fizik ve AI

**Input Action:** Oyuncunun “zıpla”, “hareket et”, “etkileş” gibi niyetini temsil eden Enhanced Input asset'i.

**Input Mapping Context:** Fiziksel tuş/eksenleri Input Action'lara bağlayan ve önceliklendirilebilen asset.

**Modifier:** Girdi değerini dead zone, negate veya swizzle gibi dönüşümden geçirir.

**Trigger:** Girdinin hangi koşulda Started/Triggered/Completed sayılacağını belirler.

**Collision Channel:** Nesne veya trace türlerini sınıflandıran kanal.

**Collision Response:** Belirli kanala Ignore, Overlap veya Block cevabı.

**Trace:** Bir çizgi/şekil boyunca collision sorgusu yapıp vurulan sonucu bulma işlemi.

**NavMesh:** AI agent'ın yürüyebileceği alanın navigasyon gösterimi.

**AIController:** AI Pawn'ın karar ve hareket komutlarını yöneten Controller.

**AI Perception:** Görme, işitme gibi algı olaylarını üreten sistem.

**Blackboard:** Behavior Tree'nin karar anahtarlarını saklayan bellek asset'i.

**Behavior Tree:** AI kararlarını selector, sequence, decorator, service ve task düğümleriyle düzenleyen ağaç.

**EQS:** Aday çevre noktalarını üretip test ve puanlamayla en uygun sonucu seçen Environment Query System.

## Görsel, animasyon, ses ve UI

**Static Mesh:** İskeletle deforme olmayan geometri asset'i.

**Skeletal Mesh:** Kemik iskeletiyle deforme olabilen geometri.

**Material:** Yüzeyin render ve ışık etkileşimini tanımlayan shader grafiği.

**Material Instance:** Parent material parametrelerini değiştiren, hızlı yeniden kullanım asset'i.

**Dynamic Material Instance:** Runtime sırasında parametreleri değiştirilebilen material instance.

**PBR:** Fiziksel temelli render yaklaşımı; base color, metallic ve roughness gibi tutarlı yüzey değerleri kullanır.

**Shader:** GPU'nun yüzey/ışık ve diğer render hesaplarını yapan programı.

**Lumen:** UE5'in dinamik global illumination ve reflection sistemi.

**Nanite:** Uygun mesh'ler için sanallaştırılmış geometri sistemi.

**Animation Blueprint:** Skeletal Mesh'in runtime final pozunu üreten özel Blueprint.

**Blend Space:** Hız/yön gibi parametrelere göre animasyon örneklerini karıştıran asset.

**State Machine:** Idle, Run, Jump gibi animasyon durumları ve geçişlerini düzenleyen grafik.

**Montage:** Saldırı veya reload gibi kontrollü animasyon akışlarını section/slot üzerinden oynatan asset.

**Anim Notify:** Animasyon zaman çizgisinde belirli anda olay/işaret üreten yapı.

**Root Motion:** Dünya hareketinin animasyonun root kemiğinden alınması yaklaşımı.

**IK Retargeter:** Animasyonu farklı iskelet/oranlara aktarmaya yardım eden UE5 aracı.

**Niagara:** Gerçek zamanlı parçacık ve görsel efekt sistemi.

**Sound Attenuation:** 3B sesin mesafe ve uzaysal yayılım davranışı.

**MetaSounds:** Node tabanlı, örnek hassasiyetinde programlanabilir ses sistemi.

**UMG:** Widget Blueprint tabanlı oyun kullanıcı arayüzü sistemi.

**Slate:** Unreal Editor ve düşük seviye runtime UI altyapısında kullanılan C++ UI framework'ü.

**Anchor:** UMG öğesinin farklı ekran boyutlarında bağlı kaldığı panel referansı.

**DPI Scaling:** UI'nin farklı çözünürlük/piksel yoğunluklarında okunabilir ölçekte sunulması.

## Build ve performans

**Development Editor:** Editor ile çalışan geliştirme hedefi/yapılandırması.

**Development Build:** Hata ayıklama ve geliştirme imkânları daha açık bağımsız oyun yapısı.

**Shipping Build:** Son kullanıcı dağıtımı için tanılama/konsol gibi özellikleri kısıtlanmış yapı.

**Cook:** Asset'leri hedef platformun runtime formatına dönüştürme işlemi.

**Stage:** Derlenmiş ve cook edilmiş çıktıları dağıtım klasöründe toplama işlemi.

**Package:** Oyunu çalıştırılabilir dağıtım yapısına dönüştürme süreci.

**Derived Data Cache (DDC):** Shader ve asset dönüşümleri gibi yeniden üretilebilir türetilmiş verilerin önbelleği.

**Profiling:** CPU, GPU, memory, ağ ve yükleme süresini ölçerek darboğaz arama işi.

**Unreal Insights:** Trace verisini kaydedip thread, memory, asset load, ağ ve UI gibi alanları inceleyen araç takımı.

**Game Thread:** Gameplay kodu ve birçok Engine işinin yürütüldüğü ana CPU thread'i.

**Render Thread:** Render komutlarını hazırlayan CPU thread'i.

**GPU Bound:** Kare süresini esas olarak GPU işinin sınırlaması.

**CPU Bound:** Kare süresini esas olarak CPU işinin sınırlaması.

**Draw Call:** CPU'nun GPU'ya belirli geometri/materyal durumunu çizmesi için gönderdiği komut grubu.

**Overdraw:** Aynı ekran pikselinin özellikle saydam katmanlarla birden fazla kez işlenmesi.

**LOD:** Uzaklığa/koşula göre daha düşük ayrıntılı temsil kullanarak maliyeti azaltma düzeyi.

**Culling:** Görünmeyen veya gereksiz nesneleri çizim/işleme dışında bırakma.

**Frame Budget:** Hedef FPS'e ulaşmak için bir karenin CPU/GPU'da kullanabileceği milisaniye sınırı.
