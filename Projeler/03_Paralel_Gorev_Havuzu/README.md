# Proje 3 — Paralel Görev Havuzu

Bu proje C++20 jthread, stop_token, condition_variable_any, packaged_task ve future kullanır.

## Derleme

    cmake -S . -B build
    cmake --build build --config Debug
    .\build\Debug\gorev_havuzu.exe

## İncelenecek noktalar

- Görev neden shared_ptr içindeki packaged_task ile tutuluyor?
- Destructor neden önce stop isteyip sonra notify_all çağırıyor?
- Members neden bu sırada tanımlandı?
- submit ile destructor aynı anda çalışırsa nasıl bir politika gerekir?

## Geliştirme görevleri

1. Havuz kapanınca submit'i reddet.
2. Kuyruk kapasitesi ekle.
3. Öncelikli görevler ekle.
4. Görev istatistiklerini atomik sayaçlarla tut.
5. Exception atan görevlerin future üzerinden taşındığını test et.

