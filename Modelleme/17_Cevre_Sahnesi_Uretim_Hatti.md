# 17 — Çevre Sahnesi Üretim Hattı

Bu ders önceki konuları tek projede birleştirir. Amaç, küçük bir bilimkurgu bakım odasını fikirden Unreal içinde gezilebilir dioramaya kadar tamamlamaktır. Çevre üretimi yalnız model sayısını artırmak değildir; kompozisyon, ölçek, tekrar kullanımı, malzeme dili, ışık ve performans birlikte yönetilir.

## Proje kapsamı

Sahne: Terk edilmiş bir uzay istasyonunda bakım odası.

Zorunlu içerik:

- Modüler duvar, zemin, tavan, iç/dış köşe
- Kapı ve çerçevesi
- Bir kahraman varlık: enerji jeneratörü
- İki orta prop: takım çantası ve terminal
- Üç küçük prop: kablo, kutu, uyarı levhası
- Trim sheet ve en az bir tiling materyal
- Decal veya vertex paint ile varyasyon
- Collision ve LOD
- Unreal içinde ışık, kamera ve profil testi

Kapsamı bu listenin üzerinde büyütme. İlk bitmiş küçük sahne, yarım bırakılmış dev şehirden daha öğreticidir.

## 1. Brief ve hikâye

Tek paragraf yaz:

> Oda yıllardır bakımsızdır. Jeneratör hâlâ zayıf enerji verir. Personel aceleyle ayrılmış, takım çantası açık kalmış, su sızıntısı sağ köşede pas ve kir oluşturmuştur.

Bu hikâye her çizik için bahane değildir; büyük görsel kararları yönlendirir. Odak jeneratörse ışık ve çizgiler gözü ona taşır. Takım çantası ikincil anlatı öğesidir. Her duvarı aynı yoğunlukta ayrıntılandırma.

## 2. Referans panosu

Referansları kategorilere ayır:

- Mimari oran ve endüstriyel yapı
- Jeneratör biçimi ve mekanizma
- Metal boya, pas, su izi
- Kablo ve bağlantı elemanları
- Işık ve atmosfer
- Sunum kompozisyonu

Kaynak bağlantılarını kaydet. Başka bir sanatçının tasarımını birebir kopyalamak yerine birden fazla gerçek kaynak ve biçim fikrini sentezle.

## 3. Unreal graybox

Sahneyi önce Unreal içinde basit kutularla kur. Oda yaklaşık 8 × 6 metre ve 3 metre yüksek olabilir. Karakter kapsülüyle yürü, kapı genişliğini, kamera çarpışmasını ve odak noktasını test et.

Üç temel kamera belirle:

- Girişte genel plan
- Jeneratör üç çeyrek yakın plan
- Takım çantası ve çevresel hikâye planı

Graybox onaylanmadan detaylı modül üretme. Blender blockout ile Unreal graybox ölçülerini aynı tabloda tut.

## 4. Varlık listesi ve bütçe

Basit tablo oluştur:

| Varlık | Adet | Önem | Yaklaşım | Doku |
|---|---:|---|---|---|
| Duvar modülü | 8+ | Orta | Trim + tiling | Paylaşımlı |
| Jeneratör | 1 | Kahraman | High/low bake | Benzersiz 2K |
| Takım çantası | 1 | Orta | High/low | Atlas/1K |
| Kablo | 6 | Düşük | Curve/mesh | Tiling |
| Levha | 4 | Düşük | Decal/atlas | Paylaşımlı |

Rakamlar örnektir; hedef platforma göre değişir. Önemli olan üretime başlamadan önce hangi varlığın benzersiz kaynak hak ettiğini bilmektir.

## 5. Modüler kit üretimi

50 cm grid üzerinde 100, 200 ve 400 cm genişlikte duvar parçaları yap. Pivotları alt köşede aynı kurala göre ayarla. İç köşe, dış köşe ve kapı geçişini test et. Trim sheet'i kolon, panel kenarı ve kapı çerçevesinde tekrar kullan.

Modülleri Blender'da güzel bir oda halinde kilitleyip tek mesh export etme. Unreal'da grid snapping ile yeniden kurulabildiklerini doğrula. Gereksiz küçük modül sayısını artırma; her parça belirgin bir kombinasyon ihtiyacını çözmelidir.

## 6. Kahraman varlık

Jeneratör için:

1. Blockout ve siluet onayı
2. İşlevsel parçalara ayırma
3. High-poly bevel ve panel ayrıntısı
4. Low-poly ve UV
5. Normal/AO bake
6. PBR texture
7. LOD ve collision
8. Unreal materyal ve test

Jeneratörde yanıp sönen emissive şerit olabilir. Blender'da temel maske hazırla, zaman davranışını Unreal Material veya Blueprint tarafında kur.

## 7. Malzeme dili

Sahnenin tamamında üç ana yüzey ailesi seç:

- Boyalı koyu metal
- Açık renk kompozit panel
- Kauçuk/kablo

