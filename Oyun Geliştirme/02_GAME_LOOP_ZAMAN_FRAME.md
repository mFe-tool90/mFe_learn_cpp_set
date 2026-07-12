# 02 — Game Loop, Zaman ve Frame

## Basit döngü

    while (oyunAcik) {
        inputOku();
        dunyaGuncelle(deltaTime);
        ekraniCiz();
    }

Gerçek motorlar pencere mesajı, fizik, animation, audio, networking ve render thread gibi daha karmaşık aşamalar içerir. Temel fikir input–simulation–render çevrimidir.

## Delta time neden gerekir?

Her frame konuma 1 eklemek 60 FPS'te saniyede 60, 120 FPS'te 120 birim hareket üretir. Hız saniye başına tanımlanır:

    konum += hiz * deltaTime;

Bu yöntem değişken frame rate'te yaklaşık bağımsız hareket sağlar.

## Sabit fizik adımı

Fizik simülasyonları değişken büyük adımlarda kararsız olabilir. Fixed timestep bir accumulator ile sabit küçük adımlar çalıştırır. Render farklı hızda yapılabilir ve iki fizik durumu arasında interpolation uygulanabilir.

## Spiral of death

Bir frame çok uzar, sistem açığı kapatmak için çok sayıda fizik adımı çalıştırır, frame daha da uzar. Frame delta'sını sınırlamak, maksimum alt adım sayısı ve performans bütçesi gerekir.

## Tick her şey için gerekli mi?

Hayır. Her Actor'ın her frame tick etmesi büyük projede maliyet yaratır. Event, timer, animation notify, overlap ve async callback kullan. Tick gerekiyorsa kapalı başlatıp yalnız aktif durumda açmayı düşün.

## Oyun zamanları

- Real time: gerçek geçen süre
- Game time: pause veya time dilation'dan etkilenebilir
- Fixed simulation time: fizik adımı
- Network/server time: makineler arası senkron durum

Cooldown ve save timestamp için hangi zaman türünü kullandığını açık seç.

## Frame bütçesi

60 FPS yaklaşık 16.67 ms, 30 FPS yaklaşık 33.33 ms frame süresi verir. CPU game thread, render thread ve GPU'nun hangisinin sınır olduğunu profiling ile bul.

## Alıştırmalar

1. Delta time kullanmayan hareketi farklı FPS'te karşılaştır.
2. Timer ile her frame tick arasındaki farkı göster.
3. 60 FPS için sistemlere basit ms bütçesi dağıt.
4. Pause sırasında çalışması ve durması gereken sistemleri listele.

