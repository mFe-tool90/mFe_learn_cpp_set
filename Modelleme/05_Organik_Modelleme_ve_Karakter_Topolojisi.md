# 05 — Organik Modelleme ve Karakter Topolojisi

Organik modelleme; insan, hayvan, yaratık, bitki ve yumuşak biçimli nesneleri üretmeyi kapsar. Hard-surface modellemede düzlem ve mekanik birleşimler öne çıkarken organik modellemede hacim geçişi, anatomi, siluet ve deformasyon önemlidir. Karakterin yalnızca nötr pozda güzel görünmesi yetmez; omuzunu kaldırdığında, dizini büktüğünde ve yüz ifadesi yaptığında da yüzeyin kontrollü davranması gerekir.

## Önce hacim, sonra anatomi ayrıntısı

Bir insan gövdesini kas adları ezberleyerek değil, büyük kütleleri okuyarak başlat:

- Kafatası ve çene
- Göğüs kafesi
- Leğen kemiği kütlesi
- Üst ve alt kol hacimleri
- Üst ve alt bacak hacimleri
- El ve ayak kama biçimleri

Göğüs kafesi ve pelvis iki ayrı sert kütle gibi düşünülebilir; omurga aralarında esnek bağlantıdır. Omuz kuşağı kolun hareketine katılır. Kalça bacağın gövdeye basit bir silindir gibi yapıştığı yer değildir. Bu ilişkiler, topolojinin neden eklem çevresinde halkalar oluşturduğunu açıklar.

**Landmark**, yüzeyden okunabilen kemik veya biçim işaretidir. Köprücük kemiği, dirsek, diz kapağı, kalça tepesi ve ayak bileği gibi işaretler oranı kontrol etmeyi kolaylaştırır. Referans kullanırken yalnızca kaslı bir fotoğrafa değil, farklı vücut tiplerine ve açılara bak.

## Topoloji neyi çözmeli?

Topoloji, vertex ve edge'lerin yüzey üzerindeki düzenidir. Organik modelde iyi topoloji üç hedefi dengeler:

1. Nötr halde doğru biçim
2. Animasyonda temiz deformasyon
3. Hedef platforma uygun geometri bütçesi

**Edge loop**, yüzey boyunca devam eden kenar halkasıdır. Ağız, göz, omuz, dirsek, kalça ve diz çevresindeki halkalar biçimin bükülmesini destekler. Her yerde eşit yoğunluk gerekmez. Yüz ve eller yakın planda daha yoğun; sırtın geniş düz bölgeleri daha seyrek olabilir.

**Pole**, normal edge akışının birleşip yön değiştirdiği vertex bölgesidir. Üç, beş veya daha fazla kenarın buluşması doğaldır; önemli olan pole'u yoğun deformasyon ve siluet bölgesinden mümkünse uzak tutmaktır. Pole bir hata değil, akışı yönlendiren araçtır.

## Modelleme yaklaşımı

Organik karakter için iki yaygın yol vardır:

- **Doğrudan polygon modelleme:** Düşük yoğunluklu mesh üzerinde extrude, loop cut ve proportional editing kullanılır. Stilize ve düşük poli karakterlerde hızlıdır.
- **Sculpt + retopoloji:** Önce yoğun mesh ile hacim serbestçe şekillendirilir, sonra üstüne animasyona uygun temiz mesh çizilir. Gerçekçi veya karmaşık karakterlerde yaygındır.

Her iki yöntemde de simetri başlangıçta zaman kazandırır. Mirror modifier kullan, fakat finalde küçük asimetriler eklemek karakteri doğal gösterebilir. Yüz rig'i veya özel tasarım gerektirmiyorsa asimetriyi kontrollü ve son aşamada yap.

## Örnek uygulama: stilize keşif karakteri

1. Karakter yüksekliğini yaklaşık 170 cm belirle ve sahneye ölçü çubuğu koy.
2. Ön ve yan referansı yalnızca rehber olarak hizala; iki çizimin her zaman tamamen tutarlı olmadığını kabul et.
3. Gövdeyi düşük poligonlu bir küp veya küpten başlat. Mirror modifier ile yarım model çalış.
4. Göğüs kafesi ve pelvis arasında bel hacmini kur. Gövdeyi tek düz silindir yapma.
5. Omuzdan kol, kalçadan bacak extrude et. Dirsek ve diz çevresine bükülmeyi destekleyen en az üç kontrollü halka koy.
6. El ve ayağı önce kama biçiminde tut; parmakları erken ayrıntılandırma.
7. Kafayı ayrı veya birleşik mesh olarak blockout yap. Boynun kafatasına ve gövdeye girişini ön, yan ve üç çeyrek açıdan kontrol et.
8. Silueti koyu matcap ile incele. Kıyafet, çanta ve ekipmanın karakterin okunmasına nasıl katkı verdiğini test et.
9. Basit bir armature ile kolu 90 derece, dizi yaklaşık 100 derece bükerek topolojiyi erken dene.

