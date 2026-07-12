# 13 — Animasyon İlkeleri ve Aksiyonlar

Animasyon, nesnenin yalnızca bir noktadan diğerine gitmesi değil; ağırlık, niyet, ritim ve tepki hissi vermesidir. Blender'da konum, dönüş, ölçek, kemik pozu, shape key veya başka sayısal özellikler zaman içinde anahtarlanabilir. Oyun için animasyon üretirken güzel hareket kadar döngü, root motion, isimlendirme ve export düzeni de önemlidir.

## Temel terimler

- **Keyframe:** Belirli karede bir özelliğin kaydedilmiş değeri.
- **Interpolation:** İki keyframe arasındaki değerin nasıl hesaplandığı.
- **Timeline:** Zaman ve oynatma alanı.
- **Dope Sheet:** Keyframe'leri satır ve zaman düzeninde gösterir.
- **Graph Editor:** Animasyon eğrilerini sayısal değişim olarak gösterir.
- **Action:** Bir nesne veya rig için animasyon klibi.
- **NLA:** Birden fazla Action'ı klip gibi düzenleyip karıştıran sistem.
- **Pose-to-pose:** Önce ana hikâye pozlarının, sonra ara pozların kurulması.
- **In-place:** Karakterin dünya içinde ilerlemeden yerinde hareket ettiği klip.
- **Root motion:** Dünya hareketinin root kemiği üzerinden animasyonda taşınması.
- **Loop:** Başlangıç ve bitiş arasında kesintisiz tekrar.

## Ana animasyon ilkeleri

Klasik animasyon ilkelerinin oyun varlığına doğrudan yarayanları:

- **Timing:** Hareketin kaç kare sürdüğü; hız ve ağırlık algısını belirler.
- **Spacing:** Kareler arasındaki mesafe dağılımı; hızlanma/yavaşlama hissi verir.
- **Anticipation:** Ana hareketten önce hazırlık; örneğin zıplamadan çömelme.
- **Follow-through:** Ana gövde durduğunda gevşek parçaların hareketi sürdürmesi.
- **Overlap:** Gövde, kol, saç ve ekipmanın aynı anda değil küçük farklarla hareket etmesi.
- **Arc:** Organik uzuvların çoğu düz çizgi yerine yay izler.
- **Squash and stretch:** Hacim korunarak esneme/sıkışma; stil düzeyine göre kullanılır.
- **Silhouette:** Pozun dış hatla okunması.
- **Exaggeration:** Oyun kamerasında okunurluk için niyetin kontrollü büyütülmesi.

Gerçekçi animasyonda da bu ilkeler vardır; yalnızca miktarları daha ölçülüdür.

## Keyframe ve eğriler

I tuşu ile seçili özelliğe keyframe eklenebilir. Automatic Keying hızlıdır ama yanlış kemik veya özelliklere istemeden key bırakabilir. Kayıt düğmesi açıkken hangi kanalların key aldığını sık sık kontrol et.

Interpolation türleri:

- **Bezier:** Doğal ease-in/ease-out sağlar; çoğu organik hareket için başlangıçtır.
- **Linear:** Sabit hız; mekanik hareket veya teknik testte kullanışlıdır.
- **Constant:** Değer aniden değişir; stepped pose-to-pose çalışma ve bazı oyun durumları için yararlıdır.

Graph Editor'da eğrinin dikliği hızdır. Yatay bölüm duruş, dik bölüm hızlı değişim demektir. Eğri üzerindeki gereksiz titreşim key kalabalığından doğabilir.

## Örnek uygulama 1: mekanik kapak

1. Kapağın origin'ini menteşe hattında doğrula.
2. Kare 1'de kapalı Rotation için keyframe koy.
3. Kare 8'de çok küçük ters yönde anticipation ekle.
4. Kare 24'te kapağı yaklaşık 105 derece aç.
5. Kare 28'de hedefi birkaç derece geç.
6. Kare 34'te son açıya dönerek settle oluştur.
7. Graph Editor'da eğriyi incele; mekanizma ağırsa açılışın başı ve sonu daha yavaş olabilir.
8. Kapağın gövde içinden geçmediğini ve menteşenin fiziksel sınırını kontrol et.

## Örnek uygulama 2: yerinde idle ve yürüyüş

