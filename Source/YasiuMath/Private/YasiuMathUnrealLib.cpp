/* 
 * Copyright (c) 2025 Grzegorz Krug.
 * All Rights Reserved.
 */


#include "YasiuMathUnrealLib.h"
#include "CoreMinimal.h"
#include "YasiuMathLib.h"


FVector YasiuMath::Rotation::RotateBoundingBox( const FVector& Box, const FQuat& Rotation )
{
    // FVector BoxSize = BoxSize / 2;

    FVector X = Rotation.GetAxisX();
    FVector Y = Rotation.GetAxisY();
    FVector Z = Rotation.GetAxisZ();

    FVector NewBox;
    NewBox.X = FMath::Abs(X.X) * Box.X + FMath::Abs(Y.X) * Box.Y + FMath::Abs(Z.X) * Box.Z;
    NewBox.Y = FMath::Abs(X.Y) * Box.X + FMath::Abs(Y.Y) * Box.Y + FMath::Abs(Z.Y) * Box.Z;
    NewBox.Z = FMath::Abs(X.Z) * Box.X + FMath::Abs(Y.Z) * Box.Y + FMath::Abs(Z.Z) * Box.Z;

    return NewBox;
}

void YasiuMath::Rotation::RotateCameraWithoutRoll(
    FRotator& CurrentRotator,
    float YawChange,
    float PitchChange,
    const float PitchLimit
)
{
    const float tempYaw = CurrentRotator.Yaw + YawChange;
    const float tempPitch = CurrentRotator.Pitch + PitchChange;

    CurrentRotator.Yaw = tempYaw;
    CurrentRotator.Pitch = FMath::Clamp(tempPitch, -PitchLimit, PitchLimit);
    CurrentRotator.Roll = 0;
}

FVector YasiuMath::Algebra::RemapVector(
    const FVector& Input,
    const FVector2d& InputRange,
    const FVector2d& OutputRange,
    const bool ClampOutput
)
{
    const auto OutX = YasiuMath::Algebra::Remap<double>(
        Input.X,
        InputRange.X,
        InputRange.Y,
        OutputRange.X,
        OutputRange.Y,
        ClampOutput
    );
    const auto OutY = YasiuMath::Algebra::Remap<double>(
        Input.Y,
        InputRange.X,
        InputRange.Y,
        OutputRange.X,
        OutputRange.Y,
        ClampOutput
    );
    const auto OutZ = YasiuMath::Algebra::Remap<double>(
        Input.Z,
        InputRange.X,
        InputRange.Y,
        OutputRange.X,
        OutputRange.Y,
        ClampOutput
    );

    return FVector(OutX, OutY, OutZ);
}

FVector3f YasiuMath::Algebra::RemapVector(
    const FVector3f& Input,
    const FVector2f& InputRange,
    const FVector2f& OutputRange,
    const bool ClampOutput
)
{
    const auto OutX = YasiuMath::Algebra::Remap<float>(
        Input.X,
        InputRange.X,
        InputRange.Y,
        OutputRange.X,
        OutputRange.Y,
        ClampOutput
    );
    const auto OutY = YasiuMath::Algebra::Remap<float>(
        Input.Y,
        InputRange.X,
        InputRange.Y,
        OutputRange.X,
        OutputRange.Y,
        ClampOutput
    );
    const auto OutZ = YasiuMath::Algebra::Remap<float>(
        Input.Z,
        InputRange.X,
        InputRange.Y,
        OutputRange.X,
        OutputRange.Y,
        ClampOutput
    );

    return FVector3f(OutX, OutY, OutZ);
}

FIntVector2 YasiuMath::Numeric::RoundVector( const FVector2d& Input )
{
    return FIntVector2(FMath::RoundToInt(Input.X), FMath::RoundToInt(Input.Y));
}

FIntVector3 YasiuMath::Numeric::RoundVector( const FVector3d& Input )
{
    return FIntVector3(FMath::RoundToInt(Input.X), FMath::RoundToInt(Input.Y), FMath::RoundToInt(Input.Z));
}

FIntVector2 YasiuMath::Numeric::CeilVector( const FVector2d& Input )
{
    return FIntVector2(FMath::CeilToInt(Input.X), FMath::CeilToInt(Input.Y));
}

FIntVector3 YasiuMath::Numeric::CeilVector( const FVector3d& Input )
{
    return FIntVector3(FMath::CeilToInt(Input.X), FMath::CeilToInt(Input.Y), FMath::CeilToInt(Input.Z));
}

FIntVector2 YasiuMath::Numeric::FloorVector( const FVector2d& Input )
{
    return FIntVector2(FMath::FloorToInt(Input.X), FMath::FloorToInt(Input.Y));
}

FIntVector3 YasiuMath::Numeric::FloorVector( const FVector3d& Input )
{
    return FIntVector3(FMath::FloorToInt(Input.X), FMath::FloorToInt(Input.Y), FMath::FloorToInt(Input.Z));
}

FVector2d YasiuMath::Numeric::GridSnapVector( const FVector2d& Input, const float snapSize )
{
    const auto X = FMath::GridSnap<float>(Input.X, snapSize);
    const auto Y = FMath::GridSnap<float>(Input.Y, snapSize);
    return FVector2d(X, Y);
}

FVector3d YasiuMath::Numeric::GridSnapVector( const FVector3d& Input, const float snapSize )
{
    const auto X = FMath::GridSnap<double>(Input.X, snapSize);
    const auto Y = FMath::GridSnap<double>(Input.Y, snapSize);
    const auto Z = FMath::GridSnap<double>(Input.Z, snapSize);
    return FVector3d(X, Y, Z);
}

FVector2d YasiuMath::Numeric::GridSnapVector( const FVector2d& Input, const FVector2d SnapComponents )
{
    FVector2d Out;
    Out.X = FMath::GridSnap(Input.X, SnapComponents.X);
    Out.Y = FMath::GridSnap(Input.Y, SnapComponents.Y);
    return Out;
}

FVector3d YasiuMath::Numeric::GridSnapVector( const FVector3d& Input, const FVector3d SnapComponents )
{
    FVector3d Out;
    Out.X = FMath::GridSnap(Input.X, SnapComponents.X);
    Out.Y = FMath::GridSnap(Input.Y, SnapComponents.Y);
    Out.Z = FMath::GridSnap(Input.Z, SnapComponents.Z);
    return Out;
}

bool YasiuMath::Numeric::IsVectorEqual( const FVector3d& Vec1, const FVector3d& Vec2, const float Eps )
{
    if ( !FMath::IsNearlyEqual(Vec1.X, Vec2.X, Eps) ) {
        return false;
    }
    if ( !FMath::IsNearlyEqual(Vec1.Y, Vec2.Y, Eps) ) {
        return false;
    }
    if ( !FMath::IsNearlyEqual(Vec1.Z, Vec2.Z, Eps) ) {
        return false;
    }

    return true;
}

FLinearColor YasiuMath::Color::InterpColorLinear( float Value01, const FLinearColor& Col0, const FLinearColor& Color1 )
{
    return FMath::Lerp(Col0, Color1, FMath::Clamp(Value01, 0.f, 1.f));
}

FLinearColor YasiuMath::Color::InterpColorHSV( float Value01, const FLinearColor& Col0, const FLinearColor& Color1 )
{
    return FLinearColor::LerpUsingHSV(Col0, Color1, FMath::Clamp(Value01, 0.f, 1.f));
}
