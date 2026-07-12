# 07 — Animation, AI, UI ve Save

## Animation pipeline

Skeletal Mesh, Skeleton, Animation Sequence, Animation Blueprint ve Physics Asset ayrı asset'lerdir. State Machine idle/walk/run/jump geçişlerini yönetebilir. Blend Space hız ve yön parametreleriyle animasyonları karıştırır.

Anim notify ayak sesi, saldırı penceresi veya VFX için belirli animation anında event üretir. Gameplay hasarını yalnız görsel notify'a kör bağlarsan network ve frame sorunlarını düşün.

## Retarget

Farklı iskeletler arasında IK Rig/Retargeter iş akışını kullan. Kemik yönü, retarget pose ve root motion ayarlarını kontrol et. İskelet isimlerinin aynı olması tek başına yeterli olmayabilir.

## AI

NavMeshBoundsVolume yürünebilir alanı üretir. AIController Pawn'ı yönetir. Blackboard karar verisini, Behavior Tree akışı taşır. AI Perception oyuncuyu görme/duyma olayları sağlayabilir.

Başlangıç ağacı:

    Selector
      Sequence: Target var -> Move To Target -> Attack
      Sequence: PatrolPoint seç -> Move To PatrolPoint -> Wait

## UI/UMG

Widget oluşturmayı PlayerController/HUD veya uygun UI katmanında yap. Health component event'ini widget'a bağla. Her frame property binding yerine event tabanlı güncelleme düşün.

## SaveGame

USaveGame türevi class'a kalıcı veriyi koy. Slot adı ve kullanıcı index politikasını belirle. Actor pointer yerine kalıcı ID ve veri kaydet. Level yüklenince ID ile eşleştir.

## Kaynaklar

- AI Behavior Tree: https://dev.epicgames.com/documentation/unreal-engine/behavior-tree-in-unreal-engine---overview
- Skeletal Mesh: https://dev.epicgames.com/documentation/unreal-engine/skeletal-mesh-assets-in-unreal-engine

