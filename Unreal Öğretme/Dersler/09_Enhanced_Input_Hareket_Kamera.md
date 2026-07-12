# 09 — Enhanced Input, Hareket ve Kamera

## Hedef

Ham tuşlardan bağımsız Input Action tasarlamak; klavye/gamepad hareketini Character ve kamera akışına bağlamak.

## Dört temel parça

- **Input Action (IA):** “Move”, “Look”, “Jump”, “Interact” gibi oyuncu niyeti.
- **Input Mapping Context (IMC):** Bu niyetin hangi fiziksel girdilere bağlandığı ve bağlam önceliği.
- **Modifier:** Ham değeri dönüştürür; dead zone, negate, swizzle gibi.
- **Trigger:** Eylemin ne zaman tetiklendiğini tanımlar; pressed, hold, tap, chord gibi.

`IA_Move` için Axis2D, `IA_Look` Axis2D, `IA_Jump` Digital, `IA_Interact` Digital seçin. `IMC_Gameplay` içine WASD ve gamepad stick eşlemelerini ekleyin. W/S ve A/D değerlerini doğru eksenlere çevirmek için Negate/Swizzle modifier'larını kullanın.

## Mapping Context ekleme

Yerel oyuncunun `EnhancedInputLocalPlayerSubsystem`'ine BeginPlay/PawnClientRestart gibi uygun noktada context eklenir. Aynı context'i tekrar tekrar eklemediğinizi kontrol edin. UI açıldığında daha yüksek öncelikli `IMC_Menu` ekleyip gameplay context'ini kaldırabilir veya girdileri tüketebilirsiniz.

## C++ bağlama özeti

```cpp
void AKursCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);
    auto* Enhanced = CastChecked<UEnhancedInputComponent>(PlayerInputComponent);
    Enhanced->BindAction(MoveAction, ETriggerEvent::Triggered,
                         this, &AKursCharacter::Move);
    Enhanced->BindAction(JumpAction, ETriggerEvent::Started,
                         this, &ACharacter::Jump);
    Enhanced->BindAction(JumpAction, ETriggerEvent::Completed,
                         this, &ACharacter::StopJumping);
}
```

`Build.cs` içinde `EnhancedInput` modülünü eklemek gerekebilir. Input Action asset referanslarını Blueprint child üzerinde atayın ve null kontrolü yapın.

## Kamera yönüne göre hareket

Move Axis2D `(X,Y)` değerini doğrudan dünya X/Y sanmayın. Controller yaw dönüşünden forward/right yönleri çıkarın:

```text
Control Rotation -> keep Yaw only
Forward = GetForwardVector
Right   = GetRightVector
AddMovementInput(Forward, Move.Y)
AddMovementInput(Right, Move.X)
```

Third Person karakterde Spring Arm kamera çarpışmasını yönetir. Character'ın `Use Controller Rotation Yaw` ve CharacterMovement `Orient Rotation to Movement` ayarları birlikte düşünülmelidir; çelişkili ayarlar titreme/yanlış yön oluşturabilir.

## Mini uygulama: Oyun ve menü bağlamı

1. Gameplay action/context asset'lerini oluşturun.
2. Klavye ve gamepad ile hareket/bakış test edin.
3. `IA_Pause` ile `WBP_Pause` açın.
4. Menü açılınca `Set Input Mode Game and UI`, mouse cursor true; kapanınca `Game Only`, cursor false yapın.
5. Aynı Escape girdisinin hem menü açıp hem anında kapatmamasını trigger/context önceliğiyle çözün.
6. Sensitivity ve invert-Y ayarlarını modifier veya kod katmanında tasarlayın.

## Sık hatalar

- Eski Axis Mapping eğitimiyle Enhanced Input asset'lerini karıştırmak.
- Mapping Context'i hiçbir Local Player subsystem'ine eklememek.
- `Triggered` ile her kare çağrılan eylemde tek seferlik işlem yapmak.
- UI açılırken input mode/cursor/focus ayarlarını eksik bırakmak.
- Gamepad dead zone'u hesaba katmamak.
- Input Action asset'i null iken bind etmeye çalışmak.
- Dünya yönüyle kamera yönünü karıştırmak.

## Alıştırmalar

1. Koşma için Hold trigger ve stamina şartı ekleyin.
2. Araç için ayrı Mapping Context oluşturup possess sırasında değiştirin.
3. Tuş yeniden eşleme ekranı için kullanıcı ayar akışını taslak olarak çizin.
4. Gamepad stick ve mouse için ayrı hassasiyet uygulayın.

## Resmî kaynaklar

- [Enhanced Input](https://dev.epicgames.com/documentation/en-us/unreal-engine/enhanced-input-in-unreal-engine)
- [Input overview](https://dev.epicgames.com/documentation/en-us/unreal-engine/input-overview-in-unreal-engine)
- [Third Person template](https://dev.epicgames.com/documentation/en-us/unreal-engine/third-person-template-in-unreal-engine)

