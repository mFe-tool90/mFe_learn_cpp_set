# 03 — Referans, Ölçü ve Blockout

Modellemeye ayrıntıyla başlamak, temeli çizilmeden eve pencere seçmeye benzer. **Blockout**, varlığın en büyük kütlelerini basit şekillerle kurup oran, siluet, kullanım ve kamera görünüşünü doğrulama aşamasıdır. İyi blockout kötü ayrıntıyı engeller; kötü blockout ise kaliteli texture ile bile kurtarılamaz.

## Referans türleri

- **Oran referansı:** Nesnenin parçalarının birbirine göre büyüklüğünü gösterir.
- **Ölçü referansı:** Gerçek santimetre, metre veya tasarım birimi verir.
- **Malzeme referansı:** Ahşap, metal, taş veya kumaşın yüzey davranışını gösterir.
- **Mekanizma referansı:** Menteşe, kilit, süspansiyon gibi parçaların nasıl çalıştığını anlatır.
- **Stil referansı:** Gerçekçi, stilize, düşük poli veya çizgi film dilini tanımlar.
- **Sunum referansı:** Son modelin ışık, kamera ve arka plan yaklaşımını belirler.

Tek bir fotoğraf gerçeği eksik anlatabilir. Perspektif görüntü ölçüleri çarpıtır; lens ve kamera açısı nesneyi olduğundan farklı gösterebilir. Ön, yan, üst ve üç çeyrek açıları birlikte kullan. İnternette bulduğun her görseli projeye kopyalamak yerine kaynağını ve kullanım hakkını not et.

## Modelleme brifi yazma

Başlamadan şu sorulara cevap ver:

1. Varlık oyunda ne işe yarıyor?
2. Oyuncu ona ne kadar yaklaşacak?
3. Hangi kamera açısından görülecek?
4. Hareketli parçaları var mı?
5. Gerçekçi mi, stilize mi?
6. Hedef platform ve yaklaşık geometri/doku bütçesi ne?
7. Tekil kahraman varlık mı, onlarca kez kullanılan çevre parçası mı?

Birinci şahıs silahı ile uzaktaki dekor silahı aynı ayrıntı düzeyini istemez. Mobil strateji oyunundaki bina ile yakın plan sinematik bina aynı bütçeyi kullanmaz.

## Blockout ilkeleri

Önce **primary forms**, yani ana kütleleri kur: gövde, büyük kapak, tekerlek, kol gibi. Ardından secondary forms denilen orta parçalar gelir. Vida, çizik, kaynak izi gibi tertiary details en son aşamadır.

Blockout sırasında:

- Küp, silindir ve küre gibi primitive'lerle başla.
- Sayısal Dimensions kullan.
- Büyük negatif boşlukları, delikleri ve açıklıkları erken test et.
- Silueti farklı açılardan kontrol et.
- Materyal ayrıntısı yerine düz renk kullan.
- Bir insan veya Unreal mannequin ölçek referansı bulundur.
- Ayrı hareket edecek parçaları baştan ayır.

Siluet testi için modeli tek koyu renk yapıp parlak arka planda döndür. Nesnenin kimliği yalnızca dış hatla okunmuyorsa ana oranlar yeterince güçlü olmayabilir.

## Örnek uygulama: bilim kurgu sandığı blockout'u

Hedef: Oyuncunun bel hizasına gelen, iki kişi tarafından taşınabilecek bir ikmal sandığı.

1. Yaklaşık ölçüyü 120 × 60 × 70 cm belirle.
2. Ana gövdeyi tek küple kur ve scale uygula.
3. Kapağı ayrı bir kutu yap; arka kenardaki origin'i menteşe dönüşü için düşün.
4. Dört köşeye daha küçük koruyucu kütleler ekle.
5. İki yana tutma kolları için basit kutular yerleştir.
6. Ön yüzde kilit mekanizmasını tek bir kutu ve silindirle temsil et.
7. Modeli ön, yan, üst ve oyuncu göz yüksekliğine yakın kameradan incele.
8. Sandığın kapalı ve yaklaşık 100 derece açık iki görünüşünü dene.

