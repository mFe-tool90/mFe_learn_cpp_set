# Türkçe 3B Modelleme ve Oyun Varlığı Eğitimi

Bu klasör, daha önce Blender açmamış birinin sıfırdan başlayıp Unreal Engine için temiz, optimize ve sunulabilir oyun varlıkları üretebilmesi amacıyla hazırlanmıştır. Dersler yalnızca hangi düğmeye basılacağını anlatmaz; bir modelin neden belirli biçimde kurulduğunu, motorun hangi veriye ihtiyaç duyduğunu ve hatalı kararların sonraki aşamaları nasıl etkilediğini de açıklar.

Metinlerin tamamı özgün Türkçe anlatımdır. Bağlantılar, konuyu güncel ve resmî belgelerden doğrulamak isteyenler için Blender ve Epic Games kaynaklarına gider. Blender ve Unreal Engine sürümleri geliştikçe bazı menü adları değişebilir; temel kavramlar ve üretim sırası aynı kalır.

## Eğitim sonunda neler yapabileceksin?

- Blender arayüzünde güvenli ve düzenli çalışmak
- Referanslardan doğru oranlarda blockout hazırlamak
- Hard-surface eşya ve organik karakter modellemek
- Sculpt sonucunu oyun için uygun topolojiye dönüştürmek
- UV açmak, texel density yönetmek ve PBR doku hazırlamak
- High-poly ayrıntıları low-poly modele bake etmek
- Trim sheet, atlas ve modüler çevre setleri tasarlamak
- Basit iskelet, skin ağırlığı ve animasyon üretmek
- LOD ve collision hazırlamak
- Static Mesh ve Skeletal Mesh varlıklarını Unreal Engine'e aktarmak
- Sahneyi performans bütçesine göre optimize etmek
- Çalışmayı düzgün görsellerle portfolyoda sunmak

## Önerilen çalışma sırası

