# 08 — Gameplay Framework: Doğru Bilgiyi Doğru Sınıfa Koymak

## Hedef

GameInstance, GameMode, GameState, PlayerController, PlayerState, Pawn ve Character rollerini ayırmak.

## Sınıfların görevleri

- **GameInstance:** Uygulama açılışından kapanışa kadar yaşar; level geçişinde kalır. Yerel oturum servisi ve profil koordinasyonu için uygundur. Ağda kendiliğinden ortak değildir.
- **GameMode:** Eşleşmenin kurallarını, spawn ve kazanma akışını yönetir. Yalnız sunucuda bulunur.
- **GameState:** Herkesin görmesi gereken eşleşme durumunu taşır: kalan süre, takım skoru, maç aşaması.
- **PlayerController:** Bir oyuncunun karar/girdi tarafıdır; kendi istemcisinde ve sunucuda karşılığı bulunur. UI sahipliği için uygundur.
- **PlayerState:** Oyuncu Pawn değişse de süren ve diğer oyunculara çoğaltılacak bilgiler: isim, skor, takım.
- **Pawn:** Controller tarafından possess edilebilen dünya temsili.
- **Character:** Capsule, Skeletal Mesh ve CharacterMovement sunan Pawn türü.
- **HUD:** Eski Canvas HUD ve/veya Widget'ları koordine edebilir; modern projede UMG çoğunlukla PlayerController üzerinden yönetilir.

## Akış örneği

Oyuncu bağlanır -> GameMode uygun PlayerController/Pawn sınıflarını üretir -> Controller Pawn'ı possess eder -> PlayerState ortak oyuncu verisini taşır -> GameState eşleşme zamanını paylaşır.

Tek oyuncuda her sınıf aynı makinede olduğu için yanlış yerleşim gizlenebilir. Multiplayer başladığında Client'ın GameMode'a erişememesi veya GameInstance verisinin diğer makineye gitmemesi hatayı ortaya çıkarır.

## Mini uygulama: Süreli kristal maçı

1. `GM_CrystalMatch` GameMode oluşturun; varsayılan Pawn/Controller/State sınıflarını atayın.
2. GameMode maç başlangıcında bir timer başlatsın; Tick kullanmayın.
3. Kalan süreyi `GS_CrystalMatch` GameState'te tutun ve değişimi yayınlayın.
4. Her oyuncunun skoru `PS_CrystalPlayer` PlayerState'te olsun.
5. Kazanma kontrolünü GameMode yapsın; UI yalnız GameState/PlayerState'i gözlemlesin.
6. PlayerController HUD'u oluşturup owning player olarak kendini versin.

Sorumluluk cümlesi: **Kural GameMode'da, ortak sonuç State'te, sunum PlayerController/UI'da.**

## Possession örneği

Oyuncu karakterden araca geçiyorsa PlayerController aynı kalır, eski Pawn unpossess olur, araç Pawn possess edilir. Skoru Character'da tutarsanız araç değişiminde kaybedebilirsiniz; PlayerState bu yüzden doğru yerdir.

## Sık hatalar

- GameMode'dan client UI güncellemeye çalışmak.
- Kalıcı ayarları level Actor'ında tutmak.
- Her şeyi GameInstance'a koyup global bağımlılık yaratmak.
- Pawn öldüğünde kaybolmaması gereken skoru Pawn'da saklamak.
- `Get Player Character(0)` ile çok oyunculu sahipliği varsaymak.
- GameMode override'ını doğru map/world settings'e atamamak.
- UI için Owning Player vermeyip split-screen/ağ senaryosunu bozmak.

## Alıştırmalar

1. Character'ı yok edip yeniden spawn edin; skorun PlayerState'te kaldığını doğrulayın.
2. Bir araç Pawn oluşturup aynı PlayerController ile possess edin.
3. Main menu ve oyun map'inde farklı GameMode kullanın.
4. Her framework sınıfı için “ömrü”, “sunucu/istemci varlığı” ve “örnek veri” tablosu hazırlayın.

## Resmî kaynaklar

- [Gameplay Framework](https://dev.epicgames.com/documentation/en-us/unreal-engine/gameplay-framework-in-unreal-engine)
- [Gameplay Framework hızlı referans](https://dev.epicgames.com/documentation/en-us/unreal-engine/gameplay-framework-quick-reference-in-unreal-engine)
- [Possessing Pawns](https://dev.epicgames.com/documentation/en-us/unreal-engine/possessing-pawns-in-unreal-engine)

