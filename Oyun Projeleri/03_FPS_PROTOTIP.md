# Proje 3 — FPS Prototipi

## Hedef

Tek küçük arena, bir hitscan silah, hedef kuklaları, şarjör/reload, can ve skor.

## Sistemler

- First person camera
- Enhanced Input: move/look/fire/reload
- Weapon component veya weapon Actor
- Line trace
- Damage/health component
- Ammo state
- Crosshair ve hit marker
- Target dummy AI/state

## Ateş akışı

Input -> cooldown kontrolü -> ammo azalt -> camera trace -> hit doğrula -> damage uygula -> VFX/ses -> UI güncelle.

Muzzle yönü ile camera trace hedefi arasında ikinci trace gerekebilir; silah duvara yakınken mermi kameradan çıkıyormuş gibi engeli atlamamalıdır.

## Network'e geçiş

Önce tek oyunculu temizle. Sonra server authority, input RPC, fire rate doğrulama, ammo replication, cosmetic multicast ve lag compensation gereksinimini ayrı milestone yap.

## Güvenlik

Client'ın bildirdiği hasar, ammo veya hedefe güvenme. Server silah durumu, zaman ve trace koşullarını doğrular.

