// Fill out your copyright notice in the Description page of Project Settings.


#include "Enemigo2.h"
#include "Components/SkeletalMeshComponent.h"

AEnemigo2::AEnemigo2()
{
	PrimaryActorTick.bCanEverTick = true;
	USkeletalMeshComponent* skeletalMesh = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("SkeletalMesh"));
	RootComponent = skeletalMesh;
	skeletalMesh->SetupAttachment(RootComponent);
	static ConstructorHelpers::FObjectFinder<USkeletalMesh> ObjetoMallaEnemigo(TEXT("SkeletalMesh'/Game/Assets/ben10/swampfire-ben-10-alien-force/source/swampfire.swampfire'"));
	if (ObjetoMallaEnemigo.Succeeded())
	{
		skeletalMesh->SetSkeletalMesh(ObjetoMallaEnemigo.Object);
	}
}
