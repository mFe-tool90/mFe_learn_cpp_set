# 01 — Oyun Matematiği

## Koordinat sistemi

2B konum (x, y), 3B konum (x, y, z) ile temsil edilir. Eksen yönleri motora göre değişebilir; Unreal koordinat sistemini ve birimlerini resmî belgede doğrula.

## Vektör

Vektör yön ve büyüklük taşır. Konum farkı, hız, kuvvet ve yüzey normali gibi birçok kavram vektördür.

    Vector3 hedefYon = hedefKonum - oyuncuKonum;
    float mesafe = hedefYon.length();
    Vector3 birimYon = hedefYon.normalized();

Sıfır vektörü normalize etme; uzunluğu sıfırken bölme oluşur.

## Dot product

İki yönün ne kadar aynı tarafa baktığını ölçer. Normalize vektörlerde sonuç yaklaşık -1 ile 1 arasındadır:

- 1: aynı yön
- 0: dik
- -1: zıt yön

Düşman oyuncuyu görüş konisi içinde mi görüyor sorusunda kullanılır.

    float uygunluk = dot(dusmanIleri, oyuncuyaYon);
    if (uygunluk > 0.7f) { /* görüş açısında */ }

## Cross product

3B'de iki vektöre dik yön üretir. Sağ/sol yönü, yüzey normali ve koordinat tabanı hesaplarında kullanılır. İşlem sırası sonucu ters çevirir.

## Uzunluk ve uzaklığın karesi

Yalnız karşılaştırma yapacaksan karekök almadan squared distance kullanabilirsin:

    if (delta.lengthSquared() < yaricap * yaricap) { }

Ölçmeden mikro optimizasyon yapma; bu örnek sık yapılan temel hesaptır.

## Interpolation

Lerp iki değer arasında t ile ara değer üretir. t genelde 0–1 aralığındadır. Her frame current = lerp(current, target, speed * dt) yaklaşımı tam doğrusal sabit süre değil, hedefe üstel yaklaşım üretir; hangi hareketi istediğini bil.

## Rotation

Euler açıları anlaşılır ama gimbal lock ve interpolation sorunları yaşayabilir. Quaternion birleşim ve yumuşak 3B dönüşlerde kullanılır. Başlangıçta motorun hazır rotation/look-at fonksiyonlarını kullan, fakat yerel ve dünya uzayı farkını öğren.

## Matrix/transform

Transform konum, dönüş ve ölçeği birleştirir. Parent-child hiyerarşisinde child'ın world transform'u parent transform'undan etkilenir. Matrix çarpım sırası önemlidir.

## Alıştırmalar

1. İki nokta arasındaki yön ve mesafe.
2. Görüş konisi testi.
3. Oyuncunun sağında mı solunda mı testi.
4. Delta time ile sabit hızda hareket.
5. Parent'a bağlı silah socket konumu şeması.

