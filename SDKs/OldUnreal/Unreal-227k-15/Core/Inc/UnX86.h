/*=============================================================================
	UnX86.h: Unreal X86 specific architecture code.

	Revision history:
		* Created by Fernando Velazquez (Higor)
=============================================================================*/

//
// Unreal X86 requires SSE2 instruction set.
// And X64 requires SSE3 instruction set.
//
#define USES_SIMD_128 1
#define USES_SSE_INTRINSICS 1
#define USES_SSE2_INTRINSICS 1

#include <xmmintrin.h>
#include <emmintrin.h>

#if BUILD_64
# define USES_SSE3_INTRINSICS 1
# include <pmmintrin.h>
#endif

#if _MSC_VER
# include <intrin.h>
#else
# include <x86intrin.h>
#endif

#include <math.h>



//
// Round a floating point number to an integer using SSE intrinsics
// Note that (int+.5) is rounded to (int+1).
//
#define DEFINED_appRound 1
inline INT appRound(FLOAT Value)
{
	// From the intel docs: "If a converted result is larger than the maximum signed doubleword integer, 
	// the floating-point invalid exception is raised, and if this exception is masked, the indefinite 
	// integer value (80000000H) is returned."
	INT Result = _mm_cvtss_si32(_mm_load_ss(&Value));
	// Manually convert indefinite integer values to MAXINT
	if (Result == (INT)0x80000000 && Value > 0.0f)
		Result = 0x7fffffff;
	return Result;
}
inline INT appRound(DOUBLE Value)
{
	INT Result = _mm_cvtsd_si32(_mm_load_sd(&Value));
	if (Result == (INT)0x80000000 && Value > 0.0)
		Result = 0x7fffffff;
	return Result;
}

/*-----------------------------------------------------------------------------
	SSE intrinsics helpers.
-----------------------------------------------------------------------------*/

FORCEINLINE __m128  _mm( float F )  { return _mm_set_ss(F); }
FORCEINLINE __m128d _mm( double D ) { return _mm_set_sd(D); }

FORCEINLINE int _mm_movemask_epi32( __m128i v )   { return _mm_movemask_ps(_mm_castsi128_ps(v)); }

// Single input shuffle
#define _mm_pshufd_ps(v, i) _mm_castsi128_ps( _mm_shuffle_epi32( _mm_castps_si128(v), i))
#define _mm_pshufd_pd(v, i) _mm_castsi128_pd( _mm_shuffle_epi32( _mm_castpd_si128(v), i))

// Reverse input
#define _mm_reverse_ps(v) _mm_pshufd_ps(v, 0b00011011)
#define _mm_reverse_pd(v) _mm_pshufd_pd(v, 0b01001110)

// Swap low and high 64 bits
#define _mm_swaplh_ps(v) _mm_pshufd_ps(v, 0b01001110)

// Horizontal operations shuffle:
// 
// ax ay az aw | bx by bz bw
// into:
// ax az bx bz | ay aw by bw
//
// With a result of operating (and concatenating) as follows:
// (ax ay) (az aw) (bx by) (bz bw)
#define HORIZONTAL_PAIR_SHUFFLE(a, b) _mm_shuffle_ps(a, b, 0b10001000), _mm_shuffle_ps(a, b, 0b11011101)
FORCEINLINE __m128 _mm_hmin_ps( __m128 a, __m128 b ) { return _mm_min_ps(HORIZONTAL_PAIR_SHUFFLE(a,b)); }
FORCEINLINE __m128 _mm_hmax_ps( __m128 a, __m128 b ) { return _mm_max_ps(HORIZONTAL_PAIR_SHUFFLE(a,b)); }

#if !USES_SSE3_INTRINSICS
# define _mm_hadd_ps(a,b) _mm_hadd_ps_compat(a,b)
# define _mm_hsub_ps(a,b) _mm_hsub_ps_compat(a,b)
FORCEINLINE __m128 _mm_hadd_ps_compat( __m128 a, __m128 b ) { return _mm_add_ps(HORIZONTAL_PAIR_SHUFFLE(a,b)); }
FORCEINLINE __m128 _mm_hsub_ps_compat( __m128 a, __m128 b ) { return _mm_sub_ps(HORIZONTAL_PAIR_SHUFFLE(a,b)); }
#endif

