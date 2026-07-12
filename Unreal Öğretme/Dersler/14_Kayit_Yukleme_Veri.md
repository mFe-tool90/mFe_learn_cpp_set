# 14 — Kayıt/Yükleme ve Veri Odaklı Tasarım

## Hedef

Kalıcı oyuncu verisini runtime Actor referanslarından ayırmak; SaveGame, Data Asset, Data Table ve soft reference rollerini anlamak.

## Üç veri ömrü

- **Runtime state:** Açık level'daki anlık can, kapı instance'ı, aktif mermi.
- **Session state:** Level geçişinde sürebilen seçimler/oturum; GameInstance veya uygun subsystem koordine edebilir.
- **Persistent state:** Uygulama kapandıktan sonra kalması gereken ayar/ilerleme; SaveGame dosyası.

SaveGame içine canlı Actor pointer'ı kaydetmek güvenilir değildir. Bunun yerine kararlı kimlik ve sade veri kaydedin: seviye adı, checkpoint ID, item ID/adedi, transform, görev durumu. Yüklemede dünyadaki sistemi bu veriden yeniden kurun.

## Mini uygulama: Profil ve ilerleme

`SG_PlayerProgress` sınıfında:

```text
SaveVersion: Integer
LastCheckpointId: Name
UnlockedLevelIds: Array<Name>
InventoryCounts: Map<Name, Integer>
BestScore: Integer
```

İş akışı:

1. `Does Save Game Exist` ile slotu kontrol edin.
2. Yoksa `Create Save Game Object` ile varsayılan profil üretin.
3. Varsa yükleyip doğru sınıfa cast edin ve `SaveVersion` doğrulayın.
4. Değişiklikleri tek bir Save Service/GameInstance Subsystem üzerinden yapın.
5. Büyük kayıtları oyun thread'ini durdurmamak için async save/load akışını değerlendirin.
6. Geçici dosya/başarısız yazma ve bozuk veri için güvenli hata mesajı tasarlayın.

## Sürümleme

Proje büyürken save şeması değişir. `SaveVersion` ile eski sürümü tanıyıp migration yapın:

```text
if version == 1:
  old CoinCount -> InventoryCounts["Coin"]
  version = 2
```

Eski kayıtları test fixture gibi saklamak geriye uyumluluğu doğrular. Yükleme başarısızsa dosyayı hemen ezmek yerine backup/yeniden başlatma seçeneği sunun.

## Data Asset ve Data Table

Item tanımı (ad, ikon, ağırlık, sınıf) tasarım verisidir; her item instance'ında kopyalanmamalıdır. Data Asset tek varlık türü ve zengin asset referansları için; Data Table çok sayıda benzer satırı tablo hâlinde düzenlemek için uygundur.

Hard reference, hedef asset'in bağımlılık zincirine katılmasına yol açabilir. İsteğe bağlı büyük içerikte `TSoftObjectPtr`/Soft Object Reference ile asset'i gerektiğinde async yüklemeyi düşünün. Soft reference performansı otomatik çözmez; yükleme yaşam döngüsü tasarlanmalıdır.

## Sık hatalar

- Actor referansını doğrudan SaveGame'e koymak.
- Her coin toplamada diske senkron büyük kayıt yazmak.
- Tek slot adını farklı kullanıcılar için paylaşmak.
- Save sürümü tutmamak.
- Ayar, checkpoint ve anlık combat durumunu tek dev sınıfa doldurmak.
- Load tamamlanmadan veriyi kullanmak.
- İstemcinin multiplayer otoriter ilerlemeyi tek başına kaydetmesine güvenmek.

## Alıştırmalar

1. İki profil slotu ve profil seçme ekranı oluşturun.
2. V1 kaydını V2 inventory Map yapısına migrate edin.
3. Checkpoint ID ile doğru PlayerStart noktasına spawn olun.
4. Item tanımlarını Primary Data Asset'e taşıyın.
5. Bozuk/eksik kayıt senaryosu için kullanıcı dostu geri dönüş tasarlayın.

## Resmî kaynaklar

- [Saving and Loading](https://dev.epicgames.com/documentation/en-us/unreal-engine/saving-and-loading-your-game-in-unreal-engine)
- [Data Driven Gameplay](https://dev.epicgames.com/documentation/en-us/unreal-engine/data-driven-gameplay-elements-in-unreal-engine)
- [Asynchronous Asset Loading](https://dev.epicgames.com/documentation/en-us/unreal-engine/asynchronous-asset-loading-in-unreal-engine)
- [Asset Management](https://dev.epicgames.com/documentation/en-us/unreal-engine/asset-management-in-unreal-engine)