Idle için 1–61 kare gibi ilk ve son pozun aynı olduğu bir aralık seçebilirsin. Nefes, ağırlık kayması ve küçük baş/kol gecikmeleri ekle; bütün kemikleri aynı ritimde sallama.

Yürüyüş döngüsünün ana pozları contact, down, passing ve up olarak düşünülebilir:

1. Contact: Bir topuk önde, diğer ayak parmakta.
2. Down: Ağırlık öndeki ayağa iner.
3. Passing: Arkadaki bacak öne geçerken destek ayağı üzerinde yükselir.
4. Up: Yeni contact öncesi gövde en yüksek noktaya gelir.

Karşı yarıda bacaklar yer değiştirir. Kollar bacaklara ters salınır. Kalça ve göğüs küçük zıt dönüşlerle denge sağlar. Ayakların zeminde kaymaması için temas süresince destek ayağının dünya konumunu kontrol et.

## Oyun klibi hazırlama

Her hareketi ayrı ve açık Action adıyla tut:

- CH_Idle
- CH_Walk_Fwd
- CH_Run_Fwd
- CH_Jump_Start
- CH_Jump_Loop
- CH_Jump_Land

Action'ın frame range'ini ve FPS'ini proje standardına göre belirle. Unreal içe aktarımında klip başına dosya veya tek FBX içindeki take/animation düzeni ekip kararına bağlıdır. Skeleton, rest pose ve kemik adları bütün kliplerde aynı kalmalıdır.

Root motion kullanıyorsan root kemiğinin hareketi tutarlı ve zemin ekseninde temiz olmalıdır. In-place klipte karakterin pelvis hareketi olabilir ama root genellikle dünya merkezinde kalır. İki yaklaşımı karıştırmak motor içinde çift hareket veya kayma üretir.

## Sık yapılan hatalar

- **Her kemiği aynı karede hareket ettirmek:** Hareket robotik görünür.
- **Sadece pozlara bakıp spacing'i unutmak:** Güzel kareler arasında kötü hareket oluşur.
- **İlk ve son kareyi iki kez oynatmak:** Loop sınırında küçük duraklama olur.
- **Ayak temasını takip etmemek:** Foot sliding ortaya çıkar.
- **Action adlarını belirsiz bırakmak:** Export ve engine tarafında klipler karışır.
- **Auto Key açıkken fark etmeden key eklemek:** Rig'in beklenmedik kanalları kilitlenir.
- **Root motion ile in-place hareketi karıştırmak:** Karakter iki kez ilerler veya hiç ilerlemez.
- **Sadece yakın planda test etmek:** Oyun kamerasında poz ve ritim okunmaz.

## Alıştırmalar

1. Topun düşme ve sekme animasyonunu Bezier, Linear ve Constant interpolation ile karşılaştır.
2. Ağır ve hafif iki sandık kapağı animasyonu üret; yalnız timing ve spacing'i değiştir.
3. 2 saniyelik seamless idle döngüsü yap.
4. Yerinde yürüyüşte destek ayağının kaymasını Graph Editor ve viewport ile düzelt.
5. Aynı yürüyüşü yorgun, neşeli ve gizlenen üç duyguya uyarlayarak silueti değiştir.

## Teslim çıktısı

- Animasyon_Calismalari.blend
- Kapak_Ac, Idle ve Walk Action'ları
- Ana pozların yan yana olduğu pose sheet
- FPS, frame aralığı ve root motion karar belgesi
- Loop sınırının kesintisiz olduğunu gösteren kısa video
- Unreal içinde oynatılan en az bir animasyonun ekran görüntüsü

## Resmî kaynaklar

- [Blender keyframe sistemi](https://docs.blender.org/manual/en/latest/animation/keyframes/index.html)
- [Graph Editor](https://docs.blender.org/manual/en/latest/editors/graph_editor/index.html)
- [Actions](https://docs.blender.org/manual/en/latest/animation/actions.html)
- [Nonlinear Animation](https://docs.blender.org/manual/en/latest/editors/nla/index.html)
- [Unreal Engine animasyon sistemi](https://dev.epicgames.com/documentation/en-us/unreal-engine/animation-system-in-unreal-engine)
- [Unreal Engine root motion](https://dev.epicgames.com/documentation/en-us/unreal-engine/root-motion-in-unreal-engine)
