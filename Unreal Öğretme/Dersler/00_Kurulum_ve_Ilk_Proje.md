# 00 — Kurulum, Sürümler ve İlk Proje

## Hedef

Unreal Engine, Visual Studio ve proje şablonlarının görevini ayırmak; UE 5.6.1 ile tekrar açılabilen temiz bir eğitim projesi oluşturmak.

## Kavramlar

**Engine**, oyunu çalıştıran render, fizik, ses, ağ ve varlık sistemlerinin bütünüdür. **Editor**, bu engine'i kullanarak seviye ve içerik ürettiğiniz araçtır. **Proje**, size ait kaynak kodu, ayarlar ve varlıklardır. **Template** ise başlangıç düzenidir; bitmiş oyun değildir.

Blueprint projesi oluşturmak C++ eklemeyi engellemez. Daha sonra `Tools > New C++ Class` ile ilk C++ sınıfını eklediğinizde Unreal, `Source` klasörünü ve IDE dosyalarını üretir. Başlangıçta C++ kullanacağınızı biliyorsanız doğrudan C++ şablonu seçmek derleyici kurulumunu erken doğrular.

## Kurulum iş akışı

1. Epic Games Launcher içinden UE **5.6.1** kurulumunu doğrulayın. Engine seçeneklerinde hedef platform bileşenlerini ekleyin.
2. Visual Studio Installer'da C++ masaüstü ve C++ oyun geliştirme iş yüklerini, güncel Windows SDK'yı seçin.
3. Unreal Project Browser'da `Games > Third Person`, `C++`, `Desktop`, `Maximum Quality`, `Starter Content: Off` seçin.
4. Proje yolunda mümkünse kısa ASCII karakterler kullanın: `D:\UEProjects\KristalArena`. Eğitim klasörünün Türkçe olması sorun değildir; fakat bazı eski harici araçlar proje yolundaki özel karakterlerle zorlanabilir.
5. Projeyi `KursProjesi` adıyla oluşturun. İlk shader hazırlığı zaman alabilir; bu bir kilitlenme değildir.
6. Editor açılınca `Edit > Project Settings > Maps & Modes` bölümünü, sonra `Platforms > Windows` ayarlarını inceleyin. Bilmediğiniz ayarı rastgele değiştirmeyin.
7. `File > Save All`, ardından Editor'ü kapatıp `.uproject` dosyasından yeniden açın.

## İlk doğrulama

`Play` düğmesinin yanındaki menüden **Selected Viewport**, **New Editor Window** ve **Standalone Game** farklı test biçimleridir. PIE (Play In Editor) hızlı iterasyon içindir; paketlenmiş oyunla birebir aynı değildir.

C++ projesinde Visual Studio çözümünü açın ve yapılandırmayı `Development Editor`, platformu `Win64` seçin. Editor kapalıyken bir kez derleyin. Hata varsa Output penceresindeki ilk gerçek `error` satırını bulun; son satır çoğu zaman yalnızca “build failed” özetidir.

## Mini uygulama: İlk değişiklik

1. Haritayı `Content/Maps/L_KursBaslangic` olarak kaydedin.
2. Sahneye bir Cube ekleyip adını `SM_TestPlatform` yapın.
3. Transform değerini `(Location X=300, Y=0, Z=100)` olarak girin.
4. Play sırasında platforma yürüyün.
5. Stop deyin; Play sırasında yapılan değişikliklerin çoğunun kalıcı olmadığını gözlemleyin.

Bu ayrım önemlidir: **Edit World** kalıcı içeriktir, **Play World** geçici çalışma kopyasıdır.

## Sürüm uyumluluğu notu

Bu kurs UE 5.6.1'e göre uygulanır. Epic bağlantıları 5.x'in güncel sayfasını açabilir. Sağ üstteki sürüm seçicisinden 5.6 seçin. Bir eğitim videosunda UE4'e ait `Edit > Project Settings > Input` eksen eşlemeleri görülürse, bu kurstaki Enhanced Input dersini izleyin; yeni projelerde varlık tabanlı sistem tercih edilir.

## Sık hatalar

- **Engine'i Visual Studio sanmak:** Editor içerik üretir; C++ derleyicisi Visual Studio bileşenlerinden gelir.
- **Projeyi bulutla canlı eşlenen klasöre koymak:** OneDrive benzeri araçlar kilitli ara dosyalarda sorun çıkarabilir.
- **Her uyarıyı hata saymak:** Sarı uyarıları okuyun ama önce kırmızı derleme hatasını çözün.
- **Engine klasörünü değiştirmek:** Başlangıçta `Engine/Source` yerine yalnızca kendi `Project/Source` alanınızda çalışın.
- **Sürüm yükseltirken tek kopya kullanmak:** Önce commit/backup alın, sonra “Open a Copy” ile deneyin.

## Alıştırmalar

1. Blank ve Third Person şablonlarını ayrı projelerde açıp klasör/ayar farklarını yazın.
2. Bir Blueprint projesine boş bir Actor C++ sınıfı ekleyin; oluşan klasörleri not edin.
3. `Development Editor` ile `Development` hedeflerinin neden farklı olduğunu araştırıp iki cümleyle açıklayın.
4. Projenizin UE sürümünü ve kurulum gereksinimlerini anlatan beş satırlık README hazırlayın.

## Resmî kaynaklar

- [Unreal Engine'i kurma](https://dev.epicgames.com/documentation/en-us/unreal-engine/install-unreal-engine)
- [Yeni proje oluşturma](https://dev.epicgames.com/documentation/en-us/unreal-engine/creating-a-new-project-in-unreal-engine)
- [Visual Studio kurulumu](https://dev.epicgames.com/documentation/en-us/unreal-engine/setting-up-visual-studio-development-environment-for-cplusplus-projects-in-unreal-engine)

