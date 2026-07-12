# Proje 2 — Unreal 3B Toplama Oyunu

## Hedef

Third Person karakter 10 enerji küresi toplar, kapıyı açar ve çıkışa ulaşır.

## Sistemler

- AAcademyCharacter: hareket ve input
- UHealthComponent: ileride hasar için
- ACollectible: sphere collision ve score value
- ADoor: gerekli skor gelince animasyon/event
- AAcademyGameState: toplam ve toplanan skor
- WBP_HUD: skor göstergesi
- SaveGame: en iyi süre

## Akış

1. Character overlap alanına girer.
2. Client network oyununda server'a güvenli toplama isteği gider.
3. Server collectible'ın geçerli ve yakın olduğunu doğrular.
4. GameState skoru artırır.
5. Collectible yok edilir veya gizlenir.
6. HUD OnRep/event ile güncellenir.
7. Gerekli skor kapıyı açar.

## Asset

İlk hafta küp/küre kullan. Mekanik bitince Blender'da enerji küresi kaidesi ve kapı modeli yap. Pivot/collision/UV pipeline'ını uygula.

## Test

- Aynı küre iki kez sayılmıyor.
- HUD doğru.
- Kapı tam 10'da açılıyor.
- Level yeniden başlayınca durum sıfırlanıyor.
- Save en iyi süreyi koruyor.
- Packaged build doğru map'i açıyor.

