# 15 — Ses, Niagara ve Oynanış Geri Bildirimi

## Hedef

Oyuncunun eyleminin sonucunu ses, parçacık, kamera ve UI ile okunur hâle getirmek; efektleri gameplay kuralından ayırmak.

## Geri bildirim katmanları

Bir vuruşun anlaşılması yalnız damage sayısına bağlı değildir. Animasyon hazırlığı, çarpma sesi, Niagara kıvılcımı, kısa hit-stop/kamera tepkisi ve düşman animasyonu aynı olayı farklı kanallardan anlatır. Her katmanı aşırı kullanmak görüntüyü gürültüye çevirir; öncelik ve süre belirleyin.

**Sound Wave** ses verisidir. **Sound Cue** node tabanlı rastgelelik/karışım sağlar; **MetaSounds** daha programlanabilir ses grafiğidir. **Attenuation** mesafeye ve uzaysal davranışa karar verir. 2D UI sesi ile dünyadaki 3D patlama sesi aynı ayarı kullanmamalıdır.

**Niagara System**, emitter'ları ve kullanıcı parametrelerini birleştirir. Sistem, “hasar ver” kuralı değil görsel sonuç üretmelidir. Oyun kuralını efekt tamamlandığında çalışan rastgele callback'e bağlamak kırılgandır.

## Mini uygulama: Kristal toplama geri bildirimi

1. Lisansı uygun kısa bir `SFX_CrystalPickup` Sound Wave içe aktarın.
2. Sesin normalization/loop ayarını kontrol edin; pickup için loop kapalı olsun.
3. `NS_CrystalBurst` Niagara System oluşturun; kısa ömürlü sprite emitter, renk parametresi ve outward velocity kullanın.
4. Pickup toplanınca sunucu kuralı puanı bir kez versin.
5. Görsel olayda Niagara'yı konumda spawn edin, sesi oynatın, UI skor animasyonunu tetikleyin.
6. Multiplayer'da yalnız ilgili oyuncuya özel UI/ses ile herkese görünmesi gereken dünya efektini ayırın.

## Parametre ve tekrar kullanım

Her kristal rengi için Niagara kopyalamak yerine `User.CrystalColor` parametresi açın. Blueprint/C++ spawn parametresiyle rengi verin. Ses varyasyonu için küçük pitch/volume aralığı monotonluğu azaltabilir; anlaşılabilir kritik sinyallerde aşırı random kullanmayın.

Sık üretilen mermi izi veya çarpma efektinde spawn/destroy maliyeti oluşabilir. Önce profiler ile ölçün; gerekiyorsa pooling düşünün. Premature pooling karmaşık yaşam döngüsü hataları yaratabilir.

## Ses karışımı

Music, SFX, Voice ve UI için Sound Class düzeni kurun. Kullanıcı ses ayarını Sound Mix/Control Bus gibi uygun sisteme uygulayın ve SaveGame/User Settings ile saklayın. Master volume'u her Audio Component'i tek tek gezerek değiştirmeyin.

## Sık hatalar

- Gameplay hasarını Niagara collision'a kontrolsüz bağlamak.
- Tek frame'de aynı sesi onlarca kez oynatıp clipping yaratmak.
- Attenuation olmadan tüm dünya seslerini 2D çalmak.
- Bitmeyen/auto destroy olmayan efektleri level'da biriktirmek.
- Her Tick efekt spawn etmek.
- Particle count, translucency ve overdraw maliyetini görmezden gelmek.
- Telif/lisansı belirsiz ses dosyasını GitHub'a eklemek.

## Alıştırmalar

1. Tek Niagara System'i üç renk parametresiyle tekrar kullanın.
2. Yakın/uzak silah sesi için attenuation eğrisini test edin.
3. SFX ve Music ses kaydırıcılarını oluşturup yeniden açılışta yükleyin.
4. `stat niagara` ve GPU profiler ile yoğun efekt sahnesini ölçün.
5. Renk körlüğünü düşünerek pickup türlerini yalnız renkle değil şekil/sesle de ayırın.

## Resmî kaynaklar

- [Niagara overview](https://dev.epicgames.com/documentation/en-us/unreal-engine/overview-of-niagara-effects-for-unreal-engine)
- [Audio Engine](https://dev.epicgames.com/documentation/en-us/unreal-engine/audio-engine-overview-in-unreal-engine)
- [MetaSounds](https://dev.epicgames.com/documentation/en-us/unreal-engine/metasounds-in-unreal-engine)
- [Sound Attenuation](https://dev.epicgames.com/documentation/en-us/unreal-engine/sound-attenuation-in-unreal-engine)

