/*=============================================================================
	ParticleSprayerRI.h
=============================================================================*/
#if _MSC_VER
#pragma pack (push,4)
#endif

#ifndef NAMES_ONLY

class PARTICLESYSTEMS_API UParticleSprayerRI : public URenderIterator
{
public:
    ActorBuffer Actors[128];
    FDataBuffer Data[128];
    FLOAT PreviousTickTime;
    FLOAT ParticleTimer;
    INT Cursor;
    INT TemplateIndex;
    INT TemplateIteration;
    FLOAT LargestWeight;
    INT NumParticles;
    BITFIELD bClipped:1 GCC_PACK(4);
    FVector LastLocation GCC_PACK(4);
    FRotator LastRotation;
    FRotator LastParticleRotation;
    DECLARE_CLASS(UParticleSprayerRI,URenderIterator,0,ParticleSystems)
    NO_DEFAULT_CONSTRUCTOR(UParticleSprayerRI)
};

#endif

#if _MSC_VER
#pragma pack (pop)
#endif

/*-----------------------------------------------------------------------------
	The End.
-----------------------------------------------------------------------------*/