#undef HORIZONTAL_PAIR_SHUFFLE

// Horizontal reduction shuffles:
//
// Reverse: x y z w
// Into:    w z y x     -> xw yz zy wx
// 
// Swap LH: xw yz zy wx
// Into:    zy wx xw zy -> xwzy yzwx zywx wxzy
FORCEINLINE __m128 _mm_reduce_add_ps( __m128 a )
{
	a = _mm_add_ps(a, _mm_reverse_ps(a));
	a = _mm_add_ps(a, _mm_swaplh_ps(a));
	return a;
}
FORCEINLINE __m128 _mm_reduce_min_ps( __m128 a )
{
	a = _mm_min_ps(a, _mm_reverse_ps(a));
	a = _mm_min_ps(a, _mm_swaplh_ps(a));
	return a;
}
FORCEINLINE __m128 _mm_reduce_max_ps( __m128 a )
{
	a = _mm_max_ps(a, _mm_reverse_ps(a));
	a = _mm_max_ps(a, _mm_swaplh_ps(a));
	return a;
}

FORCEINLINE __m128d _mm_reduce_add_pd( __m128d a )
{
	return _mm_add_pd(a, _mm_reverse_pd(a));
}


// DEPRECATED, REMOVE
FORCEINLINE __m128 _mm_coords_sum_ps   ( __m128 v) { return _mm_reduce_add_ps(v); }
FORCEINLINE __m128 _mm_coords_sum_xy_ps( __m128 v) { return _mm_hadd_ps(v, v); }


// Trick to emit all bits set to 1
// MSVC      -> load from constant
// GCC/CLANG -> emit "pcmpeqd xmm0, xmm0"
FORCEINLINE __m128i _mm_setallones_si128() { __m128i u = _mm_undefined_si128(); return _mm_cmpeq_epi32(u, u); }
FORCEINLINE __m128  _mm_setallones_ps()    { __m128  u = _mm_undefined_ps();    return _mm_cmpeq_ps(u, u); }
FORCEINLINE __m128d _mm_setallones_pd()    { __m128d u = _mm_undefined_pd();    return _mm_cmpeq_pd(u, u); }

#define _mm_srli_ps(v,i) _mm_castsi128_ps( _mm_srli_epi32( _mm_castps_si128(v), i))
#define _mm_srli_pd(v,i) _mm_castsi128_pd( _mm_srli_epi64( _mm_castpd_si128(v), i))

FORCEINLINE __m128i _mm_setabsmask_epi32() { return _mm_srli_epi32( _mm_setallones_si128(), 1); }
FORCEINLINE __m128  _mm_setabsmask_ps()    { return _mm_srli_ps(    _mm_setallones_ps(),    1); }
FORCEINLINE __m128d _mm_setabsmask_pd()    { return _mm_srli_pd(    _mm_setallones_pd(),    1); }

//
// Visual Studio doesn't have built-in intrinsics operators
// Note: GCC/CLANG consider __m128i as int64x2, so do not use operators for those
//
#if _MSC_VER && !defined(__XNAMATHVECTOR_INL__)

// __m128

FORCEINLINE __m128 operator-( __m128 v )   { return _mm_xor_ps(v, _mm_castsi128_ps(_mm_set1_epi32(0x80000000))); }

FORCEINLINE __m128 operator+( __m128 a, __m128 b)   { return _mm_add_ps(a, b); }
FORCEINLINE __m128 operator-( __m128 a, __m128 b)   { return _mm_sub_ps(a, b); }
FORCEINLINE __m128 operator*( __m128 a, __m128 b)   { return _mm_mul_ps(a, b); }
FORCEINLINE __m128 operator/( __m128 a, __m128 b)   { return _mm_div_ps(a, b); }

FORCEINLINE __m128 operator&( __m128 a, __m128 b)   { return _mm_and_ps(a, b); }
FORCEINLINE __m128 operator|( __m128 a, __m128 b)   { return _mm_or_ps(a, b); }

FORCEINLINE __m128 operator+( __m128 a, float b)   { return a + _mm_set1_ps(b); }
FORCEINLINE __m128 operator-( __m128 a, float b)   { return a - _mm_set1_ps(b); }
FORCEINLINE __m128 operator*( __m128 a, float b)   { return a * _mm_set1_ps(b); }
FORCEINLINE __m128 operator/( __m128 a, float b)   { return a / _mm_set1_ps(b); }

