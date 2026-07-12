# 04 — Hata Mesajı Okuma ve Debug

Kod yazmanın büyük kısmı ilk seferde doğru kod yazmak değil, yanlış davranışın nedenini bulmaktır.

## Üç hata türü

### Derleme hatası

Kod C++ kurallarına uymuyordur:

    int yas = ;

Derleyici dosya adı, satır numarası ve bir açıklama verir. İlk gerçek hatadan sonra gelen hataların bir kısmı zincirleme olabilir. Önce ilk hatayı düzeltip yeniden derle.

### Linker hatası

Fonksiyon bildirildi ama tanımı bulunamadı veya gerekli kütüphane bağlanmadı:

    int topla(int, int); // bildirim var
    // tanım yok

“unresolved external symbol” mesajında sembol adını bul, tanımın gerçekten derlemeye dahil olup olmadığını kontrol et.

### Çalışma zamanı ve mantık hatası

Program derlenir ama çöker ya da yanlış sonuç verir. Örneğin sıfıra bölme, vector sınırı dışına çıkma veya ortalama hesabında yanlış formül.

## Hata mesajını okuma sırası

1. Hangi dosya?
2. Hangi satır?
3. Hata kodu veya ana cümle ne?
4. O satırdan hemen önce eksik ; veya } var mı?
5. Değişkenin türü beklenen tür mü?
6. En küçük hangi kodla hata tekrar oluşuyor?

Hata mesajının tamamını Codex'e gönder. Yalnız “çalışmıyor” demek sorunu bulmayı zorlaştırır.

## Breakpoint nedir?

Breakpoint programı seçilen satırda durdurur. Visual Studio'da satırın sol kenarına tıklayabilir veya F9 kullanabilirsin. F5 debug başlatır.

Program durunca:

- Locals: yerel değişken değerleri
- Watch: özellikle takip ettiğin ifadeler
- Call Stack: buraya hangi fonksiyonlardan gelindiği
- Step Over (F10): satırı çalıştır, çağrının içine girme
- Step Into (F11): çağrılan fonksiyonun içine gir
- Step Out: mevcut fonksiyondan çıkana kadar devam et

## Örnek mantık hatası

    int toplam{0};
    for (int i{1}; i <= 5; ++i) {
        toplam = i; // hata: önceki toplamı siliyor
    }

Beklenen 15, gerçekleşen 5'tir. toplam satırına breakpoint koyup her turdaki değeri izlersen hatayı görürsün. Doğrusu toplam += i olmalıdır.

## Lastik ördek yöntemi

Kodu satır satır sanki hiç bilmeyen birine anlat. “Bu satır toplamı artırıyor” dediğinde satır aslında toplam = i ise çelişkiyi fark edebilirsin. Bunu bana da yaptırabilirsin: “Kodu sıfırdan birine satır satır açıkla” de.

## Sistemli hata çözme

1. Beklediğin sonucu yaz.
2. Gerçek sonucu yaz.
3. Aynı hatayı tekrar üret.
4. Girdiyi ve kodu küçült.
5. Bir hipotez kur.
6. Tek bir şeyi değiştir.
7. Sonucu yeniden ölç.
8. Düzeltmeden sonra test ekle.

Rastgele satır silip eklemek debug değildir.

## Alıştırmalar

1. Bilerek eksik ;, eksik }, yanlış isim ve yanlış tür hataları üret.
2. Bir döngüde breakpoint ile i değerini takip et.
3. Sıfıra bölmeyi giriş kontrolüyle engelle.
4. vector::at kullanıp sınır dışı exception'ını gözlemle.
5. Düzelttiğin bir hata için “sebep–düzeltme–koruyucu test” notu yaz.