Pas, toz ve yağ bu ana yüzeylerin üstündeki durum katmanlarıdır. Her objeye farklı rastgele materyal vermek görsel dili dağıtır. Trim, tiling texture ve material instance ile aynı aileyi koru; renk ve roughness varyasyonunu parametrelerle yap.

## 8. Set dressing ve kompozisyon

Önce büyük, sonra orta, sonra küçük parçaları yerleştir. Prop'ları boşluk doldurmak için eşit dağıtma. Oyuncunun geçmişte ne olduğunu okuyabileceği kümeler yap: açık takım çantası + yere düşen anahtar + sökülmüş jeneratör kapağı gibi.

Görsel gürültüyü dinlenme alanlarıyla dengele. Odak çevresinde kontrast, ışık veya yön çizgileri kullan. Her köşeyi aynı parlaklıkta ve ayrıntıda tutma.

## 9. Işık ve teknik doğrulama

İlk olarak okunurluk için sade ışık kur. Ana ışık, dolgu ve vurgu ayrımını düşün; fakat fiziksel sahne kaynaklarını koru. Emissive yüzeyin tek başına bütün odayı aydınlatacağını varsayma.

Şunları test et:

- Açık/kapalı kapı collision'ı
- LOD geçişleri
- Texture mip ve streaming
- Lightmap veya Lumen yaklaşımının proje ayarı
- Reflection ve roughness davranışı
- Nanite kullanılan/kullanılmayan varlıklar
- Shader complexity ve overdraw
- Hedef kamera ve oynanış yüksekliği

## Örnek kilometre taşı takvimi

- Gün 1: Brief, referans, varlık listesi
- Gün 2: Unreal graybox ve kamera
- Gün 3–4: Modüler kit ve trim planı
- Gün 5–7: Jeneratör high/low
- Gün 8: UV ve bake
- Gün 9–10: Texture ve materyaller
- Gün 11: Prop üretimi
- Gün 12: Set dressing ve decal
- Gün 13: Işık ve optimizasyon
- Gün 14: Düzeltme, render ve paketleme

Süre deneyime göre değişir. Her günün sonunda oynanabilir/görülebilir bir sürüm kaydet.

## Sık yapılan hatalar

- **Kapsamı sürekli büyütmek:** Sahne bitmez, kalite her yere dağılır.
- **Graybox olmadan asset üretmek:** Modüller gerçek mekâna uymaz.
- **Her varlığa benzersiz 4K texture:** Bellek ve süre boşa harcanır.
- **Hikâye yerine rastgele kir:** Yüzeyler gürültülü ama anlamsız görünür.
- **Modüler birleşimleri son gün test etmek:** Açıklık ve ışık sızıntısı birikir.
- **Sadece güzellik karesine çalışmak:** Oynanış kamerasında arka bölgeler bozuk kalır.
- **Işıkla kötü materyali saklamak:** Başka ortamda varlık çöker.
- **Profil testini sona bırakmak:** Bütçeyi aşan sistemleri yeniden kurmak gerekir.

## Alıştırmalar

1. Aynı graybox için korku ve temiz bilimkurgu olmak üzere iki ışık/kompozisyon taslağı yap.
2. Beş modülle en az üç farklı oda düzeni kur.
3. Aynı duvarı decal, vertex paint ve prop kümesiyle üç varyanta dönüştür.
4. Bir hero prop ile üç destek prop'un ayrıntı bütçesini karşılaştır.
5. Sahneyi bütün küçük prop'lar kapalıyken test et; kompozisyonun ana kütlelerle çalışıp çalışmadığını değerlendir.

## Teslim çıktısı

- Brief, kaynak bağlantıları ve varlık listesi
- Blender kaynak dosyaları ve sürüm geçmişi
- Unreal graybox ile final karşılaştırması
- En az yedi modüler parça, bir hero ve beş destek varlığı
- Trim/tiling/benzersiz texture kullanım tablosu
- Collision, LOD ve profil doğrulama görüntüleri
- Üç final kamera görseli ve 20–40 saniyelik gezinti videosu
- Proje sonunda neyi farklı yapacağını anlatan kısa retrospektif

## Resmî kaynaklar

- [Unreal Engine level tasarımı ve çevre oluşturma](https://dev.epicgames.com/documentation/en-us/unreal-engine/designing-visuals-rendering-and-graphics-with-unreal-engine)
- [Unreal Engine materyaller](https://dev.epicgames.com/documentation/en-us/unreal-engine/unreal-engine-materials)
- [Unreal Engine Lumen](https://dev.epicgames.com/documentation/en-us/unreal-engine/lumen-global-illumination-and-reflections-in-unreal-engine)
- [Unreal Engine Nanite](https://dev.epicgames.com/documentation/en-us/unreal-engine/nanite-virtualized-geometry-in-unreal-engine)
- [Unreal Engine level düzenleme](https://dev.epicgames.com/documentation/en-us/unreal-engine/level-editor-in-unreal-engine)
- [Blender asset üretimi için modelleme kılavuzu](https://docs.blender.org/manual/en/latest/modeling/index.html)
