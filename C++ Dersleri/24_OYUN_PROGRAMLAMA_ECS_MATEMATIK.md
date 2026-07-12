# 24 — Oyun Programlama için C++ ve ECS

Oyun programlama; input, simülasyon, fizik, yapay zekâ, ses ve render sistemlerinin zaman içinde birlikte çalışmasıdır. Motor kullanmak bu temelleri gereksiz yapmaz; onları hazır bileşenler üzerinden yönetmeni sağlar.

## Oyun döngüsü

Basit fikir:

    while (oyunAcik) {
        olaylariOku();
        guncelle(deltaTime);
        ciz();
    }

Değişken delta time, hareketi saniye cinsinden ölçekler:

    konum += hiz * deltaTime;

Fizik için sabit zaman adımı daha kararlı olabilir:

    biriken += kareSuresi;
    while (biriken >= sabitAdim) {
        fizikGuncelle(sabitAdim);
        biriken -= sabitAdim;
    }

“Spiral of death” yaşamamak için kare süresini ve tur sayısını sınırlamak gerekir. Render konumu iki fizik durumu arasında interpolate edilebilir.

## Vektör matematiği

2B vektör:

    struct Vec2 {
        float x{};
        float y{};
    };

    Vec2 operator+(Vec2 a, Vec2 b)
    {
        return {a.x + b.x, a.y + b.y};
    }

Uzunluk, normalize, dot product ve dönüşüm temel araçlardır. Sıfır vektörü normalize etme. Derece/radyan birimini tür veya isimle açık tut. Motorun koordinat sistemi, eksen yönü ve birim ölçeğini belgele.

## Entity-Component-System düşüncesi

- Entity: Kimlik.
- Component: Veri; Position, Velocity, Health.
- System: Belirli component birleşimini işleyen davranış.

    for (Entity e : hareketEdenler) {
        positions[e] += velocities[e] * dt;
    }

ECS her oyun için şart değildir. Az sayıda farklı nesnede basit composition yeterlidir. Çok sayıda benzer varlık ve veri odaklı işlemde ECS avantaj sağlar. Entity kimliğinde generation sayacı kullanmak, silinmiş kimliğin yanlış yeni varlığı göstermesini önleyebilir.

## Oyun durumu ve kaynaklar

Texture, mesh ve ses dosyasını her varlık için tekrar yükleme. Asset manager kimlikten kaynağa erişim ve cache sağlar. Yükleme başarısızlığı, placeholder ve async yükleme politikası tasarla. GPU kaynağını doğru thread ve yaşam döngüsünde bırak.

Oyun kayıtlarında doğrudan nesne belleğini yazma. Kalıcı kimlik, sürüm ve göç politikası kullan. Runtime pointerlarını kaydetme.

## Determinism

Replay veya ağ senkronizasyonunda aynı girdiyle aynı sonuç gerekebilir. Kayan nokta, iteration sırası, rastgele sayı üretimi ve thread zamanlaması determinism'i etkiler. Rastgele motor seed'ini kayıt altına al; görsel rastgelelikle oyun kuralı rastgeleliğini ayır.

## Unreal bağlantısı

Ana paketteki [Unreal Engine](../Unreal%20Engine/) dersleri Actor, Component, Gameplay Framework ve motor araçlarını; [Unreal C++ Örnekleri](../Unreal%20C++%20Örnekleri/) bölümü motor kod örneklerini içerir. Bu C++ dersindeki yaşam süresi kurallarını Unreal'ın UObject garbage collection sistemiyle karıştırma: UObject pointerları için motorun işaretleme kurallarını izlemek gerekir.

## Sık yapılan hatalar

- Kare başına hareket miktarı kullanıp FPS'e bağlı hız üretmek.
- Her nesneyi derin kalıtım ağacına koymak.
- update içinde sürekli heap allocation yapmak.
- Input'u doğrudan fizik durumuna ve UI'ya bağlamak.
- Ölçmeden “ECS daha hızlıdır” demek.

## Alıştırmalar

1. Sabit timestep kullanan konsol simülasyonu yaz.
2. Vec2 için toplama, skaler çarpma, uzunluk ve normalize testleri yaz.
3. Entity kimliği ve Position/Velocity component depolarıyla küçük hareket sistemi kur.
4. Ana paketteki [Oyun Projeleri](../Oyun%20Projeleri/) planlarından birine bu mimari kararları uygula.

Sonraki ders: [Windows sistem programlamaya giriş](25_WINDOWS_SISTEM_PROGRAMLAMA.md).
