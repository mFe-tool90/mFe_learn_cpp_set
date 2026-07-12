# 05 — Kaynak Kontrolü, Git ve Ekip Düzeni

## Hedef

Unreal projesini GitHub'a uygun hâle getirmek; binary asset çakışmalarını azaltan çalışma alışkanlığı kazanmak.

## Neyi neden saklıyoruz?

Kaynak kontrolü yalnız yedek değildir. Değişimin kim tarafından, neden ve hangi sürümde yapıldığını gösterir; çalışan duruma dönmeyi ve ekipte paralel çalışmayı sağlar.

Commit edilmesi gereken temel alanlar:

```text
Config/
Content/
Plugins/          # size ait veya dağıtım izni olanlar
Source/
KursProjesi.uproject
KursProjesi.sln   # genellikle yeniden üretilebilir, şart değil
```

Üretilen/geçici alanlar: `Binaries/`, `DerivedDataCache/`, `Intermediate/`, `Saved/`, `.vs/`. Bunları GitHub'ın UnrealEngine `.gitignore` şablonuyla dışlayın. `Content` içindeki `.uasset` ve `.umap` binary olduğu için Git LFS kullanmak depo boyutunu ve indirme davranışını yönetir; LFS tek başına merge edilebilir yapmaz.

## İş akışı

1. Çalışmaya başlamadan `git pull` ve durum kontrolü yapın.
2. Küçük bir iş seçin: “kapı etkileşim mesajı” gibi.
3. İlgili level/asset için ekip arkadaşınızla sahiplik anlaşın. Perforce kilitlemeye daha yatkındır; Git ekibinde de binary asset sahipliği açık olmalıdır.
4. Değiştirin, Editor'de compile/save/test edin.
5. `git status` ile beklenmeyen büyük veya geçici dosyaları bulun.
6. `git diff` C++/Config metnini gösterir; Blueprint için Editor diff araçlarını kullanın.
7. “changes” değil, `Add interaction prompt event` gibi niyeti anlatan commit yazın.

## Mini uygulama: Güvenli özellik dalı

- `feature/interaction-prompt` branch'i açın.
- Bir Widget ve onu besleyen dispatcher değişikliği yapın.
- Değişiklik öncesi/sonrası ekran görüntüsünü PR açıklamasına koyun.
- Test adımlarını yazın: proje sürümü, harita, PIE modu, beklenen sonuç.
- Main ile çakışma varsa binary dosyaları körlemesine birleştirmeyin; hangi sürümün temel alınacağını ekipçe seçip diğer değişikliği yeniden uygulayın.

## Unreal'a özel ekip kuralları

- Aynı persistent level'ı herkesin değiştirmesi yerine One File Per Actor/World Partition veya level instance/sublevel yaklaşımını proje ihtiyacına göre değerlendirin.
- Blueprint değişikliklerini küçük tutun; dev grafikte iki kişinin farklı alanı değiştirmesi yine aynı `.uasset` dosyasında çakışabilir.
- Redirector düzeltmesi ve toplu klasör taşıma, ekip duyurusuyla yapılmalıdır.
- Engine yükseltmesi ayrı branch ve temiz commit'te yapılır; tüm ekip aynı engine sürümünü kullanır.
- Marketplace içeriğinin lisansı GitHub'da yeniden dağıtıma izin vermeyebilir.

## Sık hatalar

- DerivedDataCache'i commit edip depoyu gigabaytlarla şişirmek.
- `.uasset` dosyasını metin sanıp merge aracıyla bozmak.
- Aynı level'da iki kişinin habersiz çalışması.
- `Saved/Autosaves` içeriğini ana kaynak sanmak.
- Engine sürüm yükseltmesini özellik değişiklikleriyle aynı commit'e karıştırmak.
- API anahtarları ve servis parolalarını Config dosyasına koyup GitHub'a göndermek.

## Alıştırmalar

1. Boş Unreal projesinde doğru `.gitignore` ile ilk commit'i oluşturun.
2. Yanlışlıkla eklenmiş `Intermediate` dosyasını diskte silmeden Git takibinden çıkarma adımlarını araştırın.
3. İki branch'te aynı Blueprint'i değiştirip çakışma senaryosunu test deposunda gözlemleyin.
4. PR şablonuna UE sürümü, test haritası, test adımları ve varlık lisansı alanı ekleyin.

## Resmî kaynaklar

- [Unreal Engine source control](https://dev.epicgames.com/documentation/en-us/unreal-engine/source-control-in-unreal-engine)
- [Editor içinde source control](https://dev.epicgames.com/documentation/en-us/unreal-engine/using-source-control-in-the-unreal-editor)
- [GitHub UnrealEngine gitignore](https://github.com/github/gitignore/blob/main/UnrealEngine.gitignore)