## Yüz topolojisi

Yüz animasyonu yapılacaksa ağız ve göz çevresinde kapalı halkalar önemlidir. Ağız halkaları dudakların açılıp büzülmesine, göz halkaları göz kırpmaya yardım eder. Burun kenarı, yanak ve çene akışları bu halkalar arasında yön değiştirir.

Sadece düz ön görünüşte yüz çizmek maskeye benzeyen bir sonuç verir. Kafatasının yan hacmini, çenenin altını, göz küresinin kapaklara etkisini ve ağız namlusunun öne çıkışını üç boyutlu düşün. Göz küresini gerçek bir küre olarak erken eklemek göz kapağını doğru yüzeye oturtur.

## Kıyafet ve katmanlar

Kıyafet tenin üzerine rastgele şişirilmiş ikinci deri değildir. Kumaş gerginlik noktaları arasında katlanır. Dirsek, koltuk altı, bel kemeri ve diz arkasında sıkışma kıvrımları; göğüs ve omuz gibi destek noktalarından aşağı doğru çekilme oluşur.

Oyun karakterinde çıplak gövdenin kıyafet altında kalan görünmez yüzlerini tutmak şart değildir. Fakat kıyafet değişimi veya özelleştirme sistemi varsa modüler gövde parçaları ve birleşim sınırları planlanmalıdır.

## Sık yapılan hatalar

- **Anatomi ayrıntısına erken girmek:** Temel oran ve ağırlık duygusu yanlış kalır.
- **Sadece ön ve yan görünüşe bakmak:** Üç çeyrek açıdaki hacim çökük veya şişkin çıkar.
- **Her yerde eşit poligon yoğunluğu:** Yüz ve eklemler yetersiz, düz bölgeler gereksiz yoğun olur.
- **Ekleme tek edge loop koymak:** Bükülünce hacim kaybı ve keskin kırılma oluşur.
- **Pole'u dirsek veya ağız köşesine bırakmak:** Deformasyonda sıkışma görülebilir.
- **T-pose'u bitmiş poz sanmak:** Omuz anatomisi ve oyun rig'i için A-pose çoğu zaman daha doğal başlangıç sunar; proje rig standardı belirleyicidir.
- **Kıyafeti vücut kopyası yapmak:** Kumaş kalınlığı, ağırlığı ve katlanma mantığı kaybolur.
- **Referanssız stilizasyon:** Tasarım kararı yerine rastlantısal oranlar ortaya çıkar.

## Alıştırmalar

1. Yalnızca on primitive ile insan kütle blockout'u yap.
2. Aynı kafa için gerçekçi, kahramansı ve sevimli üç oran varyantı üret.
3. Basit bir silindir eklemi iki, üç ve beş destek halkasıyla bükerek karşılaştır.
4. Bir yüz fotoğrafında kemik landmark'larını ve ana hacimleri çizerek işaretle.
5. Aynı kıyafeti gergin, bol ve kalın kumaş olarak üç kez blockout et.

## Teslim çıktısı

- Karakter_Blockout_v001.blend
- Ön, yan, arka ve üç çeyrek görünüş
- Dirsek ve diz bükülme testi
- Topoloji yoğunluğunu gösteren wireframe görüntüsü
- Kullanılan referansların kaynak listesi
- Hedef kamera, karakter boyu ve tahmini geometri bütçesini açıklayan kısa not

## Resmî kaynaklar

- [Blender mesh yapısı](https://docs.blender.org/manual/en/latest/modeling/meshes/structure.html)
- [Loop seçimi ve edge loop kavramı](https://docs.blender.org/manual/en/latest/modeling/meshes/selecting/loops.html)
- [Mirror modifier](https://docs.blender.org/manual/en/latest/modeling/modifiers/generate/mirror.html)
- [Blender insan referans mesh'leri](https://www.blender.org/download/demo-files/)
