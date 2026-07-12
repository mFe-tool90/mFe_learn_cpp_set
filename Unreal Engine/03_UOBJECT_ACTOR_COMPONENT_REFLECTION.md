# 03 — UObject, Actor, Component ve Reflection

## UObject

UObject reflection, garbage collection, serialization ve editor entegrasyonunun temelidir. Her C++ sınıfının UObject olması gerekmez; yalnız motor yaşam döngüsü ve araç sistemlerine katılması gereken türleri UObject yap.

## Actor

AActor world'de bulunan, spawn edilebilen nesnedir. Transform doğrudan Actor'ın root component'i üzerinden temsil edilir. BeginPlay, EndPlay ve Tick yaşam döngüsü olayları vardır.

## Component

UActorComponent davranış, USceneComponent transform, UPrimitiveComponent render/collision yeteneği sağlar. HealthComponent birçok Actor'a eklenebilen davranış için uygundur.

## Reflection macro'ları

    UCLASS()
    class YOURPROJECT_API ACollectible : public AActor
    {
        GENERATED_BODY()

    public:
        UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Collectible")
        int32 ScoreValue{10};
    };

Unreal Header Tool bu macro'ları tarar. generated.h dosyası header'daki son include olmalıdır.

## Garbage collection ve pointer türleri

UObject referanslarında engine sürümüne uygun TObjectPtr, TWeakObjectPtr, TSoftObjectPtr ve raw pointer kullanım kurallarını öğren. GC'nin referansı görmesi gereken üye çoğunlukla UPROPERTY ile işaretlenmelidir. Normal C++ nesnelerinde unique_ptr/shared_ptr ile UObject GC modelini karıştırma.

## Constructor ve BeginPlay

Constructor class default/component kurulumuna uygundur. World'e, diğer runtime Actor'lara veya oyuncuya güvenmek için erken olabilir. BeginPlay runtime başlangıç mantığı içindir. Component'leri CreateDefaultSubobject ile constructor'da kur.

## Spawn ve destroy

Actor NewObject ile değil çoğunlukla World->SpawnActor ile oluşturulur. Yok etmek için Destroy çağrılır; delete kullanılmaz. UObject için uygun factory/NewObject kullanılır.

## Default değerler

C++ constructor varsayılanı, Blueprint class default'u ve level instance override'ı farklı katmanlardır. Bir değerin neden beklenenden farklı olduğunu araştırırken bu katmanları kontrol et.

## Kaynak

https://dev.epicgames.com/documentation/unreal-engine/programming-with-cpp-in-unreal-engine