FORCEINLINE __m128 operator+( float a, __m128 b)   { return _mm_set1_ps(a) + b; }
FORCEINLINE __m128 operator-( float a, __m128 b)   { return _mm_set1_ps(a) - b; }
FORCEINLINE __m128 operator*( float a, __m128 b)   { return _mm_set1_ps(a) * b; }
FORCEINLINE __m128 operator/( float a, __m128 b)   { return _mm_set1_ps(a) / b; }

FORCEINLINE __m128& operator+=( __m128& a, __m128 b)   { return (a = a+b); }
FORCEINLINE __m128& operator-=( __m128& a, __m128 b)   { return (a = a-b); }
FORCEINLINE __m128& operator*=( __m128& a, __m128 b)   { return (a = a*b); }
FORCEINLINE __m128& operator/=( __m128& a, __m128 b)   { return (a = a/b); }

FORCEINLINE __m128 operator==( __m128 a, __m128 b)   { return _mm_cmpeq_ps(a, b); }
FORCEINLINE __m128 operator!=( __m128 a, __m128 b)   { return _mm_cmpneq_ps(a, b); }
FORCEINLINE __m128 operator> ( __m128 a, __m128 b)   { return _mm_cmpgt_ps(a, b); }
FORCEINLINE __m128 operator>=( __m128 a, __m128 b)   { return _mm_cmpge_ps(a, b); }
FORCEINLINE __m128 operator< ( __m128 a, __m128 b)   { return _mm_cmplt_ps(a, b); }
FORCEINLINE __m128 operator<=( __m128 a, __m128 b)   { return _mm_cmple_ps(a, b); }

// __m128d

FORCEINLINE __m128d operator+( __m128d a, __m128d b)   { return _mm_add_pd(a, b); }
FORCEINLINE __m128d operator-( __m128d a, __m128d b)   { return _mm_sub_pd(a, b); }
FORCEINLINE __m128d operator*( __m128d a, __m128d b)   { return _mm_mul_pd(a, b); }
FORCEINLINE __m128d operator/( __m128d a, __m128d b)   { return _mm_div_pd(a, b); }

FORCEINLINE __m128d operator&( __m128d a, __m128d b)   { return _mm_and_pd(a, b); }
FORCEINLINE __m128d operator|( __m128d a, __m128d b)   { return _mm_or_pd(a, b); }

FORCEINLINE __m128d operator+( __m128d a, double b)   { return a + _mm_set1_pd(b); }
FORCEINLINE __m128d operator-( __m128d a, double b)   { return a - _mm_set1_pd(b); }
FORCEINLINE __m128d operator*( __m128d a, double b)   { return a * _mm_set1_pd(b); }
FORCEINLINE __m128d operator/( __m128d a, double b)   { return a / _mm_set1_pd(b); }

FORCEINLINE __m128d operator+( double a, __m128d b)   { return _mm_set1_pd(a) + b; }
FORCEINLINE __m128d operator-( double a, __m128d b)   { return _mm_set1_pd(a) - b; }
FORCEINLINE __m128d operator*( double a, __m128d b)   { return _mm_set1_pd(a) * b; }
FORCEINLINE __m128d operator/( double a, __m128d b)   { return _mm_set1_pd(a) / b; }

FORCEINLINE __m128d& operator+=( __m128d& a, __m128d b)   { return (a = a+b); }
FORCEINLINE __m128d& operator-=( __m128d& a, __m128d b)   { return (a = a-b); }
FORCEINLINE __m128d& operator*=( __m128d& a, __m128d b)   { return (a = a*b); }
FORCEINLINE __m128d& operator/=( __m128d& a, __m128d b)   { return (a = a/b); }

FORCEINLINE __m128d operator==( __m128d a, __m128d b)   { return _mm_cmpeq_pd(a, b); }
FORCEINLINE __m128d operator!=( __m128d a, __m128d b)   { return _mm_cmpneq_pd(a, b); }
FORCEINLINE __m128d operator> ( __m128d a, __m128d b)   { return _mm_cmpgt_pd(a, b); }
FORCEINLINE __m128d operator>=( __m128d a, __m128d b)   { return _mm_cmpge_pd(a, b); }
FORCEINLINE __m128d operator< ( __m128d a, __m128d b)   { return _mm_cmplt_pd(a, b); }
FORCEINLINE __m128d operator<=( __m128d a, __m128d b)   { return _mm_cmple_pd(a, b); }

