# 08 — Unreal Replication ve Multiplayer

## Temel model

Server yetkilidir. Çoğu Actor varsayılan olarak replicate etmez; C++'ta bReplicates veya Blueprint ayarıyla etkinleştirilir. Yalnız işaretlemek yetmez; property/RPC ve ownership kuralları ayrı tasarlanır.

## Replike property

Header'da Replicated veya ReplicatedUsing, cpp'de GetLifetimeReplicatedProps ve DOREPLIFETIME kullanılır. OnRep fonksiyonu client görsel/UI tepkisi için kullanılabilir; server tarafı davranışını ayrıca yürüt.

## RPC

    UFUNCTION(Server, Reliable)
    void ServerTryInteract(AActor* Target);

Client hedefi önerir; server mesafe, görüş, cooldown ve hedef geçerliliğini doğrular. RPC'yi güven sınırı kabul et.

## Ownership

Client yalnız sahip olduğu Actor/Controller üzerinden server RPC gönderebilir. Dünyadaki rastgele Actor'a client RPC çağrısı koyup çalışmasını bekleme. İstek PlayerController/Pawn/owned component üzerinden yönlendirilebilir.

## Cosmetic ve gameplay ayrımı

Server hasarı ve skoru hesaplar. Client/multicast ses, muzzle flash ve kamera efekti gösterebilir. Görsel event kaybolsa oyun durumu bozulmamalıdır.

## Relevancy ve dormancy

Uzak ve değişmeyen Actor'lar için relevancy, update frequency ve dormancy bant genişliğini azaltır. Ayarları ölçmeden agresif yaparsan geç güncellenme bug'ları oluşabilir.

## Test

PIE'de listen/dedicated server, birden çok client, packet lag/loss emülasyonu ve join-in-progress test et. Packaged client/server davranışını da doğrula.

## Kaynak

https://dev.epicgames.com/documentation/unreal-engine/networking-overview-for-unreal-engine

