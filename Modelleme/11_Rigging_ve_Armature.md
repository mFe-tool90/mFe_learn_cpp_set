# 11 — Rigging ve Armature

**Rigging**, bir mesh'i kontrollü biçimde pozlandırmak ve animasyonlamak için kemik, kontrol, constraint ve deformasyon düzeni kurmaktır. Blender'da kemik yapısına **Armature** denir. Basit bir sandık kapağı için tek kemik yeterliyken insan karakter için deformasyon ve kontrol kemikleri içeren hiyerarşi gerekir.

## Temel terimler

- **Bone:** Hiyerarşide dönüşüm taşıyan kemik öğesi.
- **Joint:** Kemiklerin birleştiği eklem bölgesi.
- **Parent / Child:** Üst kemik hareketinin alt kemiği etkilediği ilişki.
- **Root bone:** Rig'in dünya hareketini yöneten en üst kemik.
- **Deform bone:** Mesh vertex'lerini etkileyen kemik.
- **Control bone:** Animatörün kullandığı, çoğu zaman doğrudan deform etmeyen kontrol.
- **Constraint:** Bir kemiğin konum, dönüş veya hedef davranışını sınırlayan kural.
- **FK:** Kemiklerin zincir boyunca ebeveynden çocuğa döndürüldüğü sistem.
- **IK:** Uç nokta hedefi taşındığında zincirin ara eklemlerinin hesaplandığı sistem.
- **Rest Pose:** Rig'in bağlandığı temel duruş.
- **Pose:** Animasyon sırasında kemik dönüşümleriyle oluşan duruş.

## Kemik hiyerarşisi

İnsan rig'inde örnek sade hiyerarşi:

    root
      pelvis
        spine_01
          spine_02
            neck
              head
            clavicle_l
              upperarm_l
                lowerarm_l
                  hand_l
        thigh_l
          calf_l
            foot_l
              ball_l

Sağ taraf benzer şekilde kurulur. İsim standardında _l ve _r gibi taraf eklerini tutarlı kullanmak simetri araçlarını kolaylaştırır. Unreal'ın mannequin veya hedef animasyon sistemiyle yeniden hedefleme yapacaksan kemik yönleri, adları ve root düzeni proje başlangıcında planlanmalıdır.

## Armature oluşturma

Armature'ı Object Mode'da ekledikten sonra Edit Mode'da kemiklerin rest yapısını düzenlersin. Pose Mode'da poz ve constraint ayarları yapılır. Edit Mode'daki kemik dönüşü ile Pose Mode'daki dönüş aynı şey değildir; rest pose'u geç değiştirmek mevcut animasyon ve skin sonucunu etkileyebilir.

Kemik eklemlerini yalnızca yüzeyde görünen dirsek noktasına değil, gerçek dönüş merkezine yerleştir. Diz ve dirsek tek düzlemde bükülme eğilimindedir; IK'nin hangi yöne bakacağını belirlemek için hafif doğal büküm ve pole target kullanılır.

## FK ve IK ne zaman?

Kol havada serbest salınıyorsa FK doğal yaylar verir. El duvara, masaya veya silaha sabitlenecekse IK hedefi kolaylık sağlar. Ayak zeminde kalırken gövde hareket ediyorsa IK tercih edilir. Profesyonel rig'ler FK/IK geçişi sunabilir; ilk öğrenme projesinde önce iki sistemi ayrı kur.

## Constraint örnekleri

- **IK:** Belirlenen zinciri hedefe uzatır.
- **Copy Rotation:** Başka kemiğin dönüşünü kopyalar.
- **Limit Rotation:** Eklemin fiziksel olmayan yönde dönmesini engeller.
- **Track To / Damped Track:** Kemiği hedefe yöneltir.
- **Child Of:** Kontrolü geçici veya anahtarlanabilir ebeveyne bağlar.

Constraint eklemek rig'i otomatik olarak iyi yapmaz. Sıralarını, uzaylarını ve influence değerlerini anlamadan çok sayıda constraint kullanmak düzeltmesi zor bir sistem yaratır.

## Örnek uygulama: basit iki bacaklı rig

