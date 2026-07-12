# Proje Kilometre Taşları

Bu bölüm, derslerin “okundu” olarak değil, çalışan ürünlerle tamamlanmasını sağlar. Örnek proje: üçüncü şahıs bakış açılı küçük bir **Kristal Toplama Arenası**. Aynı adımları korku, platform, yarış veya FPS fikrine uyarlayabilirsiniz.

## K0 — Proje sözleşmesi

Bir sayfalık tasarım yazın:

- Oyuncu 30 saniye içinde ne yapıyor?
- Kazanma ve kaybetme koşulu nedir?
- Klavye/fare ve gamepad kontrolleri nelerdir?
- Hedef platform ve kare hızı nedir?
- İlk sürümde kesinlikle olmayacak üç özellik nedir?

**Çıkış ölçütü:** UE 5.6.1 ile açılan boş Git deposu, doğru `.gitignore`, `Content/Maps/L_Prototype` haritası ve tek commit.

## K1 — Gri kutu oynanış

Model ve güzel ışık kullanmadan zemin, rampalar ve engeller kurun. Karakter hareket etsin; beş kristali toplayınca kapı açılsın. Kristal davranışını `BP_PickupBase`, iletişimi `BPI_Interactable` veya bir Actor Component ile kurun.

**Test:** Aynı kristal iki kez puan vermemeli. Oyuncu alan dışına düşerse başlangıç noktasına dönmeli. Haritayı yeniden açınca kırık referans olmamalı.

## K2 — C++ omurga

Can, puan veya etkileşim gibi tekrar kullanılan çekirdek davranışlardan en az birini C++ sınıfına taşıyın. Görsel ayarlar Blueprint çocuk sınıfında kalsın. `UPROPERTY` ile gerekli alanları Editor'e, `UFUNCTION` ile gerekli olayları Blueprint'e açın.

**Çıkış ölçütü:** Editor kapalıyken Development Editor derlemesi hatasız; ardından proje açılıp Blueprint çocuk sınıfı test edilmiş olmalı.

## K3 — Sunum katmanı

- Materyal instance ile üç kristal çeşidi
- Idle/Walk/Run/Jump animasyonları
- Can/puan HUD'u ve duraklatma menüsü
- Toplama sesi ve Niagara efekti

**Test:** 16:9 ve 16:10 ekran önizlemelerinde UI taşmamalı. Efektler oynanış durumunu değiştirmemeli; yalnızca geri bildirim üretmeli.

## K4 — Yapay zekâ veya ağ seçimi

**Tek oyunculu rota:** NavMesh üzerinde devriye gezen, oyuncuyu görünce kovalayan ve görüş kaybolunca son konuma giden düşman.

**Çok oyunculu rota:** İki istemci kristal toplayabilsin; puanı yalnızca sunucu değiştirsin ve GameState/PlayerState üzerinden herkes görsün.

**Çıkış ölçütü:** En az üç başarısız durumun videosu veya test notu: engel arkasında görüş, istemci gecikmesi, oyuncunun oyundan çıkması gibi.

## K5 — Kayıt ve veri

Ayarları ve ilerlemeyi ayırın. Ses seviyesi, dil ve grafik ayarları kullanıcı profilinde; açılan bölüm ve en yüksek skor ilerleme kaydında olsun. Kayıt yoksa güvenli varsayılanlar üretin. Bozuk kayıt durumunda oyun çökmemeli.

## K6 — Performans bütçesi

Hedef donanım ve bütçe yazın. 60 FPS için toplam kare yaklaşık 16,67 ms'dir. `stat unit`, `stat gpu` ve Unreal Insights ile ölçüm alın. Bir optimizasyon yapmadan önce ve sonra aynı sahne/kamera koşulunda sonuçları kaydedin.

**Çıkış ölçütü:** “Daha hızlı hissettiriyor” değil; ölçüm tablosu ve açıklanan darboğaz.

## K7 — Paket ve yayın adayı

Development paketi üretin; başka bir klasörde veya mümkünse başka bilgisayarda çalıştırın. Ardından Shipping paketi oluşturun. Menüde oyundan çıkış, varsayılan harita, kaydetme yolu, çözünürlük ve ses testlerini yapın.

### Yayın kontrol listesi

- [ ] Paket temiz makinede açılıyor.
- [ ] Klavye/fare ve seçtiğiniz gamepad test edildi.
- [ ] Başlangıç, kazanma, kaybetme, yeniden başlatma döngüsü çalışıyor.
- [ ] Paket içinde geliştirici konsoluna ihtiyaç yok.
- [ ] Kullanılmayan büyük varlıklar ve test haritaları pakete girmiyor.
- [ ] Lisans ve üçüncü taraf bildirimleri hazır.
- [ ] GitHub README'sinde kurulum, kontroller, UE sürümü, görseller ve bilinen sorunlar var.

## K8 — Öğretilebilirlik

Projeyi başka birine verin. Sözlü yardım etmeden README'yi izleyerek projeyi açmasını ve bir küçük değişiklik yapmasını isteyin. Takıldığı noktalar belgelerin eksikleridir. Bir projenin profesyonel sayılması yalnızca koduna değil, devredilebilir olmasına da bağlıdır.
