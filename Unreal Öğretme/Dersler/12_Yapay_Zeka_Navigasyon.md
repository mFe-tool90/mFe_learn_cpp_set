# 12 — Yapay Zekâ, Navigation ve Behavior Tree

## Hedef

NavMesh üzerinde devriye gezen, oyuncuyu algılayıp kovalayan ve görüş kaybolunca son bilinen konumu araştıran AI kurmak.

## Parçalar

- **NavMesh:** Collision geometrisinden yürünebilir alan üretir.
- **AIController:** AI Pawn'ın karar ve possession tarafıdır.
- **AI Perception:** Görme/işitme gibi algılardan Actor güncellemeleri üretir.
- **Blackboard:** Karar sisteminin kullandığı anahtar-değer hafızası.
- **Behavior Tree:** Selector, Sequence, Decorator, Service ve Task düğümleriyle karar akışı.
- **EQS:** Çevredeki aday noktaları üreterek test/puanlama yapar; ilk AI için şart değildir.

Unreal Behavior Tree olay odaklı çalışmaya uygundur. Her kare service ile tüm dünyayı taramak yerine perception olayı Blackboard'u günceller; decorator observer ilgili dalı yeniden değerlendirir.

## Mini uygulama: Devriye ve kovalamaca

1. Level'a `NavMeshBoundsVolume` koyup oynanış alanını kapsayın; `P` ile yeşil NavMesh'i görün.
2. `BP_GuardCharacter`, `BP_GuardAIController` oluşturun. Character'ın AI Controller Class ve Auto Possess AI ayarlarını doğrulayın.
3. Blackboard anahtarları: `TargetActor` (Object/Actor), `LastKnownLocation` (Vector), `PatrolPoint` (Vector).
4. AI Perception Sight ayarlarını Controller'a ekleyin; oyuncunun algılanabilir olmasını sağlayın.
5. Algı güncellenince hedef görülüyorsa TargetActor ve son konumu yazın; kaybolunca TargetActor'ı temizleyip son konumu koruyun.
6. Behavior Tree önceliği:

```text
Root
 -> Selector
    -> Sequence [TargetActor is set]
       -> Move To TargetActor
       -> Attack Task
    -> Sequence [LastKnownLocation is set]
       -> Move To LastKnownLocation
       -> Wait/Search
       -> Clear LastKnownLocation
    -> Patrol branch
```

7. Play sırasında Behavior Tree debugger'da seçili AI instance'ın aktif dalını izleyin.

## Nav ve hareket sorunları

`Move To` başarısızsa önce hedefin NavMesh üzerinde olup olmadığını, agent radius/height ile Character capsule uyumunu, kapıların nav obstacle davranışını ve hedef kabul yarıçapını kontrol edin. “AI bozuk” demeden önce path following debug verisini inceleyin.

## Karar ile eylemi ayırma

Behavior Tree “hangi eylem?”i seçer; saldırı component'i eylemin kurallarını uygular. Task içinde uzun, stateful Blueprint akışları yazmak yerine açıkça tamamlanan/başarısız olan task tasarlayın. Latent task abort edildiğinde temizlik yapın.

## Sık hatalar

- NavMeshBoundsVolume ekleyip build/coverage kontrol etmemek.
- Blackboard key type'ını yanlış seçmek.
- Service'te her 0.0 saniyede oyuncu aramak.
- Selector/Sequence mantığını ters anlamak.
- Task'ı `Finish Execute` etmeden ağacı kilitlemek.
- AI Perception affiliation ayarlarını gözden kaçırmak.
- Attack mesafesi ile MoveTo acceptance radius'unu uyumsuz yapmak.

## Alıştırmalar

1. Rastgele devriye yerine dört PatrolPoint dolaştırın.
2. İşitme algısı ekleyip görüşten farklı araştırma süresi kullanın.
3. Cover noktası seçmek için basit EQS hazırlayın.
4. İki AI'nın aynı dar noktada sıkışmasını gözlemleyip avoidance seçeneklerini araştırın.
5. Behavior Tree dal değişimini gameplay debugger ile belgeleyin.

## Resmî kaynaklar

- [Navigation System](https://dev.epicgames.com/documentation/en-us/unreal-engine/navigation-system-in-unreal-engine)
- [Behavior Trees](https://dev.epicgames.com/documentation/en-us/unreal-engine/behavior-trees-in-unreal-engine)
- [Behavior Tree overview](https://dev.epicgames.com/documentation/en-us/unreal-engine/behavior-tree-in-unreal-engine---overview)
- [AI Perception](https://dev.epicgames.com/documentation/en-us/unreal-engine/ai-perception-in-unreal-engine)