Bu aşamada kablo, vida, çizik veya panel oyuğu ekleme. Önce kapak gerçekten açılabiliyor mu, tutacak ele sığıyor mu, sandık devrilmeden duruyor mu sorularını çöz.

## Oran karşılaştırması

Referans görseli Image Empty olarak ekleyebilir, opaklığını düşürebilir ve ön/yan görünüşte hizalayabilirsin. Fakat fotoğraftaki perspektifi ortografik çizim sanma. Uzunluğu bilinen tek parçayı ölçek çıpası seç: örneğin standart kapı yüksekliği veya araç tekeri çapı. Diğer oranları buna göre yaklaşık çıkar.

Karakter için sekiz kafa yüksekliği gibi klasik oran kuralları başlangıç noktasıdır, yasa değildir. Stilize tasarımda baş, el ve ayak bilinçli büyütülebilir. Önemli olan değişimin rastlantı değil, tasarım kararı olmasıdır.

## Onay kapıları

Profesyonel üretimde blockout, ayrıntıya geçmeden onaylanır. Tek başına çalışsan bile kendine şu kapıları koy:

- Ölçek onayı
- Siluet onayı
- İşlev ve hareket onayı
- Kamera mesafesi onayı
- Modüler bağlantı onayı

Bir kapı başarısızsa ayrıntıyı ertele. Bu yaklaşım, iki saatlik blockout düzeltmesini iki günlük retopoloji düzeltmesine dönüşmeden yakalar.

## Sık yapılan hatalar

- **Tek referansa körü körüne güvenmek:** Perspektif ve görünmeyen parçalar yanlış yorumlanır.
- **Detaya erken başlamak:** Ana oran değişince ayrıntılar çöpe gider.
- **Ölçek insanı koymamak:** Varlığın oyun dünyasındaki büyüklüğü anlaşılmaz.
- **Sadece güzel açıdan kontrol etmek:** Arka, alt veya oyun kamerasından sorunlar saklanır.
- **Mekanizmayı düşünmemek:** Kapak gövdenin içinden geçer, teker dönemez veya karakter tutamağa erişemez.
- **Blockout'u bitmiş model gibi cilalamak:** Bu aşamanın amacı hızlı karar vermektir.
- **Stili karıştırmak:** Bazı parçalar gerçekçi ince, bazıları aşırı kalın olduğunda tasarım dili dağılır.

## Alıştırmalar

1. Evindeki bir sandalyeyi yalnızca kutu ve silindirlerle on dakikada blockout yap.
2. Aynı sandalyenin gerçekçi ve stilize iki varyantını üret.
3. Üç farklı siluete sahip sandık tasarla; ayrıntı kullanmadan hangisinin daha okunur olduğunu karşılaştır.
4. Bir kapının 90 derece açılmasını blockout aşamasında test et.
5. Aynı varlığı üstten strateji kamerası ve birinci şahıs kamerasında inceleyip gereken oran değişikliklerini yaz.

## Teslim çıktısı

- Referans panosu veya kaynak bağlantıları listesi
- Bilimkurgu_Sandik_Blockout_v001.blend
- Ön, yan, üst ve oyun kamerasından dört ekran görüntüsü
- Ölçüler, hedef kamera ve hareketli parçaları içeren kısa brief
- En az iki blockout revizyonunu yan yana gösteren karşılaştırma

## Resmî kaynaklar

- [Blender görüntü nesneleri](https://docs.blender.org/manual/en/latest/modeling/empties.html)
- [Primitive mesh ekleme](https://docs.blender.org/manual/en/latest/modeling/meshes/primitives.html)
- [Blender ölçüm aracı](https://docs.blender.org/manual/en/latest/editors/3dview/toolbar/measure.html)
- [Unreal Engine ölçek ve ölçü birimleri](https://dev.epicgames.com/documentation/en-us/unreal-engine/units-of-measurement-in-unreal-engine)
