# 02 — Blueprint ve C++ Birlikte Kullanımı

Blueprint ve C++ rakip değildir. Sağlam Unreal projeleri çoğunlukla ikisini görevlerine göre birleştirir.

## C++ için uygun işler

- Temel gameplay sistemleri ve kurallar
- Yeniden kullanılabilir component'ler
- Performans kritik veya karmaşık algoritma
- Network authority/replication altyapısı
- Test edilecek çekirdek mantık
- Blueprint'e sunulacak güvenli API

## Blueprint için uygun işler

- Asset referansları ve designer ayarları
- Hızlı prototip
- Level-specific olaylar
- UI düzeni ve basit akış
- Animasyon state bağlantıları
- C++ tarafından sunulan event'lerin içerik tarafı

## Önerilen desen

1. AMyCharacter C++ sınıfı hareket, sağlık ve interaction sözleşmesini tanımlar.
2. BP_MyCharacter bu sınıftan türetilir.
3. Skeletal mesh, animation Blueprint, ses ve görsel asset'ler BP'de atanır.
4. Tasarımcı BlueprintImplementableEvent ile görsel tepki ekler.

## Blueprint callable ve event

    UFUNCTION(BlueprintCallable, Category="Health")
    void ApplyDamage(float Amount);

    UFUNCTION(BlueprintImplementableEvent, Category="Health")
    void OnDeathVisuals();

BlueprintNativeEvent hem C++ varsayılanı hem Blueprint override imkânı sağlar. Her fonksiyonu Blueprint'e açma; küçük ve güvenli arayüz oluştur.

## Değişken görünürlüğü

EditAnywhere her yerde düzenlenebilir; EditDefaultsOnly yalnız class defaults; VisibleAnywhere görünür ama düzenlenmez. BlueprintReadOnly ve BlueprintReadWrite Blueprint erişimini kontrol eder. Private alanı meta AllowPrivateAccess ile açmak mümkün olsa da encapsulation amacını düşün.

## Blueprint performansı

Sorun “Blueprint her zaman yavaş” değildir. Çok sayıda Actor Tick, karmaşık döngü, sık cast/get-all-actors ve ağır per-frame graph sorun yaratır. Unreal Insights ve Blueprint profiler ile ölç.

## Live Coding uyarısı

Fonksiyon gövdesi değişikliklerinde yararlı olabilir. UCLASS/UPROPERTY düzeni, constructor veya header yapısı değiştiğinde editor kapalı tam rebuild daha güvenli olabilir. Önemli asset'leri kaydet ve kaynak kontrolü kullan.

