# 03 — Input, Hareket ve Kamera

## Fiziksel tuş ile eylemi ayır

Kod “W basıldı” yerine “MoveForward değeri geldi” demelidir. Böylece klavye, gamepad, erişilebilirlik ve tuş değiştirme kolaylaşır.

## Input türleri

- Digital: basılı/basılı değil
- Axis: -1 ile 1 gibi sürekli değer
- 2D axis: gamepad stick veya WASD birleşimi
- Triggered/started/completed: eylem yaşam aşamaları

## Hareket vektörü

İleri ve sağ girişini doğrudan toplarsan çaprazda uzunluk sqrt(2) olur ve oyuncu daha hızlı gider. Vektörü maksimum 1 uzunluğa sınırla.

## Kamera göreli hareket

Üçüncü şahıs oyunda W dünya X ekseni değil, kameranın yere izdüşen ileri yönüdür. Kamera pitch'ini doğrudan kullanırsan oyuncu yukarı/aşağı hareket edebilir. Yatay yönü çıkar ve normalize et.

## Character controller ve rigid body

Character controller kontrollü hareket, basamak ve zemin davranışı için uygundur. Rigid body fizik kuvvetleriyle etkileşir. Oyuncuyu her frame transform teleport ederek fizik çözümünü atlamak çarpışma sorunları yaratabilir.

## Kamera sistemleri

- First person
- Third person spring arm
- Fixed camera
- Top-down/isometric
- Rail camera
- Cinematic camera

Kamera collision, smoothing, FOV, shoulder swap ve motion sickness seçeneklerini düşün.

## Geri bildirim

Input alındığını yalnız hareketle değil animasyon, ses, kamera, VFX ve UI ile de bildir. Ancak screen shake ve motion blur için ayar/erişilebilirlik seçeneği sun.

## Alıştırmalar

1. WASD ve gamepad için ortak Move action tasarla.
2. Çapraz hız problemini çöz.
3. Kamera göreli hareketi vektörlerle açıkla.
4. Sprint ve stamina ekle; her frame yerine doğru zaman/event modelini seç.

