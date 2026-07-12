# 03 — Rig, Weight ve Animation

## Static mi skeletal mı?

Kapı menteşe gibi rigid parçalardan oluşuyorsa ayrı static mesh/component veya bone sistemi düşünülebilir. Karakter gibi sürekli deforme olan model skeletal mesh ister.

## İskelet

Root bone tüm karakterin temelidir. Pelvis, spine, neck, head, arm ve leg hiyerarşisi parent-child dönüşleri taşır. Kemik yönü ve scale export pipeline'ında tutarlı olmalıdır.

## Skinning

Vertex'ler bir veya daha fazla kemiğin etkisine weight değerleriyle bağlanır. Toplam etki normalize edilir. Omuz, kalça, dirsek ve dizde yanlış weight çökmeye veya lastik gibi uzamaya yol açar.

## Weight paint testi

Yalnız T/A pose'da bakma. Dirsek 90 derece, diz bükülme, omuz yukarı, kalça dönüş ve ekstrem pozlarla test et. Deformasyona göre topology ve ağırlığı birlikte düzelt.

## IK ve FK

FK kolu omuzdan ele sırayla döndürür. IK eli hedefe koyar ve zinciri çözer. Yürüyüşte ayak yerleştirme, elin silaha tutunması ve animation rig araçlarında IK yararlıdır.

## Animation ilkeleri

Timing, spacing, anticipation, follow-through, arcs ve weight hissini çalış. Teknik olarak doğru keyframe hareketi iyi animation anlamına gelmez.

## Root motion

Hareket animation kökünden gelebilir veya gameplay movement tarafından sürülebilir. Saldırı/dodge gibi hassas hareketlerde root motion yararlı; multiplayer ve kontrol tasarımı etkisini düşün.

## Unreal aktarımı

Mesh ve skeleton FBX ile, animation aynı veya ayrı FBX olarak aktarılabilir. Unreal import'ta doğru Skeleton seç, animation frame aralığı ve root motion ayarını kontrol et.

## Kaynaklar

- Blender skinning: https://docs.blender.org/manual/en/3.4/animation/armatures/skinning/introduction.html
- Unreal skeletal import: https://dev.epicgames.com/documentation/unreal-engine/importing-skeletal-meshes-using-fbx-in-unreal-engine

