# 12 — Weight Paint ve Deformasyon

Armature tek başına mesh'i hareket ettirmez. Her vertex'in hangi kemiği ne oranda takip edeceğini belirleyen değerlere **skin weight** denir. Blender'da bu değerler vertex group'larda tutulur ve Weight Paint modunda renklerle düzenlenir. Mavi sıfıra, kırmızı bire yakın etkiyi temsil eder; ara renkler geçiştir.

## Bağlama yöntemleri

Mesh'i armature'a parent ederken yaygın seçenekler:

- **With Automatic Weights:** Blender, kemik yakınlığına göre ilk ağırlıkları hesaplar.
- **With Empty Groups:** Kemik adlarına uygun boş vertex group'lar açar; ağırlıkları sen verirsin.
- **With Envelope Weights:** Kemik envelope hacimlerine göre dağıtır.

Automatic Weights başlangıç sağlar, final sonuç garantisi değildir. Parmakların gövdeyi çekmesi, etek veya aksesuarın yanlış kemiğe bağlanması ve eklem hacminin çökmesi elle düzeltilmelidir.

## Ağırlık kuralları

Bir vertex birden fazla kemiği takip edebilir. Örneğin dirsek çevresinde upperarm ve lowerarm etkisi karışır. Toplam ağırlığın normalize edilmesi, sonuçların tutarlı olmasına yardım eder. Unreal gibi gerçek zamanlı motorlarda vertex başına kemik influence sayısı sınırlı veya performans açısından maliyetli olabilir; gereksiz çok küçük etkileri temizlemek gerekir.

**Normalize All**, seçili vertex'lerde deform gruplarının toplamını 1'e getirir. **Auto Normalize**, boyama sırasında bir gruba eklenen etkinin diğerlerinden dengeli azalmasını sağlar. **Limit Total**, vertex başına izin verilen grup sayısını sınırlar. Araçları kullanırken gözle deformasyon testini bırakma.

## Eklem deformasyonu

Bir dirseği düz silindir gibi bükersen iç tarafta sıkışma, dış tarafta gerilme olur. Geometri ve weight birlikte çalışır:

- Eklem merkezinde dönüşe uygun edge halkaları
- İç tarafta kontrollü sıkışma
- Dış tarafta hacmi koruyan dağılım
- Komşu kemikler arasında yumuşak geçiş
- Gerekirse corrective shape key veya ek twist kemiği

Weight paint kötü topolojiyi tamamen düzeltemez. Aynı şekilde iyi topoloji yanlış ağırlıkla düzgün bükülmez.

## Örnek uygulama: dirsek ve diz düzeltme

1. Mesh'i Automatic Weights ile armature'a bağla.
2. Pose Mode'da sol dirseği yaklaşık 120 derece bük.
3. Weight Paint modunda yalnız upperarm_l ve lowerarm_l gruplarını sırayla görüntüle.
4. Ön kol etkisinin üst kola çok taşındığı veya hiç ulaşmadığı bölgeleri Smooth ve Add/Subtract ile düzelt.
5. Auto Normalize açıkken küçük fırça adımlarıyla çalış.
6. Dirseği 0, 45, 90 ve 120 derecede kontrol et; tek poz için aşırı düzeltme yapma.
7. Diz için aynı süreci tekrarla. Kalça ve omuz gibi üç eksenli eklemlerin daha karmaşık olduğunu not et.
8. Clean ve Limit Total araçlarıyla çok küçük gereksiz etkileri azalt; sonuç değişimini test et.
9. Unreal'a test export yap, motordaki deformasyonu aynı animasyonla doğrula.

## Omuz ve kalça

Omuz yalnız üst kolun gövdeden döndüğü bir menteşe değildir. Köprücük kemiği ve kürek kemiği hissi kol yükselirken hacme katılır. Basit oyun rig'inde clavicle kemiğini doğru kullanmak omuz çökmesini azaltır.

Kalça, pelvis kütlesi ve uyluk arasındaki derin eklemdir. Bacağın ön, yan ve geriye hareketini test et. Sadece yürüyüş pozuna göre weight yapmak tekme, çömelme veya oturma animasyonunda başarısız olabilir.