#endif

//
// SSE instruction set provides us with RSQRTSS for a fast approximation of inverse square root
// https://software.intel.com/en-us/cpp-compiler-developer-guide-and-reference-arithmetic-intrinsics-2
//
// When applying Newton iterations the error should be as follows:
//   n=0: 0.000254273
//   n=1: 1.19209e-07
//
FORCEINLINE __m128 _mm_newton_n1_rsqrt_ss( __m128 x )
{
	const float three = 3.0f;
	const float onehalf = 0.5f;
	__m128 z = _mm_rsqrt_ss(x); // ~= 1/sqrt(x) (estimate)
	__m128 r = _mm_sub_ss( _mm_load_ss(&three), _mm_mul_ss( _mm_mul_ss(x, z), z)); //3-xzz
	return _mm_mul_ss( _mm_load_ss(&onehalf), _mm_mul_ss(z, r) ); //(0.5)z * (3-xzz)
}


/*-----------------------------------------------------------------------------
	SSE Math helpers.
-----------------------------------------------------------------------------*/

namespace SSE
{
	typedef INT     int32;
	typedef SQWORD  int64;
	typedef DWORD   uint32;
	typedef QWORD   uint64;
	typedef __m128i int32x4;
	typedef float   float32;
	typedef double  float64;
	typedef __m128  float32x4;
	typedef __m128d float64x2;

#if __INTELLISENSE__
	FORCEINLINE __m128  _mm( float32 F ) { return _mm_set_ss(F); }
	FORCEINLINE __m128d _mm( float64 F ) { return _mm_set_sd(F); }
#endif

	// Load and stores
	FORCEINLINE float32x4 SetFloat32( float32 F )               { return _mm_set_ss(F); }
	FORCEINLINE float64x2 SetFloat64( float64 F )               { return _mm_set_sd(F); }
	FORCEINLINE float32x4 SetFloat32x4( float32 F )             { return _mm_set1_ps(F); }
	FORCEINLINE float64x2 SetFloat64x2( float64 F )             { return _mm_set1_pd(F); }
	FORCEINLINE float32x4 LoadFloat32x1( const float32* F )     { return _mm_load_ss(F); }
	FORCEINLINE float32x4 LoadFloat32x2( const float32* F )     { return _mm_loadl_pi(_mm_setzero_ps(), (const __m64*)F); }
	FORCEINLINE float32x4 LoadFloat32x4( const float32* F )     { return _mm_loadu_ps(F); }
	FORCEINLINE float64x2 LoadFloat64x1( const float64* F )     { return _mm_load_sd(F); }
	FORCEINLINE float64x2 LoadFloat64x2( const float64* F )     { return _mm_loadu_pd(F); }
	FORCEINLINE float32 GetFloat32( float32x4 V )               { return _mm_cvtss_f32(V); }
	FORCEINLINE float64 GetFloat64( float64x2 V )               { return _mm_cvtsd_f64(V); }
	FORCEINLINE void StoreFloat32x1( float32x4 V, float32* F )  { _mm_store_ss(F, V); }
	FORCEINLINE void StoreFloat32x2( float32x4 V, float32* F )  { _mm_storel_pi((__m64*)F, V); }
	FORCEINLINE void StoreFloat32x4( float32x4 V, float32* F )  { _mm_storeu_ps(F, V); }
	FORCEINLINE void StoreFloat64x1( float64x2 V, float64* F )  { _mm_store_sd(F, V); }
	FORCEINLINE void StoreFloat64x2( float64x2 V, float64* F )  { _mm_storeu_pd(F, V); }

	FORCEINLINE float32x4 SetFloat32x4( float32 X, float32 Y, float32 Z, float32 W ) { return _mm_set_ps(W, Z, Y, X); }

	// Reinterpret casts
	FORCEINLINE float32x4 AsFloat32( int32x4   V ) { return _mm_castsi128_ps(V); }
	FORCEINLINE int32x4   AsInt    ( float32x4 V ) { return _mm_castps_si128(V); }

