# 02 — Level, Actor ve Component Mantığı

## Hedef

Unreal dünyasının temel yapı taşlarını ayırmak; bir etkileşimli kapıyı tekrar kullanılabilir Component yaklaşımıyla tasarlamak.

## Sınıf, asset ve instance

**Sınıf** tarif, **instance** o tariften üretilmiş canlı nesnedir. `BP_Door` bir Blueprint Class asset'i; level'a koyduğunuz `BP_Door_C_0` onun instance'ıdır. Instance üzerindeki `Instance Editable` özellikleri farklı olabilir.

**Actor**, dünyada bulunabilen, Transform'a sahip temel varlıktır. **Component**, Actor'a eklenen uzmanlaşmış parçadır:

- `SceneComponent`: konum/dönüş/ölçek hiyerarşisine katılır.
- `StaticMeshComponent`: statik geometri çizer.
- `BoxComponent`: overlap/collision alanı sağlar.
- `AudioComponent`: ses oynatır.
- `ActorComponent`: Transform gerektirmeyen yeniden kullanılabilir mantık taşır.

Bir Actor'ın bir **Root Component**'i olur. Alt Scene Component'lerin Transform'u root'a göre görecelidir. Kapı kanadı yanlış noktada dönüyorsa sorun çoğu zaman pivot veya component hiyerarşisidir.

## Collision temeli

Collision üç cevap kullanır: `Ignore`, `Overlap`, `Block`. Kanal, “hangi tür şey?” sorusunu; cevap ise “onunla ne yapayım?” sorusunu yanıtlar. Örneğin etkileşim çizgisi için özel `Interactable` trace channel açıp kapının bu kanalı Block etmesini sağlayabilirsiniz.

Overlap olayı için genellikle iki tarafın collision ayarları uyumlu ve `Generate Overlap Events` açık olmalıdır. Görsel mesh ile collision şeklinin aynı olması şart değildir; basit collision daha ucuz ve öngörülebilirdir.

## Mini uygulama: Etkileşimli kapı

1. `BP_Door` adlı Actor Blueprint oluşturun.
2. Root olarak `SceneComponent`, altına `Frame`, `DoorLeaf` Static Mesh component'leri ekleyin.
3. `DoorLeaf` pivotu menteşede değilse araya `Hinge` Scene Component koyun; kanadı onun altına bağlayın.
4. `bIsOpen` boolean, `OpenAngle` float (varsayılan 90), `OpenDuration` float değişkenleri ekleyin.
5. Timeline'da 0–1 arası yumuşak bir float track oluşturun.
6. Update sırasında `Lerp (Rotator)` ile kapalı ve açık dönüşü hesaplayıp Hinge'e `Set Relative Rotation` uygulayın.
7. `Interact` adlı function yazın: açıksa Reverse, kapalıysa Play; durumu güncelleyin.

Akış özeti:

```text
Interact
  -> Branch(bIsOpen)
      True  -> Timeline Reverse
      False -> Timeline Play
  -> Set bIsOpen = NOT bIsOpen
```

Bu ilk sürüm tek oyuncu içindir. Ağ dersinde kapı durumunun yalnız sunucuda değiştirilip istemcilere çoğaltılması ele alınır.

## Composition neden değerlidir?

Her etkileşimli nesneyi `BP_InteractableBase` sınıfından türetmek bir süre sonra kalıtım ağacını şişirir. Bunun yerine `BPI_Interactable` ile “etkileşilebilir” sözleşmesi, `AC_Highlight` ile vurgu davranışı eklenebilir. Kapı, sandık ve NPC farklı sınıflar olmasına rağmen ortak yeteneği composition ile taşır.

## Yaşam döngüsü

- Construction Script: Editor'de property değişince de çalışabilir; ağır veya kalıcı yan etkili iş koymayın.
- BeginPlay: Oyun başladığında runtime hazırlığı.
- Tick: Etkinse her kare çağrılır. Her Actor'a gereksiz Tick açmak büyüyen projede maliyetlidir.
- EndPlay: Level geçişi, destroy veya oyun kapanışı gibi bitişlerde temizlik.

Sürekli Tick yerine olay, timer veya Timeline çoğu oyun mantığında daha anlaşılırdır.

## Sık hatalar

- Kapıyı dünya koordinatında döndürüp farklı konuma taşındığında bozulmasına yol açmak.
- Timeline Update'e pahalı arama (`Get All Actors of Class`) koymak.
- Collision preset adını kontrol etmeden “No Collision” bırakmak.
- Component referansını başka Actor sanıp cast etmeye çalışmak.
- Construction Script'te rastgele değer üretip her derlemede sahneyi değiştirmek.
- Actor instance'larını kopyaladıktan sonra hepsinde aynı benzersiz ID'yi bırakmak.

## Alıştırmalar

1. Kapıya kilitli durum ve anahtar gereksinimi ekleyin; UI doğrudan kapıyı cast etmesin.
2. Açılma yönünü oyuncunun konumuna göre seçin.
3. `AC_InteractableHighlight` component'i yazıp kapı ve sandığa ekleyin.
4. Collision görünümünü `show collision` konsol komutuyla inceleyin.

## Resmî kaynaklar

- [Actors](https://dev.epicgames.com/documentation/en-us/unreal-engine/actors-in-unreal-engine)
- [Components](https://dev.epicgames.com/documentation/en-us/unreal-engine/components-in-unreal-engine)
- [Collision](https://dev.epicgames.com/documentation/en-us/unreal-engine/collision-in-unreal-engine---overview)
- [Actor yaşam döngüsü](https://dev.epicgames.com/documentation/en-us/unreal-engine/unreal-engine-actor-lifecycle)