## Twist ve hacim kaybı

Ön kol 180 derece döndüğünde tek kemiğe bağlı mesh şeker ambalajı gibi buruşabilir. Twist bone veya dağıtılmış dönüş sistemi, rotasyonu kol boyunca paylaştırır. Blender'da constraint ve driver'larla kaynak rig kurulabilir; Unreal skeleton standardın twist kemik içeriyorsa hiyerarşiyi ona göre hazırla.

Corrective shape key, belirli pozda kaybolan hacmi hedef biçimle düzeltir. Bu ileri bir çözümdür; önce kemik yerleşimi, topoloji ve ağırlık hatalarını çöz. Düzeltici şekli temel problemleri saklamak için kullanma.

## Aksesuarlar ve sert parçalar

Kemer tokası, zırh plakası veya gözlük gibi sert parça yumuşak biçimde bükülmemelidir. Bazı vertex'ler tek kemiğe yüzde yüz bağlanabilir veya parça doğrudan kemiğe parent edilebilir. Seçim, parçanın deriyle birlikte deform olup olmayacağına bağlıdır.

Kıyafet gövdenin içinden geçiyorsa yalnız ağırlık sorunu olmayabilir; animasyon aralığı, kıyafet topolojisi, collision veya cloth sistemi gerekebilir.

## Sık yapılan hatalar

- **Automatic Weights sonucunu final kabul etmek:** Gizli yanlış etkiler animasyonda ortaya çıkar.
- **Auto Normalize kapalıyken kontrolsüz boyamak:** Toplam ağırlıklar tutarsızlaşabilir.
- **Sadece tek pozda düzeltmek:** Diğer açılarda hacim bozulur.
- **Fırçayı çok güçlü kullanmak:** Sert bantlar ve ani deformasyon oluşur.
- **Yanlış vertex group'a boyamak:** Görünür etki beklenmedik kemiğe gider.
- **Geometri sorununu weight ile çözmeye çalışmak:** Eklemde yeterli edge yoksa yumuşak bükülme oluşmaz.
- **Sert aksesuarı çok kemiğe dağıtmak:** Metal plaka lastik gibi eğilir.
- **Engine influence sınırını kontrol etmemek:** İçe aktarma sırasında ağırlıklar budanabilir veya uyarı çıkar.

## Alıştırmalar

1. İki kemikli silindiri sert robot eklemi ve yumuşak kol olarak iki farklı weight ile hazırla.
2. Dirseği dört farklı açıda test eden pose seti oluştur.
3. Sert bir dizlik modelini tek kemiğe, kumaş kayışı iki kemiğe bağla.
4. Limit Total öncesi ve sonrası vertex influence sayısını karşılaştır.
5. Bir omuz deformasyonunu clavicle etkisi olmadan ve kullanarak karşılaştır.

## Teslim çıktısı

- Karakter_Weights_v001.blend
- Dirsek, diz, omuz ve kalça için önce/sonra görselleri
- Vertex başına hedef influence sınırı notu
- Sert aksesuar ve yumuşak kumaş ağırlık karşılaştırması
- En az sekiz test pozu
- Unreal içe aktarım uyarıları varsa ekran görüntüsü ve çözüm notu

## Resmî kaynaklar

- [Blender Weight Paint](https://docs.blender.org/manual/en/latest/sculpt_paint/weight_paint/index.html)
- [Armature Deform parent](https://docs.blender.org/manual/en/latest/animation/armatures/skinning/parenting.html)
- [Vertex Groups](https://docs.blender.org/manual/en/latest/modeling/meshes/properties/vertex_groups/index.html)
- [Unreal Engine Skeletal Mesh belgeleri](https://dev.epicgames.com/documentation/en-us/unreal-engine/skeletal-mesh-assets-in-unreal-engine)
- [Unreal Engine FBX Skeletal Mesh hattı](https://dev.epicgames.com/documentation/en-us/unreal-engine/fbx-skeletal-mesh-pipeline-in-unreal-engine)
