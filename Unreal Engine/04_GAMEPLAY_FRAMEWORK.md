# 04 — Gameplay Framework

## Sınıflar ve görevleri

- GameInstance: Uygulama boyunca ve level geçişlerinde yaşar; oturum/üst seviye servisler.
- GameMode: Maç kuralları ve spawn akışı; network'te yalnız server.
- GameState: Her oyuncunun bilmesi gereken maç durumu; replike edilir.
- PlayerState: Oyuncu adı, skor, takım gibi katılımcı durumu.
- PlayerController: İnsan oyuncunun iradesi, input ve owning-client bağlantısı.
- AIController: AI iradesi.
- Pawn: Controller'ın possess edebildiği dünya bedeni.
- Character: Capsule ve CharacterMovement içeren insan benzeri Pawn.
- HUD/Widget: Oyuncuya bilgi gösterimi.
- PlayerCameraManager: Oyuncu kamera davranışı.

## Veriyi doğru yere koyma

Maç süresi GameState, tek oyuncunun skoru PlayerState, server spawn kuralı GameMode, level arası seçilen karakter GameInstance veya uygun save/subsystem'de olabilir. Her şeyi GameInstance'a koymak global durum sorununa dönüşür.

## Network farkı

GameMode client'ta bulunmaz. Client UI maç skoruna GameMode üzerinden erişmeye çalışırsa multiplayer'da bozulur; GameState kullanılmalıdır. PlayerController her client'ta yalnız kendisi için vardır; tüm oyuncu bilgileri PlayerState'te tutulur.

## Possession akışı

GameMode oyuncu için Pawn spawn eder, PlayerController Pawn'ı possess eder, input Controller/Pawn üzerinden hareket üretir. Ölümde eski Pawn yok edilip yeni Pawn spawn/possess edilebilir; PlayerState skoru korur.

## Subsystem seçimi

Engine, Editor, GameInstance, World ve LocalPlayer ömrüne bağlı subsystem türleri vardır. Servisin kaç dünya/oyuncu için var olması gerektiğine göre seç.

## Alıştırma

Bir takım arena oyunu için şu verilerin yerini belirle: maç süresi, takım skoru, oyuncu skoru, yerel hassasiyet ayarı, aktif Pawn canı, seçilen harita ve save slot'u.

## Kaynak

https://dev.epicgames.com/documentation/unreal-engine/gameplay-framework-in-unreal-engine

