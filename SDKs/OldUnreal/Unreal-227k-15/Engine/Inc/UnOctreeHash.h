/*=============================================================================
	UnOctreeHash.h: Octree collision hash
	Copyright 1997-1999 Epic Games, Inc. All Rights Reserved.

	Revision history:
		* Created by Marco
=============================================================================*/

constexpr INT MAX_ActorsPerNode = 3; // Maximum number of actors per leaf until it starts splitting it into smaller leafs.
constexpr FLOAT MIN_LeafExtent = 128.f; // Minimum detail level of leafs

struct FOctreeNode;

enum EBoundsArea
{
	EBA_ZMax = (1<<0),
	EBA_YMax = (1<<1),
	EBA_XMax = (1<<2),
	EBA_ZMin = (1<<3),
	EBA_YMin = (1<<4),
	EBA_XMin = (1<<5),
};

struct FZeroExtLineData
{
	BYTE bInterpolating,bShoveCheck;
	FVector Start,End,Extent,Dir,SqDir;
	FBox VisBox;
	BYTE ExtraFlags;
	FLOAT Distance;
	FCheckResult* FirstHit;
	AActor* TestActor;
	DWORD TraceFlags;
	FMemStack* Mem;

	inline void SetTraceData()
	{
		Dir = (End - Start);
		SqDir = FVector(1.f / Dir.X, 1.f / Dir.Y, 1.f / Dir.Z);
	}
	inline void SetTrace(const FVector& inStart, const FVector& inEnd, const FVector& inExtent)
	{
		Start = inStart;
		End = inEnd;
		Extent = inExtent;
		VisBox = FBox(inStart);
		VisBox += inEnd;
		VisBox.Min -= inExtent;
		VisBox.Max += inExtent;
		SetTraceData();
	}
	inline void SetZeroTrace(const FVector& inStart, const FVector& inEnd)
	{
		Start = inStart;
		End = inEnd;
		Extent = FVector(0, 0, 0);
		VisBox = FBox(inStart);
		VisBox += inEnd;
		SetTraceData();
	}
	inline void SetPointCheck(const FVector& inPoint, const FVector& inExtent)
	{
		Start = inPoint;
		Extent = inExtent;
		VisBox = FBox(inPoint);
		VisBox.Min -= inExtent;
		VisBox.Max += inExtent;
	}
	inline void SetRadiusCheck(const FVector& inPoint, FLOAT inRadius)
	{
		Start = inPoint;
		Extent = FVector(inRadius, inRadius, inRadius);
		VisBox = FBox(inPoint);
		VisBox.Min -= Extent;
		VisBox.Max += Extent;
	}

	inline UBOOL TestLineBoxIntersect(const FVector& CenterPoint, const FVector& Extent) const;
	inline UBOOL TestLineBoxIntersect(const FBox& Bounds) const;
	inline UBOOL TestLineBoxIntersect(const FOctreeNode* Node) const;
};

struct FOctreeNode
{
	TArray<AActor*> ActorList;
	FVector MidPoint;
	FLOAT Extent;
	FOctreeNode* Leafs; // 8 octree leafs if any.
	FOctreeNode* Parent;
	UBOOL bHasActors; // Whatever if children down here have any actors in it.

	FOctreeNode(const FVector& P, FLOAT Ex)
		: ActorList(0)
		, MidPoint(P)
		, Extent(Ex)
		, Leafs(NULL)
		, Parent(NULL)
		, bHasActors(FALSE)
	{}
	FOctreeNode()
		: ActorList(0)
		, MidPoint(FVector(0, 0, 0))
		, Extent(0)
		, Leafs(NULL)
		, Parent(NULL)
		, bHasActors(FALSE)
	{}
	inline BYTE GetBoundingLeafItem( const FBox& Bounds ) const;
	inline BYTE GetMultiBoundingLeafs( const FBox& Bounds ) const;
	inline bool LeafsHaveActors() const;
	void InitChildren();
	void AddActor(AActor* NewActor);
	bool RemoveActor(AActor* Other);
	void AddDebugLines();
	bool LineCheck();
	bool PointCheck();
	bool RadiusCheck();
	bool FastTrace();
	bool EncroachmentCheck();
	void ZeroLineCheck( struct FOctreeCollisionHash* tree, FLOAT T0X, FLOAT T0Y, FLOAT T0Z, FLOAT T1X, FLOAT T1Y, FLOAT T1Z );
	~FOctreeNode() noexcept(false);
private:
	void AddActorInternal(AActor* NewActor);
	void UpdateHasActors();
};


