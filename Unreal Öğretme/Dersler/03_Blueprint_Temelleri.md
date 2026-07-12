# 03 — Blueprint Programlama Temelleri

## Hedef

Blueprint'i “kutu bağlama” olarak değil, türleri ve yürütme akışı olan bir programlama dili olarak kullanmak.

## Düğüm ve pin türleri

Beyaz **execution pin**, işlemlerin sırasını belirler. Renkli **data pin**, değer taşır. `Pure` düğümün execution pini yoktur; sonucu gerektiğinde hesaplanır. Aynı pure düğümü grafikte birden fazla noktaya bağlamak beklediğinizden fazla hesaplatabilir.

Temel veri türleri:

- Boolean: doğru/yanlış
- Integer/Integer64: tam sayı
- Float/Double: ondalık sayı
- Name: hızlı kimlik/etiket benzeri ad
- String: işlenen metin
- Text: oyuncuya gösterilen ve yerelleştirilebilen metin
- Vector/Rotator/Transform: uzaydaki değerler
- Object Reference: canlı UObject/Actor referansı
- Class Reference: hangi sınıftan nesne üretileceği

Container türleri: **Array** sıralı liste, **Set** benzersiz öğeler, **Map** anahtar-değer eşleşmesidir.

## Kontrol akışı

`Branch` koşula göre iki yol seçer. `ForEachLoop` her öğeyi işler. `Sequence`, aynı olaydan sıralı çıkışlar üretir fakat mimari ayrıştırma sağlamaz. `DoOnce`, `Gate`, timer ve delay akış kontrolü sağlar; nerede sıfırlandıklarını açıkça tasarlayın.

**Function**, hemen tamamlanır ve dönüş değeri olabilir; latent `Delay` içeremez. **Custom Event**, olay akışında kullanılır, replication ayarı alabilir ve latent node çalıştırabilir. **Macro**, düğüm şablonudur; aşırı kullanım hata izlemeyi zorlaştırır.

## Mini uygulama: Skor sayacı

`BP_GameplayScore` Actor'ı oluşturun:

1. `Score` integer, `TargetScore` integer (10), `bFinished` boolean ekleyin.
2. `AddScore(Amount)` function'ında negatif miktarı engelleyin.
3. `Score = Clamp(Score + Amount, 0, TargetScore)` hesaplayın.
4. Hedefe ulaşıldığında yalnız bir kez `OnTargetReached` dispatcher'ını çağırın.
5. `GetProgress()` pure function'ı `Score / TargetScore` oranını float döndürsün; sıfıra bölmeyi kontrol edin.

Sözde akış:

```text
AddScore(Amount)
 -> Branch(Amount > 0 AND NOT bFinished)
 -> Set Score = Clamp(...)
 -> Branch(Score >= TargetScore)
 -> Set bFinished = true
 -> Call OnTargetReached
```

Bu örnek, UI'nin her kare Score okumak yerine değişim olayına abone olmasına hazırlanır.

## Debug etme

Blueprint Editor üstündeki **Debug Filter** ile doğru instance'ı seçin. Bir execution kablosuna breakpoint koyun. Çalışma durduğunda pin değerlerini inceleyin. `Print String` hızlıdır fakat kalıcı teşhis sistemi değildir; kategori ve bağlam içeren log yaklaşımına geçin.

`Accessed None`, bir Object Reference'ın geçerli nesne göstermediği anlamına gelir. Yalnız `Is Valid` eklemek semptomu gizleyebilir. Referansın ne zaman atanması gerektiğini bulun: spawn sırasında mı, BeginPlay'de mi, başka olayla mı?

## Sık hatalar

- Her kare `Get All Actors of Class` çağırmak.
- `Delay` ile gerçek durum yönetimi yapmaya çalışmak.
- Float değerlerini doğrudan `==` ile karşılaştırmak; tolerans kullanmamak.
- `Text`, `String`, `Name` farkını görmezden gelmek.
- Değişkenleri public açıp herkesin her şeyi değiştirmesine izin vermek.
- Dev Event Graph oluşturup function ve component'lere ayırmamak.
- Cast başarısız çıkışını bağlamamak ve nedenini araştırmamak.

## Alıştırmalar

1. Skoru azaltan fakat sıfırın altına indirmeyen fonksiyon ekleyin.
2. `OnScoreChanged(NewScore, Progress)` dispatcher'ı ile UI güncelleyin.
3. Array içindeki toplama değerlerini Map tabanlı item adetlerine dönüştürün.
4. Bilerek boş referans kullanıp `Accessed None` üretin; breakpoint ile kaynağını belgeleyin.

## Resmî kaynaklar

- [Blueprint'e giriş](https://dev.epicgames.com/documentation/en-us/unreal-engine/introduction-to-blueprints-visual-scripting-in-unreal-engine)
- [Blueprint temel scripting](https://dev.epicgames.com/documentation/en-us/unreal-engine/basic-scripting-with-blueprints-in-unreal-engine)
- [Blueprint debugger](https://dev.epicgames.com/documentation/en-us/unreal-engine/blueprint-debugger-in-unreal-engine)

