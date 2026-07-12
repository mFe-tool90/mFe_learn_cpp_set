# Proje 5 — Küçük Multiplayer Arena

Bu proje Unreal single-player temelleri bitmeden yapılmamalıdır.

## Hedef

İki oyuncu, tek arena, 3 dakikalık skor maçı, respawn ve scoreboard.

## Framework

- GameMode: maç kuralı, spawn/respawn, yalnız server
- GameState: süre ve takım/toplam durum
- PlayerState: oyuncu adı ve skor
- PlayerController: yerel UI ve input
- Character: hareket/can/silah

## Milestone

1. İki PIE client hareketi
2. Server damage ve ölüm
3. PlayerState skor
4. GameState süre
5. Respawn
6. Scoreboard
7. Packet lag/loss testi
8. Dedicated server build araştırması

## Test

Client kendine skor veremiyor, GameMode'a client erişimi yok, geç katılan doğru süre/skoru görüyor, ayrılan oyuncu temizleniyor, ölüm iki kez sayılmıyor.

