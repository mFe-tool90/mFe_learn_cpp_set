# 05 — Character ve Enhanced Input

## Asset'ler

En az şu asset'leri oluştur:

- IA_Move: Axis2D
- IA_Look: Axis2D
- IA_Jump: Digital
- IMC_Default: tuş ve gamepad eşlemeleri

Mapping Context'i Local Player Enhanced Input subsystem'e ekle. Context öncelikleri UI, araç kullanımı ve farklı karakter kontrol şemaları arasında geçiş sağlar.

## Build.cs

Enhanced Input kullanıyorsan module bağımlılığına EnhancedInput eklenmelidir. Header include etmek tek başına linker/module bağımlılığını çözmez.

## Character bileşenleri

- Capsule: ana collision
- SkeletalMesh: görsel karakter
- CharacterMovement: yürüme, düşme, ağ hareketi
- SpringArm: üçüncü şahıs kamera mesafesi/collision
- Camera: görüntü

## Input bağlama

SetupPlayerInputComponent içinde UEnhancedInputComponent'e cast edip action'ları fonksiyonlara bağla. Move değeri FVector2D olarak okunur; Controller yaw yönünden forward/right vektörleri çıkarılıp AddMovementInput çağrılır.

## Input yaşam aşaması

- Started: ilk etkinleşme
- Triggered: koşul sağlandığı sürece
- Completed: bittiğinde
- Canceled: trigger tamamlanmadan kesildiğinde

Jump için Started/Completed, sürekli Move için Triggered uygun olabilir.

## Context ekleme zamanı

LocalPlayer ve Controller hazır olduğunda ekle. Possession veya BeginPlay sıralamasını ve multiplayer sahipliğini düşün. Aynı context'i tekrar tekrar eklememek için yaşam döngüsünü açık yönet.

## Debug

Enhanced Input için resmî debug komutlarını kullan; güncel belgede showdebug enhancedinput örneği bulunur. Input Action asset türü, context önceliği, trigger/modifier ve controller possession durumunu kontrol et.

## Kaynak

https://dev.epicgames.com/documentation/unreal-engine/enhanced-input-in-unreal-engine