| Sıra | Ders | Ana çıktı |
|---:|---|---|
| 1 | [Blender arayüzü ve proje düzeni](01_Blender_Arayuzu_ve_Proje_Duzeni.md) | Düzenli bir başlangıç dosyası |
| 2 | [Nesne modları ve transformlar](02_Nesne_Modlari_ve_Transformlar.md) | Ölçeği doğru basit sahne |
| 3 | [Referans, ölçü ve blockout](03_Referans_Olcu_ve_Blockout.md) | Okunabilir blockout |
| 4 | [Hard-surface modelleme](04_Hard_Surface_Modelleme.md) | Oyun eşyası modeli |
| 5 | [Organik modelleme ve karakter topolojisi](05_Organik_Modelleme_ve_Karakter_Topolojisi.md) | Düşük detaylı karakter gövdesi |
| 6 | [Sculpt ve retopoloji](06_Sculpt_ve_Retopoloji.md) | Sculpt ile temiz oyun mesh'i |
| 7 | [UV açma](07_UV_Acma_ve_Texel_Density.md) | Çakışmasız UV düzeni |
| 8 | [PBR malzeme ve dokular](08_PBR_Malzeme_ve_Dokular.md) | Tam PBR doku seti |
| 9 | [High-poly / low-poly baking](09_High_Low_Poly_Baking.md) | Temiz normal ve AO bake |
| 10 | [Trim sheet, atlas ve modüler kit](10_Trim_Sheet_Atlas_ve_Moduler_Kit.md) | Yeniden kullanılabilir çevre seti |
| 11 | [Rigging ve armature](11_Rigging_ve_Armature.md) | Kontrol edilebilir iskelet |
| 12 | [Weight paint ve deformasyon](12_Weight_Paint_ve_Deformasyon.md) | Temiz bükülen karakter |
| 13 | [Animasyon ve aksiyonlar](13_Animasyon_Ilkeleri_ve_Aksiyonlar.md) | Idle ve yürüyüş animasyonu |
| 14 | [LOD ve collision](14_LOD_ve_Collision.md) | Motor için performans varyantları |
| 15 | [Unreal Engine'e aktarım](15_Unreal_Engine_Aktarim.md) | Doğru içe alınmış varlık |
| 16 | [Oyun varlığı optimizasyonu](16_Oyun_Varligi_Optimizasyonu.md) | Ölçülmüş ve optimize model |
| 17 | [Çevre sahnesi üretim hattı](17_Cevre_Sahnesi_Uretim_Hatti.md) | Küçük oynanabilir diorama |
| 18 | [Portfolyo, sunum ve yayınlama](18_Portfolyo_Sunum_ve_Yayinlama.md) | Yayınlanabilir çalışma sayfası |

İlk kez modelleme yapıyorsan dersleri sırayla tamamla. Daha önce Blender kullandıysan bile 1, 2, 3, 7, 9, 14 ve 15. dersleri atlama; oyun motoruna aktarım sorunlarının çoğu bu aşamalardaki eksiklerden çıkar.

## Dersleri nasıl çalışmalısın?

Her ders dört kez temas edilecek şekilde tasarlandı:

1. **Oku:** Terimleri ve kararların nedenini anlamaya çalış.
2. **Uygula:** Dersteki örneği aynen kur.
3. **Değiştir:** Aynı yöntemi farklı ölçü veya biçimde tekrar et.
4. **Teslim et:** Ders sonunda istenen dosyaları ve ekran görüntülerini üret.

Sadece videoyu veya metni takip ederek oluşan dosya, tek başına öğrenildiğini göstermez. Ekrana bakmadan benzer bir varlığı yeniden kurabiliyorsan konu yerleşmeye başlamıştır.

## Dosya ve klasör standardı

Her proje için şu düzeni kullan:

    ProjeAdi/
      00_Referans/
      01_Blender/
      02_High/
      03_Low/
      04_Texture/
      05_Export/
      06_Unreal/
      07_Render/

Blender dosyalarını sürümleyerek kaydet: Sandik_v001.blend, Sandik_v002.blend gibi. Final_final_son.blend türü belirsiz adlar yerine artan sürüm numarası kullan. Dışa aktarılan dosyalara SM_Sandik_A.fbx veya SK_Karakter_A.fbx gibi anlamlı adlar ver. SM, Static Mesh; SK, Skeletal Mesh anlamına gelir.

## Ölçülebilir kalite kontrol listesi

Bir modeli tamamladığını söylemeden önce şunları kontrol et:

- Model gerçek veya tasarlanan ölçeğe uyuyor mu?
- Scale uygulanmış mı ve origin mantıklı yerde mi?
- Görünmeyen, üst üste binen veya açıkta kalan yüzler var mı?
- Normaller doğru yöne bakıyor mu?
- Siluet, kameranın beklenen uzaklığında okunuyor mu?
- UV adaları gereksiz biçimde çakışıyor mu?
- Benzer parçaların texel density değeri tutarlı mı?
- Normal map yönü ve renk uzayı doğru mu?
- LOD geçişleri rahatsız edici mi?
- Collision oynanışı doğru temsil ediyor mu?
- Unreal içe aktarımında uyarı oluşuyor mu?
- Dosya adları ve klasör düzeni başka birinin anlayacağı kadar açık mı?

## Kullanılacak araçlar

- Blender: modelleme, UV, rig, animasyon ve temel texture işlemleri
- Unreal Engine: varlık doğrulama, malzeme, collision, LOD ve performans testi
- İsteğe bağlı doku aracı: Substance 3D Painter, ArmorPaint, Quixel Mixer veya Blender
- İsteğe bağlı görsel düzenleyici: Krita veya GIMP
- Sürüm kontrolü: Git; büyük ikili dosyalar için gerekirse Git LFS

Bu eğitim belirli bir ücretli araca bağımlı değildir. Temel uygulamalar Blender ve Unreal Engine ile tamamlanabilir.

## GitHub'da yayınlarken

- Depoya bir lisans eklemeden önce hangi kullanım haklarını vermek istediğine karar ver.
- Başkasına ait model, konsept, doku veya görseli izinsiz yükleme.
- Referans görselleri depoya eklemek yerine mümkünse kaynak sayfasına bağlantı ver.
- Büyük .blend, .fbx ve texture dosyaları deponun boyutunu hızla artırır; örnek dosyaları seçerek koy veya Git LFS kullan.
- README içine kendi ilerleme görsellerini, kullanılan yazılımları ve çalışma süresini ekle.

## Ana resmî kaynaklar

- [Blender Kullanım Kılavuzu](https://docs.blender.org/manual/en/latest/)
- [Blender eğitim ve destek sayfası](https://www.blender.org/support/tutorials/)
- [Unreal Engine belgeleri](https://dev.epicgames.com/documentation/en-us/unreal-engine/)
- [Epic Games FBX içerik hattı](https://dev.epicgames.com/documentation/en-us/unreal-engine/fbx-content-pipeline)

Bu bağlantılar ek okuma içindir. Eğitimi tamamlamak için yabancı dil bilmen gerekmez; derslerde geçen bütün temel terimler ilk kullanıldıkları yerde Türkçe olarak açıklanır.
