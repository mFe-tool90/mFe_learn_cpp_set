# 13 — UMG: HUD, Menü ve Kullanıcı Arayüzü

## Hedef

Farklı ekranlarda çalışan, olayla güncellenen ve doğru input focus kullanan HUD/duraklatma menüsü oluşturmak.

## UMG yapısı

Widget Blueprint'in **Designer** alanı hiyerarşi ve görsel düzeni, **Graph** alanı davranışı yönetir. Canvas Panel her şey için varsayılan çözüm değildir. Horizontal/Vertical Box, Overlay, Grid, Size Box ve Scale Box ile niyeti anlatan responsive hiyerarşi kurun.

Anchor, öğenin ekran değişiminde hangi referans noktasına bağlı kalacağını belirler. Alignment, widget'ın kendi boyutuna göre pivotudur. DPI Scaling farklı çözünürlüklerde fiziksel okunabilirliği etkiler.

## Mini uygulama: Olay tabanlı HUD

1. `WBP_HUD` oluşturun; can için Progress Bar, puan için Text ekleyin.
2. PlayerController BeginPlay'de bir kez `Create Widget` çağırıp referansı saklasın ve `Add to Viewport` yapsın.
3. Owning Player olarak ilgili PlayerController'ı verin.
4. Character'daki Health Component `OnHealthChanged` olayına HUD/Controller üzerinden bind olun.
5. Widget function'ı `SetHealth(Current, Max)` ile oranı hesaplayıp gösterimi güncellesin.
6. Her kare property binding kullanmak yerine değer değiştiğinde event push edin.

Bu yaklaşım veri akışını açık eder ve gereksiz Tick benzeri UI değerlendirmesini azaltır.

## Duraklatma menüsü

```text
IA_Pause
 -> Create once / Set Visibility Visible
 -> Set Game Paused(true)
 -> Set Input Mode UI Only (Widget to Focus)
 -> Set Show Mouse Cursor(true)
```

Devam butonunda tersini uygulayın. Paused durumundayken gerekli input action/widget olaylarının çalışabilmesi için ilgili ayarları test edin. Menü, pause yapan oyuncuya ait olmalıdır.

## UI mimarisi

Widget doğrudan GameMode'a puan yazmamalı. UI bir komut niyeti yayınlar; Controller veya servis kuralları uygular. Görüntülenen veri event/delegate veya view-model benzeri katmandan gelir. Liste öğelerini tekrar kullanmak için User Widget şablonları oluşturun.

Türkçe karakterleri destekleyen lisanslı font kullanın. Text türünü tercih etmek yerelleştirme yolunu açık tutar. Kontrast, yazı boyutu, yalnız renge dayanmayan bilgi, gamepad focus ve ekran okuyucu erişilebilirliği düşünülmelidir.

## Sık hatalar

- BeginPlay veya Tick'te tekrar tekrar Widget yaratmak.
- Owning Player vermemek.
- Widget property binding'lerinde pahalı cast/arama yapmak.
- Her öğeyi Canvas'a mutlak piksel konumuyla dizmek.
- Input Mode değiştirip focus/cursor'u unutmamak.
- Widget gizlenince delegate bağlarını ve referans ömrünü yönetmemek.
- Shipping build'de çıkış butonu koymamak.

## Alıştırmalar

1. 16:9, 16:10 ve ultrawide preview'da HUD'u test edin.
2. Klavye, mouse ve gamepad ile kullanılabilen pause menüsü yapın.
3. Can azalınca yalnız sayı değil renk/ikon/animasyon geri bildirimi ekleyin.
4. Ayar satırlarını tekrar kullanılabilir `WBP_SettingRow` widget'ına ayırın.
5. UI güncellemelerini Unreal Insights Slate alanında gözlemleyin.

## Resmî kaynaklar

- [UMG Quick Start](https://dev.epicgames.com/documentation/en-us/unreal-engine/umg-ui-designer-quick-start-guide-in-unreal-engine)
- [Widget oluşturma](https://dev.epicgames.com/documentation/en-us/unreal-engine/creating-widgets-in-unreal-engine)
- [Widget şablonları](https://dev.epicgames.com/documentation/en-us/unreal-engine/creating-umg-widget-templates-in-unreal-engine)
- [UMG optimizasyonu](https://dev.epicgames.com/documentation/en-us/unreal-engine/optimization-guidelines-for-umg-in-unreal-engine)

