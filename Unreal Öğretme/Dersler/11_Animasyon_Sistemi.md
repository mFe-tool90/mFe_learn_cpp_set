# 11 — Karakter Animasyon Sistemi

## Hedef

Skeleton, Skeletal Mesh, Animation Sequence, Animation Blueprint, State Machine ve Montage rollerini ayırmak.

## Varlık zinciri

**Skeletal Mesh** deformasyon alan karakter geometrisidir. **Skeleton**, kemik hiyerarşisi ve uyumluluk temelidir. **Animation Sequence**, zaman içindeki kemik pozlarıdır. **Animation Blueprint (AnimBP)** runtime'da hangi pozun üretileceğine karar verir. **Montage**, saldırı/yeniden doldurma gibi kontrollü tek seferlik akışları slotlar üzerinden oynatır.

AnimBP iki ana alana sahiptir:

- **Event Graph / Thread-safe update:** hız, havada olma, yön gibi karar verilerini hesaplar.
- **AnimGraph:** state machine, blend ve pose düğümleriyle son pozu üretir.

Gameplay mantığını AnimBP içine taşımayın. Animasyon, karakter durumunu gözlemleyip sunar; hasar vermek veya mermi harcamak esas gameplay sisteminin sorumluluğudur.

## Mini uygulama: Locomotion

1. Karakter Skeletal Mesh'ine doğru AnimBP atayın.
2. `Speed = Velocity.Size2D()` ve `bIsInAir = CharacterMovement.IsFalling()` değerlerini alın.
3. Idle/Walk/Run için 1D Blend Space hazırlayın: 0, yürüme ve koşma hızlarına örnekler koyun.
4. State Machine: `Locomotion`, `JumpStart`, `JumpLoop`, `JumpEnd` durumlarını kurun.
5. Geçişlerde yalnız boolean değil, sequence remaining time gibi koşullar kullanın.
6. Anim Preview ve PIE içinde farklı hızları test edin.

## Saldırı montage akışı

1. Attack Montage oluşturun ve `UpperBody` slotu kullanın.
2. AnimGraph'ta locomotion pose ile slotu gerekirse `Layered Blend Per Bone` üzerinden birleştirin.
3. Hasar penceresi için Anim Notify/Notify State ekleyin.
4. Notify, silah component'ine “vuruş kontrolü yap” mesajı versin; doğrudan düşmana sabit hasar yazmasın.
5. Montage interrupted ve completed yollarını ayrı ele alıp saldırı kilidini her ikisinde temizleyin.

## Root motion ve in-place

In-place animasyonda dünya hareketini CharacterMovement, görsel pozu animasyon sağlar. Root motion'da hareket animasyon kökünden gelir. Ağ, kontrol hissi ve level collision gereksinimine göre seçin. Tek bir projede bilinçsiz karışım ayak kayması ve otorite sorunlarına yol açar.

Retargeting, farklı iskeletler arasında animasyon aktarmayı sağlar. UE5 IK Rig/IK Retargeter akışı kemik eşlemesi ve retarget pose gerektirir. Sonucu eller, ayaklar, root ve oran farklarıyla test edin.

## Sık hatalar

- AnimBP'de her update pahalı Actor araması yapmak.
- Cast sonucunu her kare yeniden bulmak; cached property access seçeneklerini değerlendirmemek.
- State transition'larda iki yönü aynı anda doğru yapıp zıplama yaratmak.
- Montage slotunu AnimGraph'a eklememek.
- Notify'nin ağda otomatik olarak güvenli gameplay otoritesi sağladığını sanmak.
- Skeleton uyumluluğunu yalnız kemik isimlerine bakarak varsaymak.
- Foot sliding'i hız/Blend Space ayarı yerine rastgele play rate ile örtmek.

## Alıştırmalar

1. Sekiz yönlü locomotion için 2D Blend Space kurun.
2. Crouch state ve ayrı hız ekleyin.
3. Saldırı combo'sunu montage section'larıyla tasarlayın.
4. Bir animasyonu IK Retargeter ile başka karaktere aktarın; sorunları belgeleyin.
5. Attack notify sırasında istemcinin değil sunucunun hasar kararını vermesini ağ dersiyle birleştirin.

## Resmî kaynaklar

- [Animation Blueprints](https://dev.epicgames.com/documentation/en-us/unreal-engine/animation-blueprints-in-unreal-engine)
- [State Machines](https://dev.epicgames.com/documentation/en-us/unreal-engine/state-machines-in-unreal-engine)
- [Animation Montages](https://dev.epicgames.com/documentation/en-us/unreal-engine/animation-montage-in-unreal-engine)
- [IK Rig Retargeting](https://dev.epicgames.com/documentation/en-us/unreal-engine/ik-rig-animation-retargeting-in-unreal-engine)

