/* 
 * Copyright (c) 2025 Grzegorz Krug.
 * All Rights Reserved.
 */

/* File for used in C++ but requires unreal variables or objects. */

/// \file

#pragma once


#include "Math/MathFwd.h"
#include "YasiuConstants.h"


namespace YasiuMath {
    namespace Rotation {
        /**
         * @brief Rotate Box and calculate new bounding box along same axes to fit old box inside.
         * 
         * Helps find suboptimal bounding box for rotated meshes
         * @note Function can take both Dimensions and Box Extent.
         * @param Box Dimension of Bounding box
         * @param Rotation Rotation to calculate
         * @return Returns size in same units as passed **Box**
         */
        FVector YASIUMATH_API RotateBoundingBox( const FVector& Box, const FQuat& Rotation );

        /**
         * @brief Adjust rotator yaw and pitch and keeps roll 0.
         * 
         * @param CurrentRotator 
         * @param YawChange 
         * @param PitchChange 
         * @param PitchLimit Limits pitch value to <-PitchLimit, PitchLimit> 
         */
        void YASIUMATH_API RotateCameraWithoutRoll(
            FRotator& CurrentRotator,
            float YawChange,
            float PitchChange,
            const float PitchLimit = 85
        );
    }


    namespace Algebra {
        /**
        * @brief Remaps Value between **input** range to **output** range with optional clamping.
        * @param Input Input value
        * @param InputRange Input range vector consisting of <Low, High>
        * @param OutputRange Output range vector consisting of <Low, High>
        * @param ClampOutput Flag to clamp output
        * @return Value
        */
        FVector YASIUMATH_API RemapVector(
            const FVector& Input,
            const FVector2d& InputRange,
            const FVector2d& OutputRange,
            const bool ClampOutput
        );

        /**
        * @brief Remaps Value between **input** range to **output** range with optional clamping.
        * @param Input Input value
        * @param InputRange Input range vector consisting of <Low, High>
        * @param OutputRange Output range vector consisting of <Low, High>
        * @param ClampOutput Flag to clamp output
        * @return Value
        */
        FVector3f YASIUMATH_API RemapVector(
            const FVector3f& Input,
            const FVector2f& InputRange,
            const FVector2f& OutputRange,
            const bool ClampOutput
        );
    }


    namespace Numeric {
        /**
         * @brief Rounding vector using closer decimal
         * @param Input 
         * @return 
         */
        FIntVector2 YASIUMATH_API RoundVector( const FVector2d& Input );

        /**
         * @brief Rounding vector using closer decimal
         * @param Input 
         * @return 
         */
        FIntVector3 YASIUMATH_API RoundVector( const FVector3d& Input );

        /**
         * Rounding up for vectors.
         * @param Input 
         * @return 
         */
        FIntVector2 YASIUMATH_API CeilVector( const FVector2d& Input );

        /**
         * Rounding up for vectors.
         * @param Input 
         * @return 
         */
        FIntVector3 YASIUMATH_API CeilVector( const FVector3d& Input );

        /**
         * Rounding down for vectors.
         * @param Input 
         * @return 
         */
        FIntVector2 YASIUMATH_API FloorVector( const FVector2d& Input );

        /**
         * Rounding down for vectors.
         * @param Input 
         * @return 
         */
        FIntVector3 YASIUMATH_API FloorVector( const FVector3d& Input );

        /**
         * Snapping function for Vector2.
         * @param Input Input vector for calculation
         * @param snapSize 
         * @return 
         */
        FVector2d YASIUMATH_API GridSnapVector( const FVector2d& Input, const float snapSize );

        /**
         * Snapping function for Vector3.
         * @param Input Input vector for calculation
         * @param snapSize 
         * @return 
         */
        FVector3d YASIUMATH_API GridSnapVector( const FVector3d& Input, const float snapSize );

        /**
         * Snapping function for Vector, each component independently.
         * @param Input Input vector for calculation
         * @param SnapComponents Values for snapping each component -> X,Y,Z
         * @return 
         */
        FVector2d YASIUMATH_API GridSnapVector( const FVector2d& Input, const FVector2d SnapComponents );

        /**
         * Snapping function for Vector, each component independently.
         * @param Input Input vector for calculation
         * @param SnapComponents Values for snapping each component -> X,Y,Z
         * @return 
         */
        FVector3d YASIUMATH_API GridSnapVector( const FVector3d& Input, const FVector3d SnapComponents );

        bool YASIUMATH_API IsVectorEqual(
            const FVector3d& Vec1,
            const FVector3d& Vec2,
            const float Eps = YasiuMath::Constants::EPS_Comparison
        );
    }


    namespace Color {
        /**
         * Lerp function for color with clamp.
         * @param Value01 
         * @param Col0 
         * @param Color1 
         * @return 
         */
        FLinearColor YASIUMATH_API InterpColorLinear( float Value01, const FLinearColor& Col0, const FLinearColor& Color1 );

        /**
         * Lerp function for color with clamp.
         * @param Value01 
         * @param Col0 
         * @param Color1 
         * @return 
         */
        FLinearColor YASIUMATH_API InterpColorHSV( float Value01, const FLinearColor& Col0, const FLinearColor& Color1 );
    }
}
