


#include "Enemy/Enemy.h"
#include "Components/MeshComponent.h"
#include "Components/CapsuleComponent.h"
#include "Openworld/DebugMacros.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Kismet/GameplayStatics.h"
#include "Components/AttributeComponent.h"
#include "HUD/HealthBarComponent.h"


AEnemy::AEnemy()
{
	PrimaryActorTick.bCanEverTick = true;

	GetMesh()->SetCollisionObjectType(ECollisionChannel::ECC_WorldDynamic);
	GetMesh()->SetCollisionResponseToChannel(ECollisionChannel::ECC_Visibility, ECollisionResponse::ECR_Block);
	GetMesh()->SetCollisionResponseToChannel(ECollisionChannel::ECC_Camera, ECollisionResponse::ECR_Ignore);
	GetMesh()->SetGenerateOverlapEvents(true);
	GetCapsuleComponent()->SetCollisionResponseToChannel(ECollisionChannel::ECC_Camera, ECollisionResponse::ECR_Ignore);

	Attributes = CreateDefaultSubobject<UAttributeComponent>(FName("Attributes"));

	HealthBarWidget = CreateDefaultSubobject<UHealthBarComponent>(FName("HealthBar"));
	HealthBarWidget->SetupAttachment(GetRootComponent());
}

void AEnemy::BeginPlay()
{
	Super::BeginPlay();
	
	if (HealthBarWidget)
	{
		HealthBarWidget->SetVisibility(false);
	}
	
}

void AEnemy::Die(const FVector& ImpactPoint)
{
	if (DeathPose != EDeathPose::EDP_Alive) return;

	const int32 Selection = DirectionalDeathReact(ImpactPoint);
	FName SectionName = FName();
	switch (Selection)
	{
	case 0:
		SectionName = FName("Death1");
		DeathPose = EDeathPose::EDP_Death1;
		break;
	case 1:
		SectionName = FName("Death2");
		DeathPose = EDeathPose::EDP_Death2;
		break;
	case 2:
		SectionName = FName("Death3");
		DeathPose = EDeathPose::EDP_Death3;
		break;
	case 3:
		SectionName = FName("Death4");
		DeathPose = EDeathPose::EDP_Death4;
		break;
	case 4:
		SectionName = FName("Death5");
		DeathPose = EDeathPose::EDP_Death5;
		break;
	case 5:
		SectionName = FName("Death6");
		DeathPose = EDeathPose::EDP_Death6;
		break;
	case 6:
		SectionName = FName("Death7");
		DeathPose = EDeathPose::EDP_Death7;
		break;
	case 7:
		SectionName = FName("Death8");
		DeathPose = EDeathPose::EDP_Death8;
		break;
	default:
		break;
	}
	if (GetMesh())
	{
		UAnimInstance* AnimInstance = GetMesh()->GetAnimInstance();

		if (AnimInstance && DeathMontage)
		{
			AnimInstance->Montage_Play(DeathMontage);
			AnimInstance->Montage_JumpToSection(SectionName, DeathMontage);
		}
	}
	if (HealthBarWidget)
	{
		HealthBarWidget->SetVisibility(false);
	}
	GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	SetLifeSpan(3.5f);
}

double AEnemy::GetDirectionalAngle(const FVector& ImpactPoint)
{
	const FVector Forward = GetActorForwardVector().GetSafeNormal();
	const FVector ImpactLowered(ImpactPoint.X, ImpactPoint.Y, GetActorLocation().Z);
	const FVector ToHit = (ImpactLowered - GetActorLocation()).GetSafeNormal();

	const double CosTheta = FVector::DotProduct(Forward, ToHit);

	double Theta = FMath::Acos(FMath::Clamp(CosTheta, -1.0, 1.0));
	Theta = FMath::RadiansToDegrees(Theta);

	const FVector CrossProduct = FVector::CrossProduct(Forward, ToHit);
	if (CrossProduct.Z < 0)
	{
		Theta *= -1.0f;
	}
	return Theta;
}

void AEnemy::PlayHitReactMontage(const FName& SectionName)
{
	UAnimInstance* AnimInstance = GetMesh()->GetAnimInstance();
	if (AnimInstance && HitReactMontage)
	{
		AnimInstance->Montage_Play(HitReactMontage);
		AnimInstance->Montage_JumpToSection(SectionName, HitReactMontage);
	}
}

void AEnemy::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (CombatTarget)
	{
		double DistanceToTarget = (CombatTarget->GetActorLocation() - GetActorLocation()).Size();
		if (DistanceToTarget > CombatRadius)
		{
			CombatTarget = nullptr;
			if (HealthBarWidget)
			{
				HealthBarWidget->SetVisibility(false);
			}
		}
	}

}

void AEnemy::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

}

void AEnemy::GetHit_Implementation(const FVector& ImpactPoint)
{
	if (!Attributes) return;
	
	if (Attributes->IsAlive())
	{
		DirectionalHitReact(ImpactPoint);
		if (HealthBarWidget)
		{
			HealthBarWidget->SetVisibility(true);
		}
	}
	else
	{
		Die(ImpactPoint);
	}
	if (HitSound)
	{
		UGameplayStatics::PlaySoundAtLocation(this, HitSound, GetActorLocation());
	}
	if (HitParticles)
	{
		UGameplayStatics::SpawnEmitterAtLocation(this, HitParticles, ImpactPoint);
	}
}

void AEnemy::DirectionalHitReact(const FVector& ImpactPoint)
{
	double Theta = GetDirectionalAngle(ImpactPoint);
	FName Section("FromBack");
	if (Theta >= -45.0f && Theta < 45.0f)
	{
		Section = FName("FromFront");
	}
	else if (Theta >= 45.0f && Theta < 135.0f)
	{
		Section = FName("FromRight");
	}
	else if (Theta >= -135.0f && Theta < -45.0f)
	{
		Section = FName("FromLeft");
	}

	PlayHitReactMontage(Section);
}

int32 AEnemy::DirectionalDeathReact(const FVector& ImpactPoint)
{
	double Theta = GetDirectionalAngle(ImpactPoint);
	int32 Selection = 0;
	if (Theta >= -45.0f && Theta < 45.0f)
	{
		Selection = FMath::RandRange(0, 1);
	}
	else if(Theta >= 45.0f && Theta < 135.0f)
	{
		Selection = FMath::RandRange(6, 7);
	}
	else if (Theta >= -135.0f && Theta < -45.0f)
	{
		Selection = FMath::RandRange(4, 5);
	}
	else
	{
		Selection = FMath::RandRange(2, 3);
	}
	return Selection;
}

float AEnemy::TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser)
{
	if (!Attributes || !Attributes->IsAlive()) return 0.0f;

	Attributes->ReceiveDamage(DamageAmount);
	if (HealthBarWidget)
	{
		HealthBarWidget->SetHealthPercent(Attributes->GetHealthPercent());
	}
	if (EventInstigator)
	{
		CombatTarget = EventInstigator->GetPawn();
	}
	
	return DamageAmount;
}


