// Fill out your copyright notice in the Description page of Project Settings.

#include "PlayerBrain.h"
#include "ExtraBackroomsBase.h"
#include "GameFramework/SpringArmComponent.h"
#include "Camera/CameraComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Components/InputComponent.h"
#include "GameFramework/Controller.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"

// Sets default values
APlayerBrain::APlayerBrain()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	CharMoveComp = Cast<UCharacterMovementComponent>(this->GetComponentByClass(UCharacterMovementComponent::StaticClass()));

	SpringArmComp = CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArmComp"));
	SpringArmComp->SetupAttachment(RootComponent);

	CameraComp = CreateDefaultSubobject<UCameraComponent>(TEXT("CameraComp"));
	CameraComp->SetupAttachment(SpringArmComp);

	MeshComp = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("PlayerMesh"));
	MeshComp->SetupAttachment(RootComponent);

	BaseTurnRate = 45;
	BaseLookUpRate = 45;
	ShiftPressed = false;

	ExtraBackroomsBase::Print("Player Created!");
}

// Called every frame
void APlayerBrain::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (CharMoveComp) {

		auto PlayerController = GetWorld()->GetFirstPlayerController();
		if (PlayerController->IsInputKeyDown(EKeys::LeftShift)) {
			ShiftPressed = true;
		}
		else
		{
			ShiftPressed = false;
		}

		float MoveForward = 0;
		float MoveRight = 0;

		if (PlayerController->IsInputKeyDown(EKeys::S)) {
			MoveForward = -1;
		}
		if (PlayerController->IsInputKeyDown(EKeys::W)) {
			MoveForward = 1;
		}
		if (PlayerController->IsInputKeyDown(EKeys::A)) {
			MoveRight = -1;
		}
		if (PlayerController->IsInputKeyDown(EKeys::D)) {
			MoveRight = 1;
		}

		float WalkSpeed = 1;
		if (ShiftPressed) {
			WalkSpeed = 2;
		}
		CharMoveComp->MaxWalkSpeed = WalkSpeed * 600;

		if (Controller && (MoveForward != 0 || MoveRight != 0)) {
			const FRotator Rotation = Controller->GetControlRotation();
			const FRotator YawRotation(0, Rotation.Yaw, 0);

			FVector DirectionForward = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X) * MoveForward;
			FVector DirectionRight = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y) * MoveRight;
			FVector Direction(0, 0, 0);
			if (MoveForward != 0) {
				Direction = DirectionForward;
			}
			if (MoveRight != 0) {
				if (MoveForward != 0) {
					Direction = DirectionForward / 1.5 + DirectionRight / 1.5;
				}
				else {
					Direction = DirectionRight;
				}
			}
			AddMovementInput(Direction);
		}
	}
}

// Called to bind functionality to input
void APlayerBrain::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	PlayerInputComponent->BindAction("Jump", IE_Pressed, this, &ACharacter::Jump);
	PlayerInputComponent->BindAction("Jump", IE_Released, this, &ACharacter::StopJumping);

	PlayerInputComponent->BindAxis("Turn", this, &APawn::AddControllerYawInput);
	PlayerInputComponent->BindAxis("LookUp", this, &APawn::AddControllerPitchInput);
	PlayerInputComponent->BindAxis("TurnRate", this, &APlayerBrain::TurnAtRate);
	PlayerInputComponent->BindAxis("LookUpRate", this, &APlayerBrain::LookUpRate);
}

void APlayerBrain::MoveForward(float Value) {
	if (Controller && Value != 0) {
		const FRotator Rotation = Controller->GetControlRotation();
		const FRotator YawRotation(0, Rotation.Yaw, 0);

		FVector Direction = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X) * Value;
		AddMovementInput(Direction);
	}
}

void APlayerBrain::MoveRight(float Value) {
	if (Controller && Value != 0) {
		const FRotator Rotation = Controller->GetControlRotation();
		const FRotator YawRotation(0, Rotation.Yaw, 0);

		FVector Direction = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y) * Value;
		AddMovementInput(Direction);
	}
}

void APlayerBrain::TurnAtRate(float Value) {
	AddControllerYawInput(Value * BaseTurnRate * GetWorld()->GetDeltaSeconds());
}

void APlayerBrain::LookUpRate(float Value) {
	AddControllerPitchInput(Value * BaseLookUpRate * GetWorld()->GetDeltaSeconds());
}