	// Component-wise evaluation of comparison operators
	// Note: SSE comparison operators return the same type as inputs
	template <int X, int Y, int Z, int W>
	FORCEINLINE bool EvaluateCmp( float32x4 V )
	{
		static_assert(X==0 || X==1, "Bad X parameter");
		static_assert(Y==0 || Y==1, "Bad Y parameter");
		static_assert(Z==0 || Z==1, "Bad Z parameter");
		static_assert(W==0 || W==1, "Bad W parameter");
		constexpr int32 BitMask = (X > 0) * 0b0001
		                        | (Y > 0) * 0b0010
		                        | (Z > 0) * 0b0100
		                        | (W > 0) * 0b1000;
		int32 VBits = _mm_movemask_ps(V);
		return (BitMask == 0b1111) ? ((VBits)           == BitMask)
		                           : ((VBits & BitMask) == BitMask);
	}

	template <int X, int Y, int Z, int W>
	FORCEINLINE bool IsNaN( float32x4 V )
	{
		return !EvaluateCmp<X,Y,Z,W>(_mm_cmpord_ps(V, V));
	}

	// Coordinate manipulation functions
	FORCEINLINE float32 GetX( float32x4 V )            { return GetFloat32(V); }
	FORCEINLINE float32 GetY( float32x4 V )            { return GetFloat32(_mm_pshufd_ps(V, 0b01010101)); }
	FORCEINLINE float32 GetZ( float32x4 V )            { return GetFloat32(_mm_pshufd_ps(V, 0b10101010)); }
	FORCEINLINE float32 GetW( float32x4 V )            { return GetFloat32(_mm_pshufd_ps(V, 0b11111111)); }
	FORCEINLINE float32x4 SetX( float32x4 V, float X ) { return _mm_move_ss(V,_mm_set_ss(X)); }
	FORCEINLINE float32x4 SetY( float32x4 V, float Y ) { return _mm_shuffle_ps(_mm_shuffle_ps(_mm_set_ss(Y), V, 0b01000100), V, 0b11100010); }
	FORCEINLINE float32x4 SetZ( float32x4 V, float Z ) { return _mm_shuffle_ps(V, _mm_shuffle_ps(_mm_set_ss(Z), V, 0b11100100), 0b11000100); }
	FORCEINLINE float32x4 SetW( float32x4 V, float W ) { return _mm_shuffle_ps(V, _mm_shuffle_ps(_mm_set_ss(W), V, 0b11100100), 0b00100100); }
	FORCEINLINE float32x4 CopyX( float32x4 Dst, float32x4 Src ) { return _mm_move_ss(Dst, Src); }
	FORCEINLINE float32x4 CopyXY( float32x4 Dst, float32x4 Src ) { return _mm_shuffle_ps(Src, Dst, 0b11100100); }

	// Select V0 if Op=0, V1 if Op=1
	FORCEINLINE float32x4 BitwiseSelect( float32x4 V0, float32x4 V1, float32x4 Op ) { return _mm_or_ps( _mm_and_ps(Op, V1), _mm_andnot_ps(Op, V0)); }
	FORCEINLINE float32x4 BitwiseSelect( float32   F0, float32x4 V1, float32x4 Op ) { return BitwiseSelect(SetFloat32x4(F0), V1, Op); }
	FORCEINLINE float32x4 BitwiseSelect( float32x4 V0, float32   F1, float32x4 Op ) { return BitwiseSelect(V0, SetFloat32x4(F1), Op); }

	// Math functions
	FORCEINLINE float32x4 Abs( float32x4 V )  { return _mm_and_ps(V, _mm_setabsmask_ps()); }
	FORCEINLINE float64x2 Abs( float64x2 V )  { return _mm_and_pd(V, _mm_setabsmask_pd()); }

	FORCEINLINE float32   Sqrt( float32 F )   { return GetFloat32(_mm_sqrt_ss(_mm(F))); }
	FORCEINLINE float64   Sqrt( float64 F )   { float64x2 V = _mm(F); return GetFloat64(_mm_sqrt_sd(V,V)); }
	FORCEINLINE float32x4 Sqrt( float32x4 V ) { return _mm_sqrt_ps(V); }
	FORCEINLINE float64x2 Sqrt( float64x2 V ) { return _mm_sqrt_pd(V); }

