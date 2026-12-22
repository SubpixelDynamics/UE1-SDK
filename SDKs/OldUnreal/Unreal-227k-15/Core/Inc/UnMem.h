/*=============================================================================
	UnMem.h: FMemStack class, ultra-fast temporary memory allocation
	Copyright 1997-1999 Epic Games, Inc. All Rights Reserved.

	Revision history:
		* Created by Tim Sweeney
=============================================================================*/

/*-----------------------------------------------------------------------------
	Globals.
-----------------------------------------------------------------------------*/

// Enums for specifying memory allocation type.
enum EMemZeroed {MEM_Zeroed=1};
enum EMemOned   {MEM_Oned  =1};

/*-----------------------------------------------------------------------------
	FMemStack.
-----------------------------------------------------------------------------*/

//
// Simple linear-allocation memory stack.
// Items are allocated via PushBytes() or the specialized operator new()s.
// Items are freed en masse by using FMemMark to Pop() them.
//
class CORE_API FMemStack
{
public:
	// Get bytes.
	template<INT Align2>
	FORCEINLINE BYTE* PushBytes( const INT AllocSize )
	{
		// Debug checks.
		guardSlow(FMemStack::PushBytesT);

		#if BUILD_64
        static constexpr INT Align = (Align2 >= 16) ? Align2 : 16;
        #else
        static constexpr INT Align = Align2;
		#endif

		checkSlow(AllocSize>=0);
        static_assert((Align & (Align - 1)) == 0, "Bad Align parameter");
		checkSlow(Top<=End);

		// Try to get memory from the current chunk.
		BYTE* Result = (BYTE *)(((size_t)Top+(Align-1))&~(Align-1));
		Top = Result + AllocSize;

		// Make sure we didn't overflow.
		if( Top > End )
		{
			// We'd pass the end of the current chunk, so allocate a new one.
			AllocateNewChunk( AllocSize + Align );
			Result = (BYTE *)(((size_t)Top+(Align-1))&~(Align-1));
			Top    = Result + AllocSize;
		}
		return Result;
		unguardSlow;
	}

	FORCEINLINE BYTE* PushBytes( const INT AllocSize, INT Align )
	{
		// Debug checks.
		guardSlow(FMemStack::PushBytes);

		#if BUILD_64
		Align = Max(Align,16);
		#endif

		checkSlow(AllocSize>=0);
		checkSlow((Align&(Align-1))==0);
		checkSlow(Top<=End);

		// Try to get memory from the current chunk.
		BYTE* Result = (BYTE *)(((size_t)Top+(Align-1))&~(Align-1));
		Top = Result + AllocSize;

		// Make sure we didn't overflow.
		if( Top > End )
		{
			// We'd pass the end of the current chunk, so allocate a new one.
			AllocateNewChunk( AllocSize + Align );
			Result = (BYTE *)(((size_t)Top+(Align-1))&~(Align-1));
			Top    = Result + AllocSize;
		}
		return Result;
		unguardSlow;
	}

	// Main functions.
	void Init( INT DefaultChunkSize );
	void Exit();
	void Tick();
	INT GetByteCount();

	// Friends.
	friend class FMemMark;
	friend void* operator new( size_t Size, FMemStack& Mem, INT Count, INT Align);
	friend void* operator new( size_t Size, FMemStack& Mem, EMemZeroed Tag, INT Count, INT Align );
	friend void* operator new( size_t Size, FMemStack& Mem, EMemOned Tag, INT Count, INT Align );

	// Types.
	struct FTaggedMemory
	{
		FTaggedMemory* Next;
		INT DataSize;
		BYTE Data[1];
	};

private:
	// Constants.
	enum {MAX_CHUNKS=1024};

	// Variables.
	BYTE*			Top;				// Top of current chunk (Top<=End).
	BYTE*			End;				// End of current chunk.
	INT				DefaultChunkSize;	// Maximum chunk size to allocate.
	FTaggedMemory*	TopChunk;			// Only chunks 0..ActiveChunks-1 are valid.

	// Static.
	static FTaggedMemory* UnusedChunks;

	// Functions.
	BYTE* AllocateNewChunk( INT MinSize );
	void FreeChunks( FTaggedMemory* NewTopChunk );
};

/*-----------------------------------------------------------------------------
	FMemStack templates.
-----------------------------------------------------------------------------*/

// Operator new for typesafe memory stack allocation.
template <class T> inline T* New( FMemStack& Mem, const INT Count, const INT Align )
{
	guardSlow(FMemStack::New);
	return (T*)Mem.PushBytes( Count*sizeof(T), Align );
	unguardSlow;
}
template <class T> inline T* NewZeroed( FMemStack& Mem, const INT Count, const INT Align )
{
	guardSlow(FMemStack::New);
	BYTE* Result = Mem.PushBytes( Count*sizeof(T), Align );
	appMemzero( Result, Count*sizeof(T) );
	return (T*)Result;
	unguardSlow;
}
template <class T> inline T* NewOned( FMemStack& Mem, const INT Count, const INT Align )
{
	guardSlow(FMemStack::New);
	BYTE* Result = Mem.PushBytes( Count*sizeof(T), Align );
	appMemset( Result, 0xff, Count*sizeof(T) );
	return (T*)Result;
	unguardSlow;
}
template <class T, const INT Align = DEFAULT_ALIGNMENT> inline T* New( FMemStack& Mem, const INT Count = 1 )
{
	guardSlow(FMemStack::New);
	return (T*)Mem.PushBytes<Align>( Count*sizeof(T) );
	unguardSlow;
}
template <class T, const INT Align = DEFAULT_ALIGNMENT> inline T* NewZeroed( FMemStack& Mem, const INT Count = 1 )
{
	guardSlow(FMemStack::New);
	BYTE* Result = Mem.PushBytes<Align>( Count*sizeof(T) );
	appMemzero( Result, Count*sizeof(T) );
	return (T*)Result;
	unguardSlow;
}
template <class T, const INT Align = DEFAULT_ALIGNMENT> inline T* NewOned( FMemStack& Mem, const INT Count = 1 )
{
	guardSlow(FMemStack::New);
	BYTE* Result = Mem.PushBytes<Align>( Count*sizeof(T) );
	appMemset( Result, 0xff, Count*sizeof(T) );
	return (T*)Result;
	unguardSlow;
}

