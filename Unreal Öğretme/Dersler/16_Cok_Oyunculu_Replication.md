# 16 — Çok Oyunculu Oyun ve Replication

## Hedef

Server authority, ownership, replicated property ve RPC kavramlarıyla iki istemcili güvenli bir kristal toplama prototipi kurmak.

## Zihinsel model

Her makine aynı dünya kopyasını çalıştırmaz; her biri kendi nesne örneklerine sahiptir. **Server**, otoriter oyun durumuna karar verir. **Client**, yerel input ve sunumu yapar, sunucudan gelen durumu gösterir. Replication, seçilen Actor/property/olayların ağ üzerinden uygun kopyalara iletilmesidir.

- **Authority:** Bu Actor'ın otoriter kopyası mıyım?
- **Ownership:** Hangi bağlantı bu Actor üzerinden Server RPC gönderebilir?
- **Role:** Yerel kopyanın ağ rolü.
- **Replicated property:** Değer sunucudan istemcilere gider.
- **RepNotify:** Değer ulaştığında sunum/tepki function'ı çalıştırır.
- **Server RPC:** Sahip istemci sunucudan eylem ister; sunucu doğrular.
- **Client RPC:** Sunucu belirli owning client'a mesaj gönderir.
- **NetMulticast RPC:** Sunucudan ilgili kopyalara geçici olay gönderir; kalıcı state yerine kullanılmamalı.

RPC bir “uzaktan güven” değildir. Client `Server_AddScore(9999)` diyorsa sunucu kabul etmemelidir. Client yalnız “toplamayı deniyorum” niyeti gönderir; mesafe, durum ve nesne geçerliliğini server doğrular.

## Mini uygulama: Ağda kristal toplama

1. PIE ayarlarında Number of Players = 2, Net Mode = Play As Listen Server ile başlayın.
2. Pickup Actor'da `Replicates` açın. Toplama collision'ını otoritede değerlendirin.
3. Sunucu, geçerli overlap/interaction sonrası PlayerState skorunu artırıp pickup'ı destroy etsin.
4. PlayerState skorunu Replicated/RepNotify yapın. UI, OnRep/delegate üzerinden güncellensin.
5. Ortak takım skoru gerekiyorsa GameState'te tutun; GameMode yalnız sunucuda kuralı uygulasın.
6. İki pencerenin aynı pickup'ı iki kez puanlamadığını test edin.

Örnek property:

```cpp
UPROPERTY(ReplicatedUsing=OnRep_Score)
int32 Score = 0;

UFUNCTION()
void OnRep_Score();

void AKursPlayerState::GetLifetimeReplicatedProps(
    TArray<FLifetimeProperty>& Out) const
{
    Super::GetLifetimeReplicatedProps(Out);
    DOREPLIFETIME(AKursPlayerState, Score);
}
```

Server'da property değişirken OnRep otomatik client yolu gibi çağrılmayabilir; ortak bildirim fonksiyonunu açıkça tasarlayın.

## State ve event ayrımı

Kapı açık mı? Geç bağlanan oyuncunun da bilmesi gereken **state**; replicated property kullanın. Kısa namlu parlaması **event** olabilir; multicast veya replicated state değişiminden türetilen kozmetik yol düşünün. Reliable RPC'yi her mermi izi için kullanmak kuyruğu doldurabilir; güvenilirlik iş gereksinimidir.

## Character movement

CharacterMovement hazır prediction/correction sistemi sunar. Yeni hareket yeteneğini yalnız Transform multicast ederek yazmak jitter ve hile riski doğurur. Sprint, dash gibi yetenekleri movement prediction modeline uygun tasarlamak ileri konudur; önce hazır CharacterMovement davranışını anlayın.

## Test

Listen Server, dedicated server ile aynı değildir. Paketlenmiş Development build ve ayrı server/client süreçleriyle test edin. Gecikme ve paket kaybı emülasyonunda input tepkisi, tekrar RPC ve düzeltmeleri gözlemleyin. Ağ hataları hızlı yerel bağlantıda saklanır.

## Sık hatalar

- Client'ın GameMode'a erişmesini beklemek.
- Client'ta replicated property Set edip kalacağını sanmak.
- Her şeyi multicast yapmak.
- RPC'yi owner olmayan level Actor üzerinden göndermek.
- Görsel efekti dedicated server'da çalıştırmaya uğraşmak.
- Replicated Actor'ın spawn işlemini client'ta yapmak.
- Reliable RPC'yi yüksek frekansta kullanmak.
- `GetPlayerController(0)` ile uzak oyuncu sahipliğini karıştırmak.

## Alıştırmalar

1. Replicated kapı durumunu geç bağlanan istemciyle test edin.
2. Client'ın sahte toplama isteğini mesafe doğrulamasıyla reddedin.
3. Oyuncu skorunu Character'dan PlayerState'e taşıyın.
4. 150 ms gecikme ve paket kaybında prototipi test edip sorun tablosu çıkarın.
5. Listen ve dedicated server'da UI/kozmetik kod yollarını karşılaştırın.

## Resmî kaynaklar

- [Networking overview](https://dev.epicgames.com/documentation/en-us/unreal-engine/networking-overview-for-unreal-engine)
- [Actor replication](https://dev.epicgames.com/documentation/en-us/unreal-engine/actor-replication-in-unreal-engine)
- [Replicating functions](https://dev.epicgames.com/documentation/en-us/unreal-engine/replicating-functions-in-blueprints)
- [Multiplayer programming quick start](https://dev.epicgames.com/documentation/en-us/unreal-engine/multiplayer-programming-quick-start-for-unreal-engine)