	FORCEINLINE float32 InvSqrt( float32 F )  { return GetFloat32(_mm_newton_n1_rsqrt_ss(SetFloat32(F))); }
	FORCEINLINE float64 InvSqrt( float64 F )  { return 1.0 / Sqrt(F); }

	// This does not have a double equivalent
	FORCEINLINE float32 InvSqrtFast( float32 F ) { return GetFloat32(_mm_rsqrt_ss(_mm(F))); }

	// Min, Max
	FORCEINLINE float32   Min( float32   A, float32   B ) { return GetFloat32(_mm_min_ss(_mm(A), _mm(B))); }
	FORCEINLINE float32x4 Min( float32x4 A, float32x4 B ) { return _mm_min_ps(A, B); }
	FORCEINLINE float64   Min( float64   A, float64   B ) { return GetFloat64(_mm_min_sd(_mm(A), _mm(B))); }
	FORCEINLINE float64x2 Min( float64x2 A, float64x2 B ) { return _mm_min_pd(A, B); }
	FORCEINLINE float32   Max( float32   A, float32   B ) { return GetFloat32(_mm_max_ss(_mm(A), _mm(B))); }
	FORCEINLINE float32x4 Max( float32x4 A, float32x4 B ) { return _mm_max_ps(A, B); }
	FORCEINLINE float64   Max( float64   A, float64   B ) { return GetFloat64(_mm_max_sd(_mm(A), _mm(B))); }
	FORCEINLINE float64x2 Max( float64x2 A, float64x2 B ) { return _mm_max_pd(A, B); }

	// Min, Max with single component expansion
	FORCEINLINE float32x4 Min( float32x4 A, float32   B ) { return Min(A, SetFloat32x4(B)); }
	FORCEINLINE float32x4 Min( float32   A, float32x4 B ) { return Min(SetFloat32x4(A), B); }
	FORCEINLINE float32x4 Max( float32x4 A, float32   B ) { return Max(A, SetFloat32x4(B)); }
	FORCEINLINE float32x4 Max( float32   A, float32x4 B ) { return Max(SetFloat32x4(A), B); }

	// Operate on pairs and concatenate ([AxAy], [AzAw], [BxBy], [BzBw])
	FORCEINLINE float32x4 PairwiseAdd( float32x4 A, float32x4 B ) { return _mm_hadd_ps(A, B); }
	FORCEINLINE float32x4 PairwiseMin( float32x4 A, float32x4 B ) { return _mm_hmin_ps(A, B); }
	FORCEINLINE float32x4 PairwiseMax( float32x4 A, float32x4 B ) { return _mm_hmax_ps(A, B); }

	FORCEINLINE float32 AddAcross  ( float32x4 V ) { return GetFloat32(_mm_reduce_add_ps(V)); }
	FORCEINLINE float64 AddAcross  ( float64x2 V ) { return GetFloat64(_mm_reduce_add_pd(V)); }
	FORCEINLINE float32 MinAcross  ( float32x4 V ) { return GetFloat32(_mm_reduce_min_ps(V)); }
	FORCEINLINE float32 MaxAcross  ( float32x4 V ) { return GetFloat32(_mm_reduce_max_ps(V)); }

	FORCEINLINE float32 AddAcrossXY( float32x4 V ) { return GetFloat32(_mm_hadd_ps(V, V)); }

	template <typename TYPE_RES, typename TYPE_MIN, typename TYPE_MAX>
	FORCEINLINE TYPE_RES Clamp( TYPE_RES X, TYPE_MIN Min, TYPE_MAX Max )
	{
	//	return X<Min ? Min : X<Max ? X : Max;
		Max = BitwiseSelect(Max, Min, X<Min);
		return SSE::Min(Max, SSE::Max(Min, X));
	}

	// Conversion instructions in SSE uses round-to-nearest-even. 
	// Therefore we must use workarounds to have proper round, floor, ceil behavior.
	FORCEINLINE float32   ToFloat32  ( int32   I ) { return _mm_cvtss_f32(_mm_cvtsi32_ss(_mm_undefined_ps(), I)); }
	FORCEINLINE float32x4 ToFloat32x4( int32x4 V ) { return _mm_cvtepi32_ps(V); }

