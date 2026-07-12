# Proje 1 — 2B Platform Oyunu

## Öğrettikleri

Input, velocity, gravity, collision, state machine, animation, camera, collectible, UI, checkpoint ve level design.

## Minimum sürüm

- Sağa/sola hareket
- Zıplama
- Tek platform level'ı
- Beş collectible
- Bitiş kapısı
- Düşünce yeniden başlama

## Hareket

Yatay acceleration/deceleration, maksimum hız, havada kontrol ve coyote time ayarlarını veri olarak tut. Jump buffer, oyuncu yere değmeden az önce basılan zıplamayı kısa süre saklar.

## Durumlar

Idle, Run, Jump, Fall, Hurt, Dead. Animation state ile gameplay state'i kör biçimde aynı enum'a bağlama; görsel state gameplay verisinden türetilebilir.

## Milestone

1. Gün: kapsül/kutu ile hareket
2. Gün: zıplama ve kamera
3. Gün: collectible ve skor
4. Gün: ölüm/checkpoint
5. Gün: animation/ses/UI
6. Gün: level polish
7. Gün: paketleme ve test

## Ek görevler

Moving platform, düşman patrol, dash, duvar zıplama ve gamepad desteğini sırayla ekle. Her özellikten sonra level'ı bitirilebilir durumda tut.

