# 01 — Unreal Editor ve Varlık Düzeni

## Hedef

Editor panellerini ezberlemek yerine hangi soruyu hangi panelin cevapladığını öğrenmek ve büyüyebilen bir Content klasörü kurmak.

## Editor'ün zihinsel haritası

- **Viewport:** Dünyayı görür ve Actor'ları yerleştirirsiniz.
- **World Outliner:** Açık level içindeki Actor örneklerini listeler.
- **Details:** Seçili nesnenin özelliklerini gösterir.
- **Content Browser/Drawer:** Diskte paketler hâlinde saklanan proje varlıklarını yönetir.
- **Output Log:** Engine, oyun ve araçların metin çıktısıdır.
- **Message Log:** Derleme, harita kontrolü ve paketleme gibi işlemlerin odaklı sonuçlarıdır.

`Ctrl + Space` Content Drawer'ı açar. Viewport'ta sağ fare + `WASD` gezinir; `Q/E` aşağı/yukarı taşır. Actor seçiliyken `W`, `E`, `R` sırasıyla taşıma, döndürme ve ölçekleme araçlarıdır. `F` seçili Actor'a odaklanır. `End`, uygun durumda nesneyi zemine indirir.

## Asset ile Actor arasındaki fark

`SM_Crate` adlı Static Mesh, Content Browser'daki **asset**tir. Onu level'a üç kez sürüklerseniz üç **Actor instance** oluşur. Mesh'i asset düzeyinde değiştirmeniz üçünü de etkiler; yalnız bir Actor'ın Transform'unu değiştirmek diğerlerini etkilemez.

Unreal varlıkları çoğunlukla `.uasset`, level'lar `.umap` olarak saklanır. Bunlar düz metin değildir. İşletim sistemi Explorer'ından taşıma yapmak yerine Content Browser kullanın; Unreal referansları takip edip redirector üretebilir.

## Önerilen klasör yapısı

```text
Content/
  KursProjesi/
    Art/
      Materials/
      Meshes/
      Textures/
    Audio/
    Blueprints/
      Characters/
      Components/
      Interactables/
    Input/
    Maps/
    UI/
  Developers/
```

Projenin kendi içeriğini tek kök altında toplamak göç, paketleme ve filtrelemeyi kolaylaştırır. Marketplace paketini kendi klasöründe tutun; içindeki her şeyi sizin köke sürüklemek güncellemeyi zorlaştırır.

Yaygın önekler: `BP_` Blueprint, `BPI_` interface, `WBP_` widget, `M_` material, `MI_` material instance, `T_` texture, `SM_` static mesh, `SK_` skeletal mesh, `A_` animation, `L_` level, `SFX_` ses efekti. Bunlar engine zorunluluğu değil, ekip iletişimidir.

## Mini uygulama: Düzenli oda

1. `L_TrainingRoom` level'ı oluşturun.
2. `Meshes`, `Materials`, `Blueprints` klasörlerini hazırlayın.
3. Beş Cube ile zemin ve duvar kurun. Actor adlarını `Floor_01`, `Wall_North_01` gibi anlamlı yapın.
4. İlgili Actor'ları `RoomShell` adlı Outliner klasöründe gruplayın.
5. Bir materyal oluşturup parametreli sürümünü ileride kullanmak üzere `M_Blockout` diye adlandırın.
6. Content Browser'da boş klasöre sağ tıklayıp `Fix Up Redirectors in Folder` işleminin nerede olduğunu bulun; ihtiyacınız yoksa çalıştırmanız gerekmez.
7. `Tools > Audit > Size Map` ve Reference Viewer'ı bir asset üzerinde açıp bağımlılık yönlerini gözlemleyin.

## Referans düşüncesi

Bir Blueprint başka bir asset'i doğrudan referans ederse, o asset yükleme/paketleme zincirine katılabilir. Küçük projede sorun görünmez; büyüyünce tek bir ana Blueprint'in devasa bağımlılık ağı oluşabilir. Reference Viewer bu yüzden yalnız düzen aracı değil, performans ve paket boyutu aracıdır.

## Sık hatalar

- `NewFolder`, `NewBlueprint`, `Cube2` adlarını bırakmak.
- Aynı kavramı `Materials`, `Material`, `Mats` adlı üç klasöre bölmek.
- Asset'i Windows Explorer'dan taşımak ve referansları bozmak.
- Her şey için hard reference kullanmak; büyük isteğe bağlı içerikte soft reference düşünmemek.
- Outliner klasörü ile Content klasörünü aynı şey sanmak. İlki level düzenidir, ikincisi asset paketleridir.
- Ölçeği negatif veya aşırı değerlerle yamamak; özellikle collision ve ışıkta beklenmedik sonuç üretmek.

## Alıştırmalar

1. 30 Actor'lık sahneyi Outliner klasörleri ve isimlerle beş dakikada anlaşılır hâle getirin.
2. Bir asset'i Content Browser'dan taşıyın; redirector oluşumunu ve düzeltme akışını inceleyin.
3. Aynı Static Mesh'in üç instance'ına farklı material instance uygulayın.
4. Reference Viewer'da bir Blueprint'in bağımlılıklarını ekran görüntüsüyle belgeleyin.

## Resmî kaynaklar

- [Unreal Editor arayüzü](https://dev.epicgames.com/documentation/en-us/unreal-engine/unreal-editor-interface)
- [Viewport kontrolleri](https://dev.epicgames.com/documentation/en-us/unreal-engine/viewport-controls-in-unreal-engine)
- [Content Browser](https://dev.epicgames.com/documentation/en-us/unreal-engine/content-browser-in-unreal-engine)
- [Varlıkları önerilen şekilde adlandırma](https://dev.epicgames.com/documentation/en-us/unreal-engine/recommended-asset-naming-conventions-in-unreal-engine-projects)