1. Karakter mesh'ini A-pose'da, dünya merkezinde ve scale uygulanmış halde hazırla.
2. Tek kemik ekle, pelvis ve omurga zincirini extrude et.
3. Boyun ve baş kemiklerini kur.
4. Sol köprücük, üst kol, alt kol ve el zincirini oluştur; isimlere _l ekle.
5. Sol bacakta thigh_l, calf_l, foot_l ve ball_l kur.
6. Symmetrize aracıyla sağ tarafı üret; adlandırmanın otomatik eşleştiğini kontrol et.
7. Dünya hareketi için pelvisin üstünde veya ayrı düzende root kemiği tasarla.
8. Sol bacak için foot_ik_l hedefi ve knee_pole_l kontrolü ekle. Bunları deform etmeyen kontrol kemikleri yap.
9. IK constraint'i calf_l zincirine uygula; chain length değerini bacak zincirine göre ayarla.
10. Elleri, ayakları ve omurgayı uç pozlarda test etmeden mesh'i bağlama.

## Rig doğrulama pozları

Rig'i yalnızca nötr halde kontrol etme:

- Kollar yukarı
- Dirsek 120 derece
- Derin çömelme
- Diz yukarı
- Ayak parmağı bükülmesi
- Gövde öne ve yana eğilme
- Baş sağa/sola dönüş

Bu pozlar kemik merkezi, hiyerarşi ve kontrol eksiklerini gösterir. Rig test pozlarını ayrı Action veya Pose Library öğesi olarak saklamak tekrar kontrolde zaman kazandırır.

## Unreal'a uygunluk

Unreal Skeletal Mesh içe aktarımında tek bir tutarlı root hiyerarşisi, uygulanmış transformlar ve desteklenen deformasyon verisi önemlidir. Blender'daki özel kontrol kemikleri motora gitmek zorunda değildir; export sırasında yalnız deform kemiklerini seçmek düzen sağlayabilir. Ancak export sonrası kemik hiyerarşisinin animasyonlarla tamamen aynı kalması gerekir.

## Sık yapılan hatalar

- **Kemikleri yüzey görüntüsüne göre yerleştirmek:** Gerçek eklem merkezi kaçırılır.
- **Rest pose'u geç değiştirmek:** Skin ve animasyonlar kayar.
- **Root düzenini düşünmemek:** Unreal'da root motion ve yerleşim sorunları çıkar.
- **Sol/sağ isimlerini tutarsız kullanmak:** Symmetrize ve araçlar eşleşmez.
- **IK pole target koymamak:** Diz veya dirsek beklenmedik yöne döner.
- **Kontrol ve deform kemiklerini ayırmamak:** Export hiyerarşisi gereksiz karmaşıklaşır.
- **Scale uygulanmamış mesh/armature:** Bağlama ve export sonucu değişebilir.
- **Rig'i uç pozlarda test etmemek:** Sorun animasyon üretildikten sonra fark edilir.

## Alıştırmalar

1. Üç kemikli bir robot kol zinciri kur ve FK ile pozlandır.
2. Aynı kola IK hedefi ve dirsek pole kontrolü ekle.
3. Tek kemikle açılan sandık kapağı rig'i yap.
4. Bir bacak zincirinde pole hedefini farklı konumlara taşıyarak diz yönünü gözle.
5. Basit rig'i Unreal'a aktar; Skeleton Tree içinde hiyerarşiyi kontrol et.

## Teslim çıktısı

- Iki_Bacakli_Rig_v001.blend
- Kemik hiyerarşisi ekran görüntüsü
- FK ve IK kullanılan iki ayrı test pozu
- En az altı uç pozdan oluşan doğrulama sayfası
- Deform ve kontrol kemiklerini ayıran ad listesi
- Unreal'a aktarılacak kemiklerin ve root motion kararının kısa açıklaması

## Resmî kaynaklar

- [Blender armature sistemi](https://docs.blender.org/manual/en/latest/animation/armatures/index.html)
- [Kemik düzenleme](https://docs.blender.org/manual/en/latest/animation/armatures/bones/editing/index.html)
- [Inverse Kinematics](https://docs.blender.org/manual/en/latest/animation/armatures/posing/bone_constraints/inverse_kinematics/introduction.html)
- [Unreal Engine FBX Skeletal Mesh hattı](https://dev.epicgames.com/documentation/en-us/unreal-engine/fbx-skeletal-mesh-pipeline-in-unreal-engine)
- [Unreal Engine IK Rig](https://dev.epicgames.com/documentation/en-us/unreal-engine/unreal-engine-ik-rig)
