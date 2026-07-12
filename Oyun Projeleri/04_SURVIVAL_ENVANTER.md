# Proje 4 — Survival ve Envanter

## Hedef

Küçük haritada kaynak topla, üç tarif üret ve gece gelmeden barınak kur.

## Sistemler

- Item Data Asset
- Inventory component
- Stack ve kapasite
- Interaction interface
- Craft recipe data
- Hunger/time subsystem
- SaveGame
- UI drag/drop veya seçmeli liste

## Veri modeli

Item tanımı asset kimliği, ad, icon, maksimum stack, ağırlık ve kategori taşır. Inventory entry yalnız item ID/reference ve miktar tutar. Aynı statik veriyi her entry'de kopyalama.

## Transaction

Craft işlemi önce bütün malzemeyi kontrol eder, sonra tek işlem olarak eksiltip sonucu ekler. Yarıda hata olursa inventory bozulmamalıdır.

## Save

Actor pointer değil item ID, miktar ve dünya nesnesi kalıcı ID'si kaydedilir. Save format sürümü ekle.

## Scope uyarısı

Procedural dünya, multiplayer, yüzlerce item ve complex building'i ilk sürüme koyma. Bir level, 8 item ve 3 tarif yeterlidir.