	FORCEINLINE int32   FloorToInt32          ( float32   F ) { return _mm_cvtss_si32(_mm_set_ss(F + F - 0.5f)) >> 1; }
	FORCEINLINE int32   FloorToInt32          ( float64   F ) { return _mm_cvtsd_si32(_mm_set_sd(F + F - 0.5)) >> 1; }
	FORCEINLINE int32x4 FloorToInt32x4        ( float32x4 V ) { return _mm_srai_epi32(_mm_cvtps_epi32(V + V - 0.5f), 1); }
	FORCEINLINE int32   RoundToInt32          ( float32   F ) { return _mm_cvtss_si32(_mm_set_ss(F + F + 0.5f)) >> 1; }
	FORCEINLINE int32   RoundToInt32          ( float64   F ) { return _mm_cvtsd_si32(_mm_set_sd(F + F + 0.5)) >> 1; }
	FORCEINLINE int32x4 RoundToInt32x4        ( float32x4 V ) { return _mm_srai_epi32(_mm_cvtps_epi32(V + V + 0.5f), 1); }
	FORCEINLINE int32   RoundHalfEvenToInt32  ( float32   F ) { return _mm_cvtss_si32(_mm_set_ss(F)); }
	FORCEINLINE int32   RoundHalfEvenToInt32  ( float64   F ) { return _mm_cvtsd_si32(_mm_set_sd(F)); }
	FORCEINLINE int32x4 RoundHalfEvenToInt32x4( float32x4 V ) { return _mm_cvtps_epi32(V); }
	FORCEINLINE int32   CeilToInt32           ( float32   F ) { return -(_mm_cvtss_si32(_mm_set_ss(-0.5f - (F + F))) >> 1); }
	FORCEINLINE int32   CeilToInt32           ( float64   F ) { return -(_mm_cvtsd_si32(_mm_set_sd(-0.5 - (F + F))) >> 1); }
	FORCEINLINE int32x4 CeilToInt32x4         ( float32x4 V ) { return _mm_sub_epi32(_mm_setzero_si128(), _mm_srai_epi32(_mm_cvtps_epi32(-0.5f - (V + V)), 1)); }
#if BUILD_64
	FORCEINLINE int64   FloorToInt64          ( float32   F ) { return _mm_cvtss_si64(_mm_set_ss(F + F - 0.5f)) >> 1; }
	FORCEINLINE int64   FloorToInt64          ( float64   F ) { return _mm_cvtsd_si64(_mm_set_sd(F + F - 0.5)) >> 1; }
	FORCEINLINE int64   RoundToInt64          ( float32   F ) { return _mm_cvtss_si64(_mm_set_ss(F + F + 0.5f)) >> 1; }
	FORCEINLINE int64   RoundToInt64          ( float64   F ) { return _mm_cvtsd_si64(_mm_set_sd(F + F + 0.5)) >> 1; }
	FORCEINLINE int64   RoundHalfEvenToInt64  ( float32   F ) { return _mm_cvtss_si64(_mm_set_ss(F)); }
	FORCEINLINE int64   RoundHalfEvenToInt64  ( float64   F ) { return _mm_cvtsd_si64(_mm_set_sd(F)); }
	FORCEINLINE int64   CeilToInt64           ( float32   F ) { return -(_mm_cvtss_si64(_mm_set_ss(-0.5f - (F + F))) >> 1); }
	FORCEINLINE int64   CeilToInt64           ( float64   F ) { return -(_mm_cvtsd_si64(_mm_set_sd(-0.5 - (F + F))) >> 1); }
#endif

};

namespace SIMD = SSE;


/*-----------------------------------------------------------------------------
	CPUID.
-----------------------------------------------------------------------------*/

#if !_MSC_VER

#include <cpuid.h>

inline void cpuid(int regs[4], int function_id)
{
	__cpuid(function_id, regs[0], regs[1], regs[2], regs[3]);
}

inline void cpuidex(int regs[4], int function_id, int subfunction_id)
{
	__cpuid_count(function_id, subfunction_id, regs[0], regs[1], regs[2], regs[3]);
}

#else

inline void cpuid(int regs[4], int function_id)
{
	__cpuid(regs, function_id);
}

inline void cpuidex(int regs[4], int function_id, int subfunction_id)
{
	__cpuidex(regs, function_id, subfunction_id);
}

#endif

class FString;
extern CORE_API void appGetCPUInfoX86(FString& Vendor, FString& Brand, FString& Features);