/*-----------------------------------------------------------------------------
	FMemStack operator new's.
-----------------------------------------------------------------------------*/

// Operator new for typesafe memory stack allocation.
inline void* operator new( size_t Size, FMemStack& Mem, const INT Count=1, const INT Align=DEFAULT_ALIGNMENT )
{
	// Get uninitialized memory.
	guardSlow(FMemStack::New1);
	if (Align == DEFAULT_ALIGNMENT)
		return Mem.PushBytes<DEFAULT_ALIGNMENT>( static_cast<INT>(Size)*Count );
	else if (Align == 4)
		return Mem.PushBytes<4>( static_cast<INT>(Size)*Count );
	else if (DEFAULT_ALIGNMENT != sizeof(BYTE*)*2 && Align == sizeof(BYTE*)*2)
		return Mem.PushBytes<sizeof(BYTE*)*2>( static_cast<INT>(Size)*Count );
	else
		return Mem.PushBytes( static_cast<INT>(Size)*Count, Align );
	unguardSlow;
}
inline void* operator new( size_t Size, FMemStack& Mem, EMemZeroed Tag, const INT Count=1, const INT Align=DEFAULT_ALIGNMENT )
{
	// Get zero-filled memory.
	guardSlow(FMemStack::New2);
	BYTE* Result;
	if (Align == DEFAULT_ALIGNMENT)
		Result = Mem.PushBytes<DEFAULT_ALIGNMENT>(static_cast<INT>(Size)*Count );
	else if (Align == 4)
		Result = Mem.PushBytes<4>(static_cast<INT>(Size)*Count );
	else if (DEFAULT_ALIGNMENT != sizeof(BYTE*)*2 && Align == sizeof(BYTE*)*2)
		Result = Mem.PushBytes<sizeof(BYTE*)*2>(static_cast<INT>(Size)*Count );
	else
		Result = Mem.PushBytes(static_cast<INT>(Size)*Count, Align );
	appMemzero( Result, static_cast<INT>(Size)*Count );
	return Result;
	unguardSlow;
}
inline void* operator new( size_t Size, FMemStack& Mem, EMemOned Tag, const INT Count=1, const INT Align=DEFAULT_ALIGNMENT )
{
	// Get one-filled memory.
	guardSlow(FMemStack::New3);
	BYTE* Result;
	if (Align == DEFAULT_ALIGNMENT)
		Result = Mem.PushBytes<DEFAULT_ALIGNMENT>(static_cast<INT>(Size)*Count );
	else if (Align == 4)
		Result = Mem.PushBytes<4>(static_cast<INT>(Size)*Count );
	else if (DEFAULT_ALIGNMENT != sizeof(BYTE*)*2 && Align == sizeof(BYTE*)*2)
		Result = Mem.PushBytes<sizeof(BYTE*)*2>(static_cast<INT>(Size)*Count );
	else
		Result = Mem.PushBytes(static_cast<INT>(Size)*Count, Align );
	appMemset( Result, 0xff, static_cast<INT>(Size)*Count );
	return Result;
	unguardSlow;
}

/*-----------------------------------------------------------------------------
	FMemMark.
-----------------------------------------------------------------------------*/

//
// FMemMark marks a top-of-stack position in the memory stack.
// When the marker is constructed or initialized with a particular memory
// stack, it saves the stack's current position. When marker is popped, it
// pops all items that were added to the stack subsequent to initialization.
//
class FMemMark
{
public:
	// Constructors.
	FMemMark()
	{}
	FMemMark( FMemStack& InMem )
	{
		guardSlow(FMemMark::FMemMark);
		Mem          = &InMem;
		Top          = Mem->Top;
		SavedChunk   = Mem->TopChunk;
		unguardSlow;
	}

	// FMemMark interface.
	FORCEINLINE void Pop()
	{
		// Check state.
		guardSlow(FMemMark::Pop);

		// Unlock any new chunks that were allocated.
		if( SavedChunk != Mem->TopChunk )
			Mem->FreeChunks( SavedChunk );

		// Restore the memory stack's state.
		Mem->Top = Top;
		unguardSlow;
	}

private:
	// Implementation variables.
	FMemStack* Mem;
	BYTE* Top;
	FMemStack::FTaggedMemory* SavedChunk;
};

// Written by Marco, to let C++ call Pop when mem mark goes out of scope.
class FScopedMemMark : private FMemMark
{
	FScopedMemMark()
	{}
public:
	FScopedMemMark(FMemStack& InMem)
		: FMemMark(InMem)
	{}
	~FScopedMemMark() noexcept(false)
	{
		Pop();
	}
};

/*-----------------------------------------------------------------------------
	The End.
-----------------------------------------------------------------------------*/
