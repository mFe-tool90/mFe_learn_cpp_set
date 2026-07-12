# Güvenlik Politikası

## Bildirim

Bir örnekte güvenlik açığı, zararlı komut, sızdırılmış anahtar veya kişisel veri görürsen herkese açık issue içinde hassas ayrıntı paylaşma. Repository sahibinin GitHub profilindeki özel iletişim kanalını kullan. Yayınlamadan önce buraya uygun bir iletişim adresi ekle.

## Kapsam

Bu depo eğitim içeriğidir ve üretim güvenlik garantisi vermez. Örnek kodu gerçek projeye almadan önce code review, test, static analysis ve tehdit modeli uygula.

## Kernel ve Unreal uyarısı

- Kernel sürücülerini yalnız ayrı test sanal makinesinde dene.
- Unreal network RPC girdilerini güven sınırı kabul et ve server tarafında doğrula.
- Marketplace veya üçüncü taraf plugin güncellemelerini ve lisanslarını kontrol et.
- `.env`, token, parola, sertifika ve özel anahtar commit etme.

