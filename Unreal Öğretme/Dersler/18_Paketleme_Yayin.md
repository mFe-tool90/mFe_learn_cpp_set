# 18 — Paketleme, Test ve Yayına Hazırlık

## Hedef

Editor dışında çalışan Windows Development ve Shipping paketleri üretmek; cook/package hatalarını sistemli çözmek.

## Build, cook, stage, package

- **Build:** C++ kodu, modül ve plugin binary'lerini derler.
- **Cook:** Asset'leri hedef platformun runtime biçimine dönüştürür.
- **Stage:** Ürünleri geçici dağıtım klasöründe toplar.
- **Package:** Çalıştırılabilir dağıtım yapısını oluşturur.

Editor'de çalışan asset'in pakette bulunması için referans/cook kuralları önemlidir. Dynamic olarak adından yüklenen içerik açıkça cook listesine veya Asset Manager kurallarına gerek duyabilir.

## Paket öncesi kontrol

1. `Project Settings > Maps & Modes` içinde Game Default Map ve Editor Startup Map'i ayırın.
2. GameMode override'larının doğru olduğunu doğrulayın.
3. `Project Settings > Packaging` altında Development ile başlayın.
4. `Save All`, Blueprint compile ve Map Check yapın.
5. Redirector ve kırık referansları temizleyin.
6. Kaynağı belirsiz/Editor-only plugin'leri inceleyin.
7. Windows hedef bileşenlerinin kurulu olduğunu doğrulayın.
8. Paket yolunu proje dışındaki temiz bir klasör seçin.

## Mini uygulama: İki paket

**Development:** `Platforms > Windows > Package Project`. Çıktıyı çalıştırın; Output Log/console ile sorun bulun. Menü, level geçişi, kayıt ve yeniden açılışı test edin.

**Shipping:** Ayarı Shipping'e çevirin. Konsolun kullanılamayacağını varsayın; oyundan çıkış ve hata mesajı UI'da olmalı. Aynı smoke test listesini tekrarlayın.

Paketleme başarısızsa son “AutomationTool exited” satırı asıl sebep olmayabilir. Logda yukarı doğru ilk `Error:`/`Fatal` veya belirli asset yolunu bulun. Bir seferde bir kök nedeni çözün.

## Yayın testi matrisi

| Alan | Test |
|---|---|
| Başlangıç | Doğru map ve GameMode açılıyor |
| Girdi | Klavye/fare, gamepad, pause/focus |
| Grafik | Çözünürlük, fullscreen, scalability |
| Ses | Master/Music/SFX ayarları kaydoluyor |
| Kayıt | İlk açılış, mevcut kayıt, bozuk kayıt |
| Oynanış | Kazanma/kaybetme/restart döngüsü |
| Ağ | Server/client sürüm ve bağlantı akışı |
| Çıkış | Shipping içinde temiz kapanış |

Paket klasörünü zipleyip aynı geliştirme ortamı olmayan bir makinede denemek eksik runtime/varsayım sorunlarını gösterir. Antivirüs uyarıları kod imzalama ve dağıtım itibarıyla ilişkili olabilir; resmi dağıtım platformunun gereksinimlerini izleyin.

## Sık hatalar

- Game Default Map atamayı unutmak ve siyah ekran almak.
- Yalnız PIE test edip paketi son gün üretmek.
- Log'un en alt satırını kök hata sanmak.
- Shipping'de çıkış butonu koymamak.
- Developer asset/test map'lerini gereksiz cook etmek.
- Marketplace içeriğini lisans dışı yeniden dağıtmak.
- Paket çıktısını aynı kaynak proje klasörüne üretmek.
- Başka platform için gerekli SDK'yı kurmadan hedef seçmek.

## Alıştırmalar

1. Bilerek Game Default Map'i boş bırakıp hatayı gözlemleyin, sonra düzeltin.
2. Development ve Shipping paket boyutu/davranış farklarını tabloya yazın.
3. Temiz makine smoke test kontrol listesi oluşturun.
4. Bir paketin logundan ilk gerçek kök hatayı bulma pratiği yapın.
5. GitHub Release için sürüm numarası, changelog ve checksum akışı tasarlayın.

## Resmî kaynaklar

- [Packaging Your Project](https://dev.epicgames.com/documentation/en-us/unreal-engine/packaging-your-project)
- [Sharing and Releasing](https://dev.epicgames.com/documentation/en-us/unreal-engine/sharing-and-releasing-projects-for-unreal-engine)
- [Build configurations](https://dev.epicgames.com/documentation/en-us/unreal-engine/build-configurations-reference-for-unreal-engine)
- [Project Launcher](https://dev.epicgames.com/documentation/en-us/unreal-engine/using-the-project-launcher-in-unreal-engine)

