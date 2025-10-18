// Copyright Epic Games, Inc. All Rights Reserved.

#include "BoyAdventureUSFXGameMode.h"
#include "BoyAdventureUSFXCharacter.h"
#include "UObject/ConstructorHelpers.h"
#include "ObstaculoPared.h"
#include "ParedMetal.h"
#include "TrampaSierra.h"
#include "Enemigo.h"
#include "Enemigo1.h"
#include "Enemigo2.h"
#include "Enemigo3.h"
#include "Enemigo4.h"
#include "Enemigo5.h"
#include "Enemigo_6.h"
#include "Enemigo7.h"
#include "Enemigo8.h"
#include "Enemigo9.h"
#include "Enemigo10.h"
#include "Engine/World.h"
#include "Obstaculo.h"
#include "ObstaculoPiso.h"
#include "PisoLento.h"

ABoyAdventureUSFXGameMode::ABoyAdventureUSFXGameMode()
{
    // set default pawn class to our Blueprinted character
    static ConstructorHelpers::FClassFinder<APawn> PlayerPawnBPClass(TEXT("/Game/ThirdPersonCPP/Blueprints/ThirdPersonCharacter"));
    if (PlayerPawnBPClass.Class != NULL)
    {
        DefaultPawnClass = PlayerPawnBPClass.Class;
    }
}

void ABoyAdventureUSFXGameMode::BeginPlay()
{
	Super::BeginPlay();

    // Verifica que el mundo esté disponible
    UWorld* Mundo = GetWorld();
    if (Mundo)
    {
        FVector UTS01(100.0f, -500.0f, 500.0f); // Ajusta según tu escena
        FRotator RTS01(0.0f, 0.0f, 0.0f);

        ts01 = Mundo->SpawnActor<ATrampaSierra>(ATrampaSierra::StaticClass(), UTS01, RTS01);

        if (ts01)
        {
            UE_LOG(LogTemp, Warning, TEXT("trampa sierra 01 creada exitosamente"));
        }

        FVector UTS02(400.0f, -500.0f, 400.0f); // Ajusta según tu escena
        FRotator RTS02(0.0f, 0.0f, 0.0f);

        ts02 = Mundo->SpawnActor<ATrampaSierra>(ATrampaSierra::StaticClass(), UTS02, RTS02);

        if (ts02)
        {
            UE_LOG(LogTemp, Warning, TEXT("trampa sierra 02 creada exitosamente"));
        }


        // Define la ubicación y rotación del obstáculo
        FVector Ubicacion(0.0f, 0.0f, 400.0f); // Ajusta según tu escena
        FRotator Rotacion(0.0f, 0.0f, 0.0f);

        // Spawnea el actor
        FActorSpawnParameters ParametrosSpawn;
        ParametrosSpawn.Owner = this;
        ParametrosSpawn.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;

        Obstaculo = Mundo->SpawnActor<AObstaculoPared>(AObstaculoPared::StaticClass(), Ubicacion, Rotacion, ParametrosSpawn);

        if (Obstaculo)
        {

            UE_LOG(LogTemp, Warning, TEXT("Obstáculo creado exitosamente"));
        }

        // Define la ubicación y rotación del obstáculo
        FVector Ubicacion01(200.0f, -300.0f, 400.0f); // Ajusta según tu escena
        FRotator Rotacion02(0.0f, 0.0f, 0.0f);

        ParedMetal01 = Mundo->SpawnActor<AParedMetal>(AParedMetal::StaticClass(), Ubicacion, Rotacion);
    }

    GetWorld()->GetTimerManager().SetTimer(
        MovimientoTimer,
        this,
        &ABoyAdventureUSFXGameMode::MoverActorAleatoriamente,
        Intervalo,
        true
    );



   
	


	CrearEnemigos();
}

void ABoyAdventureUSFXGameMode::CrearEnemigos()
{
    if (!GetWorld()) return;
    Enemigos.Empty();

    FVector PosicionInicial(-500.f, 0.f, 300.f); // Ajusta Z según tu nivel
    float EspaciadoY = 200.f;
    float EspaciadoX = 200.0f;

    // Array de clases de enemigos
    TArray<TSubclassOf<AEnemigo>> ClasesEnemigos = {
        AEnemigo1::StaticClass(),
        AEnemigo2::StaticClass(),
        AEnemigo3::StaticClass(),
        AEnemigo4::StaticClass(),
        AEnemigo5::StaticClass(),
        AEnemigo_6::StaticClass(),
        AEnemigo7::StaticClass(),
        AEnemigo8::StaticClass(),
        AEnemigo9::StaticClass(),
        AEnemigo10::StaticClass()
    };


    for (int32 i = 0; i < ClasesEnemigos.Num(); ++i)
    {
        UClass* Clase = ClasesEnemigos[i].Get();
        if (!Clase)
        {
            UE_LOG(LogTemp, Warning, TEXT("CrearEnemigos: Clase en índice %d es NULL"), i);
            if (GEngine) GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Yellow, FString::Printf(TEXT("Clase enemigo %d NULL"), i));
            continue;
        }

        // Distribuir en X y Y para evitar solapamientos
        float OffsetX = i * EspaciadoX;
        float OffsetY = ((i % 2 == 0) ? 1 : -1) * (i / 2) * EspaciadoY;
        FVector SpawnLocation = PosicionInicial + FVector(OffsetX, OffsetY, 0.f);
        FRotator SpawnRotation = FRotator::ZeroRotator;

        FActorSpawnParameters Params;
        Params.Owner = this;
        Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

        AEnemigo* NuevoEnemigo = GetWorld()->SpawnActor<AEnemigo>(Clase, SpawnLocation, SpawnRotation, Params);
        if (NuevoEnemigo)
        {
            Enemigos.Add(NuevoEnemigo);
            UE_LOG(LogTemp, Log, TEXT("Enemigo %s creado en %s"), *Clase->GetName(), *SpawnLocation.ToString());
            if (GEngine) GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Green, FString::Printf(TEXT("Enemigo %s creado"), *Clase->GetName()));
        }
        else
        {
            UE_LOG(LogTemp, Error, TEXT("Fallo al crear enemigo %s en %s"), *Clase->GetName(), *SpawnLocation.ToString());
            if (GEngine) GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Red, FString::Printf(TEXT("Fallo crear %s"), *Clase->GetName()));
        }
    }
}






void ABoyAdventureUSFXGameMode::MoverActorAleatoriamente()
{
    FVector PosicionActual = Obstaculo->GetActorLocation();

    float NuevoX = FMath::RandRange(-RangoMovimiento.X, RangoMovimiento.X);
    float NuevoY = FMath::RandRange(-RangoMovimiento.Y, RangoMovimiento.Y);

    FVector NuevaPosicion = FVector(NuevoX, NuevoY, PosicionActual.Z);

    Obstaculo->SetActorLocation(NuevaPosicion);

    // Obtén el actor principal del mundo  
    /*AActor* OwnerActor = Cast<AActor>(GetOwner());
    if (OwnerActor)
    {
        FVector PosicionActual = OwnerActor->GetActorLocation();

        float NuevoX = FMath::RandRange(-RangoMovimiento.X, RangoMovimiento.X);
        float NuevoY = FMath::RandRange(-RangoMovimiento.Y, RangoMovimiento.Y);

        FVector NuevaPosicion = FVector(NuevoX, NuevoY, PosicionActual.Z);

        OwnerActor->SetActorLocation(NuevaPosicion);
    }  */
}

