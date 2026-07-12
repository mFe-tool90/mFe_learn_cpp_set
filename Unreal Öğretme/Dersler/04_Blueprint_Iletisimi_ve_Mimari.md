# 04 — Blueprint İletişimi ve Sağlam Mimari

## Hedef

Cast, Blueprint Interface, Event Dispatcher ve Actor Component seçeneklerini doğru soruna uygulamak; bağımlılığı azaltmak.

## Önce referansı bul

İletişim iki ayrı sorudur: “Hangi nesneyle konuşacağım?” ve “Hangi mesajı göndereceğim?” Cast yalnız ikinci sorunun tür kontrolüdür; nesneyi bulmaz. Bir overlap olayındaki `Other Actor`, line trace `Hit Actor`, spawn dönüş değeri veya editörde atanmış property gerçek referans kaynaklarıdır.

## Dört yaklaşım

### Doğrudan referans

Kapının düğmesi yalnız belirli bir kapıyı kontrol edecekse `BP_Door` referansı açık ve basittir. Details panelinden atanabilir. Sıkı bağ bilinçliyse kötü değildir.

### Cast

Elinizde `Actor` referansı var ve onun `BP_PlayerCharacter` olduğundan eminseniz cast ile özel üyelerine erişirsiniz. Her Tick cast etmek yerine sonucu uygun zamanda saklayın. Birçok sınıfı desteklemek için zincirleme cast mimari kokudur.

### Blueprint Interface

“Bu nesne etkileşimi kabul ediyor mu?” sorusuna uygundur. `BPI_Interactable` içinde `Interact(Interactor)` fonksiyonu tanımlayın. Kapı, sandık ve NPC interface'i farklı uygular. Interface veri saklamaz ve ortak implementation sağlamaz; sözleşmedir.

### Event Dispatcher

Bir üretici, onu dinleyenleri bilmeden olay yayınlar. Buton `OnPressed`, sağlık component'i `OnHealthChanged` yayınlar. UI veya kapı bind olur. Nesne ömrü değişiyorsa bind/unbind zamanını yönetin.

### Actor Component

Ortak durum ve davranış gerekir: `AC_Health`, can değeri, hasar fonksiyonu ve değişim dispatcher'ını birlikte taşır. Composition, sınıf mirasına göre farklı Actor türlerine kolay eklenir.

## Mini uygulama: Etkileşim sistemi

1. `BPI_Interactable` oluşturup `Interact(Interactor Actor)` ve `GetInteractionText` ekleyin.
2. Player Character'da kamera merkezinden kısa `Line Trace By Channel` yapın.
3. Hit Actor `Does Implement Interface` ise metni UI'ye olayla gönderin.
4. Enhanced Input `IA_Interact` tetiklendiğinde aynı referansa `Interact (Message)` çağrısı yapın.
5. Kapı interface'i açılma için, kristal toplama için uygulasın.

UI, hit Actor'ı her kare cast etmemeli. Daha iyi akış:

```text
Character detects target change
 -> OnInteractionTargetChanged(Target, Text)
 -> PlayerController/HUD receives event
 -> Widget updates once
```

## Bağımlılık yönü

Alt seviye sağlık component'inin belirli `WBP_HUD` sınıfını bilmesi yanlıştır. Sağlık sistemi olay yayınlar; sunum katmanı dinler. Böylece aynı sistem AI üzerinde UI olmadan çalışabilir ve otomatik test edilebilir.

`GameInstance` her şeye erişilen küresel depo değildir. Level geçişinde kalması gereken oturum bilgileri için uygundur; level içi kapı referanslarını orada saklamak geçersiz referanslara yol açar. Subsystem'ler de amaçları anlaşılmadan “global manager” diye kullanılmamalıdır.

## Sık hatalar

- `Get All Actors of Class` ile her iletişimde nesne aramak.
- Interface çağrısından önce gereksiz cast yapmak.
- Dispatcher'a birden fazla bind olup olayı tekrar çalıştırmak.
- Widget'ın Character iç işleyişini doğrudan değiştirmesi.
- Level Blueprint'e yeniden kullanılacak oyun sistemi yazmak.
- Circular dependency: Character HUD'u, HUD Character sınıfını hard reference eder ve ana asset zinciri büyür.

## Alıştırmalar

1. Kapı, ışık anahtarı ve NPC için aynı interface'i üç farklı şekilde uygulayın.
2. `AC_Health` component'i oluşturun; `OnHealthChanged` ve `OnDeath` olaylarını ekleyin.
3. HUD'u Character'dan ayırıp yalnız eventlerle besleyin.
4. Reference Viewer ile değişiklikten önce/sonra bağımlılık grafiğini karşılaştırın.
5. Bir dispatcher bind işlemini iki kez yaparak hatayı üretin, sonra yaşam döngüsünü düzelterek çözün.

## Resmî kaynaklar

- [Blueprint iletişimi](https://dev.epicgames.com/documentation/en-us/unreal-engine/blueprint-communication-usage-in-unreal-engine)
- [Blueprint Interface](https://dev.epicgames.com/documentation/en-us/unreal-engine/blueprint-interface-in-unreal-engine)
- [Event Dispatcher](https://dev.epicgames.com/documentation/en-us/unreal-engine/event-dispatchers-in-unreal-engine)
- [Actor Components](https://dev.epicgames.com/documentation/en-us/unreal-engine/adding-components-to-an-actor-in-unreal-engine)

