/*=============================================================================
	ParticleSystems.h: ParticleSystems public header file.
=============================================================================*/

#ifndef _INC_PARTICLESYSTEMS
#define _INC_PARTICLESYSTEMS

/*----------------------------------------------------------------------------
	API.
----------------------------------------------------------------------------*/

#ifndef PARTICLESYSTEMS_API
	#define PARTICLESYSTEMS_API DLL_IMPORT
#endif

/*-----------------------------------------------------------------------------
	Structures.
-----------------------------------------------------------------------------*/

// Sprites to be used as particles.
struct FParticle
{
	FLOAT LifeSpan;			// Number of seconds before destruction.

	FLOAT Weight;				// Relative probability of being chosen with DIST_Random.

	FLOAT MaxInitialVelocity;	// Velocity to start out with.
	FLOAT MinInitialVelocity;

	FLOAT MaxDrawScale;		// DrawScale to start out with.
	FLOAT MinDrawScale;

	FLOAT MaxScaleGlow;		// ScaleGlow to start out with.
	FLOAT MinScaleGlow;

	BYTE  GrowPhase;			// Number of toggles per lifespan.	(Toggles meaning inverting the GrowRate)
	FLOAT MaxGrowRate;		// DrawScale per second.	(positive values mean grow)
	FLOAT MinGrowRate;		//							(negative values mean shrink) 

	BYTE  FadePhase;			// Number of toggles per lifespan.	(Toggles meaning inverting the FadeRate)
	FLOAT MaxFadeRate;		// ScaleGlow per second.	(positive values mean fade in)
	FLOAT MinFadeRate;		//							(negative values mean fade out)

	FLOAT Frequency;
	FLOAT CumulativeFreq;

	FRotator MaxInitialRotation;
	FRotator MinInitialRotation;
	FRotator MaxRotationRate;
	FRotator MinRotationRate;
};

struct FDataBuffer
{
	FLOAT GrowRate;
	FLOAT GrowTime;
	FLOAT GrowTimer;
	FLOAT FadeRate;
	FLOAT FadeTime;
	FLOAT FadeTimer;
	FRotator RotationRate;
};

/*-----------------------------------------------------------------------------
	ParticleSystems public includes.
-----------------------------------------------------------------------------*/

#include "ParticleSystemsClasses.h"
#include "ParticleSprayerRI.h"

/*-----------------------------------------------------------------------------
	The End.
-----------------------------------------------------------------------------*/
#endif //_INC_PARTICLESYSTEMS
