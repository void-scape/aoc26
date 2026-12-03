#ifndef NB_H
#define NB_H

/////////////////////////////////////////////////
// NOTE(nic): Types

#include <inttypes.h>

typedef int8_t   i8;
typedef int16_t  i16;
typedef int32_t  i32;
typedef int64_t  i64;
typedef uint8_t  u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef uint64_t u64;
typedef float    f32;
typedef double   f64;
typedef i8       b8;
typedef i16      b16;
typedef i32      b32;
typedef i64      b64;

#define true  1
#define false 0

/////////////////////////////////////////////////
// NOTE(nic): Attribute Macros

#define local_persist static
#define internal      static
#define global        static

/////////////////////////////////////////////////
// NOTE(nic): Debug Macros

#if defined(NB_WIN32)
  #ifdef NB_SLOW
    #define debug_break() __debugbreak()
  #endif
#elif defined(NB_LINUX)
  #ifdef NB_SLOW
    #define debug_break() asm("int3")
  #endif
#endif

#ifdef NB_SLOW
  #define assert(c, ...) \
    do { if(!(c)){fprintf(stderr,"(%s) failed %s:%d",#c,__FILE__,__LINE__); \
            fprintf(stderr,"\n"__VA_ARGS__); \
            debug_break();}} while(0)
#else
  #define assert(c, ...) (void)(c)
#endif

/////////////////////////////////////////////////
// NOTE(nic): NB Headers

#ifndef NB_MATH_H
#define NB_MATH_H

/////////////////////////////////////////////////
// NOTE(nic): Includes

#include <math.h>

/////////////////////////////////////////////////
// NOTE(nic): Macros

#define EPSILON 1e-6f
#define PI      3.14159265358f
#define TAU     6.28318530716f

#if !defined(NB_WIN32)
  #define min(a, b)       (((b) < (a)) ? (b) : (a))
  #define max(a, b)       (((b) > (a)) ? (b) : (a))
#endif
#define clamp(v, a, b)    max(a, min(v, b))
#define clamp01(v)        clamp(v, 0, 1)
#define mod_euclid(a, b)  ((((a)%(b))+(b))%(b))
#define mod_euclidf(a, b) fmodf(fmodf(a,b)+(b),b)

/////////////////////////////////////////////////
// NOTE(nic): Float Operations

internal inline f32 fractf(f32 f);
internal inline f64 fract(f64 f);

internal inline f32 fwrapf(f32 x, f32 min, f32 max);
internal inline f64 fwrap(f64 x, f64 min, f64 max);

/////////////////////////////////////////////////
// NOTE(nic): Angles

internal inline f32 angle_to_rad(f32 angle);
internal inline f32 rad_to_angle(f32 angle);

/////////////////////////////////////////////////
// NOTE(nic): Interpolation

typedef f32 (*InterpolationFn)(f32, f32, f32);
internal inline f32 lerp(f32 a, f32 b, f32 t);
internal inline f32 lerp_exp(f32 a, f32 b, f32 t);
internal inline f32 lerp_catmull(f32 a, f32 b, f32 c, f32 d, f32 t);
internal inline f32 smoothstep1(f32 a, f32 b, f32 t);
internal inline f32 smoothstep5(f32 a, f32 b, f32 t);
internal inline f32 exp_rate(f32 factor, f32 dt);

/////////////////////////////////////////////////
// NOTE(nic): Easing Functions

internal inline f32 ease_linear(f32 t);
internal inline f32 ease_sine(f32 t);
internal inline f32 ease_quad(f32 t);
internal inline f32 ease_cubic(f32 t);
internal inline f32 ease_quart(f32 t);
internal inline f32 ease_quint(f32 t);
internal inline f32 ease_exp(f32 t);
internal inline f32 ease_circ(f32 t);

/////////////////////////////////////////////////
// NOTE(nic): Vectors

typedef union UVec2 UVec2;
union UVec2
{
  struct { u32 x, y; };
  struct { u32 v[2]; };
};

internal inline UVec2 uv2(u32 x, u32 y);

typedef union IVec2 IVec2;
union IVec2
{
  struct { i32 x, y; };
  struct { i32 v[2]; };
};

internal inline IVec2 iv2(i32 x, i32 y);

typedef union Vec2 Vec2;
union Vec2
{
  struct { f32 x, y; };
  struct { f32 v[2]; };
};

internal inline Vec2 v2(f32 x, f32 y);
internal inline Vec2 v2s(f32 v);
internal inline f32 v2_sum(Vec2 v);
internal inline Vec2 v2_angle(f32 rad);
internal inline Vec2 v2_abs(Vec2 v);
internal inline Vec2 v2_negate(Vec2 v);
internal inline Vec2 v2_fract(Vec2 v);
internal inline Vec2 v2_floor(Vec2 v);
internal inline Vec2 v2_min(Vec2 a, Vec2 b);
internal inline Vec2 v2_max(Vec2 a, Vec2 b);
internal inline Vec2 v2_clamp(Vec2 v, f32 min, f32 max);
internal inline Vec2 v2_clamp01(Vec2 v);
internal inline Vec2 v2_lerp(Vec2 a, Vec2 b, f32 t);
internal inline Vec2 v2_add(Vec2 a, Vec2 b);
internal inline Vec2 v2_sub(Vec2 a, Vec2 b);
internal inline Vec2 v2_mul(Vec2 a, Vec2 b);
internal inline Vec2 v2_div(Vec2 a, Vec2 b);
internal inline Vec2 v2_madd(Vec2 a, Vec2 b, Vec2 c);
internal inline Vec2 v2_addf(Vec2 a, f32 b);
internal inline Vec2 v2_subf(Vec2 a, f32 b);
internal inline Vec2 v2_mulf(Vec2 a, f32 b);
internal inline Vec2 v2_divf(Vec2 a, f32 b);
internal inline Vec2 v2_maddf(Vec2 a, f32 b, f32 c);
internal inline Vec2 v2_sin(Vec2 v);
internal inline Vec2 v2_cos(Vec2 v);
internal inline f32 v2_dot(Vec2 a, Vec2 b);
internal inline f32 v2_length_squared(Vec2 v);
internal inline f32 v2_length(Vec2 v);
internal inline f32 v2_distance_squared(Vec2 a, Vec2 b);
internal inline f32 v2_distance(Vec2 a, Vec2 b);
internal inline Vec2 v2_normalize(Vec2 v);

typedef union Vec3 Vec3;
union Vec3
{
  struct { f32 r, g, b; };
  struct { f32 x, y, z; };
  struct { Vec2 xy; f32 zz; };
  struct { f32 v[3]; };
};

internal inline Vec3 v3(f32 x, f32 y, f32 z);
internal inline Vec3 v3s(f32 v);
internal inline f32 v3_sum(Vec3 v);
internal inline Vec3 v3_abs(Vec3 v);
internal inline Vec3 v3_negate(Vec3 v);
internal inline Vec3 v3_fract(Vec3 v);
internal inline Vec3 v3_floor(Vec3 v);
internal inline Vec3 v3_min(Vec3 a, Vec3 b);
internal inline Vec3 v3_max(Vec3 a, Vec3 b);
internal inline Vec3 v3_clamp(Vec3 v, f32 min, f32 max);
internal inline Vec3 v3_clamp01(Vec3 v);
internal inline Vec3 v3_lerp(Vec3 a, Vec3 b, f32 t);
internal inline Vec3 v3_add(Vec3 a, Vec3 b);
internal inline Vec3 v3_sub(Vec3 a, Vec3 b);
internal inline Vec3 v3_mul(Vec3 a, Vec3 b);
internal inline Vec3 v3_div(Vec3 a, Vec3 b);
internal inline Vec3 v3_madd(Vec3 a, Vec3 b, Vec3 c);
internal inline Vec3 v3_addf(Vec3 a, f32 b);
internal inline Vec3 v3_subf(Vec3 a, f32 b);
internal inline Vec3 v3_mulf(Vec3 a, f32 b);
internal inline Vec3 v3_divf(Vec3 a, f32 b);
internal inline Vec3 v3_maddf(Vec3 a, f32 b, f32 c);
internal inline f32 v3_dot(Vec3 a, Vec3 b);
internal inline f32 v3_length_squared(Vec3 v);
internal inline f32 v3_length(Vec3 v);
internal inline f32 v3_distance_squared(Vec3 a, Vec3 b);
internal inline f32 v3_distance(Vec3 a, Vec3 b);
internal inline Vec3 v3_cross(Vec3 a, Vec3 b);
internal inline Vec3 v3_normalize(Vec3 v);

typedef union Vec4 Vec4;
union Vec4
{
  struct { f32 r, g, b, a; };
  struct { f32 x, y, z, w; };
  struct { Vec2 xy; Vec2 zw; };
  struct { Vec3 xyz; f32 ww; };
  struct { Vec3 rgb; f32 aa; };
  struct { f32 v[4]; };
};

internal inline Vec4 v4(f32 x, f32 y, f32 z, f32 w);
internal inline Vec4 v4s(f32 v);
internal inline f32 v4_sum(Vec4 v);
internal inline Vec4 v4_abs(Vec4 v);
internal inline Vec4 v4_negate(Vec4 v);
internal inline Vec4 v4_fract(Vec4 v);
internal inline Vec4 v4_floor(Vec4 v);
internal inline Vec4 v4_min(Vec4 a, Vec4 b);
internal inline Vec4 v4_max(Vec4 a, Vec4 b);
internal inline Vec4 v4_clamp(Vec4 v, f32 min, f32 max);
internal inline Vec4 v4_clamp01(Vec4 v);
internal inline Vec4 v4_lerp(Vec4 a, Vec4 b, f32 t);
internal inline Vec4 v4_add(Vec4 a, Vec4 b);
internal inline Vec4 v4_sub(Vec4 a, Vec4 b);
internal inline Vec4 v4_mul(Vec4 a, Vec4 b);
internal inline Vec4 v4_div(Vec4 a, Vec4 b);
internal inline Vec4 v4_madd(Vec4 a, Vec4 b, Vec4 c);
internal inline Vec4 v4_addf(Vec4 a, f32 b);
internal inline Vec4 v4_subf(Vec4 a, f32 b);
internal inline Vec4 v4_mulf(Vec4 a, f32 b);
internal inline Vec4 v4_divf(Vec4 a, f32 b);
internal inline Vec4 v4_maddf(Vec4 a, f32 b, f32 c);

/////////////////////////////////////////////////
// NOTE(nic): Quaternions

typedef Vec4 Quat;

internal inline Quat qt_z(f32 rad);

/////////////////////////////////////////////////
// NOTE(nic): Matrices

typedef struct Mat3 Mat3;
struct Mat3
{
  Vec3 c[3];
};

internal inline Mat3 m3_identity(void);
internal inline Vec3 m3_v3_mul(Mat3 m, Vec3 v);
internal inline Mat3 m3_mul(Mat3 a, Mat3 b);

typedef struct Mat4 Mat4;
struct Mat4
{
  Vec4 c[4];
};

internal inline Mat4 m4_identity(void);
internal inline Mat4 m4_transpose(Mat4 v);
internal inline Mat4 m4_inverse(Mat4 v);
internal inline Mat4 m4_translate(Mat4 m, Vec3 translation);
internal inline Mat4 m4_scale(Mat4 m, Vec3 scale);
internal inline Mat4 m4_rotate(Mat4 m, Quat quat);
internal inline Mat4 m4_mul(Mat4 a, Mat4 b);
internal inline Vec4 m4_v4_mul(Mat4 a, Vec4 b);

/////////////////////////////////////////////////
// NOTE(nic): Affine Transformations

typedef struct Affine3 Affine3;
struct Affine3
{
  Vec3 translation;
  Mat3 scale_rotation;
};

internal inline Affine3 a3_identity(void);
internal inline Affine3 a3_translate(Affine3 a, Vec3 translation);
internal inline Affine3 a3_scale(Affine3 a, Vec3 scale);
internal inline Affine3 a3_rotate(Affine3 a, Quat quat);
internal inline Affine3 a3_mul(Affine3 a, Affine3 b);
internal inline Vec3 a3_v3_transform(Affine3 a, Vec3 v);
internal inline Affine3 a3_from_m4(Mat4 v);
internal inline Mat4 m4_from_a3(Affine3 v);

/////////////////////////////////////////////////
// NOTE(nic): Shapes

typedef Vec4 Rect;
internal inline Vec2 rect_size(Rect rect);
internal inline b32 rect_contains(Rect rect, Vec2 point);
internal inline Rect rect_intersection(Rect a, Rect b);
internal inline b32 rect_intersects(Rect a, Rect b);
internal inline Rect rect_bounding_box(Rect a, Rect b);
internal inline Rect rect_pad(Rect rect, f32 pad);
internal inline Rect rect_shift(Rect rect, Vec2 shift);

internal inline b32 circle_contains(Vec2 pa, f32 ra, Vec2 pb, f32 rb);

/////////////////////////////////////////////////
// NOTE(nic): RNG

// NOTE(nic): based on:
// https://www.pcg-random.org/download.html
typedef struct Rng Rng;
struct Rng
{
  u64 state;
  u64 inc;
};

internal inline u32 rng_randu(Rng *rng);
internal inline f32 rng_randf(Rng *rng);
internal inline f32 rng_randfn(Rng *rng);
internal inline f32 rng_randf_range(Rng *rng, f32 min, f32 max);
internal inline f32 rng_randfn_range(Rng *rng, f32 center, f32 radius);
internal inline Rng rng_seed(u64 seed);

/////////////////////////////////////////////////
// NOTE(nic): Noise

internal inline f32 noise1_sample(f32 seed);
internal inline f32 noise1d(f32 t);
internal inline f32 noise2_sample(Vec2 st);
internal inline f32 noise2d_value(Vec2 xy, f32 freq, Vec2 t);
internal inline Vec2 noise2v_sample(Vec2 seed);
internal inline Vec2 noise2vn_sample(Vec2 seed);
internal inline f32 noise2d_gradient(Vec2 xy, f32 freq, Vec2 t);
internal inline f32 noise2d_worley(Vec2 xy, f32 freq, Vec2 t);

typedef enum NOISE
{
  NOISE_VALUE  = 1 << 0,
  NOISE_GRADIENT = 1 << 1,
  NOISE_WORLEY   = 1 << 2,
} NOISE;

typedef struct Fbm Fbm;
struct Fbm
{
  NOISE flags;
  Vec2 xy, t;
  f32 freq;
  u64 octaves;

  u64 octave;
};

internal inline f32 noise_fbm(Fbm *fbm);

#endif // NB_MATH_H

#ifndef NB_PLATFORM_H
#define NB_PLATFORM_H

/////////////////////////////////////////////////
// NOTE(nic): Includes

#include <stdlib.h>
#include <stdio.h>
#include <stdarg.h>
#include <string.h>

/////////////////////////////////////////////////
// NOTE(nic): Memory Macros

#if defined(NB_WIN32)
  #define alignof(v) __alignof(v)
  #pragma section(".rdata$", read)
  #define read_only __declspec(allocate(".rdata$"))
  #define thread_local __declspec(thread)
#elif defined(NB_LINUX)
  #define alignof(v) __alignof__(v)
  #define read_only __attribute__((section(".data.rel.ro")))
  #define thread_local __thread
#endif

/////////////////////////////////////////////////
// NOTE(nic): Deferred Loop Macro

#define concat_(a, b) a##b
#define concat(a, b)  concat_(a, b)
#define defer_loop_inner(begin, end, ident) (i32 ident = ((begin), 0); !ident; ident += 1, (end))
#define defer_loop(begin, end) for defer_loop_inner(begin, end, concat(_i, __COUNTER__))

/////////////////////////////////////////////////
// NOTE(nic): Stack Macros

#define sll_stack_push(stack, first, next, node) \
(node)->next = (stack)->first; \
(stack)->first = node;

#define sll_stack_pop(stack, next) (stack = (stack)->next)

#define dll_stack_push(stack, first, next, prev, node) \
(node)->prev = 0; \
(node)->next = (stack)->first; \
if ((stack)->first) (stack)->first->prev = node; \
(stack)->first = node;

#define dll_stack_pop(stack, next) \
if ((stack)->next) (stack)->next->prev = 0; \
(stack = (stack)->next)

/////////////////////////////////////////////////
// NOTE(nic): Linked List Macros

#define sllt_push_back(list, first, last, next, node) \
(node)->next = 0; \
if (!(list)->first) {(list)->first = node;} \
else {(list)->last->next = node;} \
(list)->last = node;

#define sllt_push_front(list, first, last, next, node) \
(node)->next = (list)->first; \
if (!(list)->last) {(list)->last = node;} \
if (!(list)->first) {(list)->first = node;} \
else {(list)->first = node;}

#define dllt_push_back(list, first, last, next, prev, node) \
(node)->next = 0; \
(node)->prev = (list)->last; \
if (!(list)->first) {(list)->first = node;} \
else {(list)->last->next = node;} \
(list)->last = node;

#define dllt_push_front(list, first, last, next, prev, node) \
(node)->next = (list)->first; \
(node)->prev = 0; \
if (!(list)->last) {(list)->last = node;} \
if (!(list)->first) {(list)->first = node;} \
else {(list)->first = node;}

#define dllt_remove(list, first, last, next, prev, node) \
if ((node)->prev) { (node)->prev->next = (node)->next; } else { (list)->first = (node)->next; } \
if ((node)->next) { (node)->next->prev = (node)->prev; } else { (list)->last = (node)->prev; }

/////////////////////////////////////////////////
// NOTE(nic): Memory Macros

#define KB(v) (v*1024ull)
#define MB(v) (KB(v)*1024ull)
#define GB(v) (MB(v)*1024ull)

#define align_size(a, b)   (((a) + ((b)-1)) & ~((b)-1))
#define is_power_of_two(n) ((n & (n-1)) == 0)
#define array_len(a)       (sizeof(a)/sizeof(*a))

internal inline u32 next_power_of_two(u32 v);

/////////////////////////////////////////////////
// NOTE(nic): Atomic Macros

#define atomic_load(ptr, ret)      __atomic_load(ptr, ret, __ATOMIC_RELAXED)
#define atomic_store(ptr, val)     __atomic_store(ptr, val, __ATOMIC_RELAXED)
#define atomic_add_fetch(ptr, val) __atomic_add_fetch(ptr, val, __ATOMIC_RELAXED)
#define atomic_add(ptr, val)       __atomic_add_fetch(ptr, val, __ATOMIC_RELAXED)

/////////////////////////////////////////////////
// NOTE(nic): Platform Info

typedef struct PlatformInfo PlatformInfo;
struct PlatformInfo
{
  u64 page_size;
  u64 core_count;
  u64 double_click_nanos;
};

PlatformInfo platform_info(void);

/////////////////////////////////////////////////
// NOTE(nic): Time

internal f32 time_secs(u64 t);
u64 time_nanos_now(void);
void time_sleep_nanos(u64 t);

/////////////////////////////////////////////////
// NOTE(nic): Virtual Memory Allocations

void *virtual_mem_reserve(u64 size);
void virtual_mem_release(void *ptr, u64 size);
void *virtual_mem_reserve_circular(u64 size); // TODO(nic): size should be a power of 2
void virtual_mem_release_circular(void *ptr, u64 size); 

/////////////////////////////////////////////////
// NOTE(nic): Memory Operations

#define mem_zero_struct(v)              mem_zero(v, sizeof(*(v))) 
#define mem_zero_array(v, n)            mem_zero(v, sizeof(*(v))*(n)) 
#define mem_copy_struct(d, s)           mem_copy(d, s, sizeof(*(d)))
#define mem_copy_array(d, s, n)         mem_copy(d, s, sizeof(*(d))*(n))
#define mem_copy_overlap_struct(d, s)   mem_copy_overlap(d, s, sizeof(*(d)))
#define mem_copy_overlap_array(d, s, n) mem_copy_overlap(d, s, sizeof(*(d))*(n))
#define mem_compare_struct(a, b)        mem_compare(a, b, sizeof(*(a)))
#define mem_compare_array(a, b, n)      mem_compare(a, b, sizeof(*(a))*n)
#define mem_swap_struct(a, b)           mem_swap(a, b, sizeof(*(a)))
#define mem_swap_array(a, b, n)         mem_swap(a, b, sizeof(*(a))*(n))

internal inline void mem_zero(void *ptr, u64 n);
internal inline void mem_copy(void *dst, void *src, u64 n);
internal inline void mem_copy_overlap(void *dst, void *src, u64 n);
internal inline i32 mem_compare(void *a, void *b, u64 n);
internal inline void mem_swap(void *a, void *b, u64 n);

/////////////////////////////////////////////////
// NOTE(nic): Arena Allocator

typedef struct Arena Arena;
struct Arena
{
  u64 size;
  u64 offset;
  void *base;
  b64 allocated;
  char *file;
  i32 line;
};

#define arena_allocate(size) arena_allocate_(size, __FILE__, __LINE__)
internal Arena arena_allocate_(u64 size, char *file, i32 line);
internal void arena_release(Arena *arena);

#define arena_push_struct(a, T)        (T*)arena_push(a,  sizeof(T),      alignof(T),  false)
#define arena_push_struct_zero(a, T)   (T*)arena_push(a,  sizeof(T),      alignof(T),  true)
#define arena_push_array(a, T, n)      (T*)arena_push(a,  sizeof(T)*(n),  alignof(T),  false)
#define arena_push_array_zero(a, T, n) (T*)arena_push(a,  sizeof(T)*(n),  alignof(T),  true)
#define arena_push_bytes(a, n)         (u8*)arena_push(a, sizeof(u8)*(n), alignof(u8), false)
#define arena_push_bytes_zero(a, n)    (u8*)arena_push(a, sizeof(u8)*(n), alignof(u8), true)

internal u8 *arena_push(Arena *arena, u64 bytes, u64 alignment, b32 zero);
internal void arena_clear(Arena *arena);

/////////////////////////////////////////////////
// NOTE(nic): Scratch Arenas

typedef struct Scratch Scratch;
struct Scratch
{
  Arena *arena;
  u64 offset;
};

internal void scratch_allocate(u64 size);
internal void scratch_release(void);

#define scratch_start(...) \
  scratch_start_(((Arena*[]){0,__VA_ARGS__})+1, array_len(((Arena*[]){0,__VA_ARGS__}))-1)

internal Scratch scratch_start_(Arena **conflicts, u64 n);
internal void scratch_end(Scratch scratch);

/////////////////////////////////////////////////
// NOTE(nic): Ranges

typedef union RngU RngU;
union RngU
{
  struct { u64 min, max; };
  struct { u64 v[2]; };
};

typedef union RngI RngI;
union RngI
{
  struct { i64 min, max; };
  struct { i64 v[2]; };
};

internal inline RngU rngu(u64 min, u64 max);
internal inline u64 rngu_size(RngU rngu);
internal inline b32 rngu_contains(RngU rngu, u64 v);

internal inline RngI rngi(i64 min, i64 max);
internal inline i64 rngi_size(RngI rngi);
internal inline b32 rngi_contains(RngI rngi, i64 v);

/////////////////////////////////////////////////
// NOTE(nic): ASCII Characters

internal b32 ascii_is_whitespace(u8 c);
internal b32 ascii_is_lowercase(u8 c);
internal b32 ascii_is_uppercase(u8 c);
internal b32 ascii_is_digit(u8 c);

internal u8 ascii_lowercase(u8 c);
internal u8 ascii_uppercase(u8 c);

/////////////////////////////////////////////////
// NOTE(nic): String Constructors

typedef struct String String;
struct String
{
  u64 size;
  u8 *str;
};

#define str_lit(s)      ((String){sizeof(s)-1,(u8*)(s)})
#define str_lit_comp(s) {sizeof(s)-1,(u8*)(s)}
#define str_varg(a)     (i32)((a).size), ((a).str)

internal String str(u8 *str, u64 size);
internal String str_zero(void);

internal u64 strc_size(char *str);
internal String strc(char *str);

internal String strfv(Arena *arena, char *fmt, va_list args);
internal String strf(Arena *arena, char *fmt, ...);

internal String str_copy_into(void *dst, String str);
internal String str_copy(Arena *arena, String str);
internal String strc_copy(Arena *arena, String str);
internal String str_lowercase(Arena *arena, String str);
internal String str_uppercase(Arena *arena, String str);

/////////////////////////////////////////////////
// NOTE(nic): String Views

internal String str_pop_front(String str, u64 n);
internal String str_pop_back(String str, u64 n);

internal String str_trim(String str);
internal String str_trim_front(String str);
internal String str_trim_back(String str);

/////////////////////////////////////////////////
// NOTE(nic): Substrings

internal b32 str_match(String a, String b);

internal b32 str_starts_with(String a, String b);
internal b32 str_starts_with_char(String str, u8 c);
internal b32 str_ends_with(String a, String b);
internal b32 str_ends_with_char(String str, u8 c);

typedef enum STR_FIND
{
  STR_FIND_CASE_INSENSITIVE = 1 << 0,
} STR_FIND;

internal u64 str_find(String a, String b, u64 offset, STR_FIND flags);
internal u64 str_find_nth(String a, String b, u64 nth, STR_FIND flags);
internal u64 str_find_char(String a, u8 b, STR_FIND flags);
internal u64 str_find_char_nth(String a, u8 b, u64 nth, STR_FIND flags);

internal String str_substr(String str, RngU range);
internal String str_copy_substr(Arena *arena, String str, RngU range);
internal String strc_copy_substr(Arena *arena, String str, RngU range);

/////////////////////////////////////////////////
// NOTE(nic): String Hashing

internal u32 str_hash(String str, u32 seed);
internal i32 str_cmp(String a, String b);

/////////////////////////////////////////////////
// NOTE(nic): String Parsing

internal u64 str_parse_u64(String *str);
internal f32 str_parse_f32(String *str);

/////////////////////////////////////////////////
// NOTE(nic): String List

typedef struct StringNode StringNode;
struct StringNode
{
  StringNode *next;
  String str;
};

typedef struct StringList StringList;
struct StringList
{
  StringNode *first;
  StringNode *last;
  u64 node_count;
  u64 str_size;
};

internal void str_list_push_node_back(StringList *list, StringNode *node);
internal void str_list_push_node_front(StringList *list, StringNode *node);
internal void str_list_push(Arena *arena, StringList *list, String str);
internal void str_list_pushf(Arena *arena, StringList *list, char *fmt, ...);
internal void str_list_push_front(Arena *arena, StringList *list, String str);
internal void str_list_push_frontf(Arena *arena, StringList *list, char *fmt, ...);
internal void str_list_terminate(Arena *arena, StringList *list);

internal String str_list_join(Arena *arena, StringList *list, String seperator);
internal String str_list_joinf(Arena *arena, StringList *list, char *fmt, ...);

internal StringList str_split(Arena *arena, String str, String seperator);
internal StringList str_splitf(Arena *arena, String str, char *fmt, ...);

/////////////////////////////////////////////////
// NOTE(nic): String Array

typedef struct StringArray StringArray;
struct StringArray
{
  u64 count;
  String *strings;
};

internal StringArray str_array_from_list(Arena *arena, StringList *list);

/////////////////////////////////////////////////
// NOTE(nic): String Fuzzy Match

typedef struct StringFuzzyMatch StringFuzzyMatch;
struct StringFuzzyMatch
{
  StringFuzzyMatch *next;
  RngU range;
};

typedef struct StringFuzzyMatchList StringFuzzyMatchList;
struct StringFuzzyMatchList
{
  StringFuzzyMatch *first;
  StringFuzzyMatch *last;
  u64 match_count;
  u64 needles_searched;
};

internal void str_fuzzy_match_list_push_node_back(StringFuzzyMatchList *list, StringFuzzyMatch *node);
internal void str_fuzzy_match_list_push(Arena *arena, StringFuzzyMatchList *list, RngU range);
internal StringFuzzyMatchList str_fuzzy_match(Arena *arena, String str, String needle);
internal StringFuzzyMatchList str_fuzzy_match_list_copy(Arena *arena, StringFuzzyMatchList list);

/////////////////////////////////////////////////
// NOTE(nic): Dynamic Library

typedef enum LIB
{
  LIB_LAZY = 1 << 0,
  LIB_NOW  = 1 << 1,
} LIB;

typedef struct Lib Lib;
struct Lib
{
  void *lib;
};

internal void lib_openf(Lib *lib, LIB flags, char *fmt, ...);
void lib_open(Lib *lib, LIB flags, String path);
void *lib_load(Lib *lib, char *symbol);
void lib_close(Lib *lib);

/////////////////////////////////////////////////
// NOTE(nic): Files

typedef struct File File;
struct File
{
  u64 fd;
};

typedef enum FILE_OPEN
{
  FILE_OPEN_READ   = 1 << 0,
  FILE_OPEN_WRITE  = 1 << 1,
  FILE_OPEN_CREATE = 1 << 2,
} FILE_OPEN;

typedef struct FileInfo FileInfo;
struct FileInfo
{
  b32 found;
  u64 size;
  // NOTE(nic): this time is not usefully related to time_nanos_now. use this
  // only for comparing against other file info mod times.
  u64 mod;
  b32 dir, file;
};

internal b32 file_is_nil(File file);
internal File file_openf(FILE_OPEN flags, char *fmt, ...);
internal FileInfo file_info_from_path(String path);
internal FileInfo file_info_from_pathf(char *fmt, ...);
internal String file_read_to_str(Arena *arena, File file);
internal String file_read_to_str_from_path(Arena *arena, String path);
internal String file_read_to_str_from_pathf(Arena *arena, char *fmt, ...);
internal void file_write_from_str(File file, String str);
internal void file_write_from_str_to_path(String str, String path);
internal void file_write_from_str_to_pathf(String str, char *fmt, ...);

File file_open(FILE_OPEN flags, String path);
void file_close(File file);
FileInfo file_info_from_file(File file);
u64 file_read(File file, void *dst, u64 bytes);
u64 file_write(File file, void *src, u64 bytes);

/////////////////////////////////////////////////
// NOTE(nic): Directories

typedef struct DirEntry DirEntry;
struct DirEntry
{
  DirEntry *next;
  String full_path;
  String name; // NOTE(nic): substr of full_path
  b32 file;
  b32 dir;
};

typedef struct DirEntryList DirEntryList;
struct DirEntryList
{
  DirEntry *first;
  DirEntry *last;
  u64 entry_count;
};

internal void dir_entry_push(Arena *arena, DirEntryList *list, DirEntry *entry);

typedef enum DIR_ENTRY_LIST
{
  DIR_ENTRY_LIST_FILE      = 1 << 0,
  DIR_ENTRY_LIST_DIR       = 1 << 1,
  DIR_ENTRY_LIST_RECURSIVE = 1 << 2,
} DIR_ENTRY_LIST;

internal DirEntryList dir_entry_list(Arena *arena, DIR_ENTRY_LIST flags, String path);
internal DirEntryList dir_entry_listf(Arena *arena, DIR_ENTRY_LIST flags, char *fmt, ...);
void dir_entry_list_append(Arena *arena, DirEntryList *list, DIR_ENTRY_LIST flags, String path);

#if 0

/////////////////////////////////////////////////
// NOTE(nic): Child Processes

typedef enum PROCESS
{
  PROCESS_PIPE_STDIN  = 1 << 0,
  PROCESS_PIPE_STDERR = 1 << 1,
  PROCESS_PIPE_STDOUT = 1 << 2,
} PROCESS;

typedef struct Process Process;
struct Process
{
  pid_t pid;
  File stdin_file;
  File stderr_file;
  File stdout_file;
};

internal Process process_launch(StringList argv_list, PROCESS flags);
internal void process_kill(Process *p);
internal i32 process_wait(Process *p);

/////////////////////////////////////////////////
// NOTE(nic): Shell Processes

internal i32 process_shell(String cmd);
internal void process_shellf(char *fmt, ...);
internal String process_capture_shell(Arena *arena, String cmd);
internal String process_capture_shellf(Arena *arena, char *fmt, ...);

/////////////////////////////////////////////////
// NOTE(nic): Threading

typedef struct ThreadContext ThreadContext;
struct ThreadContext
{
  u64 index;
  u64 thread_count;
  pthread_barrier_t *barrier;
  u64 scratch_size;
  void *scratch;
};

typedef struct ThreadRange ThreadRange;
struct ThreadRange
{
  u64 start;
  u64 end;
};

#define thread_range(n) thread_range_(thread_index(), thread_count(), n)
#define thread_sync() thread_barrier(thread_count(), 0, 0)
#define thread_broadcast(index, data) thread_barrier(index, data, sizeof(*data))

internal u64 thread_index(void);
internal u64 thread_count(void);
internal ThreadRange thread_range_(u64 thread_index, u64 thread_count, u64 values);
internal void thread_barrier(u64 index, void *data, u64 bytes);

#endif

/////////////////////////////////////////////////
// NOTE(nic): Window Handle

typedef struct WMWindow WMWindow;
struct WMWindow
{
  void *handle;
};

/////////////////////////////////////////////////
// NOTE(nic): Window Keys

typedef enum WM_KEY
{
  WM_KEY_NULL,
  WM_KEY_ESCAPE,

  WM_KEY_F1,
  WM_KEY_F2,
  WM_KEY_F3,
  WM_KEY_F4,
  WM_KEY_F5,
  WM_KEY_F6,
  WM_KEY_F7,
  WM_KEY_F8,
  WM_KEY_F9,
  WM_KEY_F10,
  WM_KEY_F11,
  WM_KEY_F12,
  WM_KEY_F13,
  WM_KEY_F14,
  WM_KEY_F15,
  WM_KEY_F16,
  WM_KEY_F17,
  WM_KEY_F18,
  WM_KEY_F19,
  WM_KEY_F20,
  WM_KEY_F21,
  WM_KEY_F22,
  WM_KEY_F23,
  WM_KEY_F24,

  WM_KEY_0,
  WM_KEY_1,
  WM_KEY_2,
  WM_KEY_3,
  WM_KEY_4,
  WM_KEY_5,
  WM_KEY_6,
  WM_KEY_7,
  WM_KEY_8,
  WM_KEY_9,
  
  WM_KEY_A,
  WM_KEY_B,
  WM_KEY_C,
  WM_KEY_D,
  WM_KEY_E,
  WM_KEY_F,
  WM_KEY_G,
  WM_KEY_H,
  WM_KEY_I,
  WM_KEY_J,
  WM_KEY_K,
  WM_KEY_L,
  WM_KEY_M,
  WM_KEY_N,
  WM_KEY_O,
  WM_KEY_P,
  WM_KEY_Q,
  WM_KEY_R,
  WM_KEY_S,
  WM_KEY_T,
  WM_KEY_U,
  WM_KEY_V,
  WM_KEY_W,
  WM_KEY_X,
  WM_KEY_Y,
  WM_KEY_Z,

  WM_KEY_MINUS,
  WM_KEY_EQUAL,
  WM_KEY_BACKSPACE,
  WM_KEY_TAB,
  WM_KEY_LEFT_BRACKET,
  WM_KEY_RIGHT_BRACKET,
  WM_KEY_BACKSLASH,
  WM_KEY_CAPS_LOCK,
  WM_KEY_SEMICOLON,
  WM_KEY_BACKTICK,
  WM_KEY_QUOTE,
  WM_KEY_RETURN,
  WM_KEY_SHIFT,
  WM_KEY_COMMA,
  WM_KEY_PERIOD,
  WM_KEY_SLASH,
  WM_KEY_CTRL,
  WM_KEY_ALT,
  WM_KEY_SPACE,
  WM_KEY_MENU,
  WM_KEY_SCROLL_LOCK,
  WM_KEY_PAUSE,
  WM_KEY_INSERT,
  WM_KEY_HOME,
  WM_KEY_PAGE_UP,
  WM_KEY_PAGE_DOWN,
  WM_KEY_DELETE,
  WM_KEY_END,
  WM_KEY_UP,
  WM_KEY_LEFT,
  WM_KEY_RIGHT,
  WM_KEY_DOWN,

  WM_KEY_LEFT_MOUSE,
  WM_KEY_MIDDLE_MOUSE,
  WM_KEY_RIGHT_MOUSE,

  WM_KEY_COUNT,
} WM_KEY;

typedef enum WM_MODIFIER
{
  WM_MODIFIER_CTRL  = 1 << 0,
  WM_MODIFIER_SHIFT = 1 << 1,
  WM_MODIFIER_ALT   = 1 << 2,
} WM_MODIFIER;

extern String wm_key_display_name[WM_KEY_COUNT];
extern String wm_key_config_name[WM_KEY_COUNT];

/////////////////////////////////////////////////
// NOTE(nic): Window Events

typedef enum WM_EVENT
{
  // NOTE(nic): window events
  WM_EVENT_CLOSE      = 1 << 0,
  WM_EVENT_LOST_FOCUS = 1 << 1,

  // NOTE(nic): input events
  WM_EVENT_PRESS      = 1 << 2,
  WM_EVENT_RELEASE    = 1 << 3,
  WM_EVENT_MOUSE      = 1 << 4,
  WM_EVENT_SCROLL     = 1 << 5,
  WM_EVENT_STRING     = 1 << 6,
} WM_EVENT;

typedef struct WMEvent WMEvent;
struct WMEvent
{
  WMEvent *next;
  WMEvent *prev;
  WMWindow window;
  u64 timestamp;
  WM_EVENT kind;
  WM_KEY key;
  WM_MODIFIER modifiers;
  String string;
  b32 right_sided;
  Vec2 mouse_position;
  Vec2 mouse_delta;
  Vec2 scroll;
};

typedef struct WMEventList WMEventList;
struct WMEventList
{
  WMEvent *first;
  WMEvent *last;
};

internal void wm_event_eat(WMEventList *list, WMEvent *event);
internal b32 wm_key_press(WMEvent *event, WM_KEY key);
internal b32 wm_key_press_modifier(WMEvent *event, WM_KEY key, WM_MODIFIER modifiers);

/////////////////////////////////////////////////
// NOTE(nic): Window
// NOTE(nic): only open one window

WMWindow wm_window_open(UVec2 size, String title);
WMEventList wm_events(Arena *arena);
UVec2 wm_window_size(WMWindow handle);
void wm_window_set_title(WMWindow handle, String title);
void wm_present(WMWindow handle);

/////////////////////////////////////////////////
// NOTE(nic): Audio
// NOTE(nic): only start one playback

typedef struct WMAudioParams WMAudioParams;
struct WMAudioParams
{
  u32 sample_rate;
  u32 channels;
  u64 buffer_frames; // NOTE(nic): audio driver backing buffer
};

void wm_audio_start_playback(WMWindow handle, WMAudioParams params);
void wm_audio_write_playback(u64 frame_count, f32 *frames);

#endif // NB_PLATFORM_H

#ifndef NB_AUDIO_H
#define NB_AUDIO_H

/////////////////////////////////////////////////
// NOTE(nic): Audio Global State

read_only u32 audio_sample_rate = 48000;
read_only i64 audio_channels = 2;

/////////////////////////////////////////////////
// NOTE(nic): Decibels

internal inline f32 linear_to_db(f32 v);
internal inline f32 db_to_linear(f32 v);
internal inline f32 volume01(f32 v);

/////////////////////////////////////////////////
// NOTE(nic): Samples

typedef struct Sample Sample;
struct Sample
{
  u32 sample_rate;
  i64 channels;
  i64 frames;
  i16 *samples;
};

typedef enum WAV_SAMPLE_FORMAT
{
  WAV_SAMPLE_FORMAT_I16,
  WAV_SAMPLE_FORMAT_F32,
} WAV_SAMPLE_FORMAT;

internal inline f32 sample_i16_to_f32(i16 sample);
internal void sample_frame(Sample *sample, f32 *frame, f32 frame_index, f32 volume);

/////////////////////////////////////////////////
// NOTE(nic): Sample Playback

typedef struct PlaybackArgs PlaybackArgs;
struct PlaybackArgs
{
  f32 speed;
  f32 volume;
  b32 loop;
};

typedef struct Playback Playback;
struct Playback
{
  f32 *frame_index;
  Sample *sample;
  PlaybackArgs args;
};

#define playback(s, f, ...) playback_(s, f, (PlaybackArgs){.speed=1,.volume=1,__VA_ARGS__})
internal Playback playback_(Sample *sample, f32 *frame_index, PlaybackArgs args);
internal void playback_speed(Playback *pb, f32 speed);
internal void playback_loop(Playback *pb, b32 loop);
internal void playback_frame(Playback *pb, f32 *frame_to_fill);
internal void playback_block(Playback *pb, u64 frame_count, f32 *frames_to_fill);

/////////////////////////////////////////////////
// NOTE(nic): Sound Sources

typedef struct Osc Osc;
struct Osc
{
  f32 freq;
  f32 phase;
};

internal void src_osc_freq(Osc *osc, f32 freq);
internal f32 src_osc_sine(Osc *osc);
internal f32 src_osc_saw(Osc *osc);

/////////////////////////////////////////////////
// NOTE(nic): Filters

// NOTE(nic): first order
typedef struct LowPass LowPass;
struct LowPass
{
  f32 coeff;
  f32 yh;
};

internal void filter_low_pass_coeff(LowPass *lp, f32 freq);
internal f32 filter_low_pass(LowPass *lp, f32 x);

// NOTE(nic): first order
typedef struct HighPass HighPass;
struct HighPass
{
    f32 coeff;
    f32 yh, xh;
};

internal void filter_high_pass_coeff(HighPass *hp, f32 freq);
internal f32 filter_high_pass(HighPass *hp, f32 x);

// NOTE(nic): second order
typedef struct Svf Svf;
struct Svf
{
    f32 k, a1, a2, a3;
    f32 ic1eq, ic2eq;
    f32 x, v1, v2;
};

internal void filter_svf_coeff(Svf *svf, f32 freq, f32 q);
internal void filter_svf_process(Svf *svf, f32 x);
internal f32 filter_svf_highpass(Svf *svf);
internal f32 filter_svf_bandpass(Svf *svf);

/////////////////////////////////////////////////
// NOTE(nic): Effects

typedef struct Bitcrush Bitcrush;
struct Bitcrush
{
  f32 decimate;  // 0-1
  f32 bit_depth; // 0-1

  i32 inc;
  f32 decimated;
};

internal f32 effect_bitcrush(Bitcrush *bc, f32 x);

/////////////////////////////////////////////////
// NOTE(nic): Frequency Domain

#define fft(signal, size, re, im)    dit2fft(signal, size, 1, re, im)
#define fftc(sre, sim, size, re, im) dit2fftc(sre, sim, size, 1, re, im)

internal void dit2fft(f32 *signal, u64 size, u64 stride, f32 *re, f32 *im);
internal void dit2fftc(f32 *sre, f32 *sim, u64 size, u64 stride, f32 *re, f32 *im);

#endif // NB_AUDIO_H

#ifndef NB_RHI_H
#define NB_RHI_H

/////////////////////////////////////////////////
// NOTE(nic): Includes

#include <stddef.h>

/////////////////////////////////////////////////
// NOTE(nic): RHI Types

typedef enum RHI_TYPE
{
  RHI_TYPE_U8,
  RHI_TYPE_U16,
  RHI_TYPE_U32,
  RHI_TYPE_I32,
  RHI_TYPE_F32,
} RHI_TYPE;

typedef enum RHI_SLOT
{
  RHI_SLOT_0,
  RHI_SLOT_1,
  RHI_SLOT_2,
  RHI_SLOT_3,
  RHI_SLOT_4,
  RHI_SLOT_5,
  RHI_SLOT_6,
  RHI_SLOT_7,
  RHI_SLOT_COUNT,
} RHI_SLOT;

typedef enum RHI_TEXTURE_FORMAT
{
  RHI_TEXTURE_FORMAT_RGBA_U8,
  RHI_TEXTURE_FORMAT_RGBA_F16,
} RHI_TEXTURE_FORMAT;

typedef struct TextureDesc TextureDesc;
struct TextureDesc
{
  RHI_TEXTURE_FORMAT format;
};

/////////////////////////////////////////////////
// NOTE(nic): Framebuffer

typedef struct Framebuffer Framebuffer;
struct Framebuffer
{
  u32 fbo;
  u32 color[8];
  u32 depth;
  TextureDesc color_desc[8];
  UVec2 size;
  b32 resize;
};

// NOTE(nic): call in any order, once on initialization, or whenever to resize
internal void rhi_framebuffer_config_start(Framebuffer *fb);
internal void rhi_framebuffer_config_size(Framebuffer *fb, UVec2 size); // NOTE(nic): resize exactly
internal void rhi_framebuffer_config_color_desc(Framebuffer *fb, u64 slot, TextureDesc desc);
internal void rhi_framebuffer_config_depth(Framebuffer *fb);
internal void rhi_framebuffer_config_end(Framebuffer *fb);

internal Framebuffer *rhi_default_framebuffer(void);
internal void rhi_framebuffer_blit_rect(Framebuffer *dst, Framebuffer *src, Rect dst_rect, Rect src_rect);

internal Rect rhi_top_framebuffer_rect(void);
internal UVec2 rhi_top_framebuffer_size(void);
internal u32 rhi_top_framebuffer_color_texture(RHI_SLOT slot);

#define rhi_framebuffer_config_color(fb, slot, ...) rhi_framebuffer_config_color_desc(fb, slot, (TextureDesc){__VA_ARGS__})
#define rhi_framebuffer_blit(dst, src) rhi_framebuffer_blit_rect(dst, src, v4(0,0,(dst)->size.x, (dst)->size.y), \
                                       v4(0,0,(src)->size.x, (src)->size.y));

/////////////////////////////////////////////////
// NOTE(nic): Texture

typedef struct Texture Texture;
struct Texture
{
  u32 id;
  UVec2 size;
};

internal void rhi_texture_config_start(Texture *tx);
internal void rhi_texture_config_size(Texture *tx, UVec2 size); // NOTE(nic): resize exactly
internal void rhi_texture_config_end(Texture *tx);

/////////////////////////////////////////////////
// NOTE(nic): Vertex Buffer

typedef enum RHI_PRIMITIVE
{
  RHI_PRIMITIVE_TRIANGLE,
  RHI_PRIMITIVE_TRIANGLE_STRIP,
} RHI_PRIMITIVE;

typedef struct Attribute Attribute;
struct Attribute
{
  u32 count;
  RHI_TYPE type;
  u32 offset;
  u32 divisor;
  b32 integer;
};

typedef struct VertexBuffer VertexBuffer;
struct VertexBuffer
{
  u32 vao, vbo, ebo, ibo;
  u32 vertex_stride, index_stride, instance_stride;
  u32 vertex_size, index_size, instance_size;
  RHI_TYPE index_type;
  u32 divisor;
  Attribute attributes[8];
  u32 instance_slots;
  RHI_PRIMITIVE primitive;

  Arena arena;
  u32 vertices, indices, instances;
  u8 *vertex_map;
  u8 *index_map;
  u8 *instance_map;
};

// NOTE(nic): call once for initialization, in the declared order
internal void rhi_vertex_buffer_config_start(VertexBuffer *vb);
internal void rhi_vertex_buffer_config_attribute_vertex(VertexBuffer *vb, u32 vertex_stride, u32 index_stride);
internal void rhi_vertex_buffer_config_attribute_instance(VertexBuffer *vb, u32 instance_stride);
internal void rhi_vertex_buffer_config_attribute_f32(VertexBuffer *vb, RHI_SLOT slot, u32 count, RHI_TYPE type, u64 offset);
internal void rhi_vertex_buffer_config_attribute_i32(VertexBuffer *vb, RHI_SLOT slot, u32 count, RHI_TYPE type, u64 offset);
internal void rhi_vertex_buffer_config_primitive(VertexBuffer *vb, RHI_PRIMITIVE primitive);
internal void rhi_vertex_buffer_config_size(VertexBuffer *vb, u32 vertices, u32 indices, u32 instances); // NOTE(nic): exact initial size
internal void rhi_vertex_buffer_config_end(VertexBuffer *vb);

// NOTE(nic): call, at most, once per frame, resizes when necessary
internal void rhi_vertex_buffer_vertex_map(VertexBuffer *vb, void **vertex_ptr, void **index_ptr, u32 vertices, u32 indices);
internal void rhi_vertex_buffer_instance_map(VertexBuffer *vb, void **instance_ptr, u32 instances);
internal void rhi_vertex_buffer_vertex_unmap(VertexBuffer *vb);
internal void rhi_vertex_buffer_instance_unmap(VertexBuffer *vb);

// NOTE(nic): chunks are exclusive
// ---
internal void rhi_vertex_buffer_render(VertexBuffer *vb);
internal void rhi_vertex_buffer_render_chunk(VertexBuffer *vb, RngU vertices);
internal void rhi_vertex_buffer_render_instances(VertexBuffer *vb);
internal void rhi_vertex_buffer_render_chunk_instances(VertexBuffer *vb, RngU vertices, RngU instances);

internal void rhi_vertex_buffer_render_indexed(VertexBuffer *vb);
internal void rhi_vertex_buffer_render_indexed_chunk(VertexBuffer *vb, RngU indices);
internal void rhi_vertex_buffer_render_indexed_instances(VertexBuffer *vb);
internal void rhi_vertex_buffer_render_indexed_chunk_instances(VertexBuffer *vb, RngU indices, RngU instances);
// ---

/////////////////////////////////////////////////
// NOTE(nic): Shader

typedef struct Shader Shader;
struct Shader
{
  u32 id;
  u32 bound;
};

internal Shader rhi_shader_compile(Arena *arena, String vert, String frag, StringList *error_list);
internal i32 rhi_shader_uniform_location(Shader *shader, String uniform);
internal i32 rhi_shader_uniform_locationf(Shader *shader, char *fmt, ...);

// NOTE(nic): call rendering functions between start and end
internal void rhi_shader_start(Shader *shader);
internal void rhi_shader_uniform_u32(Shader *shader, u32 v, String uniform);
internal void rhi_shader_uniform_i32(Shader *shader, i32 v, String uniform);
internal void rhi_shader_uniform_f32(Shader *shader, f32 v, String uniform);
internal void rhi_shader_uniform_v2(Shader *shader, Vec2 v, String uniform);
internal void rhi_shader_uniform_v3(Shader *shader, Vec3 v, String uniform);
internal void rhi_shader_uniform_v4(Shader *shader, Vec4 v, String uniform);
internal void rhi_shader_uniform_m4(Shader *shader, Mat4 v, String uniform);
internal void rhi_shader_bind_texture(Shader *shader, RHI_SLOT slot, u32 texture, String sampler);
internal void rhi_shader_render_fullscreen(Shader *shader);
internal void rhi_shader_end(Shader *shader);

#define rhi_shader_uniform_u32f(s, v, u)      rhi_shader_uniform_u32(s, v, str_lit(u));
#define rhi_shader_uniform_i32f(s, v, u)      rhi_shader_uniform_i32(s, v, str_lit(u));
#define rhi_shader_uniform_f32f(s, v, u)      rhi_shader_uniform_f32(s, v, str_lit(u));
#define rhi_shader_uniform_v2f(s, v, u)       rhi_shader_uniform_v2(s, v, str_lit(u));
#define rhi_shader_uniform_v3f(s, v, u)       rhi_shader_uniform_v3(s, v, str_lit(u));
#define rhi_shader_uniform_v4f(s, v, u)       rhi_shader_uniform_v4(s, v, str_lit(u));
#define rhi_shader_uniform_m4f(s, v, u)       rhi_shader_uniform_m4(s, v, str_lit(u));
#define rhi_shader_bind_texturef(s, sl, v, u) rhi_shader_bind_texture(s, sl, v, str_lit(u));

/////////////////////////////////////////////////
// NOTE(nic): RHI Stacks

typedef enum RHI_BLEND
{
  RHI_BLEND_NULL,
  RHI_BLEND_COMPOSITE,
  RHI_BLEND_ADDITIVE,
} RHI_BLEND;

typedef enum RHI_DEPTH
{
  RHI_DEPTH_NULL,
  RHI_DEPTH_LESS,
} RHI_DEPTH;

typedef enum RHI_CULL
{
  RHI_CULL_NULL,
  RHI_CULL_BACK_FACE,
} RHI_CULL;

typedef struct RHIStackNode RHIStackNode;
struct RHIStackNode
{
  RHIStackNode *next;
  union
  {
    Framebuffer *framebuffer;
    Vec4 viewport;
    Vec4 scissor;
    Vec4 clear_color;
    RHI_BLEND blend;
    RHI_DEPTH depth;
    RHI_CULL cull;
  };
};

typedef struct RHIStack RHIStack;
struct RHIStack
{
  Arena arena;
  RHIStackNode *free;
  RHIStackNode *top_framebuffer;
  RHIStackNode *top_viewport;
  RHIStackNode *top_scissor;
  RHIStackNode *top_clear_color;
  RHIStackNode *top_blend;
  RHIStackNode *top_depth;
  RHIStackNode *top_cull;
};

internal Framebuffer *rhi_top_framebuffer(void);
internal void rhi_push_framebuffer(Framebuffer *fb);
internal void rhi_push_framebuffer_no_clear(Framebuffer *fb);
internal void rhi_pop_framebuffer(void);

internal Vec4 rhi_top_clear_color(void);
internal void rhi_push_clear_color(Vec4 color);
internal void rhi_pop_clear_color(void);

internal void rhi_apply_viewport(Rect rect);
internal Rect rhi_top_viewport(void);
internal void rhi_push_viewport(Rect rect);
internal void rhi_pop_viewport(void);

internal void rhi_apply_scissor(Rect rect);
internal Rect rhi_top_scissor(void);
internal void rhi_push_scissor(Rect rect);
internal void rhi_pop_scissor(void);

internal void rhi_apply_blend(RHI_BLEND blend);
internal RHI_BLEND rhi_top_blend(void);
internal void rhi_push_blend(RHI_BLEND blend);
internal void rhi_pop_blend(void);

internal void rhi_apply_depth(RHI_DEPTH depth);
internal RHI_DEPTH rhi_top_depth(void);
internal void rhi_push_depth(RHI_DEPTH depth);
internal void rhi_pop_depth(void);

internal void rhi_apply_cull(RHI_CULL cull);
internal RHI_CULL rhi_top_cull(void);
internal void rhi_push_cull(RHI_CULL cull);
internal void rhi_pop_cull(void);

#define rhi_framebuffer(v)          defer_loop(rhi_push_framebuffer(v), rhi_pop_framebuffer())
#define rhi_framebuffer_no_clear(v) defer_loop(rhi_push_framebuffer_no_clear(v), rhi_pop_framebuffer())
#define rhi_viewport(v)             defer_loop(rhi_push_viewport(v), rhi_pop_viewport())
#define rhi_scissor(v)              defer_loop(rhi_push_scissor(v), rhi_pop_scissor())
#define rhi_clear_color(v)          defer_loop(rhi_push_clear_color(v), rhi_pop_clear_color())
#define rhi_blend(v)                defer_loop(rhi_push_blend(v), rhi_pop_blend())
#define rhi_depth(v)                defer_loop(rhi_push_depth(v), rhi_pop_depth())
#define rhi_cull(v)                 defer_loop(rhi_push_cull(v), rhi_pop_cull())

/////////////////////////////////////////////////
// NOTE(nic): Debugging

internal void rhi_debugging_enable(void);
internal void rhi_debugging_disable(void);

/////////////////////////////////////////////////
// NOTE(nic): Global RHI State

typedef struct RHIState RHIState;
struct RHIState
{
  RHIStack stack;
  UVec2 window_size;
  Framebuffer default_framebuffer;
};

// NOTE(nic): must be called after the window is created!
internal RHIState rhi_state_allocate(void);
internal void rhi_set_window_size(UVec2 window_size);

/////////////////////////////////////////////////
// NOTE(nic): Backend Loaders

#if defined(NB_OPENGL)
internal void rhi_opengl_load(void);
#endif

/////////////////////////////////////////////////
// NOTE(nic): Color Constructors and Conversions

internal Vec4 color_linear(f32 r, f32 g, f32 b, f32 a);
internal Vec4 color_srgb(f32 r, f32 g, f32 b, f32 a);
internal Vec4 color_srgb_packed(u32 srgb);
internal Vec4 color_hsv(f32 h, f32 s, f32 v, f32 a);
internal Vec4 v4_color_linear(Vec4 linear);
internal Vec4 v4_color_srgb(Vec4 srgb);
internal Vec4 v4_color_hsv(Vec4 hsv);

internal f32 f32_srgb_from_linear(f32 x);
internal Vec3 v3_srgb_from_linear(Vec3 linear);
internal Vec3 v3_srgb_from_hsv(Vec3 hsv);

internal f32 f32_linear_from_srgb(f32 x);
internal Vec3 v3_linear_from_srgb(Vec3 srgb);
internal Vec3 v3_linear_from_hsv(Vec3 hsv);

internal Vec4 alpha_premultiply(Vec4 color);
internal Vec4 alpha_demultiply(Vec4 color);

#endif // NB_RHI_H

#ifndef NB_UI_H
#define NB_UI_H

/////////////////////////////////////////////////
// NOTE(nic): Frame Update

internal void ui_frame_start(WMEventList *event_list, f32 dt);
internal void ui_frame_end(void);

/////////////////////////////////////////////////
// NOTE(nic): UI Types

typedef enum UI_AXIS
{
  UI_AXIS_X,
  UI_AXIS_Y,
  UI_AXIS_COUNT,
} UI_AXIS;

typedef enum UI_FOCUS
{
  UI_FOCUS_OFF,
  UI_FOCUS_ON,
} UI_FOCUS;

typedef enum UI_SIZE
{
  UI_SIZE_NULL,
  UI_SIZE_PIXELS,
  UI_SIZE_TEXT_CONTENT,
  UI_SIZE_PARENT_PERCENT,
  UI_SIZE_CHILD_SUM,
} UI_SIZE;

typedef struct UISize UISize;
struct UISize
{
  UI_SIZE kind;
  f32 value;
  f32 strictness;
};

internal UISize ui_size(UI_SIZE kind, f32 value, f32 strictness);
#define ui_px(value, strictness)         ui_size(UI_SIZE_PIXELS, value, strictness)
#define ui_em(value, strictness)         ui_size(UI_SIZE_PIXELS, (value)*ui_top_font_size(), strictness)
#define ui_pc(value, strictness)         ui_size(UI_SIZE_PARENT_PERCENT, value, strictness)
#define ui_text_content(pad, strictness) ui_size(UI_SIZE_TEXT_CONTENT, pad, strictness)
#define ui_child_sum(strictness)         ui_size(UI_SIZE_CHILD_SUM, 0.0f, strictness)

typedef struct UIKey UIKey;
struct UIKey
{
  u32 hash;
};

internal UIKey ui_key_nil(void);
internal b32 ui_key_match(UIKey a, UIKey b);
internal b32 ui_key_is_nil(UIKey a);
internal UIKey ui_key_from_str(String str);
internal UIKey ui_key_from_str_seeded(String str, u32 seed);
internal UIKey ui_key_from_parent(void);

/////////////////////////////////////////////////
// NOTE(nic): UI Box

typedef enum UI_BOX
{
  // NOTE(nic): layout
  UI_BOX_FLOATING_X         = 1 << 0,
  UI_BOX_FLOATING_Y         = 1 << 1,
  UI_BOX_FIXED_WIDTH        = 1 << 2,
  UI_BOX_FIXED_HEIGHT       = 1 << 3,

  // NOTE(nic): appearance  
  UI_BOX_DRAW_BACKGROUND    = 1 << 4,
  UI_BOX_DRAW_BORDER        = 1 << 5,
  UI_BOX_DRAW_HOT           = 1 << 6,
  UI_BOX_DRAW_ACTIVE        = 1 << 7,
  UI_BOX_DRAW_DROP_SHADOW   = 1 << 8,
  UI_BOX_DRAW_STRING        = 1 << 9,
  UI_BOX_DRAW_CURSOR        = 1 << 10,
  UI_BOX_DRAW_FUZZY_MATCH   = 1 << 11,
  UI_BOX_VIEW_CLIP          = 1 << 12,

  // NOTE(nic): interaction
  UI_BOX_CLICKABLE_MOUSE    = 1 << 13,
  UI_BOX_CLICKABLE_KEYBOARD = 1 << 14,
  UI_BOX_VIEW_SCROLL_X      = 1 << 15,
  UI_BOX_VIEW_SCROLL_Y      = 1 << 16,
  UI_BOX_VIEW_CLAMP_X       = 1 << 17,
  UI_BOX_VIEW_CLAMP_Y       = 1 << 18,
  UI_BOX_VIEW_OVERFLOW_X    = 1 << 19,
  UI_BOX_VIEW_OVERFLOW_Y    = 1 << 20,
  UI_BOX_FOCUS_HOT          = 1 << 21,
  UI_BOX_FOCUS_ACTIVE       = 1 << 22,

  UI_BOX_CLICKABLE          = UI_BOX_CLICKABLE_MOUSE|UI_BOX_CLICKABLE_KEYBOARD,
  UI_BOX_FLOATING           = UI_BOX_FLOATING_X|UI_BOX_FLOATING_Y,
  UI_BOX_VIEW_SCROLL        = UI_BOX_VIEW_SCROLL_X|UI_BOX_VIEW_SCROLL_Y,
  UI_BOX_VIEW_CLAMP         = UI_BOX_VIEW_CLAMP_X|UI_BOX_VIEW_CLAMP_Y,
  UI_BOX_FOCUS              = UI_BOX_FOCUS_HOT|UI_BOX_FOCUS_ACTIVE,
} UI_BOX;

typedef struct UIBox UIBox;
struct UIBox
{
  // NOTE(nic): persistant hash
  UIBox *hash_next;
  UIBox *hash_prev;

  // NOTE(nic): frame tree links
  UIBox *parent;
  UIBox *first;
  UIBox *last;
  UIBox *next;
  UIBox *prev;
  UIKey key;
 
  // NOTE(nic): frame styling
  UI_BOX flags;
  Vec4 text_color;
  Vec4 background_color;
  Vec4 border_color;
  Vec4 corner;
  f32 border;

  // NOTE(nic): frame layout
  f32 font_size;
  String string;
  u64 cursor, mark;
  StringFuzzyMatchList fuzzy_match;
  UI_AXIS child_axis;
  UISize size[UI_AXIS_COUNT];
  f32 fixed_size[UI_AXIS_COUNT];
  f32 fixed_position[UI_AXIS_COUNT];
  Vec2 view_offset_target;
  Vec2 view_offset;
  Vec2 view_bounds;
  Rect rect;

  // NOTE(nic): persistant state
  u64 build_frame;
  u64 click_timestamp[4];
  f32 hot_t;
  f32 active_t;
  f32 focus_hot_t;
  f32 focus_active_t;
  f32 cursor_trail;
  f32 cursor_trail_target;
};

internal b32 ui_box_is_nil(UIBox *box);
internal void ui_box_draw_string(UIBox *box, String str);
internal void ui_box_draw_cursor(UIBox *box, u64 cursor, u64 mark);
internal void ui_box_draw_fuzzy_match(UIBox *box, StringFuzzyMatchList fuzzy_match);

/////////////////////////////////////////////////
// NOTE(nic): Building Boxes

internal UIBox *ui_box_from_key(UIKey key);
internal UIBox *ui_build_box_from_key(UI_BOX flags, UIKey key);
internal UIBox *ui_build_box_from_str(UI_BOX flags, String str);
internal UIBox *ui_build_box_from_strf(UI_BOX flags, char *fmt, ...);

/////////////////////////////////////////////////
// NOTE(nic): Box Layout

typedef struct UIBoxDf UIBoxDf;
struct UIBoxDf
{
  UIBox *next;
  i32 popped;
};

internal UIBoxDf ui_traverse_df_pre(UIBox *root, UIBox *box);
internal void ui_layout_root(UIBox *root, UI_AXIS axis);

/////////////////////////////////////////////////
// NOTE(nic): UI Signal

typedef enum UI_SIGNAL
{
  UI_SIGNAL_HOVERED          = 1 << 0,
  UI_SIGNAL_PRESSED          = 1 << 1,
  UI_SIGNAL_RELEASED         = 1 << 2,
  UI_SIGNAL_CLICKED_MOUSE    = 1 << 3,
  UI_SIGNAL_CLICKED_KEYBOARD = 1 << 4,
  UI_SIGNAL_DOUBLE_CLICKED   = 1 << 5,

  UI_SIGNAL_CLICKED          = UI_SIGNAL_CLICKED_MOUSE|UI_SIGNAL_CLICKED_KEYBOARD,
} UI_SIGNAL;

typedef struct UISignal UISignal;
struct UISignal
{
  UIBox *box;
  UI_SIGNAL flags;
};

#define ui_hovered(s)        (!!((s).flags&UI_SIGNAL_HOVERED))
#define ui_pressed(s)        (!!((s).flags&UI_SIGNAL_PRESSED))
#define ui_released(s)       (!!((s).flags&UI_SIGNAL_RELEASED))
#define ui_clicked(s)        (!!((s).flags&UI_SIGNAL_CLICKED))
#define ui_double_clicked(s) (!!((s).flags&UI_SIGNAL_DOUBLE_CLICKED))

internal UISignal ui_signal_from_box(UIBox *box);

/////////////////////////////////////////////////
// NOTE(nic): Style Stacks

// NOTE(nic):
// internal void ui_top_<item>(void)
// internal void ui_push_<item>(<item>)
// internal void ui_push_next_<item>(<item>)
// internal void ui_pop_<item>(void)
// internal void ui_pop_stacks(void)
#define UI_STACKS \
  X(UIBox *,  parent,           &ui_box_nil)  \
  X(Vec4,     text_color,       v4(1,1,1,1))  \
  X(Vec4,     background_color, v4(0,0,0,1))  \
  X(Vec4,     border_color,     v4(0,0,0,1))  \
  X(Vec4,     corner,           v4(0,0,0,0))  \
  X(f32,      border,           0.0f)         \
  X(f32,      font_size,        22.0f)        \
  X(UI_AXIS,  child_axis,       UI_AXIS_X)    \
  X(UISize,   width,            ui_px(0,0))   \
  X(UISize,   height,           ui_px(0,0))   \
  X(f32,      fixed_x,          0.0f)         \
  X(f32,      fixed_y,          0.0f)         \
  X(f32,      fixed_width,      0.0f)         \
  X(f32,      fixed_height,     0.0f)         \
  X(UI_FOCUS, focus_hot,        UI_FOCUS_OFF) \
  X(UI_FOCUS, focus_active,     UI_FOCUS_OFF)

typedef struct UIStackNode UIStackNode;
struct UIStackNode
{
  UIStackNode *next;
  union 
  {
    u64 disable_flags;
#define X(type, name, nil) \
    type name;
    UI_STACKS
#undef X
  };
};

typedef struct UIStack UIStack;
struct UIStack
{
  Arena arena;
  UIStackNode *free;
  UIStackNode *top_disable_flags;
#define X(type, name, nil) \
  UIStackNode *top_##name;
  UI_STACKS
#undef X
  b8 pop_disable_flags;
#define X(type, name, nil) \
  b8 pop_##name;
  UI_STACKS
#undef X
};

// NOTE(nic): internal void ui_top_<item>(<item>)
#define X(type, name, nil) \
internal type ui_top_##name(void);
UI_STACKS
#undef X

// NOTE(nic): internal void ui_push_<item>(<item>)
#define X(type, name, nil) \
internal void ui_push_##name(type name);
UI_STACKS
#undef X

// NOTE(nic): internal void ui_push_next_<item>(<item>)
#define X(type, name, nil) \
internal void ui_push_next_##name(type name);
UI_STACKS
#undef X

// NOTE(nic): internal void ui_pop_<item>()
#define X(type, name, nil) \
internal void ui_pop_##name(void);
UI_STACKS
#undef X

internal void ui_autopop_stacks(void);
internal void ui_autopop_disable_flags(void);

// NOTE(nic): custom implementations

internal u64 ui_top_disable_flags(void);
internal void ui_push_next_disable_flags(u64 disable_flags);
internal void ui_push_disable_flags(u64 disable_flags);
internal void ui_pop_disable_flags(void);

internal void ui_push_next_fixed_position(Vec2 position);
internal void ui_push_fixed_position(Vec2 position);
internal void ui_pop_fixed_position(void);

internal void ui_push_next_rect(Rect rect);
internal void ui_push_rect(Rect rect);
internal void ui_pop_rect(void);

internal void ui_push_next_focus(UI_FOCUS focus);
internal void ui_push_focus(UI_FOCUS focus);
internal void ui_pop_focus(void);

#define ui_parent(v)           defer_loop(ui_push_parent(v),           ui_pop_parent())
#define ui_disable_flags(v)    defer_loop(ui_push_disable_flags(v),    ui_pop_disable_flags())
#define ui_text_color(v)       defer_loop(ui_push_text_color(v),       ui_pop_text_color())
#define ui_background_color(v) defer_loop(ui_push_background_color(v), ui_pop_background_color())
#define ui_border_color(v)     defer_loop(ui_push_border_color(v),     ui_pop_border_color())
#define ui_corner(v)           defer_loop(ui_push_corner(v),           ui_pop_corner())
#define ui_border(v)           defer_loop(ui_push_border(v),           ui_pop_border())
#define ui_font_size(v)        defer_loop(ui_push_font_size(v),        ui_pop_font_size())
#define ui_child_axis(v)       defer_loop(ui_push_child_axis(v),       ui_pop_child_axis())
#define ui_width(v)            defer_loop(ui_push_width(v),            ui_pop_width())
#define ui_height(v)           defer_loop(ui_push_height(v),           ui_pop_height())
#define ui_fixed_x(v)          defer_loop(ui_push_fixed_x(v),          ui_pop_fixed_x())
#define ui_fixed_y(v)          defer_loop(ui_push_fixed_y(v),          ui_pop_fixed_y())
#define ui_fixed_position(v)   defer_loop(ui_push_fixed_position(v),   ui_pop_fixed_position())
#define ui_fixed_width(v)      defer_loop(ui_push_fixed_width(v),      ui_pop_fixed_width())
#define ui_fixed_height(v)     defer_loop(ui_push_fixed_height(v),     ui_pop_fixed_height())
#define ui_rect(rect)          defer_loop(ui_push_rect(rect),          ui_pop_rect())
#define ui_focus_hot(v)        defer_loop(ui_push_focus_hot(v),        ui_pop_focus_hot())
#define ui_focus_active(v)     defer_loop(ui_push_focus_active(v),     ui_pop_focus_active())
#define ui_focus(v)            defer_loop(ui_push_focus(v),            ui_pop_focus())

internal void ui_push_row(void);
internal void ui_pop_row(void);
internal void ui_push_column(void);
internal void ui_pop_column(void);

#define ui_row()           defer_loop(ui_push_row(),    ui_pop_row())
#define ui_column()        defer_loop(ui_push_column(), ui_pop_column())
#define ui_fill_width()    ui_width(ui_pc(1,1))
#define ui_fill_height()   ui_height(ui_pc(1,1))

internal void ui_push_next_size(UI_AXIS axis, UISize size);

internal b32 ui_is_focus_hot(void);
internal b32 ui_is_focus_active(void);

/////////////////////////////////////////////////
// NOTE(nic): Core Widgets

#define ui_pad(size) defer_loop(ui_spacer(size), ui_spacer(size))
#define ui_center()  ui_pad(ui_pc(0.5,0))
internal void ui_spacer(UISize size);
internal void ui_label(String str);
internal void ui_labelf(char *fmt, ...);

/////////////////////////////////////////////////
// NOTE(nic): Text Input

internal void ui_text_input(u8 *edit_buffer, u64 edit_buffer_size, u64 *edit_size, u64 *cursor, u64 *mark);

/////////////////////////////////////////////////
// NOTE(nic): Font

// NOTE(nic): x11 has a Font struct
#define FONT_FIRST_GLYPH 32
#define FONT_GLYPH_COUNT 95

typedef struct Font Font;
struct Font
{
  f32 font_size;
  f32 ascent;
  f32 descent;
  f32 line_gap;

  void *chars;
  u32 atlas_texture;
  u64 atlas_size;
};

internal f32 font_height(Font *font, f32 font_size);
internal f32 font_width(Font *font, f32 font_size, String str);
internal f32 font_widthf(Font *font, f32 font_size, char *fmt, ...);

/////////////////////////////////////////////////
// NOTE(nic): Rendering

typedef struct UIRectInstance UIRectInstance;
struct UIRectInstance
{
  Rect dst_rect;
  Rect src_rect;
  Vec4 color[4];
  Vec4 corner;
  f32 border;
  f32 softness;
  // NOTE(nic): tells the renderer what texture to use, tells the
  // fragment shader whether or not it should sample the texture
  f32 texture;
  f32 pad;
};

typedef struct UIRectGroup UIRectGroup;
struct UIRectGroup
{
  UIRectGroup *next;
  UIRectInstance *instances;
  u64 instance_count;
  u64 instance_capacity;
};

typedef struct UIRectGroupList UIRectGroupList;
struct UIRectGroupList
{
  UIRectGroup *first;
  UIRectGroup *last;
};

typedef struct UIRectBatch UIRectBatch;
struct UIRectBatch
{
  UIRectBatch *next;
  RngU instance_range;
  Vec4 scissor_rect;
  f32 opacity;
};

typedef struct UIRectBatchList UIRectBatchList;
struct UIRectBatchList
{
  UIRectBatch *first;
  UIRectBatch *last;
};

internal UIRectInstance *ui_rect_instance(Rect src_rect, Rect dst_rect, Vec4 color, Vec4 corner, f32 border, f32 softness, u64 texture);
internal void ui_text_instance(Font *font, f32 font_size, Vec2 point, Vec4 color, String str);
internal void ui_rect_batch(Vec4 scissor_rect, f32 opacity);

/////////////////////////////////////////////////
// NOTE(nic): Global UI State

typedef struct UIBoxCacheSlot UIBoxCacheSlot;
struct UIBoxCacheSlot
{
  UIBox *first;
  UIBox *last;
};

typedef struct UIState UIState;
struct UIState
{
  Arena arena;
  Arena frame_arenas[2];
  u64 build_frame;

  // NOTE(nic): window
  WMEventList *event_list;
  Vec2 mouse_position;
  Vec2 mouse_delta;

  // NOTE(nic): parameters
  f32 scroll_speed;
  f32 animation_rate;
  u64 double_click_nanos;
  // TODO(nic): color tags
  Vec4 cursor_color;
  Vec4 selection_color;
  Vec4 focus_color;

  // NOTE(nic): layout
  UIStack stack;
  UIBox *root;
  UIKey hot_key;
  UIKey active_key;
  f32 cursor_t;

  // NOTE(nic): box cache
  u64 box_table_size; // NOTE(nic): must be a power of 2!
  UIBoxCacheSlot *box_table;
  UIBox *box_free;

  // NOTE(nic): renderer
  Arena renderer_arena;
  UIRectGroupList group_list;
  UIRectBatchList batch_list;
  u64 instance_count;
};

internal UIState ui_state_allocate(void);
internal Arena *ui_frame_arena(void);

#endif // NB_UI_H

#ifndef NB_ASSETS_H
#define NB_ASSETS_H

/////////////////////////////////////////////////
// NOTE(nic): Samples

internal Sample sample_load_from_path(Arena *arena, String path);
internal Sample sample_load_from_str(Arena *arena, String file_data);
internal Sample *sample_cached(String path);
#define sample_cachedf(path) sample_cached(str_lit(path))

/////////////////////////////////////////////////
// NOTE(nic): Textures

internal Texture texture_load_from_path(String path);
internal Texture texture_load_from_str(String file_data);
internal Texture *texture_cached(String path);
#define texture_cachedf(path) texture_cached(str_lit(path))

/////////////////////////////////////////////////
// NOTE(nic): Fonts

internal Font font_load_from_path(Arena *arena, String path);
internal Font font_load_from_str(Arena *arena, String file_data);
internal Font *font_cached(String path);
#define font_cachedf(path) font_cached(str_lit(path))

/////////////////////////////////////////////////
// NOTE(nic): Shaders

internal Shader shader_load_from_path(String path);
internal void shader_append_include_paths(Arena *arena, StringList *include_list, String file_data);
internal void shader_append_include_file(Arena *arena, StringList *src_list, StringList *file_path_list, String file_path);
internal Shader *shader_cached(String path);
internal Shader *shader_cached_start(String path);
#define shader_cachedf(path) shader_cached(str_lit(path))
#define shader_cached_startf(path) shader_cached_start(str_lit(path))

/////////////////////////////////////////////////
// NOTE(nic): Asset Cache

typedef enum ASSET
{
  // NOTE(nic): asset kind
  ASSET_SAMPLE  = 1 << 0,
  ASSET_TEXTURE = 1 << 1,
  ASSET_FONT    = 1 << 2,
  ASSET_SHADER  = 1 << 3,

  // NOTE(nic): asset state
  ASSET_LOADED  = 1 << 4,
} ASSET;

typedef struct Asset Asset;
struct Asset
{
  Asset *next;
  ASSET flags;
  u32 key;
  u64 mod;
  union
  {
    Sample sample;
    Texture texture;
    Font font;
    Shader shader;
  };
};

typedef struct AssetCache AssetCache;
struct AssetCache
{
  Arena memory;
  Asset *table;
  u64 table_size; // NOTE(nic): must be a power of 2!
  u64 overflow_count;
  u64 overflow_size;
};

internal AssetCache asset_cache_allocate(void);
internal Asset *asset_load_from_path(ASSET flags, String path);

#endif // NB_ASSETS_H

/////////////////////////////////////////////////
// NOTE(nic): NB Implementations

#ifdef NB_MATH_IMPLEMENTATION
internal inline f32 fractf(f32 f) { return f - floorf(f); }
internal inline f64 fract(f64 f)  { return f - floor(f); }

internal inline f32
fwrapf(f32 x, f32 min, f32 max)
{
  f32 r = max-min;
  f32 m = fmodf(x-min, r);
  if (m <= 0.0f) m += r;
  return m + min;
}

internal inline f64
fwrap(f64 x, f64 min, f64 max)
{
  f64 r = max-min;
  f64 m = fmod(x-min, r);
  if (m <= 0.0) m += r;
  return m + min;
}

/////////////////////////////////////////////////
// NOTE(nic): Angles

internal inline f32 angle_to_rad(f32 angle) { return angle/360.0f*TAU; }
internal inline f32 rad_to_angle(f32 angle) { return angle/TAU*360.0f; }

/////////////////////////////////////////////////
// NOTE(nic): Interpolation

internal inline f32
lerp(f32 a, f32 b, f32 t)
{
  // NOTE(nic): see:
  // https://fgiesen.wordpress.com/2012/08/15/linear-interpolation-past-present-and-future/
  return t*b + a - t*a;
}

internal inline f32
lerp_exp(f32 a, f32 b, f32 t)
{
  return powf(a, 1.0f-t)*powf(b,t);
}

internal inline f32
lerp_catmull(f32 a, f32 b, f32 c, f32 d, f32 t)
{
  f32 t2 = t*t;
  f32 t3 = t2*t;
  return 0.5f * ((2.0f * b) + (-a + c) * t + (2.0f*a - 5.0f*b + 4.0f*c - d) 
      * t2 + (-a + 3.0f*b - 3.0f*c + d) * t3);
}

internal inline f32
smoothstep1(f32 a, f32 b, f32 t)
{
  return lerp(a, b, t*t*(3.0f-2.0f*t));
}

internal inline f32
smoothstep5(f32 a, f32 b, f32 t)
{
  return lerp(a, b, t*t*t*((6.0f*t-15.0f)*t+10.0f));
}

internal inline f32
exp_rate(f32 factor, f32 dt)
{
  return 1.0f - powf(2.0f, (-factor * dt));
}

/////////////////////////////////////////////////
// NOTE(nic): Easing Functions

internal inline f32
ease_linear(f32 t)
{
  return t;
}

internal inline f32
ease_sine(f32 t)
{
  return -(cosf(t*PI)-1.0f)/2.0f;
}

internal inline f32
ease_quad(f32 t)
{
  return t < 0.5f ? 2.0f*t*t
          : 1.0f - powf(-2.0f*t+2.0f, 2.0f) / 2.0f;
}

internal inline f32
ease_cubic(f32 t)
{
  return t < 0.5f ? 4.0f*t*t*t 
          : 1.0f - powf(-2.0f*t+2.0f, 3.0f) / 2.0f;
}

internal inline f32
ease_quart(f32 t)
{
  return t < 0.5f ? 8.0f*t*t*t*t
          : 1.0f - powf(-2.0f*t+2.0f, 4.0f) / 2.0f;
}

internal inline f32
ease_quint(f32 t)
{
  return t < 0.5f ? 16.0f*t*t*t*t*t 
          : 1.0f - powf(-2.0f*t+2.0f, 5.0f) / 2.0f;
}

internal inline f32
ease_exp(f32 t)
{
  f32 result;
  if (t == 0.0f) result = 0.0f;
  else if (t == 1.0f) result = 1.0f;
  else if (t < 0.5f) result = powf(2.0f, 20.0f*t-10.0f)/2.0f;
  else result = (2.0f-powf(2.0f, -20.0f*t+10.0f))/2.0f;
  return result;
}

internal inline f32
ease_circ(f32 t)
{
  return t < 0.5f ? (1.0f - sqrtf(1.0f-powf(2.0f*t, 2.0f))) / 2.0f
          : (sqrtf(1.0f - powf(-2.0f*t+2.0f, 2.0f)) + 1.0f) / 2.0f;
}

/////////////////////////////////////////////////
// NOTE(nic): Vectors

internal inline UVec2 uv2(u32 x, u32 y) { return (UVec2){{x,y}}; }
internal inline IVec2 iv2(i32 x, i32 y) { return (IVec2){{x,y}}; }

internal inline Vec2 v2(f32 x, f32 y)                   { return (Vec2){{x,y}}; }
internal inline Vec2 v2s(f32 v)                         { return v2(v, v); }
internal inline f32 v2_sum(Vec2 v)                      { return v.x + v.y; }
internal inline Vec2 v2_angle(f32 rad)                  { return v2_normalize(v2(cosf(rad), sinf(rad))); }
internal inline Vec2 v2_abs(Vec2 v)                     { return v2(fabsf(v.x), fabsf(v.y)); }
internal inline Vec2 v2_negate(Vec2 v)                  { return v2(-v.x, -v.y); }
internal inline Vec2 v2_fract(Vec2 v)                   { return v2(fractf(v.x), fractf(v.y)); }
internal inline Vec2 v2_floor(Vec2 v)                   { return v2(floorf(v.x), floorf(v.y)); }
internal inline Vec2 v2_min(Vec2 a, Vec2 b)             { return v2(min(a.x, b.x), min(a.y, b.y)); }
internal inline Vec2 v2_max(Vec2 a, Vec2 b)             { return v2(max(a.x, b.x), max(a.y, b.y)); }
internal inline Vec2 v2_clamp(Vec2 v, f32 min, f32 max) { return v2(clamp(v.x, min, max),
                                                                    clamp(v.y, min, max)); }
internal inline Vec2 v2_clamp01(Vec2 v)                 { return v2_clamp(v, 0.0f, 1.0f); }
internal inline Vec2 v2_lerp(Vec2 a, Vec2 b, f32 t)     { return v2(lerp(a.x, b.x, t), 
                                                                    lerp(a.y, b.y, t)); }
internal inline Vec2 v2_add(Vec2 a, Vec2 b)             { return v2(a.x+b.x, a.y+b.y); }
internal inline Vec2 v2_sub(Vec2 a, Vec2 b)             { return v2(a.x-b.x, a.y-b.y); }
internal inline Vec2 v2_mul(Vec2 a, Vec2 b)             { return v2(a.x*b.x, a.y*b.y); }
internal inline Vec2 v2_div(Vec2 a, Vec2 b)             { return v2(a.x/b.x, a.y/b.y); }
internal inline Vec2 v2_madd(Vec2 a, Vec2 b, Vec2 c)    { return v2_add(v2_mul(a, b), c); }
internal inline Vec2 v2_addf(Vec2 a, f32 b)             { return v2(a.x+b, a.y+b); }
internal inline Vec2 v2_subf(Vec2 a, f32 b)             { return v2(a.x-b, a.y-b); }
internal inline Vec2 v2_mulf(Vec2 a, f32 b)             { return v2(a.x*b, a.y*b); }
internal inline Vec2 v2_divf(Vec2 a, f32 b)             { return v2(a.x/b, a.y/b); }
internal inline Vec2 v2_maddf(Vec2 a, f32 b, f32 c)     { return v2_addf(v2_mulf(a, b), c); }
internal inline Vec2 v2_sin(Vec2 v)                     { return v2(sinf(v.x), sinf(v.y)); }
internal inline Vec2 v2_cos(Vec2 v)                     { return v2(cosf(v.x), cosf(v.y)); }
internal inline f32 v2_dot(Vec2 a, Vec2 b)              { return a.x*b.x + a.y*b.y; }
internal inline f32 v2_length_squared(Vec2 v)           { return v2_dot(v, v); }
internal inline f32 v2_length(Vec2 v)                   { return sqrtf(v2_length_squared(v)); }
internal inline f32 v2_distance_squared(Vec2 a, Vec2 b) { return v2_length_squared(v2_sub(a, b)); }
internal inline f32 v2_distance(Vec2 a, Vec2 b)         { return sqrtf(v2_distance_squared(a, b)); }

internal inline Vec2
v2_normalize(Vec2 v)
{
  Vec2 result = v2(1.0f, 0.0f);
  f32 length = v2_length(v);
  if (length != 0.0f)
  {
    result.x = v.x / length;
    result.y = v.y / length;
  }
  return result;
}

internal inline Vec3 v3(f32 x, f32 y, f32 z)            { return (Vec3){{x,y,z}}; }
internal inline Vec3 v3s(f32 v)                         { return v3(v, v, v); }
internal inline f32 v3_sum(Vec3 v)                      { return v.x + v.y + v.z; }
internal inline Vec3 v3_abs(Vec3 v)                     { return v3(fabsf(v.x), fabsf(v.y), fabsf(v.z)); }
internal inline Vec3 v3_negate(Vec3 v)                  { return v3(-v.x, -v.y, -v.z); }
internal inline Vec3 v3_fract(Vec3 v)                   { return v3(fractf(v.x), fractf(v.y), fractf(v.z)); }
internal inline Vec3 v3_floor(Vec3 v)                   { return v3(floorf(v.x), floorf(v.y), floorf(v.z)); }
internal inline Vec3 v3_min(Vec3 a, Vec3 b)             { return v3(min(a.x, b.x), min(a.y, b.y), min(a.z, b.z)); }
internal inline Vec3 v3_max(Vec3 a, Vec3 b)             { return v3(max(a.x, b.x), max(a.y, b.y), max(a.z, b.z)); }
internal inline Vec3 v3_clamp(Vec3 v, f32 min, f32 max) { return v3(clamp(v.x, min, max), 
                                                                    clamp(v.y, min, max), 
                                                                    clamp(v.z, min, max)); }
internal inline Vec3 v3_clamp01(Vec3 v)                 { return v3_clamp(v, 0.0f, 1.0f); }
internal inline Vec3 v3_lerp(Vec3 a, Vec3 b, f32 t)     { return v3(lerp(a.x, b.x, t), 
                                                                    lerp(a.y, b.y, t), 
                                                                    lerp(a.z, b.z, t)); }
internal inline Vec3 v3_add(Vec3 a, Vec3 b)             { return v3(a.x+b.x, a.y+b.y, a.z+b.z); }
internal inline Vec3 v3_sub(Vec3 a, Vec3 b)             { return v3(a.x-b.x, a.y-b.y, a.z-b.z); }
internal inline Vec3 v3_mul(Vec3 a, Vec3 b)             { return v3(a.x*b.x, a.y*b.y, a.z*b.z); }
internal inline Vec3 v3_div(Vec3 a, Vec3 b)             { return v3(a.x/b.x, a.y/b.y, a.z/b.z); }
internal inline Vec3 v3_madd(Vec3 a, Vec3 b, Vec3 c)    { return v3_add(v3_mul(a, b), c); }
internal inline Vec3 v3_addf(Vec3 a, f32 b)             { return v3(a.x+b, a.y+b, a.z+b); }
internal inline Vec3 v3_subf(Vec3 a, f32 b)             { return v3(a.x-b, a.y-b, a.z-b); }
internal inline Vec3 v3_mulf(Vec3 a, f32 b)             { return v3(a.x*b, a.y*b, a.z*b); }
internal inline Vec3 v3_divf(Vec3 a, f32 b)             { return v3(a.x/b, a.y/b, a.z/b); }
internal inline Vec3 v3_maddf(Vec3 a, f32 b, f32 c)     { return v3_addf(v3_mulf(a, b), c); }
internal inline f32 v3_dot(Vec3 a, Vec3 b)              { return a.x*b.x + a.y*b.y + a.z*b.z; }
internal inline f32 v3_length_squared(Vec3 v)           { return v3_dot(v, v); }
internal inline f32 v3_length(Vec3 v)                   { return sqrtf(v3_length_squared(v)); }
internal inline f32 v3_distance_squared(Vec3 a, Vec3 b) { return v3_length_squared(v3_sub(a, b)); }
internal inline f32 v3_distance(Vec3 a, Vec3 b)         { return sqrtf(v3_distance_squared(a, b)); }

internal inline Vec3
v3_cross(Vec3 a, Vec3 b)
{
  return v3(a.y*b.z - a.z*b.y, a.z*b.x - a.x*b.z, a.x*b.y - a.y*b.x);
}

internal inline Vec3
v3_normalize(Vec3 v)
{
  Vec3 result = v3(1.0f, 0.0f, 0.0f);
  f32 length = v3_length(v);
  if (length != 0.0f)
  {
    result.x = v.x / length;
    result.y = v.y / length;
    result.z = v.z / length;
  }
  return result;
}

internal inline Vec4 v4(f32 x, f32 y, f32 z, f32 w)     { return (Vec4){{x,y,z,w}}; }
internal inline Vec4 v4s(f32 v)                         { return v4(v, v, v, v); }
internal inline f32 v4_sum(Vec4 v)                      { return v.x + v.y + v.z + v.w; }
internal inline Vec4 v4_abs(Vec4 v)                     { return v4(fabsf(v.x), fabsf(v.y), fabsf(v.z), fabsf(v.w)); }
internal inline Vec4 v4_negate(Vec4 v)                  { return v4(-v.x, -v.y, -v.z, -v.w); }
internal inline Vec4 v4_fract(Vec4 v)                   { return v4(fractf(v.x), fractf(v.y), fractf(v.z), fractf(v.w)); }
internal inline Vec4 v4_floor(Vec4 v)                   { return v4(floorf(v.x), floorf(v.y), floorf(v.z), floorf(v.w)); }
internal inline Vec4 v4_min(Vec4 a, Vec4 b)             { return v4(min(a.x, b.x), min(a.y, b.y), min(a.z, b.z), min(a.w, b.w)); }
internal inline Vec4 v4_max(Vec4 a, Vec4 b)             { return v4(max(a.x, b.x), max(a.y, b.y), max(a.z, b.z), max(a.w, b.w)); }
internal inline Vec4 v4_clamp(Vec4 v, f32 min, f32 max) { return v4(clamp(v.x, min, max), 
                                                                    clamp(v.y, min, max), 
                                                                    clamp(v.z, min, max),
                                                                    clamp(v.w, min, max)); }
internal inline Vec4 v4_clamp01(Vec4 v)                 { return v4_clamp(v, 0.0f, 1.0f); }
internal inline Vec4 v4_lerp(Vec4 a, Vec4 b, f32 t)     { return v4(lerp(a.x, b.x, t), 
                                                                    lerp(a.y, b.y, t), 
                                                                    lerp(a.z, b.z, t),
                                                                    lerp(a.w, b.w, t)); }
internal inline Vec4 v4_add(Vec4 a, Vec4 b)             { return v4(a.x+b.x, a.y+b.y, a.z+b.z, a.w+b.w); }
internal inline Vec4 v4_sub(Vec4 a, Vec4 b)             { return v4(a.x-b.x, a.y-b.y, a.z-b.z, a.w-b.w); }
internal inline Vec4 v4_mul(Vec4 a, Vec4 b)             { return v4(a.x*b.x, a.y*b.y, a.z*b.z, a.w*b.w); }
internal inline Vec4 v4_div(Vec4 a, Vec4 b)             { return v4(a.x/b.x, a.y/b.y, a.z/b.z, a.w/b.w); }
internal inline Vec4 v4_madd(Vec4 a, Vec4 b, Vec4 c)    { return v4_add(v4_mul(a, b), c); }
internal inline Vec4 v4_addf(Vec4 a, f32 b)             { return v4(a.x+b, a.y+b, a.z+b, a.w+b); }
internal inline Vec4 v4_subf(Vec4 a, f32 b)             { return v4(a.x-b, a.y-b, a.z-b, a.w-b); }
internal inline Vec4 v4_mulf(Vec4 a, f32 b)             { return v4(a.x*b, a.y*b, a.z*b, a.w*b); }
internal inline Vec4 v4_divf(Vec4 a, f32 b)             { return v4(a.x/b, a.y/b, a.z/b, a.w/b); }
internal inline Vec4 v4_maddf(Vec4 a, f32 b, f32 c)     { return v4_addf(v4_mulf(a, b), c); }

/////////////////////////////////////////////////
// NOTE(nic): Quaternions

internal inline Quat
qt_z(f32 rad)
{
  f32 s = sinf(rad*0.5f); f32 c = cosf(rad*0.5f);
  return v4(0.0f, 0.0f, s, c);
}

/////////////////////////////////////////////////
// NOTE(nic): Matrices

internal inline Mat3
m3_identity(void)
{
  Mat3 result;
  result.c[0] = v3(1.0f, 0.0f, 0.0f);
  result.c[1] = v3(0.0f, 1.0f, 0.0f);
  result.c[2] = v3(0.0f, 0.0f, 1.0f);
  return result;
}

internal inline Vec3
m3_v3_mul(Mat3 m, Vec3 v)
{
  Vec3 xxx = v3(m.c[0].x, m.c[1].x, m.c[2].x);
  Vec3 yyy = v3(m.c[0].y, m.c[1].y, m.c[2].y);
  Vec3 zzz = v3(m.c[0].z, m.c[1].z, m.c[2].z);
  return v3(v3_sum(v3_mul(xxx, v)),
            v3_sum(v3_mul(yyy, v)),
            v3_sum(v3_mul(zzz, v)));
}

internal inline Mat3
m3_mul(Mat3 a, Mat3 b)
{
  Mat3 result;
  result.c[0] = m3_v3_mul(a, b.c[0]);
  result.c[1] = m3_v3_mul(a, b.c[1]);
  result.c[2] = m3_v3_mul(a, b.c[2]);
  return result;
}

internal inline Mat4
m4_identity(void)
{
  Mat4 result;
  result.c[0] = v4(1.0f, 0.0f, 0.0f, 0.0f);
  result.c[1] = v4(0.0f, 1.0f, 0.0f, 0.0f);
  result.c[2] = v4(0.0f, 0.0f, 1.0f, 0.0f);
  result.c[3] = v4(0.0f, 0.0f, 0.0f, 1.0f);
  return result;
}

internal inline Mat4
m4_transpose(Mat4 v)
{
  f32 a11 = v.c[0].x, a21 = v.c[0].y, a31 = v.c[0].z, a41 = v.c[0].w;
  f32 a12 = v.c[1].x, a22 = v.c[1].y, a32 = v.c[1].z, a42 = v.c[1].w;
  f32 a13 = v.c[2].x, a23 = v.c[2].y, a33 = v.c[2].z, a43 = v.c[2].w;
  f32 a14 = v.c[3].x, a24 = v.c[3].y, a34 = v.c[3].z, a44 = v.c[3].w;
  v.c[0] = v4(a11, a12, a13, a14);
  v.c[1] = v4(a21, a22, a23, a24);
  v.c[2] = v4(a31, a32, a33, a34);
  v.c[3] = v4(a41, a42, a43, a44);
  return v;
}

internal inline Mat4
m4_inverse(Mat4 v)
{
  f32 a11 = v.c[0].x, a21 = v.c[0].y, a31 = v.c[0].z, a41 = v.c[0].w;
  f32 a12 = v.c[1].x, a22 = v.c[1].y, a32 = v.c[1].z, a42 = v.c[1].w;
  f32 a13 = v.c[2].x, a23 = v.c[2].y, a33 = v.c[2].z, a43 = v.c[2].w;
  f32 a14 = v.c[3].x, a24 = v.c[3].y, a34 = v.c[3].z, a44 = v.c[3].w;

  f32 det = a11*a22*a33*a44 + a11*a23*a34*a42 + a11*a24*a32*a43
            - a11*a24*a33*a42 - a11*a23*a32*a44 - a11*a22*a34*a43
            - a12*a21*a33*a44 - a13*a21*a34*a42 - a14*a21*a32*a43
            + a14*a21*a33*a42 + a13*a21*a32*a44 + a12*a21*a34*a43
            + a12*a23*a31*a44 + a13*a24*a31*a42 + a14*a22*a31*a43
            - a14*a23*a31*a42 - a13*a22*a31*a44 - a12*a24*a31*a43
            - a12*a23*a34*a41 - a13*a24*a32*a41 - a14*a22*a33*a41
            + a14*a23*a32*a41 + a13*a22*a34*a41 + a12*a24*a33*a41;

  f32 i11 =  a22*a33*a44 + a23*a34*a42 + a24*a32*a43 - a24*a33*a42 - a23*a32*a44 - a22*a34*a43;
  f32 i12 = -a12*a33*a44 - a13*a34*a42 - a14*a32*a43 + a14*a33*a42 + a13*a32*a44 + a12*a34*a43;
  f32 i13 =  a12*a23*a44 + a13*a24*a42 + a14*a22*a43 - a14*a23*a42 - a13*a22*a44 - a12*a24*a43;
  f32 i14 = -a12*a23*a34 - a13*a24*a32 - a14*a22*a33 + a14*a23*a32 + a13*a22*a34 + a12*a24*a33;

  f32 i21 = -a21*a33*a44 - a23*a34*a41 - a24*a31*a43 + a24*a33*a41 + a23*a31*a44 + a21*a34*a43;
  f32 i22 =  a11*a33*a44 + a13*a34*a41 + a14*a31*a43 - a14*a33*a41 - a13*a31*a44 - a11*a34*a43;
  f32 i23 = -a11*a23*a44 - a13*a24*a41 - a14*a21*a43 + a14*a23*a41 + a13*a21*a44 + a11*a24*a43;
  f32 i24 =  a11*a23*a34 + a13*a24*a31 + a14*a21*a33 - a14*a23*a31 - a13*a21*a34 - a11*a24*a33;

  f32 i31 =  a21*a32*a44 + a22*a34*a41 + a24*a31*a42 - a24*a32*a41 - a22*a31*a44 - a21*a34*a42;
  f32 i32 = -a11*a32*a44 - a12*a34*a41 - a14*a31*a42 + a14*a32*a41 + a12*a31*a44 + a11*a34*a42;
  f32 i33 =  a11*a22*a44 + a12*a24*a41 + a14*a21*a42 - a14*a22*a41 - a12*a21*a44 - a11*a24*a42;
  f32 i34 = -a11*a22*a34 - a12*a24*a31 - a14*a21*a32 + a14*a22*a31 + a12*a21*a34 + a11*a24*a32;

  f32 i41 = -a21*a32*a43 - a22*a33*a41 - a23*a31*a42 + a23*a32*a41 + a22*a31*a43 + a21*a33*a42;
  f32 i42 =  a11*a32*a43 + a12*a33*a41 + a13*a31*a42 - a13*a32*a41 - a12*a31*a43 - a11*a33*a42;
  f32 i43 = -a11*a22*a43 - a12*a23*a41 - a13*a21*a42 + a13*a22*a41 + a12*a21*a43 + a11*a23*a42;
  f32 i44 =  a11*a22*a33 + a12*a23*a31 + a13*a21*a32 - a13*a22*a31 - a12*a21*a33 - a11*a23*a32;

  v.c[0] = v4_mul(v4(i11, i21, i31, i41), v4s(1.0f / det));
  v.c[1] = v4_mul(v4(i12, i22, i32, i42), v4s(1.0f / det));
  v.c[2] = v4_mul(v4(i13, i23, i33, i43), v4s(1.0f / det));
  v.c[3] = v4_mul(v4(i14, i24, i34, i44), v4s(1.0f / det));
  return v;
}

internal inline Mat4
m4_translate(Mat4 m, Vec3 translation)
{
  m.c[3].xyz = v3_add(m.c[3].xyz, translation);
  return m;
}

internal inline Mat4
m4_scale(Mat4 m, Vec3 scale)
{
  m.c[0].x *= scale.x;
  m.c[1].y *= scale.y;
  m.c[2].z *= scale.z;
  return m;
}

internal inline Mat4
m4_rotate(Mat4 m, Quat quat)
{
  Mat4 rotation;
  f32 x = quat.x; f32 y = quat.y;
  f32 z = quat.z; f32 w = quat.w;
  f32 x2 = x*x; f32 y2 = y*y; f32 z2 = z*z;
  rotation.c[0] = v4(1.0f - 2.0f*y2 - 2.0f*z2, 2.0f*x*y + 2.0f*w*z,      2.0f*x*z - 2.0f*w*y,      0.0f);
  rotation.c[1] = v4(2.0f*x*y - 2.0f*w*z,      1.0f - 2.0f*x2 - 2.0f*z2, 2.0f*y*z + 2.0f*w*x,      0.0f);
  rotation.c[2] = v4(2.0f*x*z + 2.0f*w*y,      2.0f*y*z - 2.0f*w*x,      1.0f - 2.0f*x2 - 2.0f*y2, 0.0f);
  rotation.c[3] = v4(0.0f,                     0.0f,                     0.0f,                     1.0f);
  return m4_mul(m, rotation);
}

internal inline Mat4
m4_mul(Mat4 a, Mat4 b)
{
  Mat4 result;
  result.c[0] = m4_v4_mul(a, b.c[0]);
  result.c[1] = m4_v4_mul(a, b.c[1]);
  result.c[2] = m4_v4_mul(a, b.c[2]);
  result.c[3] = m4_v4_mul(a, b.c[3]);
  return result;
}

internal inline Vec4
m4_v4_mul(Mat4 a, Vec4 b)
{
  Vec4 xxxx = v4(a.c[0].x, a.c[1].x, a.c[2].x, a.c[3].x);
  Vec4 yyyy = v4(a.c[0].y, a.c[1].y, a.c[2].y, a.c[3].y);
  Vec4 zzzz = v4(a.c[0].z, a.c[1].z, a.c[2].z, a.c[3].z);
  Vec4 wwww = v4(a.c[0].w, a.c[1].w, a.c[2].w, a.c[3].w);
  Vec4 result = v4(v4_sum(v4_mul(xxxx, b)),
                   v4_sum(v4_mul(yyyy, b)),
                   v4_sum(v4_mul(zzzz, b)),
                   v4_sum(v4_mul(wwww, b)));
  return result;
}

/////////////////////////////////////////////////
// NOTE(nic): Affine Transformations

internal inline Affine3
a3_identity(void)
{
  Affine3 result;
  result.translation = v3s(0.0f);
  result.scale_rotation = m3_identity();
  return result;
}

internal inline Affine3
a3_translate(Affine3 a, Vec3 translation)
{
  a.translation = v3_add(a.translation, translation);
  return a;
}

internal inline Affine3
a3_scale(Affine3 a, Vec3 scale)
{
  a.scale_rotation.c[0].x *= scale.x;
  a.scale_rotation.c[1].y *= scale.y;
  a.scale_rotation.c[2].z *= scale.z;
  return a;
}

internal inline Affine3
a3_rotate(Affine3 a, Quat quat)
{
  Mat3 r;
  f32 x = quat.x; f32 y = quat.y;
  f32 z = quat.z; f32 w = quat.w;
  f32 x2 = x*x; f32 y2 = y*y; f32 z2 = z*z;
  r.c[0] = v3(1.0f - 2.0f*y2 - 2.0f*z2, 2.0f*x*y + 2.0f*w*z,      2.0f*x*z - 2.0f*w*y);
  r.c[1] = v3(2.0f*x*y - 2.0f*w*z,      1.0f - 2.0f*x2 - 2.0f*z2, 2.0f*y*z + 2.0f*w*x);
  r.c[2] = v3(2.0f*x*z + 2.0f*w*y,      2.0f*y*z - 2.0f*w*x,      1.0f - 2.0f*x2 - 2.0f*y2);
  a.scale_rotation = m3_mul(a.scale_rotation, r);
  return a;
}

internal inline Affine3
a3_mul(Affine3 a, Affine3 b)
{
  Mat4 am = m4_from_a3(a);
  Mat4 bm = m4_from_a3(b);
  return a3_from_m4(m4_mul(am, bm));
}

internal inline Vec3
a3_v3_transform(Affine3 a, Vec3 v)
{
  Vec3 p = m3_v3_mul(a.scale_rotation, v);
  return v3_add(p, a.translation);
}

internal inline Affine3
a3_from_m4(Mat4 v)
{
  Affine3 result;
  result.scale_rotation.c[0] = v.c[0].xyz;
  result.scale_rotation.c[1] = v.c[1].xyz;
  result.scale_rotation.c[2] = v.c[2].xyz;
  result.translation = v.c[3].xyz;
  assert(v.c[3].w == 1.0f, "%f\n", v.c[3].w);
  return result;
}

internal inline Mat4
m4_from_a3(Affine3 v)
{
  Mat4 result = {0};
  Vec3 t = v.translation;
  Vec3 *c = v.scale_rotation.c;
  result.c[0] = v4(c[0].x, c[0].y, c[0].z, 0.0f);
  result.c[1] = v4(c[1].x, c[1].y, c[1].z, 0.0f);
  result.c[2] = v4(c[2].x, c[2].y, c[2].z, 0.0f);
  result.c[3] = v4(t.x,    t.y,    t.z,    1.0f);
  return result;
}

/////////////////////////////////////////////////
// NOTE(nic): Shapes

internal inline Vec2
rect_size(Rect rect)
{
  return v2(rect.z-rect.x, rect.w-rect.y);
}

internal inline b32
rect_contains(Rect rect, Vec2 point)
{
  return rect.x <= point.x && point.x <= rect.z
      && rect.y <= point.y && point.y <= rect.w;
}

internal inline Rect
rect_intersection(Rect a, Rect b)
{
  Rect result = {0};
  result.x = max(a.x, b.x);
  result.z = min(a.z, b.z);
  result.y = max(a.y, b.y);
  result.w = min(a.w, b.w);
  result.z = max(result.z, result.x);
  result.w = max(result.w, result.y);
  return result;
}

internal inline b32
rect_intersects(Rect a, Rect b)
{
  Rect intersection = rect_intersection(a, b);
  Vec2 size = rect_size(intersection);
  return size.x && size.y;
}

internal inline Rect
rect_bounding_box(Rect a, Rect b)
{
  Rect result = {0};
  result.x = min(a.x, b.x);
  result.y = min(a.y, b.y);
  result.z = max(a.z, b.z);
  result.w = max(a.w, b.w);
  return result;
}

internal inline Rect
rect_pad(Rect rect, f32 pad)
{
  rect.x -= pad;
  rect.y -= pad;
  rect.z += pad;
  rect.w += pad;
  return rect;
}

internal inline Rect
rect_shift(Rect rect, Vec2 shift)
{
  rect.x += shift.x;
  rect.y += shift.y;
  rect.z += shift.x;
  rect.w += shift.y;
  return rect;
}

internal inline b32
circle_contains(Vec2 pa, f32 ra, Vec2 pb, f32 rb)
{
  b32 result = false;
  pb = v2_sub(pb, pa);
  if (v2_length_squared(pb) <= (ra-rb)*(ra-rb))
  {
    result = true;
  }
  return result;
}

/////////////////////////////////////////////////
// NOTE(nic): RNG

internal inline u32
rng_randu(Rng *rng)
{
  u64 oldstate = rng->state;
  rng->state = oldstate * 6364136223846793005ull + (rng->inc | 1);
  u32 xorshifted = (u32)(((oldstate >> 18u) ^ oldstate) >> 27u);
  u32 rot = oldstate >> 59u;
  return (xorshifted >> rot) | (xorshifted << ((-rot) & 31));
}

internal inline f32
rng_randf(Rng *rng)
{
  return (f32)rng_randu(rng)/4294967295.0f;
}

internal inline f32
rng_randfn(Rng *rng)
{
  return rng_randf(rng)*2.0f-1.0f;
}

internal inline f32
rng_randf_range(Rng *rng, f32 min, f32 max)
{
  return lerp(min, max, rng_randf(rng));
}

internal inline f32
rng_randfn_range(Rng *rng, f32 center, f32 radius)
{
  return center + rng_randfn(rng) * radius;
}

internal inline Rng
rng_seed(u64 seed)
{
  Rng result = {0};
  result.inc = 1442695040888963407ull;
  result.state = seed;
  rng_randu(&result);
  result.state += seed;
  rng_randu(&result);
  return result;
}

/////////////////////////////////////////////////
// NOTE(nic): Noise

internal inline f32
noise1_sample(f32 seed)
{
  // NOTE(nic): see: https://thebookofshaders.com/11/
  f32 n = sinf(seed * 12.9898f) * 43758.5453123f;
  return fractf(n);
}

internal inline f32
noise1d(f32 t)
{
  f32 a = noise1_sample(floorf(t));
  f32 b = noise1_sample(floorf(t) + 1.0f);
  return smoothstep5(a, b, fractf(t));
}

internal inline f32
noise2_sample(Vec2 st)
{
  // NOTE(nic): see: https://thebookofshaders.com/11/
  f32 n = sinf(st.x * 12.9898f + st.y * 78.233f) * 43758.5453123f;
  return fractf(n);
}

internal inline f32
noise2d_value(Vec2 xy, f32 freq, Vec2 t)
{
  xy = v2_add(v2_mul(xy, v2s(freq)), t);

  f32 xi = floorf(xy.x); f32 yi = floorf(xy.y);
  f32 xf = fractf(xy.x); f32 yf = fractf(xy.y);

  f32 tl = noise2_sample(v2(xi,      yi));
  f32 tr = noise2_sample(v2(xi+1.0f, yi));
  f32 bl = noise2_sample(v2(xi,      yi+1.0f));
  f32 br = noise2_sample(v2(xi+1.0f, yi+1.0f));

  f32 ts = smoothstep5(tl, tr, xf);
  f32 bs = smoothstep5(bl, br, xf);
  return smoothstep5(ts, bs, yf);
}

internal inline Vec2
noise2v_sample(Vec2 seed)
{
  // NOTE(nic): see: 
  // https://thebookofshaders.com/edit.php#11/2d-gnoise.frag
  Vec2 st = v2(v2_dot(seed, v2(127.1f, 311.7f)), v2_dot(seed, v2(269.5f, 183.3f)));
  return v2_fract(v2_mul(v2_sin(st), v2s(43758.5453123f)));
}

internal inline Vec2
noise2vn_sample(Vec2 seed)
{
  Vec2 dir = v2_madd(noise2v_sample(seed), v2s(2.0f), v2s(-1.0f));
  return v2_normalize(dir);
}

internal inline f32
noise2d_gradient(Vec2 xy, f32 freq, Vec2 t)
{
  xy = v2_add(v2_mul(xy, v2s(freq)), t);

  f32 xi = floorf(xy.x); f32 yi = floorf(xy.y);
  f32 xf = fractf(xy.x); f32 yf = fractf(xy.y);

  Vec2 tloffset = v2(xi,   yi);
  Vec2 troffset = v2(xi+1, yi);
  Vec2 bloffset = v2(xi,   yi+1);
  Vec2 broffset = v2(xi+1, yi+1);

  Vec2 tlgrad = noise2vn_sample(tloffset);
  Vec2 trgrad = noise2vn_sample(troffset);
  Vec2 blgrad = noise2vn_sample(bloffset);
  Vec2 brgrad = noise2vn_sample(broffset);

  f32 tl = v2_dot(v2(xf,      yf),      tlgrad);
  f32 tr = v2_dot(v2(xf-1.0f, yf),      trgrad);
  f32 bl = v2_dot(v2(xf,      yf-1.0f), blgrad);
  f32 br = v2_dot(v2(xf-1.0f, yf-1.0f), brgrad);

  f32 ts = smoothstep5(tl, tr, xf);
  f32 bs = smoothstep5(bl, br, xf);
  return smoothstep5(ts, bs, yf)*0.5f+0.5f;
}

internal inline f32
noise2d_worley(Vec2 xy, f32 freq, Vec2 t)
{
  xy = v2_add(v2_mul(xy, v2s(freq)), t);
  f32 xi = floorf(xy.x);
  f32 yi = floorf(xy.y);
  Vec2 points[] = {v2(xi,     yi),
                   v2(xi + 1, yi),
                   v2(xi - 1, yi),
                   v2(xi,     yi + 1),
                   v2(xi,     yi - 1),
                   v2(xi + 1, yi + 1),
                   v2(xi - 1, yi + 1),
                   v2(xi + 1, yi - 1),
                   v2(xi - 1, yi - 1)};
  f32 min_dist = 4.0f;
  for (u64 i = 0; i < array_len(points); i++)
  {
    Vec2 p = points[i];
    p = v2_add(p, noise2v_sample(p));
    f32 dist = v2_distance_squared(p, xy);
    min_dist = min(min_dist, dist);
  }
  return min_dist;
}

internal inline f32
noise_fbm(Fbm *fbm)
{
  f32 sample = 0.0f;
  f32 amplitude = 0.5f;
  f32 freq = fbm->freq;
  f32 (*noise)(Vec2, f32, Vec2) = 0;
  if (fbm->flags & NOISE_VALUE)  noise = noise2d_value;
  if (fbm->flags & NOISE_GRADIENT) noise = noise2d_gradient;
  if (fbm->flags & NOISE_WORLEY)   noise = noise2d_worley;
  for (u64 i = 0; i < fbm->octaves; i++) {
    if (noise && i <= fbm->octave)
    {
      sample += amplitude * noise(fbm->xy, freq, fbm->t);
      fbm->octave++;
    }
    freq *= 2.0f;
    amplitude /= 2.0f;
  }
  fbm->octave = 0;
  return sample;
}
#endif // NB_MATH_IMPLEMENTATION

#ifdef NB_AUDIO_IMPLEMENTATION
/////////////////////////////////////////////////
// NOTE(nic): Decibels

internal inline f32 linear_to_db(f32 v) { return 20.0f * log10f(v + 1e-30f); }
internal inline f32 db_to_linear(f32 v) { return powf(10.0f, v/20.0f); }
internal inline f32 volume01(f32 v)     { return db_to_linear((1.0f-v)*-60.0f); }

/////////////////////////////////////////////////
// NOTE(nic): Samples

internal inline f32
sample_i16_to_f32(i16 sample)
{
  return (f32)sample/32767.0f;
}

// TODO(nic): fast path for speed=1 samples
internal void
sample_frame(Sample *sample, f32 *frame, f32 frame_index, f32 volume)
{
  i64 i = (i64)floorf(frame_index);
  f32 f = fractf(frame_index);
  if (0 <= i && i < sample->frames)
  {
    i64 i1 = i;
    i64 i2 = min(i+1, sample->frames-1);
    assert(audio_channels == 2);
    assert(sample->channels <= 2);
    f32 sl = 0.0f;
    f32 sr = 0.0f;
    switch (sample->channels)
    {
      case 1:
      {
        f32 s1 = sample_i16_to_f32(sample->samples[i1]);
        f32 s2 = sample_i16_to_f32(sample->samples[i2]);
        sl = lerp(s1, s2, f) * volume;
        sr = sl;
      } break;
      case 2:
      {
        f32 sl1 = sample_i16_to_f32(sample->samples[i1*2]);
        f32 sr1 = sample_i16_to_f32(sample->samples[i1*2+1]);
        f32 sl2 = sample_i16_to_f32(sample->samples[i2*2]);
        f32 sr2 = sample_i16_to_f32(sample->samples[i2*2+1]);
        sl = lerp(sl1, sl2, f) * volume;
        sr = lerp(sr1, sr2, f) * volume;
      } break;
    }
    frame[0] += sl;
    frame[1] += sr;
  }
}

/////////////////////////////////////////////////
// NOTE(nic): Sample Playback

internal Playback
playback_(Sample *sample, f32 *frame_index, PlaybackArgs args)
{
  Playback result;
  result.frame_index = frame_index;
  result.sample = sample;
  result.args = args;
  return result;
}

internal void
playback_frame(Playback *pb, f32 *frame_to_fill)
{
  sample_frame(pb->sample, frame_to_fill, *pb->frame_index, pb->args.volume);
  *pb->frame_index += pb->args.speed;
  if (pb->args.loop)
  {
    *pb->frame_index = mod_euclidf(*pb->frame_index, (f32)pb->sample->frames);
  }
}

internal void
playback_block(Playback *pb, u64 frame_count, f32 *frames_to_fill)
{
  i64 samples_to_fill = frame_count * audio_channels;
  for (i64 i = 0; i < samples_to_fill; i += audio_channels)
  {
    playback_frame(pb, frames_to_fill+i);
  }
}

/////////////////////////////////////////////////
// NOTE(nic): Sound Sources

internal void
src_osc_freq(Osc *osc, f32 freq)
{
  osc->freq = freq;
}

internal f32
src_osc_sine(Osc *osc)
{
  f32 dp = 1.0f / (f32)audio_sample_rate * osc->freq;
  osc->phase = fractf(osc->phase + dp);
  return sinf(osc->phase*TAU);
}

internal f32
src_osc_saw(Osc *osc)
{
  f32 dp = 1.0f / (f32)audio_sample_rate * osc->freq;
  osc->phase = fractf(osc->phase + dp);
  f32 y = 2.0f * osc->phase - 1.0f;
  if (osc->phase < dp)
  {
    f32 p_dp = osc->phase / dp;
    y -= p_dp + p_dp - powf(p_dp, 2.0f) - 1.0f;
  }
  else if (osc->phase > 1.0f - dp)
  {
    f32 p_dp = (osc->phase - 1.0f) / dp;
    y -= powf(p_dp, 2.0f) + p_dp + p_dp + 1.0f;
  }
  return y * -1.0f;
}

/////////////////////////////////////////////////
// NOTE(nic): Filters

internal void
filter_low_pass_coeff(LowPass *lp, f32 freq)
{
  f32 alpha = TAU / (f32)audio_sample_rate * freq;
  lp->coeff = alpha / (alpha + 1.0f);
}

internal f32
filter_low_pass(LowPass *lp, f32 x)
{
  f32 y = lp->coeff * x + (1.0f - lp->coeff) * lp->yh;
  lp->yh = y;
  return y;
}

internal void
filter_high_pass_coeff(HighPass *hp, f32 freq)
{
  f32 rc = 1.0f / (TAU * freq);
  hp->coeff = rc / (rc + 1.0f / (f32)audio_sample_rate);
}

internal f32
filter_high_pass(HighPass *hp, f32 x)
{
  f32 y = hp->coeff * hp->yh + hp->coeff * (x - hp->xh);
  hp->yh = y;
  hp->xh = x;
  return y;
}

internal void
filter_svf_coeff(Svf *svf, f32 freq, f32 q)
{
  f32 g = tanf(PI * freq / (f32)audio_sample_rate);
  svf->k = 1.0f / q;
  svf->a1 = 1.0f / (1.0f + g*(g+svf->k));
  svf->a2 = g*svf->a1;
  svf->a3 = g*svf->a2;
}

internal void
filter_svf_process(Svf *svf, f32 x)
{
  f32 v3 = x - svf->ic2eq;
  f32 v1 = svf->a1 * svf->ic1eq + svf->a2 * v3;
  f32 v2 = svf->ic2eq + svf->a2 * svf->ic1eq + svf->a3 * v3;
  svf->ic1eq = 2.0f * v1 - svf->ic1eq;
  svf->ic2eq = 2.0f * v2 - svf->ic2eq;
  svf->x = x; svf->v1 = v1; svf->v2 = v2;
}

internal f32
filter_svf_highpass(Svf *svf)
{
  return svf->x - svf->k * svf->v1 - svf->v2;
}

internal f32
filter_svf_bandpass(Svf *svf)
{
  return svf->k * svf->v1;
}

/////////////////////////////////////////////////
// NOTE(nic): Effects

internal f32
effect_bitcrush(Bitcrush *bc, f32 x)
{
  f32 th = bc->decimate * 96.0f;
  if (++bc->inc > (i32)th)
  {
    bc->inc = 0;
    bc->decimated = x;
  }
  f32 bd = (1.0f - powf(1.0f - bc->bit_depth, 6.0f)) * 16.0f;
  i32 bits = (i32)bd;
  f32 bf = (2.0f - bd + (f32)bits) * 65536.0f;
  i32 temp = (i32)floorf(bc->decimated * bf);
  temp >>= bits + 1;
  temp <<= bits + 1;
  return (f32)temp / bf;
}

/////////////////////////////////////////////////
// NOTE(nic): Frequency Domain

internal inline void
dit2fft(f32 *signal, u64 size, u64 stride, f32 *re, f32 *im)
{
  if (size == 1)
  {
    re[0] = signal[0];
    im[0] = 0.0f;
  }
  else
  {
    u64 size2 = size/2;
    dit2fft(signal, size2, stride*2, re, im);
    dit2fft(signal + stride, size2, stride*2, re + size2, im + size2);
    for (u64 k = 0; k < size2; k++)
    {
      f32 pre = re[k];
      f32 pim = im[k];
      f32 f = -TAU * (f32)k / (f32)size;
      f32 sin = sinf(f), cos = cosf(f);
      f32 xre = re[k + size2];
      f32 xim = im[k + size2];
      f32 qre = xre * cos - xim * sin;
      f32 qim = xre * sin + xim * cos;
      re[k] = pre + qre;
      im[k] = pim + qim;
      re[k + size2] = pre - qre;
      im[k + size2] = pim - qim;
    }
  }
}

internal inline void
dit2fftc(f32 *sre, f32 *sim, u64 size, u64 stride, f32 *re, f32 *im)
{
  if (size == 1)
  {
    re[0] = sre[0];
    im[0] = sim[0];
  }
  else
  {
    u64 size2 = size/2;
    dit2fftc(sre, sim, size2, stride*2, re, im);
    dit2fftc(sre + stride, sim + stride, size2, stride*2, re + size2, im + size2);
    for (u64 k = 0; k < size2; k++)
    {
      f32 pre = re[k];
      f32 pim = im[k];
      f32 f = -TAU * (f32)k / (f32)size;
      f32 sin = sinf(f), cos = cosf(f);
      f32 xre = re[k + size2];
      f32 xim = im[k + size2];
      f32 qre = xre * cos - xim * sin;
      f32 qim = xre * sin + xim * cos;
      re[k] = pre + qre;
      im[k] = pim + qim;
      re[k + size2] = pre - qre;
      im[k + size2] = pim - qim;
    }
  }
}
#endif // NB_AUDIO_IMPLEMENTATION

#ifdef NB_RHI_IMPLEMENTATION
/////////////////////////////////////////////////
// NOTE(nic): Global RHI State

RHIState *rhi_state;

internal RHIState
rhi_state_allocate(void)
{
  RHIState result = {0};
  result.stack.arena = arena_allocate(MB(1));
#if defined(NB_OPENGL)
  rhi_opengl_load();
#endif
  return result;
}

internal void
rhi_set_window_size(UVec2 window_size)
{
  rhi_state->window_size = window_size;
  rhi_state->default_framebuffer.size = window_size;
}

/////////////////////////////////////////////////
// NOTE(nic): RHI Stacks

internal RHIStackNode *
rhi_stack_node(void)
{
  RHIStackNode *result = rhi_state->stack.free;
  if (result)
  {
    sll_stack_pop(rhi_state->stack.free, next);
  }
  else 
  {
    result = arena_push_struct(&rhi_state->stack.arena, RHIStackNode);
  }
  mem_zero_struct(result);
  return result;
}

/////////////////////////////////////////////////
// NOTE(nic): Clear Color Stack

internal Vec4
rhi_top_clear_color(void)
{
  Vec4 result = v4(0.0, 0.0, 0.0, 1.0);
  if (rhi_state->stack.top_clear_color)
  {
    result = rhi_state->stack.top_clear_color->clear_color;
  }
  return result;
}

internal void
rhi_push_clear_color(Vec4 color)
{
  RHIStackNode *node = rhi_stack_node();
  sll_stack_push(&rhi_state->stack, top_clear_color, next, node);
  node->clear_color = color;
}

internal void
rhi_pop_clear_color(void)
{
  RHIStackNode *node = rhi_state->stack.top_clear_color;
  if (node)
  {
    sll_stack_pop(rhi_state->stack.top_clear_color, next);
    sll_stack_push(&rhi_state->stack, free, next, node);
  }
}

/////////////////////////////////////////////////
// NOTE(nic): Viewport Stack

internal Rect
rhi_top_viewport(void)
{
  Rect result = rhi_top_framebuffer_rect();
  if (rhi_state->stack.top_viewport)
  {
    result = rhi_state->stack.top_viewport->viewport;
  }
  return result;
}

internal void
rhi_push_viewport(Rect rect)
{
  RHIStackNode *node = rhi_stack_node();
  sll_stack_push(&rhi_state->stack, top_viewport, next, node);
  node->viewport = rect;
  rhi_apply_viewport(rect);
}

internal void
rhi_pop_viewport(void)
{
  RHIStackNode *node = rhi_state->stack.top_viewport;
  if (node)
  {
    sll_stack_pop(rhi_state->stack.top_viewport, next);
    sll_stack_push(&rhi_state->stack, free, next, node);
  }
  rhi_apply_viewport(rhi_top_viewport());
}

/////////////////////////////////////////////////
// NOTE(nic): Scissor Stack

internal Rect
rhi_top_scissor(void)
{
  Rect result = rhi_top_framebuffer_rect();
  if (rhi_state->stack.top_scissor)
  {
    result = rhi_state->stack.top_scissor->scissor;
  }
  return result;
}

internal void
rhi_push_scissor(Rect rect)
{
  RHIStackNode *node = rhi_stack_node();
  sll_stack_push(&rhi_state->stack, top_scissor, next, node);
  node->scissor = rect;
  rhi_apply_scissor(rect);
}

internal void
rhi_pop_scissor(void)
{
  RHIStackNode *node = rhi_state->stack.top_scissor;
  if (node)
  {
    sll_stack_pop(rhi_state->stack.top_scissor, next);
    sll_stack_push(&rhi_state->stack, free, next, node);
  }
  rhi_apply_scissor(rhi_top_scissor());
}

/////////////////////////////////////////////////
// NOTE(nic): Blend Stack

internal RHI_BLEND
rhi_top_blend(void)
{
  RHI_BLEND result = RHI_BLEND_NULL;
  if (rhi_state->stack.top_blend)
  {
    result = rhi_state->stack.top_blend->blend;
  }
  return result;
}

internal void
rhi_push_blend(RHI_BLEND blend)
{
  RHIStackNode *node = rhi_stack_node();
  sll_stack_push(&rhi_state->stack, top_blend, next, node);
  node->blend = blend;
  rhi_apply_blend(blend);
}

internal void
rhi_pop_blend(void)
{
  RHIStackNode *node = rhi_state->stack.top_blend;
  if (node)
  {
    sll_stack_pop(rhi_state->stack.top_blend, next);
    sll_stack_push(&rhi_state->stack, free, next, node);
  }
  rhi_apply_blend(rhi_top_blend());
}

/////////////////////////////////////////////////
// NOTE(nic): Depth Stack

internal RHI_DEPTH
rhi_top_depth(void)
{
  RHI_DEPTH result = RHI_DEPTH_NULL;
  if (rhi_state->stack.top_depth)
  {
    result = rhi_state->stack.top_depth->depth;
  }
  return result;
}

internal void
rhi_push_depth(RHI_DEPTH depth)
{
  RHIStackNode *node = rhi_stack_node();
  sll_stack_push(&rhi_state->stack, top_depth, next, node);
  node->depth = depth;
  rhi_apply_depth(depth);
}

internal void
rhi_pop_depth(void)
{
  RHIStackNode *node = rhi_state->stack.top_depth;
  if (node)
  {
    sll_stack_pop(rhi_state->stack.top_depth, next);
    sll_stack_push(&rhi_state->stack, free, next, node);
  }
  rhi_apply_depth(rhi_top_depth());
}

/////////////////////////////////////////////////
// NOTE(nic): Cull Stack

internal RHI_CULL
rhi_top_cull(void)
{
  RHI_CULL result = RHI_CULL_NULL;
  if (rhi_state->stack.top_cull)
  {
    result = rhi_state->stack.top_cull->cull;
  }
  return result;
}

internal void
rhi_push_cull(RHI_CULL cull)
{
  RHIStackNode *node = rhi_stack_node();
  sll_stack_push(&rhi_state->stack, top_cull, next, node);
  node->cull = cull;
  rhi_apply_cull(cull);
}

internal void
rhi_pop_cull(void)
{
  RHIStackNode *node = rhi_state->stack.top_cull;
  if (node)
  {
    sll_stack_pop(rhi_state->stack.top_cull, next);
    sll_stack_push(&rhi_state->stack, free, next, node);
  }
  rhi_apply_cull(rhi_top_cull());
}

/////////////////////////////////////////////////
// NOTE(nic): Color Constructors and Conversions

internal Vec4
color_linear(f32 r, f32 g, f32 b, f32 a)
{
  return v4_color_linear(v4(r, g, b, a));
}

internal Vec4
color_srgb(f32 r, f32 g, f32 b, f32 a)
{
  return v4_color_srgb(v4(r, g, b, a));
}

internal Vec4
color_srgb_packed(u32 srgb)
{
  return color_srgb((f32)((srgb>>16)&0xff)/255.0f,
                    (f32)((srgb>>8)&0xff)/255.0f,
                    (f32)((srgb)&0xff)/255.0f,
                    (f32)((srgb>>24)&0xff)/255.0f);
}

internal Vec4
color_hsv(f32 h, f32 s, f32 v, f32 a)
{
  return v4_color_hsv(v4(h, s, v, a));
}

internal Vec4
v4_color_linear(Vec4 linear)
{
  return alpha_premultiply(linear);
}

internal Vec4
v4_color_srgb(Vec4 srgb)
{
  srgb.rgb = v3_linear_from_srgb(srgb.rgb);
  return color_linear(srgb.r, srgb.g, srgb.b, srgb.a);
}

internal Vec4
v4_color_hsv(Vec4 hsv)
{
  hsv.rgb = v3_linear_from_hsv(hsv.rgb);
  return alpha_premultiply(hsv);
}

internal f32
f32_srgb_from_linear(f32 x)
{
  x = clamp01(x);
  return x <= 0.0031308f ? 12.92f*x : 1.055f*powf(x, 1.0f/2.4f) - 0.055f;
}

internal Vec3
v3_srgb_from_linear(Vec3 linear)
{
  return v3(f32_srgb_from_linear(linear.r), 
        f32_srgb_from_linear(linear.g), 
        f32_srgb_from_linear(linear.b));
}

internal f32
f32_linear_from_srgb(f32 x)
{ 
  x = clamp01(x);
  return x <= 0.04045f ? x/12.92f : powf((x + 0.055f)/1.055f, 2.4f);
}

internal Vec3
v3_linear_from_srgb(Vec3 srgb)
{
  return v3(f32_linear_from_srgb(srgb.r), 
        f32_linear_from_srgb(srgb.g), 
        f32_linear_from_srgb(srgb.b));
}

internal Vec3
v3_srgb_from_hsv(Vec3 hsv)
{
  f32 h = fmodf(hsv.x * 360.0f, 360.0f);
  f32 c = hsv.z*hsv.y;
  f32 x = c*(1.0f - fabsf(fmodf(h/60.0f, 2.0f) - 1.0f));
  f32 m = hsv.z - c;
  f32 r = 0.0f;
  f32 g = 0.0f;
  f32 b = 0.0f;
  if ((h >= 0.0f && h < 60.0f) || (h >= 360.0f && h < 420.0f))
  {
    r = c;
    g = x;
    b = 0.0f;
  }
  else if (h >= 60.0f && h < 120.0f)
  {
    r = x;
    g = c;
    b = 0.0f;
  }
  else if (h >= 120.0f && h < 180.0f)
  {
    r = 0.0f;
    g = c;
    b = x;
  }
  else if (h >= 180.0f && h < 240.0f)
  {
    r = 0.0f;
    g = x;
    b = c;
  }
  else if (h >= 240.0f && h < 300.0f)
  {
    r = x;
    g = 0.0f;
    b = c;
  }
  else if ((h >= 300.0f && h <= 360.0f) || (h >= -60.0f && h <= 0.0f))
  {
    r = c;
    g = 0.0f;
    b = x;
  }
  return v3(r+m, g+m, b+m);
}

internal Vec3
v3_linear_from_hsv(Vec3 hsv)
{
  return v3_linear_from_srgb(v3_srgb_from_hsv(hsv));
}

internal Vec4
alpha_premultiply(Vec4 color)
{
  color.rgb = v3_mulf(color.rgb, color.a);
  return color;
}

internal Vec4
alpha_demultiply(Vec4 color)
{
  color.rgb = v3_divf(color.rgb, color.a);
  return color;
}

#ifdef NB_OPENGL
/////////////////////////////////////////////////
// NOTE(nic): OpenGL Definitions

#define GL_ARRAY_BUFFER                                     0x8892
#define GL_BACK                                             0x0405
#define GL_BLEND                                            0x0BE2
#define GL_BYTE                                             0x1400
#define GL_CLAMP_TO_BORDER                                  0x812D
#define GL_CLAMP_TO_EDGE                                    0x812F
#define GL_COLOR_ATTACHMENT0                                0x8CE0
#define GL_COLOR_BUFFER_BIT                                 0x00004000
#define GL_COMPILE_STATUS                                   0x8B81
#define GL_CULL_FACE                                        0x0B44
#define GL_DEBUG_OUTPUT                                     0x92E0
#define GL_DEBUG_OUTPUT_SYNCHRONOUS                         0x8242
#define GL_DEBUG_SEVERITY_HIGH                              0x9146
#define GL_DEBUG_SEVERITY_LOW                               0x9148
#define GL_DEBUG_SEVERITY_MEDIUM                            0x9147
#define GL_DEBUG_SEVERITY_NOTIFICATION                      0x826B
#define GL_DEBUG_SOURCE_API                                 0x8246
#define GL_DEBUG_SOURCE_APPLICATION                         0x824A
#define GL_DEBUG_SOURCE_OTHER                               0x824B
#define GL_DEBUG_SOURCE_SHADER_COMPILER                     0x8248
#define GL_DEBUG_SOURCE_THIRD_PARTY                         0x8249
#define GL_DEBUG_SOURCE_WINDOW_SYSTEM                       0x8247
#define GL_DEBUG_TYPE_DEPRECATED_BEHAVIOR                   0x824D
#define GL_DEBUG_TYPE_ERROR                                 0x824C
#define GL_DEBUG_TYPE_MARKER                                0x8268
#define GL_DEBUG_TYPE_OTHER                                 0x8251
#define GL_DEBUG_TYPE_PERFORMANCE                           0x8250
#define GL_DEBUG_TYPE_PORTABILITY                           0x824F
#define GL_DEBUG_TYPE_UNDEFINED_BEHAVIOR                    0x824E
#define GL_DEPTH_ATTACHMENT                                 0x8D00
#define GL_DEPTH_BUFFER_BIT                                 0x00000100
#define GL_DEPTH_COMPONENT                                  0x1902
#define GL_DEPTH_COMPONENT24                                0x81A6
#define GL_DEPTH_TEST                                       0x0B71
#define GL_DOUBLE                                           0x140A
#define GL_DRAW_FRAMEBUFFER                                 0x8CA9
#define GL_DYNAMIC_DRAW                                     0x88E8
#define GL_ELEMENT_ARRAY_BUFFER                             0x8893
#define GL_FALSE                                            0
#define GL_FLOAT                                            0x1406
#define GL_FRAGMENT_SHADER                                  0x8B30
#define GL_FRAMEBUFFER                                      0x8D40
#define GL_FRAMEBUFFER_COMPLETE                             0x8CD5
#define GL_HALF_FLOAT                                       0x140B
#define GL_INT                                              0x1404
#define GL_LESS                                             0x0201
#define GL_LINEAR                                           0x2601
#define GL_LINK_STATUS                                      0x8B82
#define GL_NEAREST                                          0x2600
#define GL_ONE                                              1
#define GL_ONE_MINUS_SRC_ALPHA                              0x0303
#define GL_R8                                               0x8229
#define GL_READ_FRAMEBUFFER                                 0x8CA8
#define GL_RED                                              0x1903
#define GL_RGBA                                             0x1908
#define GL_RGBA16F                                          0x881A
#define GL_RGBA8                                            0x8058
#define GL_RGBA8_SNORM                                      0x8F97
#define GL_SCISSOR_TEST                                     0x0C11
#define GL_SHORT                                            0x1402
#define GL_TEXTURE0                                         0x84C0
#define GL_TEXTURE_2D                                       0x0DE1
#define GL_TEXTURE_MAG_FILTER                               0x2800
#define GL_TEXTURE_MIN_FILTER                               0x2801
#define GL_TEXTURE_SWIZZLE_RGBA                             0x8E46
#define GL_TEXTURE_WRAP_S                                   0x2802
#define GL_TEXTURE_WRAP_T                                   0x2803
#define GL_TRIANGLES                                        0x0004
#define GL_TRIANGLE_STRIP                                   0x0005
#define GL_TRUE                                             1
#define GL_UNPACK_ALIGNMENT                                 0x0CF5
#define GL_UNSIGNED_BYTE                                    0x1401
#define GL_UNSIGNED_INT                                     0x1405
#define GL_UNSIGNED_SHORT                                   0x1403
#define GL_VERTEX_SHADER                                    0x8B31

typedef u32 GLenum;
typedef u8 GLboolean;
typedef u32 GLbitfield;
typedef i32 GLint;
typedef u32 GLuint;
typedef i32 GLsizei;
typedef f32 GLfloat;
typedef u8 GLchar;
typedef ptrdiff_t GLintptr;
typedef ptrdiff_t GLsizeiptr;
typedef void (*GLDEBUGPROC)(GLenum, GLenum, GLuint, GLenum, GLsizei, const GLchar *, const void *);

internal i32
rhi_gl_type(RHI_TYPE type)
{
  i32 result = 0;
  switch (type)
  {
    default:
    case RHI_TYPE_U8:  { result = GL_UNSIGNED_BYTE; }  break;
    case RHI_TYPE_U16: { result = GL_UNSIGNED_SHORT; } break;
    case RHI_TYPE_U32: { result = GL_UNSIGNED_INT; }   break;
    case RHI_TYPE_I32: { result = GL_INT; }            break;
    case RHI_TYPE_F32: { result = GL_FLOAT; }          break;
  }
  return result;
}

/////////////////////////////////////////////////
// NOTE(nic): OpenGL Function Loader

#define GL_PROCS(X) \
  X(glActiveTexture, RHIGLActiveTexture, void, (GLenum texture)) \
  X(glAttachShader, RHIGLAttachShader, void, (GLuint program, GLuint shader)) \
  X(glBindBuffer, RHIGLBindBuffer, void, (GLenum target, GLuint buffer)) \
  X(glBindFramebuffer, RHIGLBindFramebuffer, void, (GLenum target, GLuint framebuffer)) \
  X(glBindTexture, RHIGLBindTexture, void, (GLenum target, GLuint texture)) \
  X(glBindVertexArray, RHIGLBindVertexArray, void, (GLuint array)) \
  X(glBlendFunc, RHIGLBlendFunc, void, (GLenum sfactor, GLenum dfactor)) \
  X(glBlitFramebuffer, RHIGLBlitFramebuffer, void, (GLint srcX0, GLint srcY0, GLint srcX1, GLint srcY1, GLint dstX0, GLint dstY0, GLint dstX1, GLint dstY1, GLbitfield mask, GLenum filter)) \
  X(glBufferData, RHIGLBufferData, void, (GLenum target, GLsizeiptr size, const void *data, GLenum usage)) \
  X(glBufferSubData, RHIGLBufferSubData, void, (GLenum target, GLintptr offset, GLsizeiptr size, const void *data)) \
  X(glCheckFramebufferStatus, RHIGLCheckFramebufferStatus, GLenum, (GLenum target)) \
  X(glClear, RHIGLClear, void, (GLbitfield mask)) \
  X(glClearColor, RHIGLClearColor, void, (GLfloat red, GLfloat green, GLfloat blue, GLfloat alpha)) \
  X(glCompileShader, RHIGLCompileShader, void, (GLuint shader)) \
  X(glCreateProgram, RHIGLCreateProgram, GLuint, (void)) \
  X(glCreateShader, RHIGLCreateShader, GLuint, (GLenum type)) \
  X(glCullFace, RHIGLCullFace, void, (GLenum mode)) \
  X(glDebugMessageCallback, RHIGLDebugMessageCallback, void, (GLDEBUGPROC callback, const void *userParam)) \
  X(glDeleteProgram, RHIGLDeleteProgram, void, (GLuint program)) \
  X(glDeleteShader, RHIGLDeleteShader, void, (GLuint shader)) \
  X(glDeleteTextures, RHIGLDeleteTextures, void, (GLsizei n, const GLuint *textures)) \
  X(glDepthFunc, RHIGLDepthFunc, void, (GLenum func)) \
  X(glDisable, RHIGLDisable, void, (GLenum cap)) \
  X(glDrawArrays, RHIGLDrawArrays, void, (GLenum mode, GLint first, GLsizei count)) \
  X(glDrawArraysInstanced, RHIGLDrawArraysInstanced, void, (GLenum mode, GLint first, GLsizei count, GLsizei instancecount)) \
  X(glDrawBuffers, RHIGLDrawBuffers, void, (GLsizei n, const GLenum *bufs)) \
  X(glDrawElements, RHIGLDrawElements, void, (GLenum mode, GLsizei count, GLenum type, const void *indices)) \
  X(glDrawElementsInstanced, RHIGLDrawElementsInstanced, void, (GLenum mode, GLsizei count, GLenum type, const void *indices, GLsizei instancecount)) \
  X(glEnable, RHIGLEnable, void, (GLenum cap)) \
  X(glEnableVertexAttribArray, RHIGLEnableVertexAttribArray, void, (GLuint index)) \
  X(glFramebufferTexture2D, RHIGLFramebufferTexture2D, void, (GLenum target, GLenum attachment, GLenum textarget, GLuint texture, GLint level)) \
  X(glGenBuffers, RHIGLGenBuffers, void, (GLsizei n, GLuint *buffers)) \
  X(glGenFramebuffers, RHIGLGenFramebuffers, void, (GLsizei n, GLuint *framebuffers)) \
  X(glGenTextures, RHIGLGenTextures, void, (GLsizei n, GLuint *textures)) \
  X(glGenVertexArrays, RHIGLGenVertexArrays, void, (GLsizei n, GLuint *arrays)) \
  X(glGenerateMipmap, RHIGLGenerateMipmap, void, (GLenum target)) \
  X(glGetProgramInfoLog, RHIGLGetProgramInfoLog, void, (GLuint program, GLsizei bufSize, GLsizei *length, GLchar *infoLog)) \
  X(glGetProgramiv, RHIGLGetProgramiv, void, (GLuint program, GLenum pname, GLint *params)) \
  X(glGetShaderInfoLog, RHIGLGetShaderInfoLog, void, (GLuint shader, GLsizei bufSize, GLsizei *length, GLchar *infoLog)) \
  X(glGetShaderiv, RHIGLGetShaderiv, void, (GLuint shader, GLenum pname, GLint *params)) \
  X(glGetUniformLocation, RHIGLGetUniformLocation, GLint, (GLuint program, const GLchar *name)) \
  X(glLinkProgram, RHIGLLinkProgram, void, (GLuint program)) \
  X(glPixelStorei, RHIGLPixelStorei, void, (GLenum pname, GLint param)) \
  X(glScissor, RHIGLScissor, void, (GLint x, GLint y, GLsizei width, GLsizei height)) \
  X(glShaderSource, RHIGLShaderSource, void, (GLuint shader, GLsizei count, const GLchar *const *string, const GLint *length)) \
  X(glTexImage2D, RHIGLTexImage2D, void, (GLenum target, GLint level, GLint internalformat, GLsizei width, GLsizei height, GLint border, GLenum format, GLenum type, const void *pixels)) \
  X(glTexParameteri, RHIGLTexParameteri, void, (GLenum target, GLenum pname, GLint param)) \
  X(glTexParameteriv, RHIGLTexParameteriv, void, (GLenum target, GLenum pname, const GLint *params)) \
  X(glUniform1f, RHIGLUniform1f, void, (GLint location, GLfloat v0)) \
  X(glUniform1i, RHIGLUniform1i, void, (GLint location, GLint v0)) \
  X(glUniform1ui, RHIGLUniform1ui, void, (GLint location, GLuint v0)) \
  X(glUniform2f, RHIGLUniform2f, void, (GLint location, GLfloat v0, GLfloat v1)) \
  X(glUniform3f, RHIGLUniform3f, void, (GLint location, GLfloat v0, GLfloat v1, GLfloat v2)) \
  X(glUniform4f, RHIGLUniform4f, void, (GLint location, GLfloat v0, GLfloat v1, GLfloat v2, GLfloat v3)) \
  X(glUniformMatrix4fv, RHIGLUniformMatrix4fv, void, (GLint location, GLsizei count, GLboolean transpose, const GLfloat *value)) \
  X(glUseProgram, RHIGLUseProgram, void, (GLuint program)) \
  X(glVertexAttribDivisor, RHIGLVertexAttribDivisor, void, (GLuint index, GLuint divisor)) \
  X(glVertexAttribIPointer, RHIGLVertexAttribIPointer, void, (GLuint index, GLint size, GLenum type, GLsizei stride, const void *pointer)) \
  X(glVertexAttribPointer, RHIGLVertexAttribPointer, void, (GLuint index, GLint size, GLenum type, GLboolean normalized, GLsizei stride, const void *pointer)) \
  X(glViewport, RHIGLViewport, void, (GLint x, GLint y, GLsizei width, GLsizei height))

// NOTE(nic): global function pointers
#define X(name, type, ret, args) typedef ret (*type) args;
GL_PROCS(X)
#undef X
#define X(name, type, ret, args) type name;
GL_PROCS(X)
#undef X

internal void
rhi_opengl_load(void)
{
  Lib gl_lib = {0};
  typedef void *(*GLGetProcAddress)(char *);
#if defined(NB_WIN32)
  lib_open(&gl_lib, LIB_NOW, str_lit("opengl32.dll"));
  GLGetProcAddress get_proc_address = (GLGetProcAddress)lib_load(&gl_lib, "wglGetProcAddress");
#elif defined(NB_LINUX)
  String lnx_lib_names[] = {str_lit("libGL.so.1"), str_lit("libGL.so")};
  for (String *lib_name = lnx_lib_names;
       lib_name < lnx_lib_names + array_len(lnx_lib_names);
       lib_name++)
  {
    lib_open(&gl_lib, LIB_LAZY, *lib_name);
    if (gl_lib.lib)
    {
      break;
    }
  }
  GLGetProcAddress get_proc_address = (GLGetProcAddress)lib_load(&gl_lib, "glXGetProcAddress");
#endif
#define X(name, type, ret, args) \
  name = (type)get_proc_address(#name); \
  if (!name) { name = (type)lib_load(&gl_lib, #name); }
  GL_PROCS(X)
#undef X
}

/////////////////////////////////////////////////
// NOTE(nic): Framebuffer

internal Framebuffer *
rhi_default_framebuffer(void)
{
  return &rhi_state->default_framebuffer;
}

internal void
rhi_framebuffer_blit_rect(Framebuffer *dst, Framebuffer *src, Rect dst_rect, Rect src_rect)
{
  glBindFramebuffer(GL_DRAW_FRAMEBUFFER, dst->fbo);
  glBindFramebuffer(GL_READ_FRAMEBUFFER, src->fbo);
  glBlitFramebuffer((GLint)src_rect.x, (GLint)src_rect.y, (GLint)src_rect.z, (GLint)src_rect.w, 
                    (GLint)dst_rect.x, (GLint)dst_rect.y, (GLint)dst_rect.z, (GLint)dst_rect.w,  
                    GL_COLOR_BUFFER_BIT, GL_LINEAR);
}

internal void
rhi_framebuffer_config_start(Framebuffer *fb)
{
  if (fb->fbo == 0)
  {
    glGenFramebuffers(1, &fb->fbo);
  }
}

internal void
rhi_framebuffer_config_size(Framebuffer *fb, UVec2 size)
{
  if (mem_compare_struct(&fb->size, &size) != 0)
  {
    fb->resize = true;
    fb->size = size;
  }
}

internal void
rhi_framebuffer_config_color_desc(Framebuffer *fb, u64 slot, TextureDesc desc)
{
  fb->color_desc[slot] = desc;
  if (fb->color[slot] == 0)
  {
    glGenTextures(1, &fb->color[slot]);
  }
}

internal void
rhi_framebuffer_config_depth(Framebuffer *fb)
{
  if (fb->depth == 0)
  {
    glGenTextures(1, &fb->depth);
  }
}

internal void
rhi_framebuffer_config_end(Framebuffer *fb)
{
  assert(fb->fbo != 0);
  glBindFramebuffer(GL_FRAMEBUFFER, fb->fbo);
  // NOTE(nic): resize texture attachments
  for (u32 i = 0; i < array_len(fb->color); i++)
  {
    TextureDesc desc = fb->color_desc[i];
    if (fb->color[i] != 0 && fb->resize)
    {
      i32 format = 0;
      i32 pixel_type = 0;
      i32 internal_format = 0;
      switch (desc.format)
      {
        case RHI_TEXTURE_FORMAT_RGBA_U8:
        {
          format = GL_RGBA;
          pixel_type = GL_UNSIGNED_BYTE;
          internal_format = GL_RGBA8;
        } break;
        case RHI_TEXTURE_FORMAT_RGBA_F16:
        {
          format = GL_RGBA;
          pixel_type = GL_FLOAT;
          internal_format = GL_RGBA16F;
        } break;
      }
      // NOTE(nic): unnecessary delete on the first frame
      glDeleteTextures(1, &fb->color[i]);
      glGenTextures(1, &fb->color[i]);
      glBindTexture(GL_TEXTURE_2D, fb->color[i]);
      glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
      glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
      glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
      glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
      glTexImage2D(GL_TEXTURE_2D, 0, internal_format, fb->size.x, fb->size.y, 0, format, pixel_type, 0);
      glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0 + i, GL_TEXTURE_2D, fb->color[i], 0);
    }
  }
  if (fb->depth != 0 && fb->resize)
  {
    // NOTE(nic): unnecessary delete on the first frame
    glDeleteTextures(1, &fb->depth);
    glGenTextures(1, &fb->depth);
    glBindTexture(GL_TEXTURE_2D, fb->depth);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_DEPTH_COMPONENT24, fb->size.x, fb->size.y, 0, GL_DEPTH_COMPONENT, GL_UNSIGNED_INT, 0);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_TEXTURE_2D, fb->depth, 0);
  }
  // NOTE(nic): verify everything is bound correctly
  if (fb->resize)
  {
    assert(glCheckFramebufferStatus(GL_FRAMEBUFFER) == GL_FRAMEBUFFER_COMPLETE);
    fb->resize = false;
  }
  // NOTE(nic): make the framebuffer draw to the configured attachments
  u32 color_buffers = 0;
  u32 color[array_len(fb->color)];
  for (u32 i = 0; i < array_len(fb->color); i++)
  {
    if (fb->color[i])
    {
      color[color_buffers++] = GL_COLOR_ATTACHMENT0 + i;
    }
  }
  glDrawBuffers(color_buffers, color);
  glBindFramebuffer(GL_FRAMEBUFFER, 0);
  glBindTexture(GL_TEXTURE_2D, 0);
}

internal Rect
rhi_top_framebuffer_rect(void)
{
  Framebuffer *fb = rhi_top_framebuffer();
  return v4(0.0f,0.0f,(f32)fb->size.x,(f32)fb->size.y);
}

internal UVec2
rhi_top_framebuffer_size(void)
{
  Framebuffer *fb = rhi_top_framebuffer();
  return fb->size;
}

internal u32
rhi_top_framebuffer_color_texture(RHI_SLOT slot)
{
  Framebuffer *fb = rhi_top_framebuffer();
  return fb->color[slot];
}

/////////////////////////////////////////////////
// NOTE(nic): Vertex Buffer

internal void
rhi_vertex_buffer_config_start(VertexBuffer *vb)
{
  assert(vb->vao == 0);
  vb->arena = arena_allocate(MB(64));
  glGenVertexArrays(1, &vb->vao);
  glBindVertexArray(vb->vao);
  vb->primitive = GL_TRIANGLES;
}

internal void
rhi_vertex_buffer_config_attribute_vertex(VertexBuffer *vb, u32 vertex_stride, u32 index_stride)
{
  vb->divisor = 0;
  vb->vertex_stride = vertex_stride;
  vb->index_stride = index_stride;
  glGenBuffers(1, &vb->vbo);
  glGenBuffers(1, &vb->ebo);
  glBindBuffer(GL_ARRAY_BUFFER, vb->vbo);
  glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, vb->ebo);
  switch (index_stride)
  {
    case 0: default: {}break;
    case 1: { vb->index_type = GL_UNSIGNED_BYTE; }  break;
    case 2: { vb->index_type = GL_UNSIGNED_SHORT; } break;
    case 4: { vb->index_type = GL_UNSIGNED_INT; }   break;
  }
}

internal void
rhi_vertex_buffer_config_attribute_instance(VertexBuffer *vb, u32 instance_stride)
{
  vb->divisor = 1;
  vb->instance_stride = instance_stride;
  glGenBuffers(1, &vb->ibo);
  glBindBuffer(GL_ARRAY_BUFFER, vb->ibo);
}

internal void
rhi_vertex_buffer_config_attribute_f32(VertexBuffer *vb, RHI_SLOT slot, u32 count, RHI_TYPE type, u64 offset)
{
  i32 gl_type = rhi_gl_type(type);
  glEnableVertexAttribArray(slot);
  glVertexAttribDivisor(slot, vb->divisor);
  glVertexAttribPointer(slot, count, gl_type, GL_TRUE, vb->divisor ? vb->instance_stride : vb->vertex_stride, (void *)offset);
  vb->attributes[slot].count = count;
  vb->attributes[slot].type = gl_type;
  vb->attributes[slot].offset = (u32)offset;
  vb->attributes[slot].divisor = vb->divisor;
  vb->attributes[slot].integer = false;
  vb->instance_slots |= (1 << slot)*vb->divisor;
}

internal void
rhi_vertex_buffer_config_attribute_i32(VertexBuffer *vb, RHI_SLOT slot, u32 count, RHI_TYPE type, u64 offset)
{
  i32 gl_type = rhi_gl_type(type);
  glEnableVertexAttribArray(slot);
  glVertexAttribDivisor(slot, vb->divisor);
  glVertexAttribIPointer(slot, count, gl_type, vb->divisor ? vb->instance_stride : vb->vertex_stride, (void *)offset);
  vb->attributes[slot].count = count;
  vb->attributes[slot].type = gl_type;
  vb->attributes[slot].offset = (u32)offset;
  vb->attributes[slot].divisor = vb->divisor;
  vb->attributes[slot].integer = true;
  vb->instance_slots |= (1 << slot)*vb->divisor;
}

internal void
rhi_vertex_buffer_config_primitive(VertexBuffer *vb, RHI_PRIMITIVE primitive)
{
  switch (primitive)
  {
    case RHI_PRIMITIVE_TRIANGLE:
    {
      vb->primitive = GL_TRIANGLES;
    } break;
    case RHI_PRIMITIVE_TRIANGLE_STRIP:
    {
      vb->primitive = GL_TRIANGLE_STRIP;
    } break;
  }
}

internal void
rhi_vertex_buffer_config_size(VertexBuffer *vb, u32 vertices, u32 indices, u32 instances)
{
  vb->vertex_size = vertices * vb->vertex_stride;
  vb->index_size = indices * vb->index_stride;
  vb->instance_size = instances * vb->instance_stride;
}

internal void
rhi_vertex_buffer_config_end(VertexBuffer *vb)
{
  glBindVertexArray(0);
  glBindBuffer(GL_ARRAY_BUFFER, 0);
  glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
}

internal void
rhi_vertex_buffer_vertex_map(VertexBuffer *vb, void **vertex_ptr, void **index_ptr, u32 vertices, u32 indices)
{
  vb->vertices = vertices;
  vb->indices = indices;
  u32 vertex_size = vertices * vb->vertex_stride;
  u32 index_size = indices * vb->index_stride;
  vb->vertex_size = max(vb->vertex_size, vertex_size);
  vb->index_size = max(vb->index_size, index_size);

  arena_clear(&vb->arena);
  vb->vertex_map = arena_push(&vb->arena, vertex_size, vb->vertex_stride, false);
  vb->index_map = arena_push(&vb->arena, index_size, vb->index_stride, false);
  if (vertex_ptr)
  {
    *vertex_ptr = vb->vertex_map;
  }
  if (index_ptr)
  {
    *index_ptr = vb->index_map;
  }
}

internal void
rhi_vertex_buffer_instance_map(VertexBuffer *vb, void **instance_ptr, u32 instances)
{
  vb->instances = instances;
  u32 instance_size = instances * vb->instance_stride;
  vb->instance_size = max(vb->instance_size, instance_size);

  arena_clear(&vb->arena);
  vb->instance_map = arena_push(&vb->arena, instance_size, vb->instance_stride, false);
  *instance_ptr = vb->instance_map;
}

internal void
rhi_vertex_buffer_vertex_unmap(VertexBuffer *vb)
{
  // TODO(nic): is it fine to have a 0 sized buffer, or should it be skipped?
  glBindBuffer(GL_ARRAY_BUFFER, vb->vbo);
  glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, vb->ebo);
  // NOTE(nic): orphan the buffers (hopefully)
  glBufferData(GL_ARRAY_BUFFER, vb->vertex_size, 0, GL_DYNAMIC_DRAW);
  glBufferData(GL_ELEMENT_ARRAY_BUFFER, vb->index_size, 0, GL_DYNAMIC_DRAW);
  // NOTE(nic): write data into the buffer
  glBufferSubData(GL_ARRAY_BUFFER, 0, vb->vertices * vb->vertex_stride, vb->vertex_map);
  glBufferSubData(GL_ELEMENT_ARRAY_BUFFER, 0, vb->indices * vb->index_stride, vb->index_map);
  glBindBuffer(GL_ARRAY_BUFFER, 0);
  glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
}

internal void
rhi_vertex_buffer_instance_unmap(VertexBuffer *vb)
{
  glBindBuffer(GL_ARRAY_BUFFER, vb->ibo);
  // NOTE(nic): orphan the buffers (hopefully)
  glBufferData(GL_ARRAY_BUFFER, vb->instance_size, 0, GL_DYNAMIC_DRAW);
  // NOTE(nic): write data into the buffer
  glBufferSubData(GL_ARRAY_BUFFER, 0, vb->instances * vb->instance_stride, vb->instance_map);
  glBindBuffer(GL_ARRAY_BUFFER, 0);
}

internal void
rhi_vertex_buffer_render(VertexBuffer *vb)
{
  glBindVertexArray(vb->vao);
  glDrawArrays(vb->primitive, 0, vb->vertices);
  glBindVertexArray(0);
}

internal void
rhi_vertex_buffer_render_chunk(VertexBuffer *vb, RngU vertices)
{
  glBindVertexArray(vb->vao);
  glDrawArrays(vb->primitive, (u32)vertices.min, (u32)rngu_size(vertices));
  glBindVertexArray(0);
}

internal void
rhi_vertex_buffer_render_instances(VertexBuffer *vb)
{
  glBindVertexArray(vb->vao);
  glDrawArraysInstanced(vb->primitive, 0, vb->vertices, vb->instances);
  glBindVertexArray(0);
}

internal void
rhi_vertex_buffer_render_chunk_instances(VertexBuffer *vb, RngU vertices, RngU instances)
{
  glBindVertexArray(vb->vao);
  glBindBuffer(GL_ARRAY_BUFFER, vb->ibo);
  // NOTE(nic): manually offset the instance vertices
  for (u32 i = 0; i < RHI_SLOT_COUNT; i++)
  {
    u32 slot = i;
    if ((1 << slot) & vb->instance_slots)
    {
      Attribute *attr = vb->attributes + slot;
      glEnableVertexAttribArray(slot);
      glVertexAttribDivisor(slot, attr->divisor);
      u64 offset = attr->divisor * vb->instance_stride * instances.min + attr->offset;
      if (attr->integer)
      {
        glVertexAttribIPointer(slot, attr->count, attr->type, vb->instance_stride, (void *)offset);
      }
      if (!attr->integer)
      {
        glVertexAttribPointer(slot, attr->count, attr->type, GL_TRUE, vb->instance_stride, (void *)offset);
      }
    }
  }
  glDrawArraysInstanced(vb->primitive, (u32)vertices.min, (u32)rngu_size(vertices), (u32)rngu_size(instances));
  glBindVertexArray(0);
  glBindBuffer(GL_ARRAY_BUFFER, 0);
}

internal void
rhi_vertex_buffer_render_indexed(VertexBuffer *vb)
{
  glBindVertexArray(vb->vao);
  glDrawElements(vb->primitive, vb->indices, vb->index_type, (void *)0);
  glBindVertexArray(0);
}

internal void
rhi_vertex_buffer_render_indexed_chunk(VertexBuffer *vb, RngU indices)
{
  glBindVertexArray(vb->vao);
  glDrawElements(vb->primitive, (u32)rngu_size(indices), vb->index_type, (void *)(indices.min * vb->index_stride));
  glBindVertexArray(0);
}

internal void
rhi_vertex_buffer_render_indexed_instances(VertexBuffer *vb)
{
  glBindVertexArray(vb->vao);
  glDrawElementsInstanced(vb->primitive, vb->indices, vb->index_type, (void *)0, vb->instances);
  glBindVertexArray(0);
}

internal void
rhi_vertex_buffer_render_indexed_chunk_instances(VertexBuffer *vb, RngU indices, RngU instances)
{
  glBindVertexArray(vb->vao);
  glBindBuffer(GL_ARRAY_BUFFER, vb->ibo);
  // NOTE(nic): manually offset the instance vertices
  for (u32 i = 0; i < RHI_SLOT_COUNT; i++)
  {
    u32 slot = i;
    if ((1 << slot) & vb->instance_slots)
    {
      Attribute *attr = vb->attributes + slot;
      glEnableVertexAttribArray(slot);
      glVertexAttribDivisor(slot, attr->divisor);
      u64 offset = attr->divisor * vb->instance_stride * instances.min + attr->offset;
      if (attr->integer)
      {
        glVertexAttribIPointer(slot, attr->count, attr->type, vb->instance_stride, (void *)offset);
      }
      if (!attr->integer)
      {
        glVertexAttribPointer(slot, attr->count, attr->type, GL_TRUE, vb->instance_stride, (void *)offset);
      }
    }
  }
  glDrawElementsInstanced(vb->primitive, (u32)rngu_size(indices), vb->index_type, 
                          (void *)(indices.min * vb->index_stride), (u32)rngu_size(instances));
  glBindVertexArray(0);
  glBindBuffer(GL_ARRAY_BUFFER, 0);
}

/////////////////////////////////////////////////
// NOTE(nic): shaders

internal Shader
rhi_shader_compile(Arena *arena, String vert, String frag, StringList *error_list)
{
  Scratch scratch = scratch_start(arena);
  i32 error_log_size = KB(32);

  struct Shader
  {
    i32 kind;
    String source;
    char *ident;
    u32 id;
  } shaders[2] = {{GL_VERTEX_SHADER, vert, "@vert"}, {GL_FRAGMENT_SHADER, frag, "@frag"}};

  // NOTE(nic): compile vertex and fragment shader
  for (u64 i = 0; i < array_len(shaders); i++)
  {
    i32 success;
    shaders[i].id = glCreateShader(shaders[i].kind);
    glShaderSource(shaders[i].id, 1, (const GLchar **)&shaders[i].source.str, 0);
    glCompileShader(shaders[i].id);
    glGetShaderiv(shaders[i].id, GL_COMPILE_STATUS, &success);
    if (!success)
    {
      i32 error_size = 0;
      u8 *error_str = arena_push_bytes(scratch.arena, error_log_size);
      glGetShaderInfoLog(shaders[i].id, error_log_size, &error_size, (GLchar *)error_str);
      StringList error = str_split(scratch.arena, str(error_str, error_size), str_lit("\n"));
      for (StringNode *node = error.first;
           node;
           node = node->next)
      {
        str_list_push(arena, error_list, strf(scratch.arena, "%s%.*s", shaders[i].ident, str_varg(node->str)));
      }
      glDeleteShader(shaders[i].id);
      scratch_end(scratch);
      shaders[i].id = 0;
    }
  }

  Shader result = {0};
  // NOTE(nic): link vertex and fragment shader into program
  if (shaders[0].id && shaders[1].id)
  {
    i32 success;
    result.id = glCreateProgram();
    glAttachShader(result.id, shaders[0].id);
    glAttachShader(result.id, shaders[1].id);
    glLinkProgram(result.id);
    glGetProgramiv(result.id, GL_LINK_STATUS, &success);
    if (!success)
    {
      i32 error_size = 0;
      u8 *error_str = arena_push_bytes(scratch.arena, error_log_size);
      glGetProgramInfoLog(result.id, error_log_size, &error_size, (GLchar *)error_str);
      StringList error = str_split(scratch.arena, str(error_str, error_size), str_lit("\n"));
      for (StringNode *node = error.first;
           node;
           node = node->next)
      {
        str_list_push(arena, error_list, strf(scratch.arena, "@link%.*s", str_varg(node->str)));
      }
      glDeleteProgram(result.id);
      result.id = 0;
    }
  }
  scratch_end(scratch);
  return result;
}

internal i32
rhi_shader_uniform_location(Shader *shader, String uniform)
{
  Scratch scratch = scratch_start();
  String strc = strc_copy(scratch.arena, uniform);
  i32 location = glGetUniformLocation(shader->id, (GLchar *)strc.str);
  scratch_end(scratch);
  return location;
}

internal void
rhi_shader_start(Shader *shader)
{
  glUseProgram(shader->id);
}

internal void
rhi_shader_uniform_u32(Shader *shader, u32 v, String uniform)
{
  i32 location = rhi_shader_uniform_location(shader, uniform);
  glUniform1ui(location, v);
}

internal void
rhi_shader_uniform_i32(Shader *shader, i32 v, String uniform)
{
  i32 location = rhi_shader_uniform_location(shader, uniform);
  glUniform1i(location, v);
}

internal void
rhi_shader_uniform_f32(Shader *shader, f32 v, String uniform)
{
  i32 location = rhi_shader_uniform_location(shader, uniform);
  glUniform1f(location, v);
}

internal void
rhi_shader_uniform_v2(Shader *shader, Vec2 v, String uniform)
{
  i32 location = rhi_shader_uniform_location(shader, uniform);
  glUniform2f(location, v.x, v.y);
}

internal void
rhi_shader_uniform_v3(Shader *shader, Vec3 v, String uniform)
{
  i32 location = rhi_shader_uniform_location(shader, uniform);
  glUniform3f(location, v.x, v.y, v.z);
}

internal void
rhi_shader_uniform_v4(Shader *shader, Vec4 v, String uniform)
{
  i32 location = rhi_shader_uniform_location(shader, uniform);
  glUniform4f(location, v.x, v.y, v.z, v.w);
}

internal void
rhi_shader_uniform_m4(Shader *shader, Mat4 v, String uniform)
{
  i32 location = rhi_shader_uniform_location(shader, uniform);
  glUniformMatrix4fv(location, 1, false, (GLfloat *)&v);
}

internal void
rhi_shader_bind_texture(Shader *shader, RHI_SLOT slot, u32 texture, String sampler)
{
  rhi_shader_uniform_i32(shader, slot, sampler);
  glActiveTexture(GL_TEXTURE0 + slot);
  glBindTexture(GL_TEXTURE_2D, texture);
}

internal void
rhi_shader_render_fullscreen(Shader *shader)
{
  glDrawArrays(GL_TRIANGLES, 0, 3);
}

internal void
rhi_shader_end(Shader *shader)
{
  glActiveTexture(GL_TEXTURE0);
  glBindTexture(GL_TEXTURE_2D, 0);
  glUseProgram(0);
}

/////////////////////////////////////////////////
// NOTE(nic): Framebuffer Stack

internal Framebuffer *
rhi_top_framebuffer(void)
{
  Framebuffer *result = rhi_default_framebuffer();
  if (rhi_state->stack.top_framebuffer)
  {
    result = rhi_state->stack.top_framebuffer->framebuffer;
  }
  return result;
}

internal void
rhi_push_framebuffer(Framebuffer *fb)
{
  RHIStackNode *node = rhi_stack_node();
  sll_stack_push(&rhi_state->stack, top_framebuffer, next, node);
  node->framebuffer = fb;
  glBindFramebuffer(GL_FRAMEBUFFER, fb->fbo);
  rhi_push_viewport(v4(0.0f,0.0f,(f32)fb->size.x,(f32)fb->size.y));
  // NOTE(nic): clear the framebuffer
  Vec4 clear_color = rhi_top_clear_color();
  glClearColor(clear_color.r, clear_color.g, clear_color.b, clear_color.a);
  glClear(GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT);
}

internal void
rhi_push_framebuffer_no_clear(Framebuffer *fb)
{
  RHIStackNode *node = rhi_stack_node();
  sll_stack_push(&rhi_state->stack, top_framebuffer, next, node);
  node->framebuffer = fb;
  glBindFramebuffer(GL_FRAMEBUFFER, fb->fbo);
  rhi_push_viewport(v4(0.0f,0.0f,(f32)fb->size.x,(f32)fb->size.y));
}

internal void
rhi_pop_framebuffer(void)
{
  RHIStackNode *node = rhi_state->stack.top_framebuffer;
  if (node)
  {
    sll_stack_pop(rhi_state->stack.top_framebuffer, next);
    sll_stack_push(&rhi_state->stack, free, next, node);
  }
  // NOTE(nic): bind the new top framebuffer
  Framebuffer *fb = rhi_top_framebuffer();
  glBindFramebuffer(GL_FRAMEBUFFER, fb->fbo);
  rhi_pop_viewport();
}

/////////////////////////////////////////////////
// NOTE(nic): Viewport Stack

internal void
rhi_apply_viewport(Rect rect)
{
  Framebuffer *fb = rhi_top_framebuffer();
  i32 x0 = clamp((i32)floorf(rect.x), 0, (i32)fb->size.x);
  i32 y0 = clamp((i32)floorf(rect.y), 0, (i32)fb->size.y);
  i32 x1 = clamp((i32)floorf(rect.z), 0, (i32)fb->size.x);
  i32 y1 = clamp((i32)floorf(rect.w), 0, (i32)fb->size.y);
  glViewport(x0, y0, x1-x0, y1-y0);
}

/////////////////////////////////////////////////
// NOTE(nic): Scissor Stack

internal void
rhi_apply_scissor(Rect rect)
{
  Rect zero_rect = {0};
  if (mem_compare_struct(&rect, &zero_rect) != 0)
  {
    Framebuffer *fb = rhi_top_framebuffer();
    i32 x0 = clamp((i32)floorf(rect.x), 0, (i32)fb->size.x);
    i32 y0 = clamp((i32)floorf(rect.y), 0, (i32)fb->size.y);
    i32 x1 = clamp((i32)floorf(rect.z), 0, (i32)fb->size.x);
    i32 y1 = clamp((i32)floorf(rect.w), 0, (i32)fb->size.y);
    glEnable(GL_SCISSOR_TEST);
    glScissor(x0, y0, x1-x0, y1-y0);
  }
  else
  {
    glDisable(GL_SCISSOR_TEST);
  }
}

/////////////////////////////////////////////////
// NOTE(nic): Blend Stack

internal void
rhi_apply_blend(RHI_BLEND blend)
{
  if (blend == RHI_BLEND_COMPOSITE)
  {
    glEnable(GL_BLEND);
    glBlendFunc(GL_ONE, GL_ONE_MINUS_SRC_ALPHA);
  }
  if (blend == RHI_BLEND_ADDITIVE)
  {
    glEnable(GL_BLEND);
    glBlendFunc(GL_ONE, GL_ONE);
  }
  if (blend == RHI_BLEND_NULL)
  {
    glDisable(GL_BLEND);
  }
}

/////////////////////////////////////////////////
// NOTE(nic): Depth Stack

internal void
rhi_apply_depth(RHI_DEPTH depth)
{
  if (depth == RHI_DEPTH_LESS)
  {
    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LESS);
  }
  if (depth == RHI_DEPTH_NULL)
  {
    glDisable(GL_DEPTH_TEST);
  }
}

/////////////////////////////////////////////////
// NOTE(nic): Cull Stack

internal void
rhi_apply_cull(RHI_CULL cull)
{
  if (cull == RHI_CULL_BACK_FACE)
  {
    glEnable(GL_CULL_FACE);
    glCullFace(GL_BACK);
  }
  if (cull == RHI_CULL_NULL)
  {
    glDisable(GL_CULL_FACE);
  }
}

/////////////////////////////////////////////////
// NOTE(nic): Debugging

internal void
rhi_gl_debug_message_callback(GLenum source, GLenum type, GLuint id, GLenum severity, 
                              GLsizei length, const GLchar *message, const void *param)
{
  const char *src, *ty, *sev;
	switch (source)
	{
	  case GL_DEBUG_SOURCE_API:               src = "API";       break;
	  case GL_DEBUG_SOURCE_WINDOW_SYSTEM:     src = "WINDOW_SYSTEM";   break;
	  case GL_DEBUG_SOURCE_SHADER_COMPILER:   src = "SHADER_COMPILER"; break;
	  case GL_DEBUG_SOURCE_THIRD_PARTY:       src = "THIRD_PARTY";   break;
	  case GL_DEBUG_SOURCE_APPLICATION:       src = "APPLICATION";   break;
	  case GL_DEBUG_SOURCE_OTHER:             src = "OTHER";       break;
	  default:                                src = "<SOURCE>";    break;
	}
	switch (type)
	{
    case GL_DEBUG_TYPE_ERROR:               ty = "ERROR";         break;
    case GL_DEBUG_TYPE_DEPRECATED_BEHAVIOR: ty = "DEPRECATED_BEHAVIOR"; break;
    case GL_DEBUG_TYPE_UNDEFINED_BEHAVIOR:  ty = "UDEFINED_BEHAVIOR";   break;
    case GL_DEBUG_TYPE_PORTABILITY:         ty = "PORTABILITY";     break;
    case GL_DEBUG_TYPE_PERFORMANCE:         ty = "PERFORMANCE";     break;
    case GL_DEBUG_TYPE_OTHER:               ty = "OTHER";         break;
    case GL_DEBUG_TYPE_MARKER:              ty = "MARKER";        break;
    default:                                ty = "<TYPE>";        break;
	}
	switch (severity)
	{
    case GL_DEBUG_SEVERITY_HIGH:            sev = "HIGH";     break;
    case GL_DEBUG_SEVERITY_MEDIUM:          sev = "MEDIUM";     break;
    case GL_DEBUG_SEVERITY_LOW:             sev = "LOW";      break;
    case GL_DEBUG_SEVERITY_NOTIFICATION:    sev = "NOTIFICATION"; break;
    default:                                sev = "<SEVERITY>";   break;
	}
	printf("%d: GL %s %s (%s): %s\n", id, sev, ty, src, message);
}

internal void
rhi_debugging_enable(void)
{
  if (glDebugMessageCallback)
  {
    glEnable(GL_DEBUG_OUTPUT);
    glEnable(GL_DEBUG_OUTPUT_SYNCHRONOUS);
    glDebugMessageCallback(rhi_gl_debug_message_callback, 0);
  }
}

internal void
rhi_debugging_disable(void)
{
  if (glDebugMessageCallback)
  {
    glDisable(GL_DEBUG_OUTPUT);
    glDisable(GL_DEBUG_OUTPUT_SYNCHRONOUS);
  }
}
#endif // NB_OPENGL
#endif // NB_RHI_IMPLEMENTATION

#ifdef NB_UI_IMPLEMENTATION
/////////////////////////////////////////////////
// NOTE(nic): Global UI State

UIState *ui_state;
read_only UIBox ui_box_nil = {
  &ui_box_nil, 
  &ui_box_nil, 
  &ui_box_nil,
  &ui_box_nil,
  &ui_box_nil,
  &ui_box_nil,
  &ui_box_nil,
};

internal UIState
ui_state_allocate(void)
{
  UIState result = {0};
  result.box_table_size = 4096;
  result.arena = arena_allocate(GB(1));
  result.renderer_arena = arena_allocate(GB(1));
  result.frame_arenas[0] = arena_allocate(MB(64));
  result.frame_arenas[1] = arena_allocate(MB(64));
  result.stack.arena = arena_allocate(MB(64));
  result.box_table = arena_push_array(&result.arena, UIBoxCacheSlot, result.box_table_size);
  result.root = &ui_box_nil;
  result.build_frame = 1; // NOTE(nic): prevent 1st frame boxes from appearing like duplicates
  return result;
}

internal Arena *
ui_frame_arena(void)
{
  u64 index = ui_state->build_frame%array_len(ui_state->frame_arenas);
  return &ui_state->frame_arenas[index];
}

/////////////////////////////////////////////////
// NOTE(nic): UI Types

internal UISize
ui_size(UI_SIZE kind, f32 value, f32 strictness)
{
  UISize result = {0};
  result.kind = kind;
  result.value = value;
  result.strictness = strictness;
  return result;
}

/////////////////////////////////////////////////
// NOTE(nic): UI Key

internal UIKey
ui_key_nil(void)
{
  UIKey result = {0};
  return result;
}

internal b32
ui_key_match(UIKey a, UIKey b)
{
  return a.hash == b.hash;
}

internal b32
ui_key_is_nil(UIKey a)
{
  return ui_key_match(a, ui_key_nil());
}

internal UIKey
ui_key_from_str(String str)
{
  UIKey result = {0};
  result.hash = str_hash(str, 0);
  return result;
}

internal UIKey
ui_key_from_str_seeded(String str, u32 seed)
{
  UIKey result = {0};
  result.hash = str_hash(str, seed);
  return result;
}

internal UIKey
ui_key_from_parent(void)
{
  UIKey result = ui_key_nil();
  for (UIBox *p = ui_top_parent(); !ui_box_is_nil(p); p = p->parent)
  {
    if (!ui_key_is_nil(p->key))
    {
      result = p->key;
      break;
    }
  }
  return result;
}

/////////////////////////////////////////////////
// NOTE(nic): UI Box

internal b32
ui_box_is_nil(UIBox *box)
{
  return box == 0 || box == &ui_box_nil;
}

internal void
ui_box_draw_string(UIBox *box, String str)
{
  box->flags |= UI_BOX_DRAW_STRING;
  box->string = str_copy(ui_frame_arena(), str);
}

internal void
ui_box_draw_cursor(UIBox *box, u64 cursor, u64 mark)
{
  box->flags |= UI_BOX_DRAW_CURSOR;
  box->cursor = cursor;
  box->mark = mark;
}

internal void
ui_box_draw_fuzzy_match(UIBox *box, StringFuzzyMatchList fuzzy_match)
{
  box->flags |= UI_BOX_DRAW_FUZZY_MATCH;
  box->fuzzy_match = str_fuzzy_match_list_copy(ui_frame_arena(), fuzzy_match);
}

/////////////////////////////////////////////////
// NOTE(nic): UI Box Interaction

internal UISignal
ui_signal_from_box(UIBox *box)
{
  UISignal result = {0};
  if (ui_box_is_nil(box))
  {
    return result;
  }
  result.box = box;

  Vec4 rect = box->rect;
  for (WMEvent *event = ui_state->event_list->first; event; event = event->next)
  {
    b32 eat = false;
    b32 rect_contains_mouse = rect_contains(rect, event->mouse_position);

    // NOTE(nic): if nobody is active and the user clicked, then set active
    if ((box->flags & UI_BOX_CLICKABLE_MOUSE)
      && ui_key_match(ui_state->active_key, ui_key_nil())
      && event->kind == WM_EVENT_PRESS
      && event->key == WM_KEY_LEFT_MOUSE
      && rect_contains_mouse)
    {
      eat = true;
      ui_state->active_key = box->key;
      mem_copy_overlap_array(box->click_timestamp, box->click_timestamp + 1, array_len(box->click_timestamp)-1);
      box->click_timestamp[array_len(box->click_timestamp)-1] = event->timestamp;
    }

    // NOTE(nic): if active and the pointer released, then click
    if ((box->flags & UI_BOX_CLICKABLE_MOUSE)
      && ui_key_match(ui_state->active_key, box->key)
      && event->kind == WM_EVENT_RELEASE
      && event->key == WM_KEY_LEFT_MOUSE)
    {
      eat = true;
      ui_state->active_key = ui_key_nil();
      result.flags |= UI_SIGNAL_RELEASED;
      if (rect_contains_mouse)
      {
        b32 double_click = UI_SIGNAL_DOUBLE_CLICKED;
        mem_copy_overlap_array(box->click_timestamp, box->click_timestamp + 1, array_len(box->click_timestamp)-1);
        box->click_timestamp[array_len(box->click_timestamp)-1] = event->timestamp;
        for (u64 i = 0; i < array_len(box->click_timestamp); i++)
        {
          if (event->timestamp - box->click_timestamp[i] > ui_state->double_click_nanos)
          {
            double_click = 0;
          }
        }
        result.flags |= UI_SIGNAL_CLICKED_MOUSE|double_click;
      }
    }

    // NOTE(nic): if focus hot and keyboard return, then click
    if ((box->flags & UI_BOX_CLICKABLE_KEYBOARD)
        && (box->flags & UI_BOX_FOCUS_HOT)
        && event->kind == WM_EVENT_PRESS
        && event->key == WM_KEY_RETURN)
    {
      eat = true;
      result.flags |= UI_SIGNAL_CLICKED_KEYBOARD;
    }

    // NOTE(nic): if view scroll and pointer scrolls, move view offset
    if ((box->flags & UI_BOX_VIEW_SCROLL)
      && event->kind == WM_EVENT_SCROLL
      && rect_contains_mouse)
    {
      eat = true;
      if (box->flags & UI_BOX_VIEW_SCROLL_X)
      {
        box->view_offset_target.x -= event->scroll.x * ui_state->scroll_speed;
      }
      if (box->flags & UI_BOX_VIEW_SCROLL_Y)
      {
        box->view_offset_target.y -= event->scroll.y * ui_state->scroll_speed;
      }
    }

    if (eat)
    {
      wm_event_eat(ui_state->event_list, event);
    }
  }

  // NOTE(nic): clamp scroll
  if (box->flags & UI_BOX_VIEW_CLAMP)
  {
    if (box->flags & UI_BOX_VIEW_CLAMP_X)
    {
      f32 max_view_offset = box->view_bounds.x - box->fixed_size[UI_AXIS_X];
      box->view_offset_target.x = clamp(box->view_offset_target.x, 0, max_view_offset);
    }
    if (box->flags & UI_BOX_VIEW_CLAMP_Y)
    {
      f32 max_view_offset = box->view_bounds.y - box->fixed_size[UI_AXIS_Y];
      box->view_offset_target.y = clamp(box->view_offset_target.y, 0, max_view_offset);
    }
  }

  // NOTE(nic): if active, then always hot
  if (ui_key_match(ui_state->active_key, box->key))
  {
    ui_state->hot_key = box->key;
    result.flags |= UI_SIGNAL_PRESSED;
  }

  // NOTE(nic): if nobody is active or hot, then make hot on hover
  if ((box->flags & UI_BOX_CLICKABLE_MOUSE)
    && ui_key_match(ui_state->active_key, ui_key_nil())
    && ui_key_match(ui_state->hot_key, ui_key_nil())
    && rect_contains(rect, ui_state->mouse_position))
  {
    ui_state->hot_key = box->key;
  }

  // NOTE(nic): if hot, then this is the highest box and should be hovered
  if (ui_key_match(ui_state->hot_key, box->key))
  {
    result.flags |= UI_SIGNAL_HOVERED;
  }

  return result;
}

/////////////////////////////////////////////////
// NOTE(nic): Style Stacks

internal UIStackNode *
ui_stack_node(void)
{
  UIStackNode *result = ui_state->stack.free;
  if (result)
  {
    sll_stack_pop(ui_state->stack.free, next);
  }
  else 
  {
    result = arena_push_struct(&ui_state->stack.arena, UIStackNode);
  }
  mem_zero_struct(result);
  return result;
}

// NOTE(nic): internal void ui_top_<item>(<item>)
#define X(type, name, nil) \
internal type ui_top_##name(void) { \
  type result = nil; \
  if (ui_state->stack.top_##name) { \
    result = ui_state->stack.top_##name->name; \
  } \
  return result; \
}
UI_STACKS
#undef X

// NOTE(nic): internal void ui_push_<item>(<item>)
#define X(type, name, nil) \
internal void ui_push_##name(type name) { \
  UIStackNode *node = ui_stack_node(); \
  sll_stack_push(&ui_state->stack, top_##name, next, node); \
  node->name = name; \
}
UI_STACKS
#undef X

// NOTE(nic): internal void ui_push_next_<item>(<item>)
#define X(type, name, nil) \
internal void ui_push_next_##name(type name) { \
  ui_push_##name(name); \
  ui_state->stack.pop_##name = 1; \
}
UI_STACKS
#undef X

// NOTE(nic): internal void ui_pop_<item>()
#define X(type, name, nil) \
internal void ui_pop_##name(void) { \
  UIStackNode *node = ui_state->stack.top_##name; \
  if (node) { \
    sll_stack_pop(ui_state->stack.top_##name, next); \
    sll_stack_push(&ui_state->stack, free, next, node); \
  } \
}
UI_STACKS
#undef X

internal void
ui_autopop_stacks(void)
{
#define X(type, name, nil) \
  if (ui_state->stack.pop_##name) ui_pop_##name(); \
  ui_state->stack.pop_##name = 0;
  UI_STACKS
#undef X
}

internal void
ui_autopop_disable_flags(void)
{
  if (ui_state->stack.pop_disable_flags)
  {
    ui_pop_disable_flags();
  }
  ui_state->stack.pop_disable_flags = 0;
}

// NOTE(nic): custom implementations

internal u64
ui_top_disable_flags(void)
{
  u64 result = 0;
  for (UIStackNode *node = ui_state->stack.top_disable_flags;
       node;
       node = node->next)
  {
    result |= node->disable_flags;
  }
  return result;
}

internal void
ui_push_next_disable_flags(u64 disable_flags)
{
  ui_push_disable_flags(disable_flags);
  ui_state->stack.pop_disable_flags = 1;
}

internal void
ui_push_disable_flags(u64 disable_flags)
{
  UIStackNode *node = ui_stack_node();
  sll_stack_push(&ui_state->stack, top_disable_flags, next, node);
  node->disable_flags = disable_flags;
}

internal void
ui_pop_disable_flags(void)
{
  UIStackNode *node = ui_state->stack.top_disable_flags;
  if (node)
  {
    sll_stack_pop(ui_state->stack.top_disable_flags, next);
    sll_stack_push(&ui_state->stack, free, next, node);
  }
}

internal void
ui_push_next_fixed_position(Vec2 position)
{
  ui_push_next_fixed_x(position.x);
  ui_push_next_fixed_y(position.y);
}

internal void
ui_push_fixed_position(Vec2 position)
{
  ui_push_fixed_x(position.x);
  ui_push_fixed_y(position.y);
}

internal void
ui_pop_fixed_position(void)
{
  ui_pop_fixed_x();
  ui_pop_fixed_y();
}

internal void
ui_push_next_rect(Rect rect)
{
  Vec2 size = rect_size(rect);
  ui_push_next_fixed_x(rect.x);
  ui_push_next_fixed_y(rect.y);
  ui_push_next_fixed_width(size.x);
  ui_push_next_fixed_height(size.y);
}

internal void
ui_push_rect(Rect rect)
{
  Vec2 size = rect_size(rect);
  ui_push_fixed_x(rect.x);
  ui_push_fixed_y(rect.y);
  ui_push_fixed_width(size.x);
  ui_push_fixed_height(size.y);
}

internal void
ui_pop_rect(void)
{
  ui_pop_fixed_x();
  ui_pop_fixed_y();
  ui_pop_fixed_width();
  ui_pop_fixed_height();
}

internal void
ui_push_next_focus(UI_FOCUS focus)
{
  ui_push_next_focus_hot(focus);
  ui_push_next_focus_active(focus);
}

internal void
ui_push_focus(UI_FOCUS focus)
{
  ui_push_focus_hot(focus);
  ui_push_focus_active(focus);
}

internal void
ui_pop_focus()
{
  ui_pop_focus_hot();
  ui_pop_focus_active();
}

internal void
ui_push_row(void)
{
  ui_push_next_child_axis(UI_AXIS_X);
  UIBox *box = ui_build_box_from_key(0, ui_key_nil());
  ui_push_parent(box);
}

internal void
ui_pop_row(void)
{
  ui_pop_parent();
}

internal void
ui_push_column(void)
{
  ui_push_next_child_axis(UI_AXIS_Y);
  UIBox *box = ui_build_box_from_key(0, ui_key_nil());
  ui_push_parent(box);
}

internal void
ui_pop_column(void)
{
  ui_pop_parent();
}

internal void
ui_push_next_size(UI_AXIS axis, UISize size)
{
  if (axis == UI_AXIS_X) ui_push_next_width(size);
  if (axis == UI_AXIS_Y) ui_push_next_height(size);
}

internal b32
ui_is_focus_hot(void)
{
  b32 result = !!(ui_top_focus_hot() & UI_FOCUS_ON);
  for (UIStackNode *node = ui_state->stack.top_focus_hot;
       node;
       node = node->next)
  {
    if (node->focus_hot == UI_FOCUS_OFF)
    {
      result = false;
      break;
    }
  }
  return result;
}

internal b32
ui_is_focus_active(void)
{
  b32 result = !!(ui_top_focus_active() & UI_FOCUS_ON);
  for (UIStackNode *node = ui_state->stack.top_focus_active;
       node;
       node = node->next)
  {
    if (node->focus_active == UI_FOCUS_OFF)
    {
      result = false;
      break;
    }
  }
  return result;
}

/////////////////////////////////////////////////
// NOTE(nic): Core Widgets

internal void
ui_spacer(UISize size)
{
  UIBox *parent = ui_top_parent();
  ui_push_next_size(parent->child_axis, size);
  ui_build_box_from_key(0, ui_key_nil());
}

internal void
ui_label(String str)
{
  UIBox *box = ui_build_box_from_key(0, ui_key_nil());
  ui_box_draw_string(box, str);
}

internal void
ui_labelf(char *fmt, ...)
{
  Scratch scratch = scratch_start();
  va_list args;
  va_start(args, fmt);
  String str = strfv(scratch.arena, fmt, args);
  ui_label(str);
  va_end(args);
  scratch_end(scratch);
}

/////////////////////////////////////////////////
// NOTE(nic): Text Input

internal b32
ui_text_input_ascii_word_boundary(char c)
{
  return ascii_is_whitespace(c) || c == '_';
}

internal void
ui_text_input(u8 *edit_buffer, u64 edit_buffer_size, u64 *edit_size, u64 *cursor, u64 *mark)
{
  if (!ui_is_focus_active())
  {
    return;
  }

  Scratch scratch = scratch_start();
  for (WMEvent *event = ui_state->event_list->first; 
     event; 
     event = event->next)
  {
    if (event->kind == WM_EVENT_PRESS || event->kind == WM_EVENT_STRING)
    {
      String input_text = event->string;
      assert(input_text.size <= 1);

      // NOTE(nic): build up the input flags
      b32 delete = false;
      b32 word_scan = false;
      b32 keep_mark = false;
      b32 zero_delta_with_selection = false;
      b32 delta_picks_selection_side = false;
      b32 codepoint = input_text.size && input_text.str[0] >= 0x20 
                      && input_text.str[0] != 0x7f;
      i64 delta = 0;
      b32 eat = true;
      switch (event->key)
      {
        default: eat = false; break;
        case WM_KEY_LEFT:
        {
          delta_picks_selection_side = true;
          keep_mark = !!(event->modifiers & WM_MODIFIER_SHIFT);
          word_scan = !!(event->modifiers & WM_MODIFIER_CTRL);
          delta = -1;
          eat = true;
        } break;
        case WM_KEY_RIGHT:
        {
          delta_picks_selection_side = true;
          keep_mark = !!(event->modifiers & WM_MODIFIER_SHIFT);
          word_scan = !!(event->modifiers & WM_MODIFIER_CTRL);
          delta = 1;
          eat = true;
        } break;
        case WM_KEY_BACKSPACE:
        {
          zero_delta_with_selection = true;
          word_scan = !!(event->modifiers & WM_MODIFIER_CTRL);
          keep_mark = true;
          delete = true;
          delta = -1;
          eat = true;
        } break;
        case WM_KEY_DELETE:
        {
          zero_delta_with_selection = true;
          word_scan = !!(event->modifiers & WM_MODIFIER_CTRL);
          keep_mark = true;
          delete = true;
          delta = 1;
          eat = true;
        } break;
        case WM_KEY_HOME:
        {
          keep_mark = !!(event->modifiers & WM_MODIFIER_SHIFT);
          delta = -(i64)*edit_size;
          eat = true;
        } break;
        case WM_KEY_END:
        {
          keep_mark = !!(event->modifiers & WM_MODIFIER_SHIFT);
          delta = (i64)*edit_size;
          eat = true;
        } break;
      }
      if (codepoint)
      {
        eat = true;
        keep_mark = true;
      }
      if (eat)
      {
        wm_event_eat(ui_state->event_list, event);

        // NOTE(nic): build the text operation
        RngI range = {0};
        String replace = {0};
        i64 new_cursor = *cursor;
        i64 new_mark = *mark;
        i64 cdelta = delta;
        if (word_scan && *edit_size)
        {
          if (delta > 0)
          {
            u64 i = *cursor;
            while (i < *edit_size &&  ui_text_input_ascii_word_boundary(edit_buffer[i])) i++;
            while (i < *edit_size && !ui_text_input_ascii_word_boundary(edit_buffer[i])) i++;
            cdelta = i - *cursor;
          }
          else if (delta < 0)
          {
            i64 i = *cursor;
            while (i > 0 &&  ui_text_input_ascii_word_boundary(edit_buffer[i-1])) i--;
            while (i > 0 && !ui_text_input_ascii_word_boundary(edit_buffer[i-1])) i--;
            cdelta = i - (i64)*cursor;
          }
        }
        if ((*cursor != *mark) && zero_delta_with_selection)
        {
          cdelta = 0;
        }
        if ((*cursor != *mark) && delta_picks_selection_side && !keep_mark)
        {
          cdelta = 0;
          if (delta > 0)
          {
            new_cursor = max(*cursor, *mark);
          }
          else if (delta < 0)
          {
            new_cursor = min(*cursor, *mark);
          }
        }
        new_cursor += cdelta;
        new_cursor = clamp(new_cursor, 0, (i64)*edit_size);
        if (!keep_mark)
        {
          new_mark = new_cursor;
        }
        if (delete || codepoint)
        {
          range.min = min(new_cursor, new_mark);
          range.max = max(new_cursor, new_mark);
          new_cursor = new_mark = range.min;
        }
        if (codepoint)
        {
          replace = input_text;
          new_cursor = new_mark = range.min + (i64)replace.size;
        }

        // NOTE(nic): build the new string
        if (delete || replace.size)
        {
          u64 size = *edit_size + replace.size - (range.max - range.min);
          u8 *s = arena_push_bytes(scratch.arena, size);
          mem_copy_overlap(s, edit_buffer, range.min);
          mem_copy_overlap(s+range.min, replace.str, replace.size);
          mem_copy_overlap(s+range.min+replace.size, edit_buffer+range.max, *edit_size-range.max);
          mem_copy(edit_buffer, s, min(size, edit_buffer_size));
          *edit_size = size;
        }
        *cursor = new_cursor;
        *mark = new_mark;
      }
    }
  }
  scratch_end(scratch);
}

/////////////////////////////////////////////////
// NOTE(nic): Box Layout

internal UIBoxDf
ui_traverse_df_pre(UIBox *root, UIBox *box)
{
  UIBoxDf result = {0};
  result.next = &ui_box_nil;
  if (!ui_box_is_nil(box->first))
  {
    result.next = box->first;
  }
  else for (UIBox *b = box; !ui_box_is_nil(b); b = b->parent)
  {
    result.popped++;
    if (b == root)
    {
      break;
    }
    if (!ui_box_is_nil(b->next))
    {
      result.next = b->next;
      break;
    }
  }
  return result;
}

internal void
ui_layout_root(UIBox *root, UI_AXIS axis)
{
  Font *font = font_cached(str_lit("res/fira-code.ttf"));

  // NOTE(nic): standalone sizes
  for (UIBox *b = root; !ui_box_is_nil(b); b = ui_traverse_df_pre(root, b).next)
  {
    switch (b->size[axis].kind)
    {
      default: break;
      case UI_SIZE_PIXELS:
      {
        b->fixed_size[axis] = b->size[axis].value;
      } break;
      case UI_SIZE_TEXT_CONTENT:
      {
        f32 padding = b->size[axis].value;
        f32 text_size = 0.0f;
        if (axis == UI_AXIS_X) text_size = font_width(font, b->font_size, b->string);
        if (axis == UI_AXIS_Y) text_size = font_height(font, b->font_size);
        b->fixed_size[axis] = padding + text_size;
      } break;
    }
  }

  // NOTE(nic): pre-order upwards dependent
  for (UIBox *b = root; !ui_box_is_nil(b); b = ui_traverse_df_pre(root, b).next)
  {
    if (b->size[axis].kind == UI_SIZE_PARENT_PERCENT)
    {
      UIBox *fixed_parent = &ui_box_nil;
      for (UIBox *p = b->parent; !ui_box_is_nil(p); p = p->parent)
      {
        if ((p->flags & (UI_BOX_FIXED_WIDTH<<axis))
          || p->size[axis].kind == UI_SIZE_PIXELS
          || p->size[axis].kind == UI_SIZE_TEXT_CONTENT
          || p->size[axis].kind == UI_SIZE_PARENT_PERCENT)
        {
          fixed_parent = p;
          break;
        }
      }
      f32 size = fixed_parent->fixed_size[axis] * b->size[axis].value;
      b->fixed_size[axis] = size;
    }
  }

  // NOTE(nic): post-order downwards dependent
  UIBoxDf df = {0};
  for (UIBox *box = root; !ui_box_is_nil(box); box = df.next)
  {
    df = ui_traverse_df_pre(root, box);
    i32 popped = 0;
    for (UIBox *b = box; 
       !ui_box_is_nil(b) && popped <= df.popped; 
       b = b->parent, popped++)
    {
      if (b->size[axis].kind == UI_SIZE_CHILD_SUM)
      {
        f32 sum = 0.0f;
        for (UIBox *child = b->first; 
           !ui_box_is_nil(child); 
           child = child->next)
        {
          if (!(child->flags & (UI_BOX_FLOATING_X<<axis)))
          {
            if (b->child_axis == axis)
            {
              sum += child->fixed_size[axis];
            }
            else
            {
              sum = max(sum, child->fixed_size[axis]);
            }
          }
        }
        b->fixed_size[axis] = sum;
      }
    }
  }

  // NOTE(nic): pre-order solve violations
  for (UIBox *box = root; !ui_box_is_nil(box); box = ui_traverse_df_pre(root, box).next)
  {
    // NOTE(nic): clamp children sizes along non layout axis
    if (box->child_axis != axis && !(box->flags & (UI_BOX_VIEW_OVERFLOW_X<<axis)))
    {
      f32 allowed_size = box->fixed_size[axis];
      for (UIBox *child = box->first; !ui_box_is_nil(child); child = child->next)
      {
        if (!(child->flags & UI_BOX_FLOATING_X<<axis))
        {
          f32 size = child->fixed_size[axis];
          f32 violation = max(size - allowed_size, 0);
          child->fixed_size[axis] = size - violation;
        }
      }
    }

    // NOTE(nic): shrink children sizes along the layout axis by strictness
    if (box->child_axis == axis && !(box->flags & (UI_BOX_VIEW_OVERFLOW_X<<axis)))
    {
      f32 total_allowed_size = box->fixed_size[axis];
      f32 total_size_weighted = 0.0f;
      f32 total_size = 0.0f;
      for (UIBox *child = box->first; !ui_box_is_nil(child); child = child->next)
      {
        if (!(child->flags & UI_BOX_FLOATING_X<<axis))
        {
          f32 size = child->fixed_size[axis];
          total_size_weighted += size * (1.0f - child->size[axis].strictness);
          total_size += size;
        }
      }

      f32 violation = max(total_size - total_allowed_size, 0);
      if (violation > 0.0f && total_size_weighted > 0.0f)
      {
        // NOTE(nic): shrink all children by the same factor, weighted by strictness
        f32 violation_percent = clamp01(violation / total_size_weighted);
        for (UIBox *child = box->first; !ui_box_is_nil(child); child = child->next)
        {
          if (!(child->flags & UI_BOX_FLOATING_X<<axis))
          {
            f32 size = child->fixed_size[axis];
            f32 shrink_factor = size * (1.0f - child->size[axis].strictness);
            child->fixed_size[axis] -= shrink_factor * violation_percent;
          }
        }
      }
    }

    // NOTE(nic): fix upwards dependent
    if (box->flags & (UI_BOX_VIEW_OVERFLOW_X<<axis))
    {
      for (UIBox *child = box->first; !ui_box_is_nil(child); child = child->next)
      {
        if (child->size[axis].kind == UI_SIZE_PARENT_PERCENT)
        {
          child->fixed_size[axis] = box->fixed_size[axis] * child->size[axis].value;
        }
      }
    }
  }

  // NOTE(nic): pre-order compute fixed positions
  for (UIBox *b = root; !ui_box_is_nil(b); b = ui_traverse_df_pre(root, b).next)
  {
    f32 position = 0.0f;
    f32 view_bounds = 0.0f;
    for (UIBox *child = b->first; !ui_box_is_nil(child); child = child->next)
    {
      if (!(child->flags & UI_BOX_FLOATING_X<<axis))
      {
        child->fixed_position[axis] = position;
        if (b->child_axis == axis)
        {
          position += child->fixed_size[axis];
          view_bounds += child->fixed_size[axis];
        }
        else
        {
          view_bounds = max(view_bounds, child->fixed_size[axis]);
        }
      }
      child->rect.xy.v[axis] = b->rect.v[axis] + child->fixed_position[axis] - b->view_offset.v[axis];
      child->rect.zw.v[axis] = child->rect.xy.v[axis] + child->fixed_size[axis];
      child->rect = v4_floor(child->rect);
    }
    b->view_bounds.v[axis] = view_bounds;
  }
}

/////////////////////////////////////////////////
// NOTE(nic): Building Boxes

internal UIBox *
ui_box_from_key(UIKey key)
{
  UIBox *result = &ui_box_nil;
  if (!ui_key_is_nil(key))
  {
    u64 index = key.hash & (ui_state->box_table_size-1);
    for (UIBox *b = ui_state->box_table[index].first; 
       !ui_box_is_nil(b); 
       b = b->hash_next)
    {
      if (ui_key_match(b->key, key))
      {
        result = b;
        break;
      }
    }
  }
  return result;
}

internal UIBox *
ui_build_box_from_key(UI_BOX flags, UIKey key)
{
  UIBox *parent = ui_top_parent();
  UIBox *box = ui_box_from_key(key);
  b32 new_this_frame = ui_box_is_nil(box);
  b32 transient = ui_key_is_nil(key);

  // NOTE(nic): if this box was already declared, make it transient
  if (box->build_frame == ui_state->build_frame)
  {
    new_this_frame = transient = true;
    key = ui_key_nil();
  }

  // NOTE(nic): allocate a new box
  if (new_this_frame)
  {
    box = ui_state->box_free;
    if (!transient && box)
    {
      ui_state->box_free = box->next;
    }
    else
    {
      Arena *arena = transient ? ui_frame_arena() : &ui_state->arena;
      box = arena_push_struct(arena, UIBox);
    }
    mem_zero_struct(box);
  }

  // NOTE(nic): place the box into the cache
  if (new_this_frame && !transient)
  {
    u64 index = key.hash & (ui_state->box_table_size-1);
    UIBoxCacheSlot *node = ui_state->box_table + index;
    dllt_push_back(node, first, last, hash_next, hash_prev, box);
  }

  // NOTE(nic): zero frame state
  mem_zero(&box->size, sizeof(box->size));
  box->first = box->last = &ui_box_nil;
  box->next = box->prev = &ui_box_nil;

  // NOTE(nic): build tree links
  box->parent = parent;
  if (!ui_box_is_nil(parent))
  {
    if (ui_box_is_nil(parent->first))
    {
      assert(ui_box_is_nil(parent->last));
      parent->first = box;
      parent->last = box;
    }
    else
    {
      box->prev = parent->last;
      parent->last->next = box;
      parent->last = box;
    }
  }

  // NOTE(nic): fill out frame state
  box->key = key;
  box->flags = flags & ~ui_top_disable_flags();
  box->build_frame = ui_state->build_frame;
  box->text_color = ui_top_text_color();
  box->background_color = ui_top_background_color();
  box->border_color = ui_top_border_color();
  box->corner = ui_top_corner();
  box->border = ui_top_border();
  box->font_size = ui_top_font_size();
  box->child_axis = ui_top_child_axis();
  if (ui_state->stack.top_fixed_x)
  {
    box->fixed_position[UI_AXIS_X] = ui_top_fixed_x();
    box->flags |= UI_BOX_FLOATING_X;
  }
  if (ui_state->stack.top_fixed_y)
  {
    box->fixed_position[UI_AXIS_Y] = ui_top_fixed_y();
    box->flags |= UI_BOX_FLOATING_Y;
  }
  if (ui_state->stack.top_fixed_width)
  {
    box->fixed_size[UI_AXIS_X] = ui_top_fixed_width();
    box->flags |= UI_BOX_FIXED_WIDTH;
  }
  else
  {
    box->size[UI_AXIS_X] = ui_top_width();
  }
  if (ui_state->stack.top_fixed_height)
  {
    box->fixed_size[UI_AXIS_Y] = ui_top_fixed_height();
    box->flags |= UI_BOX_FIXED_HEIGHT;
  }
  else
  {
    box->size[UI_AXIS_Y] = ui_top_height();
  }
  if (ui_is_focus_hot())
  {
    box->flags |= UI_BOX_FOCUS_HOT;
  }
  if (ui_is_focus_active())
  {
    box->flags |= UI_BOX_FOCUS_ACTIVE;
  }
  ui_autopop_stacks();
  ui_autopop_disable_flags();

  return box;
}

internal UIBox *
ui_build_box_from_str(UI_BOX flags, String str)
{
  UIKey seed = ui_key_from_parent();
  UIKey key = ui_key_from_str_seeded(str, seed.hash);
  UIBox *box = ui_build_box_from_key(flags, key);
  if (flags & UI_BOX_DRAW_STRING)
  {
    ui_box_draw_string(box, str);
  }
  return box;
}

internal UIBox *
ui_build_box_from_strf(UI_BOX flags, char *fmt, ...)
{
  Scratch scratch = scratch_start();
  va_list args;
  va_start(args, fmt);
  String str = strfv(scratch.arena, fmt, args);
  UIBox *result = ui_build_box_from_str(flags, str);
  va_end(args);
  scratch_end(scratch);
  return result;
}

/////////////////////////////////////////////////
// NOTE(nic): Font

internal f32
font_height(Font *font, f32 font_size)
{
  return font_size / font->font_size * (font->ascent - font->descent + font->line_gap);
}

internal f32
font_width(Font *font, f32 font_size, String str)
{
  f32 xpos = 0.0f;
  f32 ypos = 0.0f;
  for (u64 i = 0; i < str.size; i++)
  {
    stbtt_aligned_quad quad;
    stbtt_GetPackedQuad(font->chars, (i32)font->atlas_size, (i32)font->atlas_size,
                        str.str[i] - FONT_FIRST_GLYPH, &xpos, &ypos, &quad, 0);
  }
  return font_size / font->font_size * xpos;
}

internal f32
font_widthf(Font *font, f32 font_size, char *fmt, ...)
{
  Scratch scratch = scratch_start();
  va_list args;
  va_start(args, fmt);
  String str = strfv(scratch.arena, fmt, args);
  f32 result = font_width(font, font_size, str);
  va_end(args);
  scratch_end(scratch);
  return result;
}

/////////////////////////////////////////////////
// NOTE(nic): Rendering

internal UIRectInstance *
ui_rect_instance(Rect src_rect, Rect dst_rect, Vec4 color, Vec4 corner, f32 border, f32 softness, u64 texture)
{
  UIRectInstance rect = {0};
  rect.src_rect = src_rect;
  rect.dst_rect = rect_pad(dst_rect, softness);
  rect.color[0] = color;
  rect.color[1] = color;
  rect.color[2] = color;
  rect.color[3] = color;
  rect.corner = corner;
  rect.border = border;
  rect.softness = softness;
  rect.texture = (f32)texture;
  UIRectGroup *group = ui_state->group_list.last;
  // NOTE(nic): allocate new group
  if (!group || group->instance_count == group->instance_capacity)
  {
    group = arena_push_struct_zero(&ui_state->renderer_arena, UIRectGroup);
    group->instances = arena_push_array(&ui_state->renderer_arena, UIRectInstance, 256);
    group->instance_capacity = 256;
    sllt_push_back(&ui_state->group_list, first, last, next, group);
  }
  // NOTE(nic): append rect instance to the active group
  UIRectInstance *instance = group->instances + group->instance_count++;
  ui_state->instance_count++;
  *instance = rect;
  return instance;
}

internal void
ui_text_instance(Font *font, f32 font_size, Vec2 point, Vec4 color, String str)
{
  f32 scale = font_size / font->font_size;
  f32 xstart = point.x;
  f32 ystart = point.y + font->ascent * scale;

  f32 xpos = 0.0f;
  f32 ypos = 0.0f;
  for (u64 i = 0; i < str.size; i++)
  {
    stbtt_aligned_quad quad;
    stbtt_GetPackedQuad(font->chars, (i32)font->atlas_size, (i32)font->atlas_size,
                        str.str[i] - FONT_FIRST_GLYPH, &xpos, &ypos, &quad, true);
    if (quad.x1 <= quad.x0 || quad.y1 <= quad.y0)
    {
      continue;
    }

    f32 x = xstart + (quad.x0 + 0.5f) * scale;
    f32 y = ystart + (quad.y0 + 0.5f) * scale;
    f32 z = xstart + (quad.x1 + 0.5f) * scale;
    f32 w = ystart + (quad.y1 + 0.5f) * scale;
    f32 size = (f32)font->atlas_size;

    ui_rect_instance(v4(quad.s0*size, quad.t0*size, quad.s1*size, quad.t1*size),
             v4(x, y, z, w), color, v4s(0), 0, 0, font->atlas_texture);
  }
}

internal void
ui_rect_batch(Vec4 scissor_rect, f32 opacity)
{
  u64 last_batch_rng_end = ui_state->batch_list.last ? ui_state->batch_list.last->instance_range.max : 0;
  u64 this_batch_rng_end = ui_state->instance_count;
  if (last_batch_rng_end != this_batch_rng_end)
  {
    UIRectBatch *batch = arena_push_struct_zero(&ui_state->renderer_arena, UIRectBatch);
    batch->instance_range = rngu(last_batch_rng_end, this_batch_rng_end);
    batch->scissor_rect = scissor_rect;
    batch->opacity = opacity;
    sllt_push_back(&ui_state->batch_list, first, last, next, batch);
  }
}

/////////////////////////////////////////////////
// NOTE(nic): Frame Update

internal void
ui_frame_start(WMEventList *event_list, f32 dt)
{
  ui_state->event_list = event_list;
  ui_state->scroll_speed = ui_top_font_size();
  ui_state->animation_rate = 1.0f - powf(2.0f, (-60.f * dt));
  ui_state->double_click_nanos = platform_info().double_click_nanos;
  ui_state->cursor_t = fractf(ui_state->cursor_t + dt);

  // NOTE(nic): grab the final mouse position and total delta
  mem_zero_struct(&ui_state->mouse_delta);
  for (WMEvent *event = event_list->first; event; event = event->next)
  {
    if (event->kind == WM_EVENT_MOUSE)
    {
      ui_state->mouse_delta = v2_add(ui_state->mouse_delta, event->mouse_delta);
      ui_state->mouse_position = event->mouse_position;
    }
    if (event->kind == WM_EVENT_LOST_FOCUS)
    {
      ui_state->active_key = ui_key_nil();
    }
  }

  // NOTE(nic): flush stale boxes from the cache
  for (UIBoxCacheSlot *slot = ui_state->box_table;
     slot < ui_state->box_table + ui_state->box_table_size;
     slot++)
  {
    for (UIBox *box_hash = slot->first;
       box_hash;
       box_hash = box_hash->hash_next)
    {
      if (box_hash->build_frame+1 < ui_state->build_frame)
      {
        dllt_remove(slot, first, last, hash_next, hash_prev, box_hash);
      }
    }
  }

  // NOTE(nic): if the active box was removed, clear the active key
  if (ui_box_from_key(ui_state->active_key) == &ui_box_nil
      || !(ui_box_from_key(ui_state->active_key)->flags & UI_BOX_CLICKABLE_MOUSE))
  {
    ui_state->active_key = ui_key_nil();
  }

  // NOTE(nic): create root box
  Rect root_rect = rhi_top_framebuffer_rect();
  ui_push_next_rect(root_rect);
  UIBox *root = ui_build_box_from_strf(0, "__ui_root");
  root->rect = root_rect;
  ui_state->root = root;
  ui_push_parent(root);
}

internal void
ui_frame_end(void)
{
  // NOTE(nic): layout root
  ui_pop_parent();
  ui_layout_root(ui_state->root, UI_AXIS_X);
  ui_layout_root(ui_state->root, UI_AXIS_Y);

  // NOTE(nic): animations
  for (UIBox *b = ui_state->root;
       !ui_box_is_nil(b);
       b = ui_traverse_df_pre(ui_state->root, b).next)
  {
    if (fabsf(b->view_offset_target.x - b->view_offset.x) <= 1.0f)
    {
      b->view_offset.x = b->view_offset_target.x;
    }
    if (fabsf(b->view_offset_target.y - b->view_offset.y) <= 1.0f)
    {
      b->view_offset.y = b->view_offset_target.y;
    }
    b->view_offset.x += ui_state->animation_rate * (b->view_offset_target.x - b->view_offset.x);
    b->view_offset.y += ui_state->animation_rate * (b->view_offset_target.y - b->view_offset.y);

    b->hot_t += ui_state->animation_rate * (ui_key_match(b->key, ui_state->hot_key) - b->hot_t);
    b->active_t += ui_state->animation_rate * (ui_key_match(b->key, ui_state->active_key) - b->active_t);
    b->focus_hot_t += ui_state->animation_rate * (!!(b->flags & UI_BOX_FOCUS_HOT) - b->focus_hot_t);
    b->focus_active_t += ui_state->animation_rate * (!!(b->flags & UI_BOX_FOCUS_ACTIVE) - b->focus_active_t);
  }

  // NOTE(nic): clear renderer frame state
  arena_clear(&ui_state->renderer_arena);
  ui_state->group_list.first = ui_state->group_list.last = 0;
  ui_state->batch_list.first = ui_state->batch_list.last = 0;
  ui_state->instance_count = 0;

  // NOTE(nic): collect box batches
  Framebuffer *top_framebuffer = rhi_top_framebuffer();
  Font *font = font_cached(str_lit("res/fira-code.ttf"));
  UIBoxDf df_pre = {0};
  for (UIBox *b = ui_state->root;
       !ui_box_is_nil(b);
       b = df_pre.next)
  {
    df_pre = ui_traverse_df_pre(ui_state->root, b);
    Vec4 focus_color = ui_state->focus_color;
    if (b->flags & UI_BOX_DRAW_DROP_SHADOW)
    {
      Vec4 tint = color_srgb(0,0,0,0.4f);
      ui_rect_instance(v4s(0), b->rect, tint, b->corner, 0, 4, 0);
    }
    if (b->flags & UI_BOX_DRAW_BACKGROUND)
    {
      ui_rect_instance(v4s(0), b->rect, b->background_color, b->corner, 0, 1, 0);
      if (b->flags & UI_BOX_DRAW_HOT)
      {
        Vec4 tint = color_srgb(1,1,1, b->hot_t*0.01f);
        ui_rect_instance(v4s(0), b->rect, tint, b->corner, 0, 1, 0);
      }
      if (b->flags & UI_BOX_DRAW_ACTIVE)
      {
        Vec4 light_tint = color_srgb(1,1,1, b->active_t*0.02f);
        Vec4 dark_tint = color_srgb(0,0,0, b->active_t*0.5f);
        UIRectInstance *instance = ui_rect_instance(v4s(0), b->rect, v4s(0), b->corner, 0, 1, 0);
        instance->color[0] = dark_tint;
        instance->color[2] = dark_tint;
        instance->color[1] = light_tint;
        instance->color[3] = light_tint;
      }
    }
    if (b->flags & UI_BOX_CLICKABLE)
    {
      Vec4 tint = color_srgb(focus_color.x, focus_color.y, focus_color.z, b->focus_hot_t*0.05f);
      ui_rect_instance(v4s(0), b->rect, tint, b->corner, 0, 1, 0);
    }
    if (b->flags & UI_BOX_DRAW_STRING)
    {
      Vec4 selection_color = ui_state->selection_color;
      selection_color.a = 0.2f;
      selection_color = alpha_premultiply(selection_color);
      f32 font_scale = b->font_size / font->font_size;
      f32 padding = b->size[UI_AXIS_X].value/2.0f;
      Vec2 position = {0};
      position.x = b->rect.xy.x + padding;
      position.y = b->rect.xy.y + b->fixed_size[UI_AXIS_Y]/2.0f + (font->descent - font->ascent)*font_scale/2.0f;
      if (b->flags & UI_BOX_DRAW_CURSOR)
      {
        // NOTE(nic): selection rect
        String cursor_string = str_substr(b->string, rngu(0,min(b->cursor, b->string.size)));
        String mark_string = str_substr(b->string, rngu(0,min(b->mark, b->string.size)));
        f32 cursor_position = font_width(font, b->font_size, cursor_string) + padding;
        f32 mark_position = font_width(font, b->font_size, mark_string) + padding;
        f32 start_position = min(cursor_position, mark_position);
        f32 end_position = max(cursor_position, mark_position);
        Rect selection_rect = b->rect;
        selection_rect.x = b->rect.x + start_position;
        selection_rect.z = b->rect.x + end_position;
        // TODO(nic): this is a common problem for all rect instances, a zero sized rect will 
        // grow by the softness and end up displayed
        if (rect_size(selection_rect).x > 0.001f)
        {
          ui_rect_instance(v4s(0), selection_rect, selection_color, v4s(2), 0, 1, 0);
        }
        if (b->flags & UI_BOX_FOCUS_ACTIVE)
        {
          // NOTE(nic): trail rect
          b->cursor_trail_target = cursor_position;
          b->cursor_trail += ui_state->animation_rate * (b->cursor_trail_target - b->cursor_trail);
          start_position = min(b->cursor_trail_target, b->cursor_trail);
          end_position = max(b->cursor_trail_target, b->cursor_trail);
          Rect trail_rect = b->rect;
          trail_rect.x = b->rect.x + start_position;
          trail_rect.z = b->rect.x + end_position;
          UIRectInstance *instance = ui_rect_instance(v4s(0), trail_rect, ui_state->cursor_color, v4s(2), 0, 1, 0);
          if (b->cursor_trail < cursor_position)
          {
            instance->color[0] = v4_mulf(instance->color[0], 0.0f);
            instance->color[1] = v4_mulf(instance->color[1], 0.0f);
          }
          else
          {
            instance->color[2] = v4_mulf(instance->color[2], 0.0f);
            instance->color[3] = v4_mulf(instance->color[3], 0.0f);
          }
          // NOTE(nic): cursor rect
          if (fabsf(b->cursor_trail_target - b->cursor_trail) > 1.0f)
          {
            ui_state->cursor_t = 0.0f;
          }
          Rect cursor_rect = b->rect;
          cursor_rect.x = b->rect.x + cursor_position;
          cursor_rect.z = cursor_rect.x + 1.0f;
          Vec4 cursor_color = v4_mulf(ui_state->cursor_color, sinf(ui_state->cursor_t*TAU)*0.5f+0.5f);
          ui_rect_instance(v4s(0), cursor_rect, cursor_color, v4s(0), 0, 0.25f, 0);
        }
      }
      if (b->flags & UI_BOX_DRAW_FUZZY_MATCH)
      {
        for (StringFuzzyMatch *match = b->fuzzy_match.first;
           match;
           match = match->next)
        {
          String start_string = str_substr(b->string, rngu(0,min(match->range.min, b->string.size)));
          String end_string = str_substr(b->string, rngu(0,min(match->range.max, b->string.size)));
          f32 start_position = font_width(font, b->font_size, start_string) + padding;
          f32 end_position = font_width(font, b->font_size, end_string) + padding;
          Rect match_rect = b->rect;
          match_rect.x = b->rect.x + start_position;
          match_rect.z = b->rect.x + end_position;
          ui_rect_instance(v4s(0), match_rect, selection_color, v4s(2), 0, 1, 0);
        }
      }
      ui_text_instance(font, b->font_size, position, b->text_color, b->string);
    }
    if (b->flags & UI_BOX_VIEW_CLIP)
    {
      Vec4 top_scissor = rhi_top_scissor();
      ui_rect_batch(top_scissor, 1);
      Vec4 rect_scissor_space = b->rect;
      rect_scissor_space.y = (f32)top_framebuffer->size.y - b->rect.w;
      rect_scissor_space.w = (f32)top_framebuffer->size.y - b->rect.y;
      top_scissor = rect_intersection(top_scissor, rect_scissor_space);
      rhi_push_scissor(top_scissor);
    }
    UIBox *p = b;
    for (; 0 < df_pre.popped--; p = p->parent)
    {
      if (p->flags & UI_BOX_DRAW_BORDER)
      {
        ui_rect_instance(v4s(0), p->rect, p->border_color, p->corner, p->border, 1, 0);
        if (p->flags & UI_BOX_DRAW_HOT)
        {
          Vec4 tint = color_srgb(1,1,1, p->hot_t*0.05f);
          ui_rect_instance(v4s(0), p->rect, tint, p->corner, p->border, 1, 0);
        }
      }
      if (p->flags & UI_BOX_CLICKABLE)
      {
        Vec4 tint = color_srgb(focus_color.x, focus_color.y, focus_color.z, p->focus_active_t);
        ui_rect_instance(v4s(0), p->rect, tint, p->corner, p->border, 1, 0);
      }
      if (p->flags & UI_BOX_VIEW_CLIP)
      {
        ui_rect_batch(rhi_top_scissor(), 1);
        rhi_pop_scissor();
      }
    }
  }
  ui_rect_batch(rhi_top_scissor(), 1);

  // NOTE(nic): allocate rect instance vertex buffer
  global VertexBuffer vb;
  if (vb.vao == 0)
  {
    rhi_vertex_buffer_config_start(&vb);
    rhi_vertex_buffer_config_attribute_instance(&vb, sizeof(UIRectInstance));
    rhi_vertex_buffer_config_attribute_f32(&vb, RHI_SLOT_0, 4, RHI_TYPE_F32, offsetof(UIRectInstance, dst_rect));
    rhi_vertex_buffer_config_attribute_f32(&vb, RHI_SLOT_1, 4, RHI_TYPE_F32, offsetof(UIRectInstance, src_rect));
    rhi_vertex_buffer_config_attribute_f32(&vb, RHI_SLOT_2, 4, RHI_TYPE_F32, offsetof(UIRectInstance, color[0]));
    rhi_vertex_buffer_config_attribute_f32(&vb, RHI_SLOT_3, 4, RHI_TYPE_F32, offsetof(UIRectInstance, color[1]));
    rhi_vertex_buffer_config_attribute_f32(&vb, RHI_SLOT_4, 4, RHI_TYPE_F32, offsetof(UIRectInstance, color[2]));
    rhi_vertex_buffer_config_attribute_f32(&vb, RHI_SLOT_5, 4, RHI_TYPE_F32, offsetof(UIRectInstance, color[3]));
    rhi_vertex_buffer_config_attribute_f32(&vb, RHI_SLOT_6, 4, RHI_TYPE_F32, offsetof(UIRectInstance, corner));
    rhi_vertex_buffer_config_attribute_f32(&vb, RHI_SLOT_7, 4, RHI_TYPE_F32, offsetof(UIRectInstance, border));
    rhi_vertex_buffer_config_primitive(&vb, RHI_PRIMITIVE_TRIANGLE_STRIP);
    rhi_vertex_buffer_config_size(&vb, 0, 0, 4096);
    rhi_vertex_buffer_config_end(&vb);
  }

  // NOTE(nic): map rect groups into gpu memory
  UIRectInstance *rect_ptr;
  rhi_vertex_buffer_instance_map(&vb, (void**)&rect_ptr, (u32)ui_state->instance_count);
  UIRectInstance *rect_group_ptr = rect_ptr;
  for (UIRectGroup *group = ui_state->group_list.first; 
       group; 
       rect_group_ptr += group->instance_count,
       group = group->next)
  {
    mem_copy_array(rect_group_ptr, group->instances, group->instance_count);
  }
  rhi_vertex_buffer_instance_unmap(&vb);

  // NOTE(nic): draw rect batches
  Shader *shader = shader_cached_startf("res/shaders/ui_box.glsl");
  rhi_shader_uniform_v2(shader, v2((f32)top_framebuffer->size.x, (f32)top_framebuffer->size.y), str_lit("u_viewport_size_px"));
  for (UIRectBatch *batch = ui_state->batch_list.first;
     batch;
     batch = batch->next)
  {
    rhi_shader_uniform_f32(shader, batch->opacity, str_lit("u_opacity"));
    rhi_scissor(batch->scissor_rect)
    {
      u64 instance_chunk_start = batch->instance_range.min;
      while (instance_chunk_start < batch->instance_range.max)
      {
        u32 texture = 0;
        u64 instance_chunk_end = instance_chunk_start;
        for (; instance_chunk_end < batch->instance_range.max; instance_chunk_end++)
        {
          u32 rect_texture = (u32)rect_ptr[instance_chunk_end].texture;
          if (rect_texture != 0)
          {
            if (texture == 0)
            {
              texture = rect_texture;
            }
            else if (texture != rect_texture)
            {
              break;
            }
          }
        }
        if (instance_chunk_start != instance_chunk_end)
        {
          RngU chunk_rng = rngu(instance_chunk_start, instance_chunk_end);
          rhi_shader_bind_texture(shader, RHI_SLOT_0, texture, str_lit("u_tex_color"));
          rhi_vertex_buffer_render_chunk_instances(&vb, rngu(0,4), chunk_rng);
          instance_chunk_start = instance_chunk_end;
        }
      }
    }
  }
  rhi_shader_end(shader);

  // NOTE(nic): end frame
  ui_state->hot_key = ui_key_nil();
  ui_state->build_frame++;
  arena_clear(ui_frame_arena());
}
#endif // NB_UI_IMPLEMENTATION

#ifdef NB_ASSETS_IMPLEMENTATION
internal String
asset_load_to_str_from_path(Arena *arena, String path)
{
  // TODO(nic): baking that is not compile time?
  return file_read_to_str_from_path(arena, path);
}

/////////////////////////////////////////////////
// NOTE(nic): Samples

internal Sample
sample_load_from_wav_str(Arena *arena, String file_data)
{
  Sample result = {0};

  String riff = file_data;
  String wave = str_pop_front(riff, 8);
  String chunks = str_pop_front(wave, 4);

  assert(str_starts_with(riff, str_lit("RIFF")));
  assert(str_starts_with(wave, str_lit("WAVE")));

  u64 format = 0;
  void *file_samples = 0;
  b32 format_came_first = false;
  while (chunks.size)
  {
    u32 chunk_size = *(u32*)str_pop_front(chunks, 4).str;
    // NOTE(nic): fmt must come first!
    if (str_starts_with(chunks, str_lit("fmt ")))
    {
      format_came_first = true;
      u16 *fmt_data_u16 = (u16*)(chunks.str + 8);
      u32 *fmt_data_u32 = (u32*)(chunks.str + 8);

      u16 fmt_code = fmt_data_u16[0];
      u16 channels = fmt_data_u16[1];
      u32 samples_per_sec = fmt_data_u32[1];
      u16 bits_per_sample = fmt_data_u16[7];

      result.sample_rate = samples_per_sec;
      result.channels = channels;

      if (bits_per_sample == 16) format = WAV_SAMPLE_FORMAT_I16;
      if (bits_per_sample == 32) format = WAV_SAMPLE_FORMAT_F32;

      assert((fmt_code == 1) || (fmt_code == 3));
      assert(samples_per_sec == 48000); // duh
    }
    if (str_starts_with(chunks, str_lit("data")))
    {
      assert(format_came_first, "invalid wave file\n");
      u64 bytes_per_sample = 1;
      switch (format)
      {
        case WAV_SAMPLE_FORMAT_I16: bytes_per_sample = 2; break;
        case WAV_SAMPLE_FORMAT_F32: bytes_per_sample = 4; break;
      }
      result.frames = chunk_size / bytes_per_sample / result.channels;
      file_samples = chunks.str + 8;
    }
    // NOTE(nic): pop chunk header and advance to the next chunk
    chunks = str_pop_front(chunks, 4); // id
    chunks = str_pop_front(chunks, 4); // chunk size
    chunks = str_pop_front(chunks, chunk_size);
  }

  assert(file_samples, "wave file has no data chunk\n");
  u64 sample_count = result.frames * result.channels;
  result.samples = arena_push_array_zero(arena, i16, sample_count);
  switch (format)
  {
    case WAV_SAMPLE_FORMAT_I16:
    {
      mem_copy_array(result.samples, file_samples, sample_count);
    } break;
    case WAV_SAMPLE_FORMAT_F32:
    {
      f32 *fs = file_samples;
      for (u64 i = 0; i < sample_count; i++)
      {
        result.samples[i] = (i16)(fs[i]*32767.0f);
      }
    } break;
  }

  return result;
}

internal Sample
sample_load_from_ogg_str(Arena *arena, String file_data)
{
  i16 *stb_samples;
  i32 channels, sample_rate;
  i32 size = stb_vorbis_decode_memory(file_data.str, (i32)file_data.size, &channels, &sample_rate, &stb_samples);
  assert(sample_rate == 48000);
  assert(size != -1);
  i32 sample_count = size * channels;
  // TODO(nic): override malloc with destination arena
  i16 *samples = arena_push_array(arena, i16, sample_count);
  mem_copy_array(samples, stb_samples, sample_count);
  free(stb_samples);
  Sample result = {0};
  result.sample_rate = sample_rate;
  result.channels = channels;
  result.frames = size;
  result.samples = samples;
  return result;
}

internal Sample
sample_load_from_path(Arena *arena, String path)
{
  Scratch scratch = scratch_start(arena);
  Sample result = {0};

  String file_data = asset_load_to_str_from_path(scratch.arena, path);
  if (file_data.size == 0)
  {
    printf("failed to read %.*s\n", str_varg(path));
    goto exit;
  }

  b32 is_wav = str_ends_with(path, str_lit(".wav"));
  b32 is_ogg = str_ends_with(path, str_lit(".ogg"));
  if (is_wav) result = sample_load_from_wav_str(arena, file_data);
  if (is_ogg) result = sample_load_from_ogg_str(arena, file_data);
  assert(is_wav ^ is_ogg);
exit:
  scratch_end(scratch);
  return result;
}

internal Sample *
sample_cached(String path)
{
  Asset *asset = asset_load_from_path(ASSET_SAMPLE, path);
  return &asset->sample;
}

/////////////////////////////////////////////////
// NOTE(nic): Textures

internal Texture
texture_load_from_str(String file_data)
{
  Texture result = {0};
  i32 width, height, c;
  stbi_uc *stbi_image_data = stbi_load_from_memory((stbi_uc *)file_data.str, (i32)file_data.size, &width, &height, &c, 4);
  if (stbi_image_data)
  {
    Scratch scratch = scratch_start();
    u8 *image_data = arena_push_bytes(scratch.arena, width*height*4);
    result.size.x = width;
    result.size.y = height;
    // TODO(nic): pull out into the rhi!!
    glGenTextures(1, &result.id); 
    glBindTexture(GL_TEXTURE_2D, result.id);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    for (i32 y = 0; y < height; y++)
    {
      mem_copy_array(image_data + y*width*4, stbi_image_data + (height-1-y)*width*4, width*4);
    }
    for (i32 i = 0; i < width*height*4; i += 4)
    {
      u16 r = (u16)image_data[i+0];
      u16 g = (u16)image_data[i+1];
      u16 b = (u16)image_data[i+2];
      u16 a = (u16)image_data[i+3];
      image_data[i+0] = (u8)((r*a)>>8);
      image_data[i+1] = (u8)((g*a)>>8);
      image_data[i+2] = (u8)((b*a)>>8);
      image_data[i+3] = (u8)a;
    }
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8_SNORM, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, image_data);
    glGenerateMipmap(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, 0);
    stbi_image_free(stbi_image_data);
    scratch_end(scratch);
  }
  return result;
}

internal Texture
texture_load_from_path(String path)
{
  Scratch scratch = scratch_start();
  Texture result = {0};

  String file_data = asset_load_to_str_from_path(scratch.arena, path);
  if (file_data.size == 0)
  {
    printf("failed to read %.*s\n", str_varg(path));
    goto exit;
  }

  result = texture_load_from_str(file_data);
exit:
  scratch_end(scratch);
  return result;
}

internal Texture *
texture_cached(String path)
{
  Asset *asset = asset_load_from_path(ASSET_TEXTURE, path);
  return &asset->texture;
}

/////////////////////////////////////////////////
// NOTE(nic): Fonts

internal Font
font_load_from_str(Arena *arena, String file_data)
{
  Scratch scratch = scratch_start(arena);
  Font result = {0};
  result.chars = arena_push_array(arena, stbtt_packedchar, FONT_GLYPH_COUNT);

  stbtt_fontinfo stb_font;
  i32 font_offset_for_index = stbtt_GetFontOffsetForIndex(file_data.str, 0);
  stbtt_InitFont(&stb_font, file_data.str, font_offset_for_index);

  // NOTE(nic): Pack the font into an atlas and upload to the gpu.
  f32 scale = 1.0f;
  f32 font_size = 22.0f*scale;
  stbtt_GetScaledFontVMetrics(file_data.str, 0, font_size, &result.ascent, &result.descent, &result.line_gap);
  u32 atlas_bitmap_size = (u32)(ceilf(sqrtf((f32)FONT_GLYPH_COUNT)) * font_size * 2.0f);
  u8 *atlas_bitmap_scratch = arena_push_bytes(scratch.arena, atlas_bitmap_size*atlas_bitmap_size);

  stbtt_pack_context ctx = {0};
  stbtt_PackBegin(&ctx, atlas_bitmap_scratch, atlas_bitmap_size, atlas_bitmap_size, 0, 1, NULL);
  stbtt_PackSetOversampling(&ctx, 2, 2);
  stbtt_PackFontRange(&ctx, file_data.str, 0, font_size, FONT_FIRST_GLYPH, FONT_GLYPH_COUNT, result.chars);
  stbtt_PackEnd(&ctx);

  u32 atlas_texture;
  glGenTextures(1, &atlas_texture);
  glBindTexture(GL_TEXTURE_2D, atlas_texture);
  glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_BORDER);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_BORDER);
  // NOTE(nic): swizzle bitmap coverage into all channels
  GLint rrrr[4] = { GL_RED, GL_RED, GL_RED, GL_RED };
  glTexParameteriv(GL_TEXTURE_2D, GL_TEXTURE_SWIZZLE_RGBA, rrrr);
  glTexImage2D(GL_TEXTURE_2D, 0, GL_R8, atlas_bitmap_size, atlas_bitmap_size, 0, 
         GL_RED, GL_UNSIGNED_BYTE, atlas_bitmap_scratch);
  glPixelStorei(GL_UNPACK_ALIGNMENT, 4); // NOTE(nic): default

  result.atlas_texture = atlas_texture;
  result.font_size = font_size;
  result.atlas_size = atlas_bitmap_size;

  scratch_end(scratch);
  return result;
}

internal Font
font_load_from_path(Arena *arena, String path)
{
  Scratch scratch = scratch_start(arena);
  Font result = {0};

  String file_data = asset_load_to_str_from_path(scratch.arena, path);
  if (file_data.size == 0)
  {
    printf("failed to read %.*s\n", str_varg(path));
    goto exit;
  }

  result = font_load_from_str(arena, file_data);
exit:
  scratch_end(scratch);
  return result;
}

internal Font *
font_cached(String path)
{
  Asset *asset = asset_load_from_path(ASSET_FONT, path);
  return &asset->font;
}

/////////////////////////////////////////////////
// NOTE(nic): Shaders

internal void
shader_append_include_paths(Arena *arena, StringList *include_list, String file_data)
{
  u64 include_index = 0;
  String pound_include = str_lit("#include");
  while ((include_index = str_find(file_data, pound_include, 0, 0)) < file_data.size)
  {
    file_data = str_pop_front(file_data, include_index + pound_include.size);
    u64 path_start = str_find_char_nth(file_data, '\"', 1, 0) + 1;
    u64 path_end = str_find_char_nth(file_data, '\"', 2, 0);
    String new_file_path = str_substr(file_data, rngu(path_start, path_end));
    str_list_push(arena, include_list, new_file_path);
    String new_file_data = asset_load_to_str_from_path(arena, new_file_path);
    shader_append_include_paths(arena, include_list, new_file_data);
    file_data = str_pop_front(file_data, path_end+1);
  }
}

internal void
shader_append_include_file(Arena *arena, StringList *src_list, StringList *file_path_list, String file_path)
{
  u64 include_index = 0;
  String pound_include = str_lit("#include");
  String file_data = asset_load_to_str_from_path(arena, file_path);
  if (file_data.size == 0)
  {
    printf("failed to load shader %.*s\n", str_varg(file_path));
  }
  u64 file_path_index = file_path_list->node_count;
  str_list_push(arena, file_path_list, file_path);
  str_list_push(arena, src_list, strf(arena, "#line __LINE__ %lu", file_path_index));
  while ((include_index = str_find(file_data, pound_include, 0, 0)) < file_data.size)
  {
    str_list_push(arena, src_list, str_substr(file_data, rngu(0, include_index)));
    file_data = str_pop_front(file_data, include_index + pound_include.size);
    u64 path_start = str_find_char_nth(file_data, '\"', 1, 0) + 1;
    u64 path_end = str_find_char_nth(file_data, '\"', 2, 0);
    String new_file_path = str_substr(file_data, rngu(path_start, path_end));
    b32 file_already_included = false;
    for (StringNode *node = file_path_list->first; node; node = node->next)
    {
      if (str_match(new_file_path, node->str))
      {
        file_already_included = true;
        break;
      }
    }
    // NOTE(nic): skip duplicate includes (if only c could do this!)
    if (!file_already_included)
    {
      shader_append_include_file(arena, src_list, file_path_list, new_file_path);
    }
    file_data = str_pop_front(file_data, path_end+1);
  }
  str_list_push(arena, src_list, strf(arena, "#line __LINE__ %lu", file_path_index));
  str_list_push(arena, src_list, file_data);
}

internal Shader
shader_load_from_path(String path)
{
  Scratch scratch = scratch_start();
  Shader result = {0};

  // NOTE(nic): preprocess shader source file
  StringList src_list = {0};
  StringList file_path_list = {0};
  shader_append_include_file(scratch.arena, &src_list, &file_path_list, path);
  String file_data = str_list_joinf(scratch.arena, &src_list, "\n");

  // NOTE(nic): split into vertex and fragment strings
  String version = str_lit("#version 330 core");
  String vert_ident = str_lit("@vert");
  String frag_ident = str_lit("@frag");
  u64 vert_start = str_find(file_data, vert_ident, 0, 0);
  u64 frag_start = str_find(file_data, frag_ident, 0, 0);
  u64 vert_end = (vert_start < frag_start) ? frag_start : file_data.size;
  u64 frag_end = (frag_start < vert_start) ? vert_start : file_data.size;

  if (vert_start == vert_end)
  {
    printf("missing @vert\n");
    goto exit;
  }
  if (frag_start == frag_end)
  {
    printf("missing @frag\n");
    goto exit;
  }

  String vert_src = str_substr(file_data, rngu(vert_start + vert_ident.size, vert_end));
  String frag_src = str_substr(file_data, rngu(frag_start + frag_ident.size, frag_end));

  // NOTE(nic): build vertex shader source string
  StringList vert_list = {0};
  str_list_push(scratch.arena, &vert_list, version);
  str_list_push(scratch.arena, &vert_list, vert_src);
  str_list_terminate(scratch.arena, &vert_list);
  String vert = str_list_joinf(scratch.arena, &vert_list, "\n");

  // NOTE(nic): build fragment shader source string
  StringList frag_list = {0};
  str_list_push(scratch.arena, &frag_list, version);
  str_list_push(scratch.arena, &frag_list, frag_src);
  str_list_terminate(scratch.arena, &frag_list);
  String frag = str_list_joinf(scratch.arena, &frag_list, "\n");

  StringList error_list = {0};
  result = rhi_shader_compile(scratch.arena, vert, frag, &error_list);

  // NOTE(nic): report compilation errors
  if (error_list.node_count)
  {
    vert_list = str_splitf(scratch.arena, vert, "\n");
    frag_list = str_splitf(scratch.arena, frag, "\n");
    StringArray src_file_name_array = str_array_from_list(scratch.arena, &file_path_list);
    for (StringNode *node = error_list.first; node; node = node->next)
    {
      // NOTE(nic): determine which shader source to use
      String error = node->str;
      mem_zero_struct(&src_list);
      struct ShaderSource
      {
        String ident;
        StringList src_list;
      } sources[3] = {{str_lit("@vert"), vert_list}, 
                      {str_lit("@frag"), frag_list}, 
                      {str_lit("@link")}};
      for (u64 i = 0; i < array_len(sources); i++)
      {
        if (str_starts_with(error, sources[i].ident))
        {
          error = str_pop_front(error, sources[i].ident.size);
          src_list = sources[i].src_list;
          break;
        }
      }
      // NOTE(nic): parse error location '<src_file_index>(<src_line_number>) : error C0000: <error>'
      u64 src_file_index = str_parse_u64(&error);
      error = str_pop_front(error, 1);
      u64 src_line_number = str_parse_u64(&error);
      error = str_pop_front(error, 17);
      String src_file_name = src_file_name_array.strings[src_file_index];
      printf("%.*s:%lu: %.*s\n", str_varg(src_file_name), src_line_number, str_varg(error));
      // NOTE(nic): find the corresponding line and report it
      u64 line_number = 0;
      for (StringNode *src_node = src_list.first;
           src_node;
           src_node = src_node->next)
      {
        if (str_starts_with(src_node->str, str_lit("#line")))
        {
          continue;
        }
        if (++line_number == src_line_number)
        {
          printf("%.*s\n", str_varg(src_node->str));
          break;
        }
      }
    }
  }

exit:
  scratch_end(scratch);
  return result;
}

internal Shader *
shader_cached(String path)
{
  Asset *asset = asset_load_from_path(ASSET_SHADER, path);
  return &asset->shader;
}

internal Shader *
shader_cached_start(String path)
{
  Shader *shader = shader_cached(path);
  rhi_shader_start(shader);
  return shader;
}

/////////////////////////////////////////////////
// NOTE(nic): Asset Cache

AssetCache *asset_cache;

internal AssetCache
asset_cache_allocate(void)
{
  AssetCache result = {0};
  result.table_size = 128;
  result.overflow_size = 128;

  u64 asset_count = result.table_size + result.overflow_size;
  result.memory = arena_allocate(GB(16));
  result.table = arena_push_array_zero(&result.memory, Asset, asset_count);
  return result;
}

internal Asset *
asset_load_from_path(ASSET flags, String path)
{
  u32 key = str_hash(path, 0);
  Asset *asset = asset_cache->table + (key & (asset_cache->table_size-1));
  while (asset->next && asset->key != key)
  {
    asset = asset->next;
  }
  b32 is_new_asset = false;
  if (asset->key != key)
  {
    is_new_asset = true;
    Asset *last_asset = asset;
    Asset *overflow = asset_cache->table + asset_cache->table_size;
    // NOTE(nic): asset is alive, so allocate a new one
    if (asset->flags)
    {
      last_asset = overflow + asset_cache->overflow_count++;
    }
    last_asset->key = key;
    last_asset->flags = flags;
    // NOTE(nic): a new asset was allocated above and needs to be appended
    // to the asset found by the walk
    if (last_asset != asset)
    {
      asset->next = last_asset;
      asset = last_asset;
    }
  }

  // NOTE(nic): reload the asset if any relevant files have changed since they were loaded
  Scratch scratch = scratch_start();
  StringList relevant_paths = {0};
  str_list_push(scratch.arena, &relevant_paths, path);
  if (flags & ASSET_SHADER)
  {
    String file_data = asset_load_to_str_from_path(scratch.arena, path);
    shader_append_include_paths(scratch.arena, &relevant_paths, file_data);
  }
  u64 latest_mod = asset->mod;
  for (StringNode *node = relevant_paths.first; node; node = node->next)
  {
    FileInfo info = file_info_from_path(node->str);
    latest_mod = max(latest_mod, info.mod);
  }
  // NOTE(nic): don't hot reload a new asset
  if (!is_new_asset)
  {
    if (latest_mod > asset->mod)
    {
      printf("hot reloaded %.*s\n", str_varg(path));
      asset->flags &= ~ASSET_LOADED;
    }
  }
  asset->mod = latest_mod;
  scratch_end(scratch);

  // NOTE(nic): load new asset
  if (!(asset->flags & ASSET_LOADED))
  {
    if (flags & ASSET_SAMPLE)
    {
      asset->sample = sample_load_from_path(&asset_cache->memory, path);
      asset->flags |= ASSET_LOADED;
    }
    if (flags & ASSET_TEXTURE)
    {
      asset->texture = texture_load_from_path(path);
      asset->flags |= ASSET_LOADED;
    }
    if (flags & ASSET_FONT)
    {
      asset->font = font_load_from_path(&asset_cache->memory, path);
      asset->flags |= ASSET_LOADED;
    }
    if (flags & ASSET_SHADER)
    {
      asset->shader = shader_load_from_path(path);
      asset->flags |= ASSET_LOADED;
    }
  }
  return asset;
}
#endif // NB_ASSETS_IMPLEMENTATION

#ifdef NB_PLATFORM_IMPLEMENTATION
/////////////////////////////////////////////////
// NOTE(nic): Time

internal f32
time_secs(u64 t)
{
  return (f32)((f64)t/(f64)1e9);
}

/////////////////////////////////////////////////
// NOTE(nic): Memory Operations

internal inline u32
next_power_of_two(u32 v)
{
  if (v == 0) return v;
  v--;
  v |= v >> 1;
  v |= v >> 2;
  v |= v >> 4;
  v |= v >> 8;
  v |= v >> 16;
  v++;
  return v;
}

internal inline void
mem_zero(void *ptr, u64 n)
{
  u8 *p = ptr;
  while (n--) *p++ = 0;
}

internal inline void
mem_copy(void *dst, void *src, u64 n)
{
  u8 *p = dst;
  u8 *q = src;
  while (n--) *p++ = *q++;
}

internal inline void
mem_copy_overlap(void *dst, void *src, u64 n)
{
  memmove(dst, src, n);
}

internal inline i32
mem_compare(void *a, void *b, u64 n)
{
  return memcmp(a, b, n);
}

internal inline void
mem_swap(void *a, void *b, u64 n)
{
  u8 *p = a;
  u8 *q = b;
  for (; n--; p++, q++)
  {
    u8 t = *p;
    *p = *q;
    *q = t;
  }
}

/////////////////////////////////////////////////
// NOTE(nic): Arena Allocator

internal Arena
arena_allocate_(u64 size, char *file, i32 line)
{
  Arena result = {0};
  result.size = align_size(size, platform_info().page_size);
  result.base = virtual_mem_reserve(result.size);
  assert(result.base, "failed to allocate arena with %lu bytes\n", result.size);
  result.allocated = true;
  result.file = file;
  result.line = line;
  return result;
}

internal void
arena_release(Arena *arena)
{
  virtual_mem_release(arena->base, arena->size);
}

internal u8 *
arena_push(Arena *arena, u64 bytes, u64 alignment, b32 zero)
{
  assert(arena->allocated, "tried to push to unallocated arena\ncreated in %s:%d\n", arena->file, arena->line);
  assert(arena->offset + bytes < arena->size, "arena overflow. size: %lu, offset: %lu, item: %lu\n"
         "created from %s:%d\n", arena->size, arena->offset, bytes, arena->file, arena->line);

  u64 offset = align_size(arena->offset, alignment);
  u8 *result = (u8*)arena->base + offset;
  if (zero)
  {
    mem_zero(result, bytes);
  }
  arena->offset = offset + bytes;
  return result;
}

internal void
arena_clear(Arena *arena)
{
  arena->offset = 0;
}

/////////////////////////////////////////////////
// NOTE(nic): Scratch Arenas

thread_local Arena thread_local_scratch[2];

internal void
scratch_allocate(u64 size)
{
  Arena *arena_ptr = thread_local_scratch;
  for (u64 i = 0; i < array_len(thread_local_scratch); i++, arena_ptr++)
  {
    if (!arena_ptr->allocated)
    {
      *arena_ptr = arena_allocate(size);
    }
  }
}

internal void
scratch_release(void)
{
  Arena *arena_ptr = thread_local_scratch;
  for (u64 i = 0; i < array_len(thread_local_scratch); i++, arena_ptr++)
  {
    if (arena_ptr->allocated)
    {
      arena_release(arena_ptr);
    }
  }
}

internal Scratch
scratch_start_(Arena **conflicts, u64 n)
{
  Scratch scratch = {0};
  Arena *arena = 0;
  Arena *arena_ptr = thread_local_scratch;
  for (u64 i = 0; i < array_len(thread_local_scratch); i++, arena_ptr++)
  {
    b32 conflict = false;
    Arena **conflict_ptr = conflicts;
    for (u64 j = 0; j < n; j++, conflict_ptr++)
    {
      if (arena_ptr == *conflict_ptr)
      {
        conflict = true;
        break;
      }
    }
    if (!conflict)
    {
      arena = arena_ptr;
      break;
    }
  }
  assert(arena, "ran out of scratch arenas!\n");
  assert(arena->allocated, "scratch arena is not allocated!\n");
  scratch.arena = arena;
  scratch.offset = scratch.arena->offset;
  return scratch;
}

internal void
scratch_end(Scratch scratch)
{
  scratch.arena->offset = scratch.offset;
}

/////////////////////////////////////////////////
// NOTE(nic): Ranges

internal inline RngU rngu(u64 min, u64 max)         { return (RngU){{min, max}}; }
internal inline u64 rngu_size(RngU rngu)            { return rngu.max - rngu.min; }
internal inline b32 rngu_contains(RngU rngu, u64 v) { return rngu.min <= v && v < rngu.max; }

internal inline RngI rngi(i64 min, i64 max)         { return (RngI){{min, max}}; }
internal inline i64 rngi_size(RngI rngi)            { return rngi.max - rngi.min; }
internal inline b32 rngi_contains(RngI rngi, i64 v) { return rngi.min <= v && v < rngi.max; }

/////////////////////////////////////////////////
// NOTE(nic): ASCII Characters

internal b32
ascii_is_whitespace(u8 c)
{
  return c == ' ' || c == '\n' || c == '\r' || c == '\t';
}

internal b32
ascii_is_lowercase(u8 c)
{
  return 'a' <= c && c <= 'z';
}

internal b32
ascii_is_uppercase(u8 c)
{
  return 'A' <= c && c <= 'Z';
}

internal b32
ascii_is_digit(u8 c)
{
  return '0' <= c && c <= '9';
}

internal u8
ascii_lowercase(u8 c)
{
  return ascii_is_uppercase(c) ? c | 0x20 : c;
}

internal u8
ascii_uppercase(u8 c)
{
  return ascii_is_lowercase(c) ? c & ~0x20 : c;
}

/////////////////////////////////////////////////
// NOTE(nic): String Constructors

internal String
str(u8 *str, u64 size)
{
  String result = {size, str};
  return result;
}

internal String
str_zero(void)
{
  String result = {0};
  return result;
}

internal u64
strc_size(char *str)
{
  char *end = str;
  for (; *end != 0; end++);
  return end - str;
}

internal String
strc(char *str)
{
  String result = {strc_size(str), (u8*)str};
  return result;
}

internal String
strfv(Arena *arena, char *fmt, va_list args)
{
  va_list args2;
  va_copy(args2, args);
  String result = {0};
  i32 size = vsnprintf(0, 0, fmt, args2) + 1;
  result.str = arena_push_bytes(arena, size);
  result.size = vsnprintf((char*)result.str, size, fmt, args);
  va_end(args2);
  return result;
}

internal String
strf(Arena *arena, char *fmt, ...)
{
  va_list args;
  va_start(args, fmt);
  String result = strfv(arena, fmt, args);
  va_end(args);
  return result;
}

internal String
str_copy_into(void *dst, String str)
{
  String result = {0};
  result.size = str.size;
  result.str = dst;
  mem_copy_array((u8 *)dst, str.str, str.size);
  return result;
}

internal String
str_copy(Arena *arena, String str)
{
  u8 *dst = arena_push_bytes(arena, str.size);
  return str_copy_into(dst, str);
}

internal String
strc_copy(Arena *arena, String str)
{
  u8 *dst = arena_push_bytes(arena, str.size + 1);
  String result = str_copy_into(dst, str);
  result.str[result.size] = 0;
  return result;
}

internal String
str_lowercase(Arena *arena, String str)
{
  String result = str_copy(arena, str);
  for (u64 i = 0; i < result.size; i++)
  {
    result.str[i] = ascii_lowercase(result.str[i]);
  }
  return result;
}

internal String
str_uppercase(Arena *arena, String str)
{
  String result = str_copy(arena, str);
  for (u64 i = 0; i < result.size; i++)
  {
    result.str[i] = ascii_uppercase(result.str[i]);
  }
  return result;
}

/////////////////////////////////////////////////
// NOTE(nic): String Views

internal String
str_pop_front(String str, u64 n)
{
  u64 delta = min(str.size, n);
  str.size -= delta;
  str.str += delta;
  return str;
}

internal String
str_pop_back(String str, u64 n)
{
  u64 delta = min(str.size, n);
  str.size -= delta;
  return str;
}

internal String
str_trim_front(String str)
{
  while (str.size && ascii_is_whitespace(str.str[0]))
  {
    str.size--;
    str.str++;
  }
  return str;
}

internal String
str_trim_back(String str)
{
  while (str.size && ascii_is_whitespace(str.str[str.size-1]))
  {
    str.size--;
  }
  return str;
}

internal String
str_trim(String str)
{
  str = str_trim_front(str);
  str = str_trim_back(str);
  return str;
}

/////////////////////////////////////////////////
// NOTE(nic): Substrings

internal b32
str_match(String a, String b)
{
  b32 result = false;
  if (a.size == b.size)
  {
    result = mem_compare(a.str, b.str, b.size) == 0;
  }
  return result;
}

internal b32
str_starts_with(String a, String b)
{
  a.size = min(a.size, b.size);
  return str_match(a, b);
}

internal b32
str_starts_with_char(String str, u8 c)
{
  return str.size && str.str[0] == c;
}

internal b32
str_ends_with(String a, String b)
{
  if (a.size < b.size) return false;
  a = str_pop_front(a, a.size - b.size);
  return str_match(a, b);
}

internal b32
str_ends_with_char(String str, u8 c)
{
  u64 size = str.size;
  return size && str.str[size-1] == c;
}

internal u64
str_find(String a, String b, u64 offset, STR_FIND flags)
{
  Scratch scratch = scratch_start();
  u64 clamped_offset = min(offset, a.size);
  u64 i = clamped_offset;
  a = str_pop_front(a, clamped_offset);
  if (flags & STR_FIND_CASE_INSENSITIVE)
  {
    a = str_lowercase(scratch.arena, a);
    b = str_lowercase(scratch.arena, b);
  }
  while (a.size && !str_starts_with(a, b))
  {
    a = str_pop_front(a, 1);
    i++;
  }
  scratch_end(scratch);
  return i;
}

internal u64
str_find_nth(String a, String b, u64 nth, STR_FIND flags)
{
  Scratch scratch = scratch_start();
  u64 i = 0;
  u64 n = 0;
  if (flags & STR_FIND_CASE_INSENSITIVE)
  {
    a = str_lowercase(scratch.arena, a);
    b = str_lowercase(scratch.arena, b);
  }
  while (a.size)
  {
    if (str_starts_with(a, b))
    {
      if (++n >= nth)
      {
        break;
      }
    }
    a = str_pop_front(a, 1);
    i++;
  }
  scratch_end(scratch);
  return i;
}

internal u64
str_find_char(String a, u8 b, STR_FIND flags)
{
  Scratch scratch = scratch_start();
  u64 i = 0;
  if (flags & STR_FIND_CASE_INSENSITIVE)
  {
    a = str_lowercase(scratch.arena, a);
    b = ascii_lowercase(b);
  }
  while (a.size && !str_starts_with_char(a, b))
  {
    a = str_pop_front(a, 1);
    i++;
  }
  scratch_end(scratch);
  return i;
}

internal u64
str_find_char_nth(String a, u8 b, u64 nth, STR_FIND flags)
{
  Scratch scratch = scratch_start();
  u64 i = 0;
  u64 n = 0;
  if (flags & STR_FIND_CASE_INSENSITIVE)
  {
    a = str_lowercase(scratch.arena, a);
    b = ascii_lowercase(b);
  }
  while (a.size)
  {
    if (str_starts_with_char(a, b))
    {
      if (++n >= nth)
      {
        break;
      }
    }
    a = str_pop_front(a, 1);
    i++;
  }
  scratch_end(scratch);
  return i;
}

internal String
str_substr(String str, RngU range)
{
  String result = {0};
  range.min = min(range.min, str.size);
  range.max = min(range.max, str.size);
  result.str = str.str + range.min;
  result.size = range.max - range.min;
  return result;
}

internal String
str_copy_substr(Arena *arena, String str, RngU range)
{
  String substr = str_substr(str, range);
  return str_copy(arena, substr);
}

internal String
strc_copy_substr(Arena *arena, String str, RngU range)
{
  String substr = str_substr(str, range);
  return strc_copy(arena, substr);
}

/////////////////////////////////////////////////
// NOTE(nic): String Hashing

internal u32
str_hash(String str, u32 seed)
{
  u8 *p = (u8*)str.str;
  u32 key = seed;
  u64 n = str.size;
  while (n--)
  {
    key += *p++;
    key += key << 10;
    key ^= key >> 6;
  }
  key += key << 3;
  key ^= key >> 11;
  key += key << 15;
  return key;
}

internal i32
str_cmp(String a, String b)
{
  i32 result = strncmp((char *)a.str, (char *)b.str, min(a.size, b.size));
  return result ? result : a.size == b.size;
}

/////////////////////////////////////////////////
// NOTE(nic): String Parsing

internal u64
str_parse_u64(String *str)
{
  u64 accum = 0;
  while (str->size && ascii_is_digit(str->str[0]))
  {
    accum *= 10;
    accum += (u64)str->str[0] - (u64)'0';
    *str = str_pop_front(*str, 1);
  }
  return accum;
}

internal f32
ipow10(i32 exp)
{
  f32 r = 1.0f;
  f32 b = (exp<0) ? 0.1f : 10.0f;
  u32 n = (exp<0) ? -(u32)exp : (u32)exp;
  while (n)
  {
    if (n & 1) r *= b;
    b *= b;
    n >>= 1;
  }
  return r;
}

internal f32
str_parse_f32(String *str)
{
  f32 sign = 1.0f;
  if (str_starts_with_char(*str, '-'))
  {
    sign = -1.0f;
    *str = str_pop_front(*str, 1);
  }

  u32 i = (u32)str_parse_u64(str);
  u32 f = 0;
  u32 fn = 0;
  if (str_starts_with_char(*str, '.'))
  {
    *str = str_pop_front(*str, 1);
    u8 *start = str->str;
    f = (u32)str_parse_u64(str);
    fn = (u32)(str->str - start);
  }

  f32 base = (f32)i + (f32)f/ipow10(fn);
  if (str_starts_with_char(*str, 'e') || str_starts_with_char(*str, 'E'))
  {
    *str = str_pop_front(*str, 1);
    b32 div_exp = false;

    if (str_starts_with_char(*str, '+') || str_starts_with_char(*str, '-'))
    {
      div_exp = str_starts_with_char(*str, '-');
      *str = str_pop_front(*str, 1);
    }

    while (str_starts_with_char(*str, '0'))
    {
      *str = str_pop_front(*str, 1);
    }
    u32 exp = (u32)str_parse_u64(str);

    if (div_exp)
    {
      base /= ipow10(exp);
    }
    else
    {
      base *= ipow10(exp);
    }
  }

  return sign * base;
}

/////////////////////////////////////////////////
// NOTE(nic): String List

internal void
str_list_push_node_back(StringList *list, StringNode *node)
{
  sllt_push_back(list, first, last, next, node);
  list->node_count++;
  list->str_size += node->str.size;
}

internal void
str_list_push_node_front(StringList *list, StringNode *node)
{
  sllt_push_front(list, first, last, next, node);
  list->node_count++;
  list->str_size += node->str.size;
}

internal void
str_list_push(Arena *arena, StringList *list, String str)
{
  StringNode *node = arena_push_struct(arena, StringNode);
  node->str = str;
  str_list_push_node_back(list, node);
}

internal void
str_list_pushf(Arena *arena, StringList *list, char *fmt, ...)
{
  va_list args;
  va_start(args, fmt);
  String str = strfv(arena, fmt, args);
  str_list_push(arena, list, str);
  va_end(args);
}

internal void
str_list_push_front(Arena *arena, StringList *list, String str)
{
  StringNode *node = arena_push_struct(arena, StringNode);
  node->str = str;
  str_list_push_node_front(list, node);
}

internal void
str_list_push_frontf(Arena *arena, StringList *list, char *fmt, ...)
{
  va_list args;
  va_start(args, fmt);
  String str = strfv(arena, fmt, args);
  str_list_push_front(arena, list, str);
  va_end(args);
}

internal void
str_list_terminate(Arena *arena, StringList *list)
{
  str_list_push(arena, list, str_lit("\0"));
}

internal String
str_list_join(Arena *arena, StringList *list, String seperator)
{
  String result = {0};
  if (list->node_count == 0)
  {
    return result;
  }
  result.size = list->str_size + (list->node_count - 1) * seperator.size;
  result.str = arena_push_bytes(arena, result.size);
  u8 *ptr = result.str;
  for (StringNode *node = list->first; node; node = node->next)
  {
    str_copy_into(ptr, node->str);
    ptr += node->str.size;
    if (node->next)
    {
      str_copy_into(ptr, seperator);
      ptr += seperator.size;
    }
  }
  return result;
}

internal String
str_list_joinf(Arena *arena, StringList *list, char *fmt, ...)
{
  va_list args;
  va_start(args, fmt);
  String str = strfv(arena, fmt, args);
  String result = str_list_join(arena, list, str);
  va_end(args);
  return result;
}

internal StringList
str_split(Arena *arena, String str, String seperator)
{
  StringList result = {0};
  u64 index = 0;
  while ((index = str_find(str, seperator, 0, 0)) < str.size)
  {
    str_list_push(arena, &result, str_substr(str, rngu(0, index)));
    str = str_pop_front(str, index + seperator.size);
  }
  if (str.size)
  {
    str_list_push(arena, &result, str);
  }
  return result;
}

internal StringList
str_splitf(Arena *arena, String str, char *fmt, ...)
{
  Scratch scratch = scratch_start(arena);
  va_list args;
  va_start(args, fmt);
  String seperator = strfv(scratch.arena, fmt, args);
  StringList result = str_split(arena, str, seperator);
  va_end(args);
  scratch_end(scratch);
  return result;
}

/////////////////////////////////////////////////
// NOTE(nic): String Array

internal StringArray
str_array_from_list(Arena *arena, StringList *list)
{
  StringArray result = {0};
  result.count = list->node_count;
  result.strings = arena_push_array(arena, String, list->node_count);
  u64 string_index = 0;
  for (StringNode *node = list->first;
       node;
       node = node->next,
       string_index++)
  {
    result.strings[string_index] = node->str;
  }
  return result;
}

/////////////////////////////////////////////////
// NOTE(nic): String Fuzzy Match

internal void
str_fuzzy_match_list_push_node_back(StringFuzzyMatchList *list, StringFuzzyMatch *node)
{
  sllt_push_back(list, first, last, next, node);
  list->match_count++;
}

internal void
str_fuzzy_match_list_push(Arena *arena, StringFuzzyMatchList *list, RngU range)
{
  StringFuzzyMatch *node = arena_push_struct(arena, StringFuzzyMatch);
  node->range = range;
  str_fuzzy_match_list_push_node_back(list, node);
}

internal StringFuzzyMatchList
str_fuzzy_match(Arena *arena, String haystack, String needle)
{
  Scratch scratch = scratch_start(arena);
  StringFuzzyMatchList result = {0};
  StringList needle_list = str_splitf(scratch.arena, needle, " ");
  for (StringNode *node = needle_list.first;
     node;
     node = node->next)
  {
    if (node->str.size == 0)
    {
      continue;
    }
    u64 index = 0;
    u64 offset = 0;
    while ((index = str_find(haystack, node->str, offset, STR_FIND_CASE_INSENSITIVE)) < haystack.size)
    {
      offset += index + node->str.size;
      b32 already_in_range = false;
      for (StringFuzzyMatch *match = result.first;
         match;
         match = match->next)
      {
        if (match->range.min <= index && index < match->range.max)
        {
          already_in_range = true;
          break;
        }
      }
      if (!already_in_range)
      {
        str_fuzzy_match_list_push(arena, &result, rngu(index, index + node->str.size));
        break;
      }
    }
    result.needles_searched++;
  }
  scratch_end(scratch);
  return result;
}

internal StringFuzzyMatchList
str_fuzzy_match_list_copy(Arena *arena, StringFuzzyMatchList list)
{
  StringFuzzyMatchList result = {0};
  result.needles_searched = list.needles_searched;
  for (StringFuzzyMatch *match = list.first;
     match;
     match = match->next)
  {
    str_fuzzy_match_list_push(arena, &result, match->range);
  }
  return result;
}

/////////////////////////////////////////////////
// NOTE(nic): Dynamic Library

internal void
lib_openf(Lib *lib, LIB flags, char *fmt, ...)
{
  Scratch scratch = scratch_start();
  va_list args;
  va_start(args, fmt);
  String str = strfv(scratch.arena, fmt, args);
  lib_open(lib, flags, str);
  va_end(args);
  scratch_end(scratch);
}

/////////////////////////////////////////////////
// NOTE(nic): Files

internal b32
file_is_nil(File file)
{
  File zero = {0};
  return mem_compare_struct(&file, &zero) == 0;
}

internal File
file_openf(FILE_OPEN flags, char *fmt, ...)
{
  Scratch scratch = scratch_start();
  va_list args;
  va_start(args, fmt);
  String path = strfv(scratch.arena, fmt, args);
  File result = file_open(flags, path);
  va_end(args);
  scratch_end(scratch);
  return result;
}

internal FileInfo
file_info_from_path(String path)
{
  File file = file_open(FILE_OPEN_READ, path);
  FileInfo result = file_info_from_file(file);
  file_close(file);
  return result;
}

internal FileInfo
file_info_from_pathf(char *fmt, ...)
{
  Scratch scratch = scratch_start();
  va_list args;
  va_start(args, fmt);
  String path = strfv(scratch.arena, fmt, args);
  FileInfo result = file_info_from_path(path);
  va_end(args);
  scratch_end(scratch);
  return result;
}

internal String
file_read_to_str(Arena *arena, File file)
{
  String result = {0};
  if (file_is_nil(file))
  {
    return result;
  }
  FileInfo info = file_info_from_file(file);
  result.size = info.size;
  result.str = arena_push_bytes(arena, info.size);
  file_read(file, result.str, result.size);
  return result;
}

internal String
file_read_to_str_from_path(Arena *arena, String path)
{
  File file = file_open(FILE_OPEN_READ, path);
  String result = file_read_to_str(arena, file);
  file_close(file);
  return result;
}

internal String
file_read_to_str_from_pathf(Arena *arena, char *fmt, ...)
{
  Scratch scratch = scratch_start(arena);
  va_list args;
  va_start(args, fmt);
  String path = strfv(scratch.arena, fmt, args);
  String result = file_read_to_str_from_path(arena, path);
  va_end(args);
  scratch_end(scratch);
  return result;
}

internal void
file_write_from_str(File file, String str)
{
  file_write(file, str.str, str.size);
}

internal void
file_write_from_str_to_path(String str, String path)
{
  File file = file_open(FILE_OPEN_WRITE, path);
  file_write_from_str(file, str);
  file_close(file);
}

internal void
file_write_from_str_to_pathf(String str, char *fmt, ...)
{
  Scratch scratch = scratch_start();
  va_list args;
  va_start(args, fmt);
  String path = strfv(scratch.arena, fmt, args);
  file_write_from_str_to_path(str, path);
  va_end(args);
  scratch_end(scratch);
}

/////////////////////////////////////////////////
// NOTE(nic): Directories

internal void
dir_entry_push(Arena *arena, DirEntryList *list, DirEntry *entry)
{
  sllt_push_back(list, first, last, next, entry);
  list->entry_count++;
}

internal DirEntryList
dir_entry_list(Arena *arena, DIR_ENTRY_LIST flags, String path)
{
  DirEntryList result = {0};
  dir_entry_list_append(arena, &result, flags, path);
  return result;
}

internal DirEntryList
dir_entry_listf(Arena *arena, DIR_ENTRY_LIST flags, char *fmt, ...)
{
  va_list args;
  va_start(args, fmt);
  String path = strfv(arena, fmt, args);
  DirEntryList result = dir_entry_list(arena, flags, path);
  va_end(args);
  return result;
}

#if 0

/////////////////////////////////////////////////
// NOTE(nic): Child Processes

#define READ_END 0
#define WRITE_END 1
extern char **environ;

internal Process
process_launch(StringList argv_list, PROCESS flags)
{
  Scratch scratch = scratch_start();

  Process result = {0};

  // NOTE(nic): build the command line argument strings
  u64 arg_index = 0;
  char **argv = arena_push_array_zero(scratch.arena, char *, argv_list.node_count + 1);
  for (StringNode *node = argv_list.first; node; node = node->next)
  {
    String strc = strc_copy(scratch.arena, node->str);
    argv[arg_index++] = (char *)strc.str;
  }

  // NOTE(nic): create pipes between processes
  i32 stdin_pipe[2]; 
  i32 stderr_pipe[2];
  i32 stdout_pipe[2];
  if (flags & PROCESS_PIPE_STDIN)  pipe2(stdin_pipe,  O_CLOEXEC);
  if (flags & PROCESS_PIPE_STDERR) pipe2(stderr_pipe, O_CLOEXEC);
  if (flags & PROCESS_PIPE_STDOUT) pipe2(stdout_pipe, O_CLOEXEC);

  posix_spawn_file_actions_t file_actions;
  posix_spawn_file_actions_init(&file_actions);

  if (flags & PROCESS_PIPE_STDIN)
  {
    i32 stdin_result = posix_spawn_file_actions_adddup2(&file_actions, stdin_pipe[READ_END], STDIN_FILENO);
    result.stdin_file.fd = stdin_pipe[WRITE_END];
    assert(stdin_result == 0);
  }
  else
  {
    posix_spawn_file_actions_addopen(&file_actions, STDIN_FILENO, "/dev/null", O_RDONLY, 0);
  }

  if (flags & PROCESS_PIPE_STDERR)
  {
    i32 stderr_result = posix_spawn_file_actions_adddup2(&file_actions, stderr_pipe[WRITE_END], STDERR_FILENO);
    result.stderr_file.fd = stderr_pipe[READ_END];
    assert(stderr_result == 0);
  }
  else
  {
    posix_spawn_file_actions_addopen(&file_actions, STDERR_FILENO, "/dev/null", O_WRONLY, 0);
  }

  if (flags & PROCESS_PIPE_STDOUT)
  {
    i32 stdout_result = posix_spawn_file_actions_adddup2(&file_actions, stdout_pipe[WRITE_END], STDOUT_FILENO);
    result.stdout_file.fd = stdout_pipe[READ_END];
    assert(stdout_result == 0);
  }
  else
  {
    posix_spawn_file_actions_addopen(&file_actions, STDOUT_FILENO, "/dev/null", O_WRONLY, 0);
  }

  i32 spawn_result = posix_spawnp(&result.pid, argv[0], &file_actions, 0, argv, environ);
  if (spawn_result != 0)
  {
    file_close(result.stdin_file);
    file_close(result.stderr_file);
    file_close(result.stdout_file);
    mem_zero_struct(&result);
  }
  posix_spawn_file_actions_destroy(&file_actions);

  // NOTE(nic): close the end of the pipe passed to the child process
  if (flags & PROCESS_PIPE_STDIN)  close(stdin_pipe[READ_END]);
  if (flags & PROCESS_PIPE_STDERR) close(stderr_pipe[WRITE_END]);
  if (flags & PROCESS_PIPE_STDOUT) close(stdout_pipe[WRITE_END]);

  scratch_end(scratch);
  return result;
}

internal void
process_kill(Process *p)
{
  i32 result;
  kill(p->pid, SIGKILL);
  waitpid(p->pid, &result, 0);
  file_close(p->stdin_file);
  file_close(p->stderr_file);
  file_close(p->stdout_file);
}

internal i32
process_wait(Process *p)
{
  i32 result = -1;
  file_close(p->stdin_file);
  file_close(p->stderr_file);
  file_close(p->stdout_file);
  pid_t wait_result = waitpid(p->pid, &result, 0);
  if (wait_result == p->pid)
  {
    if (WIFEXITED(result))
    { 
      result = WEXITSTATUS(result);
    }
    else if (WIFSIGNALED(result))
    { 
      result = WTERMSIG(result) + 128;
    }
  }
  return result;
}

/////////////////////////////////////////////////
// NOTE(nic): Shell Processes

internal i32
process_shell(String cmd)
{
  Scratch scratch = scratch_start();
  StringList argv = {0};
  str_list_pushf(scratch.arena, &argv, "/bin/sh");
  str_list_pushf(scratch.arena, &argv, "-c");
  str_list_push(scratch.arena, &argv, cmd);
  Process process = process_launch(argv, 0);
  i32 result = process_wait(&process);
  scratch_end(scratch);
  return result;
}

internal void
process_shellf(char *fmt, ...)
{
  Scratch scratch = scratch_start();
  va_list args;
  va_start(args, fmt);
  String cmd = strfv(scratch.arena, fmt, args);
  process_shell(cmd);
  va_end(args);
  scratch_end(scratch);
}

internal String
process_capture_shell(Arena *arena, String cmd)
{
  Scratch scratch = scratch_start(arena);
  StringList argv = {0};
  str_list_pushf(scratch.arena, &argv, "/bin/sh");
  str_list_pushf(scratch.arena, &argv, "-c");
  str_list_push(scratch.arena, &argv, cmd);
  Process process = process_launch(argv, PROCESS_PIPE_STDOUT);
  StringList output_list = {0};
  u64 block_size = 512;
  for (;;)
  {
    String block = {0};
    block.str = arena_push_bytes(scratch.arena, block_size);
    u64 read_result = file_read(process.stdout_file, block.str, block_size);
    if (read_result == 0) break;
    block.size = read_result;
    str_list_push(scratch.arena, &output_list, block);
  }
  String result = str_list_join(arena, &output_list, str_lit(""));
  process_wait(&process);
  scratch_end(scratch);
  return result;
}

internal String
process_capture_shellf(Arena *arena, char *fmt, ...)
{
  Scratch scratch = scratch_start(arena);
  va_list args;
  va_start(args, fmt);
  String cmd = strfv(scratch.arena, fmt, args);
  String result = process_capture_shell(arena, cmd);
  va_end(args);
  scratch_end(scratch);
  return result;
}

/////////////////////////////////////////////////
// NOTE(nic): Threading

thread_local ThreadContext thread_context;

internal u64
thread_index(void)
{
  return thread_context.index;
}

internal u64
thread_count(void)
{
  return thread_context.thread_count;
}

internal ThreadRange
thread_range_(u64 thread_index, u64 thread_count, u64 values)
{
  ThreadRange result = {0};

  u64 values_per_thread = values / thread_count;
  u64 leftover_values = values % thread_count;
  b32 thread_has_leftover = thread_index < leftover_values;
  u64 leftovers_before_this_thread_index = thread_has_leftover ? thread_index : leftover_values;
  u64 thread_first_value_idx = values_per_thread * thread_index + leftovers_before_this_thread_index;
  u64 thread_opl_value_idx = thread_first_value_idx + values_per_thread + !!thread_has_leftover;

  result.start = thread_first_value_idx;
  result.end = thread_opl_value_idx;
  return result;
}

internal void
thread_barrier(u64 index, void *data, u64 bytes)
{
  // NOTE(nic): copy into shared memory from thread index
  if (data && thread_index() == index)
  {
    assert(thread_context.scratch_size >= bytes);
    memcpy(thread_context.scratch, data, bytes);
  }
  pthread_barrier_wait(thread_context.barrier);

  // NOTE(nic): copy out of shared memory from if not thread index
  if (data && thread_index() != index)
  {
    memcpy(data, thread_context.scratch, bytes);
  }
  // NOTE(nic): wait for data copy to finish
  if (data)
  {
    pthread_barrier_wait(thread_context.barrier);
  }
}

#endif

/////////////////////////////////////////////////
// NOTE(nic): Window Keys

String wm_key_display_name[WM_KEY_COUNT] = {
  str_lit_comp("Invalid Key"),
  str_lit_comp("Escape"),

  str_lit_comp("F1"),
  str_lit_comp("F2"),
  str_lit_comp("F3"),
  str_lit_comp("F4"),
  str_lit_comp("F5"),
  str_lit_comp("F6"),
  str_lit_comp("F7"),
  str_lit_comp("F8"),
  str_lit_comp("F9"),
  str_lit_comp("F10"),
  str_lit_comp("F11"),
  str_lit_comp("F12"),
  str_lit_comp("F13"),
  str_lit_comp("F14"),
  str_lit_comp("F15"),
  str_lit_comp("F16"),
  str_lit_comp("F17"),
  str_lit_comp("F18"),
  str_lit_comp("F19"),
  str_lit_comp("F20"),
  str_lit_comp("F21"),
  str_lit_comp("F22"),
  str_lit_comp("F23"),
  str_lit_comp("F24"),

  str_lit_comp("0"),
  str_lit_comp("1"),
  str_lit_comp("2"),
  str_lit_comp("3"),
  str_lit_comp("4"),
  str_lit_comp("5"),
  str_lit_comp("6"),
  str_lit_comp("7"),
  str_lit_comp("8"),
  str_lit_comp("9"),

  str_lit_comp("A"),
  str_lit_comp("B"),
  str_lit_comp("C"),
  str_lit_comp("D"),
  str_lit_comp("E"),
  str_lit_comp("F"),
  str_lit_comp("G"),
  str_lit_comp("H"),
  str_lit_comp("I"),
  str_lit_comp("J"),
  str_lit_comp("K"),
  str_lit_comp("L"),
  str_lit_comp("M"),
  str_lit_comp("N"),
  str_lit_comp("O"),
  str_lit_comp("P"),
  str_lit_comp("Q"),
  str_lit_comp("R"),
  str_lit_comp("S"),
  str_lit_comp("T"),
  str_lit_comp("U"),
  str_lit_comp("V"),
  str_lit_comp("W"),
  str_lit_comp("X"),
  str_lit_comp("Y"),
  str_lit_comp("Z"),

  str_lit_comp("Minus"),
  str_lit_comp("Equal"),
  str_lit_comp("Backspace"),
  str_lit_comp("Tab"),
  str_lit_comp("Left Bracket"),
  str_lit_comp("Right Bracket"),
  str_lit_comp("Backslash"),
  str_lit_comp("Caps Lock"),
  str_lit_comp("Semicolon"),
  str_lit_comp("Backtick"),
  str_lit_comp("Quote"),
  str_lit_comp("Return"),
  str_lit_comp("Shift"),
  str_lit_comp("Comma"),
  str_lit_comp("Period"),
  str_lit_comp("Slash"),
  str_lit_comp("Ctrl"),
  str_lit_comp("Alt"),
  str_lit_comp("Space"),
  str_lit_comp("Menu"),
  str_lit_comp("Scroll Lock"),
  str_lit_comp("Pause"),
  str_lit_comp("Insert"),
  str_lit_comp("Home"),
  str_lit_comp("Page Up"),
  str_lit_comp("Page Down"),
  str_lit_comp("Delete"),
  str_lit_comp("End"),
  str_lit_comp("Up"),
  str_lit_comp("Left"),
  str_lit_comp("Right"),
  str_lit_comp("Down"),

  str_lit_comp("Left Mouse"),
  str_lit_comp("Middle Mouse"),
  str_lit_comp("Right Mouse"),
};

String wm_key_config_name[WM_KEY_COUNT] = {
  str_lit_comp("null"),
  str_lit_comp("esc"),

  str_lit_comp("f1"),
  str_lit_comp("f2"),
  str_lit_comp("f3"),
  str_lit_comp("f4"),
  str_lit_comp("f5"),
  str_lit_comp("f6"),
  str_lit_comp("f7"),
  str_lit_comp("f8"),
  str_lit_comp("f9"),
  str_lit_comp("f10"),
  str_lit_comp("f11"),
  str_lit_comp("f12"),
  str_lit_comp("f13"),
  str_lit_comp("f14"),
  str_lit_comp("f15"),
  str_lit_comp("f16"),
  str_lit_comp("f17"),
  str_lit_comp("f18"),
  str_lit_comp("f19"),
  str_lit_comp("f20"),
  str_lit_comp("f21"),
  str_lit_comp("f22"),
  str_lit_comp("f23"),
  str_lit_comp("f24"),

  str_lit_comp("0"),
  str_lit_comp("1"),
  str_lit_comp("2"),
  str_lit_comp("3"),
  str_lit_comp("4"),
  str_lit_comp("5"),
  str_lit_comp("6"),
  str_lit_comp("7"),
  str_lit_comp("8"),
  str_lit_comp("9"),

  str_lit_comp("a"),
  str_lit_comp("b"),
  str_lit_comp("c"),
  str_lit_comp("d"),
  str_lit_comp("e"),
  str_lit_comp("f"),
  str_lit_comp("g"),
  str_lit_comp("h"),
  str_lit_comp("i"),
  str_lit_comp("j"),
  str_lit_comp("k"),
  str_lit_comp("l"),
  str_lit_comp("m"),
  str_lit_comp("n"),
  str_lit_comp("o"),
  str_lit_comp("p"),
  str_lit_comp("q"),
  str_lit_comp("r"),
  str_lit_comp("s"),
  str_lit_comp("t"),
  str_lit_comp("u"),
  str_lit_comp("v"),
  str_lit_comp("w"),
  str_lit_comp("x"),
  str_lit_comp("y"),
  str_lit_comp("z"),

  str_lit_comp("minus"),
  str_lit_comp("equal"),
  str_lit_comp("backspace"),
  str_lit_comp("tab"),
  str_lit_comp("left_bracket"),
  str_lit_comp("right_bracket"),
  str_lit_comp("backslash"),
  str_lit_comp("caps_lock"),
  str_lit_comp("semicolon"),
  str_lit_comp("backtick"),
  str_lit_comp("quote"),
  str_lit_comp("return"),
  str_lit_comp("shift"),
  str_lit_comp("comma"),
  str_lit_comp("period"),
  str_lit_comp("slash"),
  str_lit_comp("ctrl"),
  str_lit_comp("alt"),
  str_lit_comp("space"),
  str_lit_comp("menu"),
  str_lit_comp("scroll_lock"),
  str_lit_comp("pause"),
  str_lit_comp("insert"),
  str_lit_comp("home"),
  str_lit_comp("page_up"),
  str_lit_comp("page_down"),
  str_lit_comp("delete"),
  str_lit_comp("end"),
  str_lit_comp("up"),
  str_lit_comp("left"),
  str_lit_comp("right"),
  str_lit_comp("down"),

  str_lit_comp("left_mouse"),
  str_lit_comp("middle_mouse"),
  str_lit_comp("right_mouse"),
};

/////////////////////////////////////////////////
// NOTE(nic): Window Events

internal void
wm_event_eat(WMEventList *list, WMEvent *event)
{
  dllt_remove(list, first, last, next, prev, event);
}

internal b32
wm_key_press(WMEvent *event, WM_KEY key)
{
  return wm_key_press_modifier(event, key, 0);
}

internal b32
wm_key_press_modifier(WMEvent *event, WM_KEY key, WM_MODIFIER modifiers)
{
  return event->kind == WM_EVENT_PRESS 
    && event->key == key 
    && event->modifiers == modifiers;
}

#ifdef NB_WIN32
/////////////////////////////////////////////////
// NOTE(nic): Win32 Platform Implementation

#include <windows.h>
#include <windowsx.h>
#include <dsound.h>

/////////////////////////////////////////////////
// NOTE(nic): Platform Info

PlatformInfo
platform_info(void)
{
  local_persist u64 page_size;
  local_persist u64 core_count;
  local_persist u64 double_click_nanos;
  if (!page_size || !core_count)
  {
    SYSTEM_INFO system_info = {0};
    GetSystemInfo(&system_info);
    page_size = system_info.dwPageSize;
    core_count = system_info.dwNumberOfProcessors;
    double_click_nanos = GetDoubleClickTime()*1000000;
  }
  PlatformInfo result = {0};
  result.page_size = page_size;
  result.core_count = core_count;
  result.double_click_nanos = double_click_nanos;
  return result;
}

/////////////////////////////////////////////////
// NOTE(nic): Time

u64
time_nanos_now(void)
{
  u64 result;
  local_persist u64 ticks_per_sec;
  if (!ticks_per_sec)
  {
    LARGE_INTEGER freq = {0};
    b32 query_result = QueryPerformanceFrequency(&freq);
    ticks_per_sec = (u64)freq.QuadPart;
    assert(query_result);
  }
  LARGE_INTEGER ticks_now = {0};
  b32 query_result = QueryPerformanceCounter(&ticks_now);
  u64 ticks = (u64)ticks_now.QuadPart;
  result = (ticks / ticks_per_sec) * 1000000000ull
           + (ticks % ticks_per_sec) * 1000000000ull / ticks_per_sec;
  assert(query_result);
  return result;
}

void
time_sleep_nanos(u64 t)
{
  // NOTE(nic): based on: https://blog.bearcats.nl/perfect-sleep-function/
  local_persist b32 sleep_is_granular = -1;
  if (sleep_is_granular == -1)
  {
    sleep_is_granular = timeBeginPeriod(1) == TIMERR_NOERROR;
  }
  b32 did_sleep = false;
  b32 did_spin = false;
  u64 target = time_nanos_now() + t;
  u64 sleep_ms = max(t / 1000000ull, 2)-2;
  if (sleep_is_granular && sleep_ms)
  {
    did_sleep = true;
    Sleep((u32)sleep_ms);
  }
  while (time_nanos_now() < target)
  {
    did_spin = true;
    YieldProcessor();
  }
  assert(!(did_sleep && !did_spin));
}

/////////////////////////////////////////////////
// NOTE(nic): Virtual Memory Allocations

void *
virtual_mem_reserve(u64 size)
{
  return VirtualAlloc(0, size, MEM_COMMIT|MEM_RESERVE, PAGE_READWRITE);
}

void
virtual_mem_release(void *ptr, u64 size)
{
  VirtualFree(ptr, 0, MEM_RELEASE);
}

void *
virtual_mem_reserve_circular(u64 size)
{
  // TODO(nic):
  return 0;
}

void
virtual_mem_release_circular(void *ptr, u64 size)
{
  // TODO(nic):
}

/////////////////////////////////////////////////
// NOTE(nic): Dynamic Library

void
lib_open(Lib *lib, LIB flags, String path)
{
  lib_close(lib);
  Scratch scratch = scratch_start();
  String pathc = strc_copy(scratch.arena, path);
  lib->lib = LoadLibraryA((LPCSTR)pathc.str);
  scratch_end(scratch);
}

void *
lib_load(Lib *lib, char *symbol)
{
  return (void *)GetProcAddress(lib->lib, symbol);
}

void
lib_close(Lib *lib)
{
  if (lib->lib)
  {
    FreeLibrary(lib->lib);
  }
}

/////////////////////////////////////////////////
// NOTE(nic): Files

File
file_open(FILE_OPEN flags, String path)
{
  Scratch scratch = scratch_start();
  DWORD access_flags = 0;
  DWORD share_flags = 0;
  DWORD create_flags = 0;
  if (flags & FILE_OPEN_READ)
  {
    access_flags |= GENERIC_READ;
    share_flags |= FILE_SHARE_READ;
    create_flags = OPEN_EXISTING;
  }
  if (flags & FILE_OPEN_WRITE)
  {
    access_flags |= GENERIC_WRITE;
    create_flags = OPEN_EXISTING;
  }
  if (flags & FILE_OPEN_CREATE)
  {
    create_flags = CREATE_ALWAYS;
  }
  String path_strc = strc_copy(scratch.arena, path);
  HANDLE handle = CreateFileA((LPCSTR)path_strc.str, access_flags, share_flags, 0, 
                              create_flags, FILE_ATTRIBUTE_NORMAL, 0);
  File result = {0};
  if (handle != INVALID_HANDLE_VALUE)
  {
    result.fd = (u64)handle;
  }
  scratch_end(scratch);
  return result;
}

void
file_close(File file)
{
  if (!file_is_nil(file))
  {
    CloseHandle((HANDLE)file.fd);
  }
}

FileInfo
file_info_from_file(File file)
{
  FileInfo result = {0};
  if (!file_is_nil(file))
  {
    BY_HANDLE_FILE_INFORMATION file_info;
    BOOL file_info_result = GetFileInformationByHandle((HANDLE)file.fd, &file_info);
    if (file_info_result)
    {
      result.found = true;
      result.size = ((u64)file_info.nFileSizeHigh << sizeof(DWORD))|((u64)file_info.nFileSizeLow);
      result.mod  = ((u64)file_info.ftLastWriteTime.dwHighDateTime << sizeof(DWORD))
                    | ((u64)file_info.ftLastWriteTime.dwLowDateTime);
      result.file = !!!(file_info.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY);
      result.dir  = !!(file_info.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY);
    }
  }
  return result;
}

u64
file_read(File file, void *dst, u64 bytes)
{
  u64 result = 0;
  if (!file_is_nil(file))
  {
    assert(bytes < (1ull<<32)-1); // NOTE(nic): must be below 4 gbs
    DWORD bytes_read = 0;
    DWORD bytes_to_read = (DWORD)bytes;
    ReadFile((HANDLE)file.fd, dst, bytes_to_read, &bytes_read, 0);
    result = bytes_read;
  }
  return result;
}

u64
file_write(File file, void *src, u64 bytes)
{
  u64 result = 0;
  if (!file_is_nil(file))
  {
    assert(bytes < (1ull<<32)-1); // NOTE(nic): must be below 4 gbs
    DWORD bytes_written = 0;
    DWORD bytes_to_write = (DWORD)bytes;
    WriteFile((HANDLE)file.fd, src, bytes_to_write, &bytes_written, 0);
    result = bytes_written;
  }
  return result;
}

/////////////////////////////////////////////////
// NOTE(nic): Directories

void
dir_entry_list_append(Arena *arena, DirEntryList *list, DIR_ENTRY_LIST flags, String path)
{
  // TODO(nic): normalize paths, i recall it being important for file paths to
  // have either forward or backward convention
  Scratch scratch = scratch_start(arena);
  String pathc = strf(scratch.arena, "%.*s/*", str_varg(path));
  WIN32_FIND_DATAA win32_find_data;
  HANDLE dir = FindFirstFileA((LPCSTR)pathc.str, &win32_find_data);
  if (dir != INVALID_HANDLE_VALUE)
  {
    do
    {
      if (win32_find_data.cFileName[0] == '.')
      {
        if (win32_find_data.cFileName[1] == 0 || 
            (win32_find_data.cFileName[1] == '.' && win32_find_data.cFileName[2] == 0))
        {
          continue;
        }
      }
      b32 is_file = !!!(win32_find_data.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY);
      b32 is_dir = !!(win32_find_data.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY);
      if (is_file && !(flags & DIR_ENTRY_LIST_FILE))
      {
        continue;
      }
      String namec = strc(win32_find_data.cFileName);
      String full_path = strf(arena, "%.*s/%.*s", str_varg(path), str_varg(namec));
      if (is_dir && (flags & DIR_ENTRY_LIST_RECURSIVE))
      {
        dir_entry_list_append(arena, list, flags, full_path);
      }
      if (is_dir && !(flags & DIR_ENTRY_LIST_DIR))
      {
        continue;
      }
      DirEntry *entry = arena_push_struct(arena, DirEntry);
      entry->name = str_pop_front(full_path, full_path.size - namec.size);;
      entry->full_path = full_path;
      entry->file = is_file;
      entry->dir = is_dir;
      dir_entry_push(arena, list, entry);
    } while (FindNextFileA(dir, &win32_find_data));
    FindClose(dir);
  }
}

/////////////////////////////////////////////////
// NOTE(nic): Window

typedef struct Win32Window Win32Window;
struct Win32Window
{
  Arena arena;
  WMEventList event_list;
  UVec2 size;
  Vec2 mouse;
  u64 timestamp;
  HWND window;
  HDC dc;
};

Win32Window win32_window;

WMEvent
win32_wparam_lparam_to_wm_event(WPARAM wp, LPARAM lp)
{
  WMEvent result = {0};
  WM_KEY key = WM_KEY_NULL;
  b32 right_sided = false;
  u32 scancode = (lp >> 16) & 0xFF;
  b32 extended = !!((lp >> 24) & 1);
  if (wp == VK_SHIFT)
  {
    wp = MapVirtualKeyW(scancode, MAPVK_VSC_TO_VK_EX);
  }
  else if (wp == VK_CONTROL)
  {
    wp = extended ? VK_RCONTROL : VK_LCONTROL;
  }
  else if (wp == VK_MENU)
  {
    wp = extended ? VK_RMENU : VK_LMENU;
  }
  switch (wp)
  {
    default: {} break;
    case VK_ESCAPE: { key = WM_KEY_ESCAPE; } break;

    case VK_F1: { key = WM_KEY_F1; } break;
    case VK_F2: { key = WM_KEY_F2; } break;
    case VK_F3: { key = WM_KEY_F3; } break;
    case VK_F4: { key = WM_KEY_F4; } break;
    case VK_F5: { key = WM_KEY_F5; } break;
    case VK_F6: { key = WM_KEY_F6; } break;
    case VK_F7: { key = WM_KEY_F7; } break;
    case VK_F8: { key = WM_KEY_F8; } break;
    case VK_F9: { key = WM_KEY_F9; } break;
    case VK_F10: { key = WM_KEY_F10; } break;
    case VK_F11: { key = WM_KEY_F11; } break;
    case VK_F12: { key = WM_KEY_F12; } break;
    case VK_F13: { key = WM_KEY_F13; } break;
    case VK_F14: { key = WM_KEY_F14; } break;
    case VK_F15: { key = WM_KEY_F15; } break;
    case VK_F16: { key = WM_KEY_F16; } break;
    case VK_F17: { key = WM_KEY_F17; } break;
    case VK_F18: { key = WM_KEY_F18; } break;
    case VK_F19: { key = WM_KEY_F19; } break;
    case VK_F20: { key = WM_KEY_F20; } break;
    case VK_F21: { key = WM_KEY_F21; } break;
    case VK_F22: { key = WM_KEY_F22; } break;
    case VK_F23: { key = WM_KEY_F23; } break;
    case VK_F24: { key = WM_KEY_F24; } break;

    case '0': { key = WM_KEY_0; } break;
    case '1': { key = WM_KEY_1; } break;
    case '2': { key = WM_KEY_2; } break;
    case '3': { key = WM_KEY_3; } break;
    case '4': { key = WM_KEY_4; } break;
    case '5': { key = WM_KEY_5; } break;
    case '6': { key = WM_KEY_6; } break;
    case '7': { key = WM_KEY_7; } break;
    case '8': { key = WM_KEY_8; } break;
    case '9': { key = WM_KEY_9; } break;

    case 'A': { key = WM_KEY_A; } break;
    case 'B': { key = WM_KEY_B; } break;
    case 'C': { key = WM_KEY_C; } break;
    case 'D': { key = WM_KEY_D; } break;
    case 'E': { key = WM_KEY_E; } break;
    case 'F': { key = WM_KEY_F; } break;
    case 'G': { key = WM_KEY_G; } break;
    case 'H': { key = WM_KEY_H; } break;
    case 'I': { key = WM_KEY_I; } break;
    case 'J': { key = WM_KEY_J; } break;
    case 'K': { key = WM_KEY_K; } break;
    case 'L': { key = WM_KEY_L; } break;
    case 'M': { key = WM_KEY_M; } break;
    case 'N': { key = WM_KEY_N; } break;
    case 'O': { key = WM_KEY_O; } break;
    case 'P': { key = WM_KEY_P; } break;
    case 'Q': { key = WM_KEY_Q; } break;
    case 'R': { key = WM_KEY_R; } break;
    case 'S': { key = WM_KEY_S; } break;
    case 'T': { key = WM_KEY_T; } break;
    case 'U': { key = WM_KEY_U; } break;
    case 'V': { key = WM_KEY_V; } break;
    case 'W': { key = WM_KEY_W; } break;
    case 'X': { key = WM_KEY_X; } break;
    case 'Y': { key = WM_KEY_Y; } break;
    case 'Z': { key = WM_KEY_Z; } break;

    case VK_OEM_MINUS: { key = WM_KEY_MINUS; } break;
    case VK_OEM_PLUS: { key = WM_KEY_EQUAL; } break;
    case VK_BACK: { key = WM_KEY_BACKSPACE; } break;
    case VK_TAB: { key = WM_KEY_TAB; } break;
    case VK_OEM_4: { key = WM_KEY_LEFT_BRACKET; } break;
    case VK_OEM_6: { key = WM_KEY_RIGHT_BRACKET; } break;
    case VK_OEM_5: { key = WM_KEY_BACKSLASH; } break;
    case VK_CAPITAL: { key = WM_KEY_CAPS_LOCK; } break;
    case VK_OEM_1: { key = WM_KEY_SEMICOLON; } break;
    case VK_OEM_3: { key = WM_KEY_BACKTICK; } break;
    case VK_OEM_7: { key = WM_KEY_QUOTE; } break;
    case VK_RETURN: { key = WM_KEY_RETURN; } break;
    case VK_LSHIFT: { key = WM_KEY_SHIFT; } break;
    case VK_RSHIFT: { key = WM_KEY_SHIFT; right_sided = true; } break;
    case VK_OEM_COMMA: { key = WM_KEY_COMMA; } break;
    case VK_OEM_PERIOD: { key = WM_KEY_PERIOD; } break;
    case VK_OEM_2: { key = WM_KEY_SLASH; } break;
    case VK_LCONTROL: { key = WM_KEY_CTRL; } break;
    case VK_RCONTROL: { key = WM_KEY_CTRL; right_sided = true; } break;
    case VK_LMENU: { key = WM_KEY_ALT; } break;
    case VK_RMENU: { key = WM_KEY_ALT; right_sided = true; } break;
    case VK_SPACE: { key = WM_KEY_SPACE; } break;
    case VK_APPS: { key = WM_KEY_MENU; } break;
    case VK_SCROLL: { key = WM_KEY_SCROLL_LOCK; } break;
    case VK_PAUSE: { key = WM_KEY_PAUSE; } break;
    case VK_INSERT: { key = WM_KEY_INSERT; } break;
    case VK_HOME: { key = WM_KEY_HOME; } break;
    case VK_PRIOR: { key = WM_KEY_PAGE_UP; } break;
    case VK_NEXT: { key = WM_KEY_PAGE_DOWN; } break;
    case VK_DELETE: { key = WM_KEY_DELETE; } break;
    case VK_END: { key = WM_KEY_END; } break;
    case VK_UP: { key = WM_KEY_UP; } break;
    case VK_LEFT: { key = WM_KEY_LEFT; } break;
    case VK_RIGHT: { key = WM_KEY_RIGHT; } break;
    case VK_DOWN: { key = WM_KEY_DOWN; } break;
  }
  result.key = key;
  result.right_sided = right_sided;
  return result;
}

void
wm_event_list_push(WMEvent event)
{
  Win32Window *window = &win32_window;
  WMEvent *node = arena_push_struct(&window->arena, WMEvent);
  mem_copy_struct(node, &event);
  node->mouse_position = window->mouse;
  node->timestamp = window->timestamp;
  dllt_push_back(&window->event_list, first, last, next, prev, node);
}

LRESULT CALLBACK
win32_window_callback(HWND window_handle, UINT window_msg, WPARAM wp, LPARAM lp)
{
  i64 result = 0;
  Win32Window *window = &win32_window;
  window->timestamp = time_nanos_now();
  switch (window_msg)
  {
    case WM_CLOSE:
    {
      WMEvent event = {0};
      event.kind = WM_EVENT_CLOSE;
      wm_event_list_push(event);
    } break;
    case WM_SIZE:
    {
      if (wp != SIZE_MINIMIZED)
      {
        window->size.x = LOWORD(lp);
        window->size.y = HIWORD(lp);
      }
    } break;
    case WM_KEYDOWN:
    case WM_KEYUP:
    {
      WMEvent event = win32_wparam_lparam_to_wm_event(wp, lp);
      event.kind = (window_msg == WM_KEYDOWN) ? WM_EVENT_PRESS : WM_EVENT_RELEASE;
      if (GetKeyState(VK_CONTROL) & 0x8000) event.modifiers |= WM_MODIFIER_CTRL;
      if (GetKeyState(VK_SHIFT)   & 0x8000) event.modifiers |= WM_MODIFIER_SHIFT;
      if (GetKeyState(VK_MENU)    & 0x8000) event.modifiers |= WM_MODIFIER_ALT;
      wm_event_list_push(event);
    } break;
    case WM_LBUTTONDOWN:
    case WM_LBUTTONUP:
    case WM_MBUTTONDOWN:
    case WM_MBUTTONUP:
    case WM_RBUTTONDOWN:
    case WM_RBUTTONUP:
    {
      WMEvent event = {0};
      event.kind = (window_msg == WM_LBUTTONDOWN 
                   || window_msg == WM_MBUTTONDOWN 
                   || window_msg == WM_RBUTTONDOWN) ? WM_EVENT_PRESS: WM_EVENT_RELEASE;
      event.key = WM_KEY_LEFT_MOUSE * (window_msg == WM_LBUTTONDOWN || window_msg == WM_LBUTTONUP)
                  + WM_KEY_MIDDLE_MOUSE * (window_msg == WM_MBUTTONDOWN || window_msg == WM_MBUTTONUP)
                  + WM_KEY_RIGHT_MOUSE * (window_msg == WM_RBUTTONDOWN || window_msg == WM_RBUTTONUP);
      wm_event_list_push(event);
      if (event.kind == WM_EVENT_PRESS)
      {
        SetCapture(window->window);
      }
      if (event.kind == WM_EVENT_RELEASE && !(wp & (MK_LBUTTON|MK_MBUTTON|MK_RBUTTON)))
      {
        ReleaseCapture();
      }
    } break;
    case WM_MOUSEMOVE:
    {
      WMEvent event = {0};
      event.kind = WM_EVENT_MOUSE;
      Vec2 new_mouse_position = v2((f32)GET_X_LPARAM(lp), (f32)GET_Y_LPARAM(lp));
      event.mouse_delta = v2_sub(new_mouse_position, window->mouse);
      window->mouse = new_mouse_position;
      wm_event_list_push(event);
    } break;
    case WM_MOUSEWHEEL:
    {
      WMEvent event = {0};
      event.kind = WM_EVENT_SCROLL;
      event.scroll.x += (f32)(GET_WHEEL_DELTA_WPARAM(wp) * !!(GET_KEYSTATE_WPARAM(wp)&MK_SHIFT))/120.0f;
      event.scroll.y += (f32)(GET_WHEEL_DELTA_WPARAM(wp) * !!!(GET_KEYSTATE_WPARAM(wp)&MK_SHIFT))/120.0f;
      wm_event_list_push(event);
    } break;
    case WM_CHAR:
    {
      if (wp >= 32 && wp != 127)
      {
        WMEvent event = {0};
        event.kind = WM_EVENT_STRING;
        event.string = strf(&window->arena, "%c", wp);
        wm_event_list_push(event);
      }
    } break;
    case WM_KILLFOCUS:
    {
      WMEvent event = {0};
      event.kind = WM_EVENT_LOST_FOCUS;
      wm_event_list_push(event);
      ReleaseCapture();
    } break;
    default:
    {
      result = DefWindowProc(window_handle, window_msg, wp, lp);
    } break;
  }
  return result;
}

WMEventList
wm_events(Arena *arena)
{
  WMEventList result = {0};
  // NOTE(nic): dispatch messages
  MSG msg;
  while (PeekMessageA(&msg, 0, 0, 0, PM_REMOVE) > 0)
  {
    TranslateMessage(&msg);
    DispatchMessageA(&msg);
  }
  // NOTE(nic): append all of the generated events
  Win32Window *window = &win32_window;
  for (WMEvent *event = window->event_list.first;
       event;
       event = event->next)
  {
    WMEvent *node = arena_push_struct(arena, WMEvent);
    mem_copy_struct(node, event);
    if (event->string.size)
    {
      node->string = str_copy(arena, event->string);
    }
    dllt_push_back(&result, first, last, next, prev, node);
  }
  // NOTE(nic): clear the message queue
  arena_clear(&window->arena);
  mem_zero_struct(&window->event_list);
  return result;
}

WMWindow
wm_window_open(UVec2 size, String title)
{
  Win32Window *window = &win32_window;
  window->arena = arena_allocate(MB(4));
  window->size = size;

  // NOTE(nic): register window class
  WNDCLASSA wnd_class_params = {0};
  wnd_class_params.style = CS_OWNDC;
  wnd_class_params.lpfnWndProc = win32_window_callback;
  wnd_class_params.hCursor = LoadCursorA(0, IDC_ARROW);
  wnd_class_params.hInstance = GetModuleHandleA(0);
  wnd_class_params.lpszClassName = "NBWindowClass";
  RegisterClassA(&wnd_class_params);

  // NOTE(nic): open window
  Scratch scratch = scratch_start();
  String titlec = strc_copy(scratch.arena, title);
  window->window = CreateWindowExA(0, wnd_class_params.lpszClassName, (LPCSTR)titlec.str,
                                   WS_OVERLAPPEDWINDOW|WS_VISIBLE, CW_USEDEFAULT, CW_USEDEFAULT,
                                   CW_USEDEFAULT, CW_USEDEFAULT, 0, 0, wnd_class_params.hInstance, 0);
  RECT client_rect;
  GetClientRect(window->window, &client_rect);
  window->size.x = client_rect.right - client_rect.left;
  window->size.y = client_rect.bottom - client_rect.top;
  scratch_end(scratch);

  // NOTE(nic): initialize opengl context
  window->dc = GetDC(window->window);
  PIXELFORMATDESCRIPTOR desired_format = {0};
  PIXELFORMATDESCRIPTOR suggested_format = {0};
  desired_format.nSize = sizeof(PIXELFORMATDESCRIPTOR);
  desired_format.nVersion = 1;
  desired_format.dwFlags = PFD_DRAW_TO_WINDOW|PFD_SUPPORT_OPENGL|PFD_DOUBLEBUFFER;
  desired_format.iPixelType = PFD_TYPE_RGBA;
  desired_format.cColorBits = 32;
  desired_format.cAlphaBits = 8;
  desired_format.iLayerType = PFD_MAIN_PLANE;
  i32 suggested_format_index = ChoosePixelFormat(window->dc, &desired_format);
  DescribePixelFormat(window->dc, suggested_format_index, sizeof(PIXELFORMATDESCRIPTOR), &suggested_format);
  SetPixelFormat(window->dc, suggested_format_index, &suggested_format);
  wglMakeCurrent(window->dc, wglCreateContext(window->dc));
  // TODO(nic): handle a missing or failed swap interval
  typedef BOOL (WINAPI *Win32WGLGetProcAddress)(i32);
  Win32WGLGetProcAddress wglSwapIntervalEXT = (Win32WGLGetProcAddress)wglGetProcAddress("wglSwapIntervalEXT");
  wglSwapIntervalEXT(0);

  WMWindow result = {0};
  result.handle = window;
  return result;
}

UVec2
wm_window_size(WMWindow handle)
{
  Win32Window *window = handle.handle;
  return window->size;
}

void
wm_window_set_title(WMWindow handle, String title)
{
  Win32Window *window = handle.handle;
  Scratch scratch = scratch_start();
  String titlec = strc_copy(scratch.arena, title);
  SetWindowTextA(window->window, (LPCSTR)titlec.str);
  scratch_end(scratch);
}

void
wm_present(WMWindow handle)
{
  Win32Window *window = handle.handle;
  SwapBuffers(window->dc);
}

/////////////////////////////////////////////////
// NOTE(nic): Audio

WMAudioParams wm_audio_params;
LPDIRECTSOUNDBUFFER win32_audio_buffer;
u32 win32_frame_index;

// TODO(nic): error logging
void
wm_audio_start_playback(WMWindow handle, WMAudioParams params)
{
  wm_audio_params = params;
  Win32Window *window = handle.handle;
  // NOTE(nic): load direct sound
  Lib direct_sound_lib = {0};
  lib_open(&direct_sound_lib, LIB_NOW, str_lit("dsound.dll"));
  if (direct_sound_lib.lib)
  {
    typedef HRESULT (WINAPI *Win32DirectSoundCreate)(LPGUID, LPDIRECTSOUND*, LPUNKNOWN);
    Win32DirectSoundCreate DirectSoundCreate = (Win32DirectSoundCreate)lib_load(&direct_sound_lib, "DirectSoundCreate");
    // NOTE(nic): open default device
    LPDIRECTSOUND direct_sound;
    if (DirectSoundCreate && SUCCEEDED(DirectSoundCreate(0, &direct_sound, 0)))
    {
      if (SUCCEEDED(IDirectSound_SetCooperativeLevel(direct_sound, window->window, DSSCL_PRIORITY)))
      {
        // NOTE(nic): allocate buffers
        DSBUFFERDESC primary_buffer_desc = {0};
        primary_buffer_desc.dwSize = sizeof(DSBUFFERDESC);
        primary_buffer_desc.dwFlags = DSBCAPS_PRIMARYBUFFER;
        LPDIRECTSOUNDBUFFER primary_buffer;
        if (SUCCEEDED(IDirectSound_CreateSoundBuffer(direct_sound, &primary_buffer_desc, &primary_buffer, 0)))
        {
          WAVEFORMATEX format = {0};
          format.wFormatTag = WAVE_FORMAT_PCM;
          format.nChannels = (WORD)params.channels;
          format.nSamplesPerSec = (WORD)params.sample_rate;
          format.nAvgBytesPerSec = params.sample_rate * params.channels * sizeof(i16);
          format.nBlockAlign = (WORD)(params.channels * sizeof(i16));
          format.wBitsPerSample = sizeof(i16) * 8;
          if (SUCCEEDED(IDirectSoundBuffer_SetFormat(primary_buffer, &format)))
          {
            DWORD buffer_bytes = (DWORD)(params.buffer_frames * params.channels * sizeof(i16));
            DSBUFFERDESC secondary_buffer_desc = {0};
            secondary_buffer_desc.dwSize = sizeof(DSBUFFERDESC);
            secondary_buffer_desc.lpwfxFormat = &format;
            secondary_buffer_desc.dwBufferBytes = buffer_bytes;
            secondary_buffer_desc.dwFlags = DSBCAPS_GLOBALFOCUS|DSBCAPS_GETCURRENTPOSITION2;
            LPDIRECTSOUNDBUFFER secondary_buffer;
            if (SUCCEEDED(IDirectSound_CreateSoundBuffer(direct_sound, &secondary_buffer_desc, &secondary_buffer, 0)))
            {
              // NOTE(nic): clear buffer
              u8 *region1_ptr; u8 *region2_ptr;
              DWORD region1_size; DWORD region2_size;
              if (SUCCEEDED(IDirectSoundBuffer_Lock(secondary_buffer, 0, buffer_bytes, &region1_ptr, 
                                                    &region1_size, &region2_ptr, &region2_size, 0)))
              {
                if (region1_size) mem_zero_array(region1_ptr, region1_size);
                if (region2_size) mem_zero_array(region2_ptr, region2_size);
                IDirectSoundBuffer_Unlock(secondary_buffer, region1_ptr, region1_size, region2_ptr, region2_size);
              }
              // NOTE(nic): start playback
              if (SUCCEEDED(IDirectSoundBuffer_Play(secondary_buffer, 0, 0, DSBPLAY_LOOPING)))
              {
                win32_audio_buffer = secondary_buffer;
              }
            }
          }
        }
      }
    }
  }
}

// TODO(nic): error logging
void
wm_audio_write_playback(u64 frame_count, f32 *frames)
{
  // TODO(nic): handle a lost buffer? will that ever happen? 
  // TODO(nic): handle switching/loosing devices
  if (win32_audio_buffer)
  {
    u32 sample_size = sizeof(i16);
    u32 frame_size = wm_audio_params.channels * sample_size;
    if (!win32_frame_index)
    {
      DWORD start_frame_index = 0;
      DWORD play_byte_index, write_byte_index;
      if (SUCCEEDED(IDirectSoundBuffer_GetCurrentPosition(win32_audio_buffer, &play_byte_index, &write_byte_index)))
      {
        start_frame_index = write_byte_index / frame_size;
      }
      win32_frame_index = start_frame_index + (u32)frame_count * 2; // NOTE(nic): two frames of latency, can it be better?
    }
    u32 frame_to_lock = win32_frame_index % wm_audio_params.buffer_frames;
    DWORD byte_to_lock = frame_to_lock * frame_size;
    DWORD bytes_to_write = (DWORD)(frame_count * frame_size);
    u8 *region1_ptr; u8 *region2_ptr;
    DWORD region1_size; DWORD region2_size;
    if (SUCCEEDED(IDirectSoundBuffer_Lock(win32_audio_buffer, byte_to_lock, bytes_to_write, &region1_ptr, 
                                          &region1_size, &region2_ptr, &region2_size, 0)))
    {
      assert(region1_size + region2_size == bytes_to_write);
      f32 *src_ptr = frames;
      i16 *dst_ptr = (i16 *)region1_ptr;
      for (u32 byte_index = 0; byte_index < region1_size; byte_index += sample_size)
      {
        f32 sample = *src_ptr++;
        *dst_ptr++ = (i16)(sample*32767.0f);
      }
      dst_ptr = (i16 *)region2_ptr;
      for (u32 byte_index = 0; byte_index < region2_size; byte_index += sample_size)
      {
        f32 sample = *src_ptr++;
        *dst_ptr++ = (i16)(sample*32767.0f);
      }
      IDirectSoundBuffer_Unlock(win32_audio_buffer, region1_ptr, region1_size, region2_ptr, region2_size);
    }
    win32_frame_index += (u32)frame_count;
  }
}
#endif // NB_WIN32
#ifdef NB_LINUX
/////////////////////////////////////////////////
// NOTE(nic): Linux Platform Implementation

#include <sys/stat.h>
#include <pthread.h>
#include <fcntl.h>
#include <spawn.h>
#include <errno.h>
#include <dlfcn.h>
#include <sys/mman.h>
#include <dirent.h>
#include <sys/types.h>
#define Font X11Font
#include <X11/Xlib.h>
#include <X11/Xutil.h>
// TODO(nic): dynamically load alsa
#pragma push_macro("assert") // NOTE(nic): fuck you alsa
#include <alsa/asoundlib.h>
#pragma pop_macro("assert")

/////////////////////////////////////////////////
// NOTE(nic): Platform Info

PlatformInfo
platform_info(void)
{
  local_persist u64 page_size;
  local_persist u64 core_count;
  local_persist u64 double_click_nanos;
  if (!page_size || !core_count)
  {
    page_size = sysconf(_SC_PAGESIZE);
    core_count = sysconf(_SC_NPROCESSORS_ONLN);
    double_click_nanos = 400000000;
  }
  PlatformInfo result = {0};
  result.page_size = page_size;
  result.core_count = core_count;
  result.double_click_nanos = double_click_nanos;
  return result;
}

/////////////////////////////////////////////////
// NOTE(nic): Time

u64
lnx_timespec_nanos(struct timespec time)
{
  return (u64)time.tv_sec * 1000000000ull + (u64)time.tv_nsec;
}

u64
time_nanos_now(void)
{
  struct timespec now;
  clock_gettime(CLOCK_MONOTONIC, &now);
  u64 result = lnx_timespec_nanos(now);
  return result;
}

void
time_sleep_nanos(u64 t)
{
  struct timespec req = {0};
  struct timespec rem = {0};
  req.tv_nsec = t;
  while (nanosleep(&req, &rem) == -1)
  {
    req = rem;
  }
}

/////////////////////////////////////////////////
// NOTE(nic): Virtual Memory Allocations

void *
virtual_mem_reserve(u64 size)
{
  return mmap(0, size, PROT_READ|PROT_WRITE, MAP_PRIVATE|MAP_ANONYMOUS, -1, 0);
}

void
virtual_mem_release(void *ptr, u64 size)
{
  munmap(ptr, size);
}

void *
virtual_mem_reserve_circular(u64 size)
{
  assert(is_power_of_two(size));
  i32 fd = memfd_create("circular_buffer", 0);
  i32 sized = ftruncate(fd, size);
  void *backing = mmap(0, size<<1, PROT_NONE, MAP_PRIVATE|MAP_ANONYMOUS, -1, 0);
  void *head = mmap(backing, size, PROT_READ|PROT_WRITE, MAP_FIXED|MAP_SHARED, fd, 0);
  void *tail = mmap(backing+size, size, PROT_READ|PROT_WRITE, MAP_FIXED|MAP_SHARED, fd, 0);
  assert(fd != -1);
  assert(sized != -1);
  assert(backing != MAP_FAILED);
  assert(head == backing);
  assert(tail == backing + size);
  close(fd);
  return backing;
}

void
virtual_mem_release_circular(void *ptr, u64 size)
{
  assert(is_power_of_two(size));
  munmap(ptr, size<<1);
}

/////////////////////////////////////////////////
// NOTE(nic): Dynamic Library

void
lib_open(Lib *lib, LIB flags, String path)
{
  lib_close(lib);
  Scratch scratch = scratch_start();
  i32 f = 0;
  if (flags & LIB_LAZY) f = RTLD_LAZY;
  if (flags & LIB_NOW) f = RTLD_NOW;
  String pathc = strc_copy(scratch.arena, path);
  lib->lib = dlopen((char *)pathc.str, f);
  scratch_end(scratch);
}

void *
lib_load(Lib *lib, char *symbol)
{
  return dlsym(lib->lib, symbol);
}

void
lib_close(Lib *lib)
{
  if (lib->lib)
  {
    dlclose(lib->lib);
  }
}

/////////////////////////////////////////////////
// NOTE(nic): Files

File
file_open(FILE_OPEN flags, String path)
{
  Scratch scratch = scratch_start();
  File result = {0};
  i32 file_flags = 0;
  if (flags & FILE_OPEN_READ)
  {
    file_flags = O_RDONLY;
  }
  if (flags & FILE_OPEN_WRITE)
  {
    file_flags = O_WRONLY;
  }
  if ((flags & FILE_OPEN_READ) && (flags & FILE_OPEN_WRITE))
  {
    file_flags = O_RDWR;
  }
  if (flags & FILE_OPEN_CREATE)
  {
    file_flags |= O_CREAT|O_TRUNC;
  }
  file_flags |= O_CLOEXEC;
  String path_strc = strc_copy(scratch.arena, path);
  i32 fd = open((char*)path_strc.str, file_flags, 0755);
  if (fd > 0)
  {
    result.fd = fd;
  }
  scratch_end(scratch);
  return result;
}

void
file_close(File file)
{
  if (!file_is_nil(file))
  {
    close(file.fd);
  }
}

FileInfo
file_info_from_file(File file)
{
  FileInfo result = {0};
  if (!file_is_nil(file))
  {
    struct stat fd_stat = {0};
    i32 fstat_result = fstat(file.fd, &fd_stat);
    if (fstat_result != -1)
    {
      result.found  = true;
      result.size   = fd_stat.st_size;
      result.mod    = lnx_timespec_nanos(fd_stat.st_mtim);
      result.file   = !!S_ISREG(fd_stat.st_mode);
      result.dir    = !!S_ISDIR(fd_stat.st_mode);
    }
  }
  return result;
}

u64
file_read(File file, void *dst, u64 bytes)
{
  u64 result = 0;
  if (!file_is_nil(file))
  {
    u8 *ptr = dst;
    i64 bytes_to_read = bytes;
    while (bytes_to_read != 0)
    {
      i64 read_result = read(file.fd, ptr, bytes_to_read);
      if (read_result >= 0)
      {
        if (read_result == 0)
        {
          break;
        }
        bytes_to_read -= read_result;
        ptr += read_result;
        result += read_result;
      }
      else if (errno != EINTR)
      {
        break;
      }
    }
  }
  return result;
}

u64
file_write(File file, void *src, u64 bytes)
{
  u64 result = 0;
  if (!file_is_nil(file))
  {
    u8 *ptr = src;
    i64 bytes_to_write = bytes;
    while (bytes_to_write != 0)
    {
      i64 write_result = write(file.fd, ptr, bytes_to_write);
      if (write_result >= 0)
      {
        if (write_result == 0) break;
        bytes_to_write -= write_result;
        ptr += write_result;
        result += write_result;
      }
      else if (errno != EINTR)
      {
        break;
      }
    }
  }
  return result;
}

/////////////////////////////////////////////////
// NOTE(nic): Directories

void
dir_entry_list_append(Arena *arena, DirEntryList *list, DIR_ENTRY_LIST flags, String path)
{
  DIR *dir;
  struct dirent *dirent;
  Scratch scratch = scratch_start(arena);
  String pathc = strc_copy(scratch.arena, path);
  if ((dir = opendir((char *)pathc.str)))
  {
    while ((dirent = readdir(dir)))
    {
      if (dirent->d_name[0] == '.')
      {
        if (dirent->d_name[1] == 0 || 
            (dirent->d_name[1] == '.' && dirent->d_name[2] == 0))
        {
          continue;
        }
      }
      b32 is_file = dirent->d_type == DT_REG;
      b32 is_dir = dirent->d_type == DT_DIR;
      if (is_file && !(flags & DIR_ENTRY_LIST_FILE))
      {
        continue;
      }
      String namec = strc(dirent->d_name);
      String full_path = strf(arena, "%.*s/%.*s", str_varg(pathc), str_varg(namec));
      if (is_dir && (flags & DIR_ENTRY_LIST_RECURSIVE))
      {
        dir_entry_list_append(arena, list, flags, full_path);
      }
      if (is_dir && !(flags & DIR_ENTRY_LIST_DIR))
      {
        continue;
      }
      DirEntry *entry = arena_push_struct(arena, DirEntry);
      entry->name = str_pop_front(full_path, full_path.size - namec.size);;
      entry->full_path = full_path;
      entry->file = is_file;
      entry->dir = is_dir;
      dir_entry_push(arena, list, entry);
    }
    closedir(dir);
  }
  scratch_end(scratch);
}

/////////////////////////////////////////////////
// NOTE(nic): Window

typedef struct LinuxWindow LinuxWindow;
struct LinuxWindow
{
  UVec2 size;
  Vec2 mouse;
  u64 timestamp;
  Display *display; 
  Window window;
  XIM xim;
  XIC xic;
  Atom close_window;
};

global LinuxWindow lnx_window;

WMEvent
lnx_keysym_to_wm_event(KeySym keysym)
{
  WMEvent result = {0};
  WM_KEY key = WM_KEY_NULL;
  b32 right_sided = false;
  switch (keysym)
  {
    default: {} break;
    case XK_Escape: { key = WM_KEY_ESCAPE; } break;

    case XK_F1: { key = WM_KEY_F1; } break;
    case XK_F2: { key = WM_KEY_F2; } break;
    case XK_F3: { key = WM_KEY_F3; } break;
    case XK_F4: { key = WM_KEY_F4; } break;
    case XK_F5: { key = WM_KEY_F5; } break;
    case XK_F6: { key = WM_KEY_F6; } break;
    case XK_F7: { key = WM_KEY_F7; } break;
    case XK_F8: { key = WM_KEY_F8; } break;
    case XK_F9: { key = WM_KEY_F9; } break;
    case XK_F10: { key = WM_KEY_F10; } break;
    case XK_F11: { key = WM_KEY_F11; } break;
    case XK_F12: { key = WM_KEY_F12; } break;
    case XK_F13: { key = WM_KEY_F13; } break;
    case XK_F14: { key = WM_KEY_F14; } break;
    case XK_F15: { key = WM_KEY_F15; } break;
    case XK_F16: { key = WM_KEY_F16; } break;
    case XK_F17: { key = WM_KEY_F17; } break;
    case XK_F18: { key = WM_KEY_F18; } break;
    case XK_F19: { key = WM_KEY_F19; } break;
    case XK_F20: { key = WM_KEY_F20; } break;
    case XK_F21: { key = WM_KEY_F21; } break;
    case XK_F22: { key = WM_KEY_F22; } break;
    case XK_F23: { key = WM_KEY_F23; } break;
    case XK_F24: { key = WM_KEY_F24; } break;

    case XK_0: { key = WM_KEY_0; } break;
    case XK_1: { key = WM_KEY_1; } break;
    case XK_2: { key = WM_KEY_2; } break;
    case XK_3: { key = WM_KEY_3; } break;
    case XK_4: { key = WM_KEY_4; } break;
    case XK_5: { key = WM_KEY_5; } break;
    case XK_6: { key = WM_KEY_6; } break;
    case XK_7: { key = WM_KEY_7; } break;
    case XK_8: { key = WM_KEY_8; } break;
    case XK_9: { key = WM_KEY_9; } break;

    case XK_A: case XK_a: { key = WM_KEY_A; } break;
    case XK_B: case XK_b: { key = WM_KEY_B; } break;
    case XK_C: case XK_c: { key = WM_KEY_C; } break;
    case XK_D: case XK_d: { key = WM_KEY_D; } break;
    case XK_E: case XK_e: { key = WM_KEY_E; } break;
    case XK_F: case XK_f: { key = WM_KEY_F; } break;
    case XK_G: case XK_g: { key = WM_KEY_G; } break;
    case XK_H: case XK_h: { key = WM_KEY_H; } break;
    case XK_I: case XK_i: { key = WM_KEY_I; } break;
    case XK_J: case XK_j: { key = WM_KEY_J; } break;
    case XK_K: case XK_k: { key = WM_KEY_K; } break;
    case XK_L: case XK_l: { key = WM_KEY_L; } break;
    case XK_M: case XK_m: { key = WM_KEY_M; } break;
    case XK_N: case XK_n: { key = WM_KEY_N; } break;
    case XK_O: case XK_o: { key = WM_KEY_O; } break;
    case XK_P: case XK_p: { key = WM_KEY_P; } break;
    case XK_Q: case XK_q: { key = WM_KEY_Q; } break;
    case XK_R: case XK_r: { key = WM_KEY_R; } break;
    case XK_S: case XK_s: { key = WM_KEY_S; } break;
    case XK_T: case XK_t: { key = WM_KEY_T; } break;
    case XK_U: case XK_u: { key = WM_KEY_U; } break;
    case XK_V: case XK_v: { key = WM_KEY_V; } break;
    case XK_W: case XK_w: { key = WM_KEY_W; } break;
    case XK_X: case XK_x: { key = WM_KEY_X; } break;
    case XK_Y: case XK_y: { key = WM_KEY_Y; } break;
    case XK_Z: case XK_z: { key = WM_KEY_Z; } break;

    case XK_minus: { key = WM_KEY_MINUS; } break;
    case XK_equal: { key = WM_KEY_EQUAL; } break;
    case XK_BackSpace: { key = WM_KEY_BACKSPACE; } break;
    case XK_Tab: { key = WM_KEY_TAB; } break;
    case XK_bracketleft: { key = WM_KEY_LEFT_BRACKET; } break;
    case XK_bracketright: { key = WM_KEY_RIGHT_BRACKET; } break;
    case XK_backslash: { key = WM_KEY_BACKSLASH; } break;
    case XK_Caps_Lock: { key = WM_KEY_CAPS_LOCK; } break;
    case XK_semicolon: { key = WM_KEY_SEMICOLON; } break;
    case XK_grave: { key = WM_KEY_BACKTICK; } break;
    case XK_apostrophe: { key = WM_KEY_QUOTE; } break;
    case XK_Return: { key = WM_KEY_RETURN; } break;
    case XK_Shift_L: { key = WM_KEY_SHIFT; } break;
    case XK_Shift_R: { key = WM_KEY_SHIFT; right_sided = true; } break;
    case XK_comma: { key = WM_KEY_COMMA; } break;
    case XK_period: { key = WM_KEY_PERIOD; } break;
    case XK_slash: { key = WM_KEY_SLASH; } break;
    case XK_Control_L: { key = WM_KEY_CTRL; } break;
    case XK_Control_R: { key = WM_KEY_CTRL; right_sided = true; } break;
    case XK_Alt_L: { key = WM_KEY_ALT; } break;
    case XK_Alt_R: { key = WM_KEY_ALT; right_sided = true; } break;
    case XK_space: { key = WM_KEY_SPACE; } break;
    case XK_Menu: { key = WM_KEY_MENU; } break;
    case XK_Scroll_Lock: { key = WM_KEY_SCROLL_LOCK; } break;
    case XK_Pause: { key = WM_KEY_PAUSE; } break;
    case XK_Insert: { key = WM_KEY_INSERT; } break;
    case XK_Home: { key = WM_KEY_HOME; } break;
    case XK_Page_Up: { key = WM_KEY_PAGE_UP; } break;
    case XK_Page_Down: { key = WM_KEY_PAGE_DOWN; } break;
    case XK_Delete: { key = WM_KEY_DELETE; } break;
    case XK_End: { key = WM_KEY_END; } break;
    case XK_Up: { key = WM_KEY_UP; } break;
    case XK_Left: { key = WM_KEY_LEFT; } break;
    case XK_Right: { key = WM_KEY_RIGHT; } break;
    case XK_Down: { key = WM_KEY_DOWN; } break;
  }
  result.key = key;
  result.right_sided = right_sided;
  return result;
}

// NOTE(nic): GLX definitions
#define GLX_RGBA		     4
#define GLX_DEPTH_SIZE	 12
#define GLX_DOUBLEBUFFER 5
typedef void * GLXContext;
typedef XID GLXDrawable;
typedef XVisualInfo *(*glXChooseVisualProc)(Display *, int, int *);
typedef GLXContext (*glXCreateContextProc)(Display *, XVisualInfo *, GLXContext, Bool);
typedef Bool (*glXMakeCurrentProc)(Display *, GLXDrawable, GLXContext);
typedef void *(*glXGetProcAddressARBProc)(char *);
typedef void (*glXSwapIntervalEXTProc)(Display *, GLXDrawable, int);
typedef void (*glXSwapBuffersProc)(Display *, GLXDrawable);
global glXSwapBuffersProc glXSwapBuffers;

// TODO(nic): log errors intelligently for crash reports
WMWindow
wm_window_open(UVec2 size, String title)
{
  LinuxWindow *window = &lnx_window;
  window->size = size;

  // NOTE(nic): load glx
  Lib glx_lib = {0};
  String glx_lib_names[] = {str_lit("libGL.so.1"), str_lit("libGLX.so.0")};
  for (String *lib_name = glx_lib_names;
       lib_name < glx_lib_names + array_len(glx_lib_names);
       lib_name++)
  {
    lib_open(&glx_lib, LIB_LAZY, *lib_name);
    if (glx_lib.lib)
    {
      break;
    }
  } 
  glXChooseVisualProc glXChooseVisual = (glXChooseVisualProc)lib_load(&glx_lib, "glXChooseVisual");
  glXCreateContextProc glXCreateContext = (glXCreateContextProc)lib_load(&glx_lib, "glXCreateContext");
  glXMakeCurrentProc glXMakeCurrent = (glXMakeCurrentProc)lib_load(&glx_lib, "glXMakeCurrent");
  glXGetProcAddressARBProc glXGetProcAddressARB = (glXGetProcAddressARBProc)lib_load(&glx_lib, "glXGetProcAddressARB");
  glXSwapIntervalEXTProc glXSwapIntervalEXT = (glXSwapIntervalEXTProc)glXGetProcAddressARB("glXSwapIntervalEXT");
  glXSwapBuffers = (glXSwapBuffersProc)lib_load(&glx_lib, "glXSwapBuffers");
  // TODO(nic): handle a missing or failed swap interval

  // NOTE(nic): open window
  Scratch scratch = scratch_start();
  window->display = XOpenDisplay(0);
  Window root = XDefaultRootWindow(window->display);
  i32 opengl_attributes[] = {GLX_RGBA, GLX_DEPTH_SIZE, 24, GLX_DOUBLEBUFFER, None};
  XVisualInfo *visual = glXChooseVisual(window->display, 0, opengl_attributes);
  Colormap color_map = XCreateColormap(window->display, root, visual->visual, AllocNone);
  XSetWindowAttributes attributes = {0};
  attributes.colormap = color_map;
  attributes.event_mask = KeyPressMask|KeyReleaseMask|ButtonPressMask|ButtonReleaseMask
                          |PointerMotionMask|ExposureMask|StructureNotifyMask|FocusChangeMask;
  window->window = XCreateWindow(window->display, root, 0, 0, size.x, size.y, 0, visual->depth, 
                                 InputOutput, visual->visual, CWColormap|CWEventMask, &attributes);
  String titlec = strc_copy(scratch.arena, title);
  XStoreName(window->display, window->window, (char *)titlec.str);
  XMapWindow(window->display, window->window);
  window->close_window = XInternAtom(window->display, "WM_DELETE_WINDOW", 0);
  XSetWMProtocols(window->display, window->window, &window->close_window, 1);
  scratch_end(scratch);

  // NOTE(nic): initialize opengl context
  GLXContext gl = glXCreateContext(window->display, visual, 0, true);
  glXMakeCurrent(window->display, window->window, gl);
  glXSwapIntervalEXT(window->display, window->window, 0);

  // NOTE(nic): initialize input context
  window->xim = XOpenIM(window->display, 0, 0, 0);
  window->xic = XCreateIC(window->xim, XNInputStyle, XIMPreeditNothing|XIMStatusNothing, 
               XNClientWindow, window->window, NULL);
  long im_mask = 0;
  XGetICValues(window->xic, XNFilterEvents, &im_mask, NULL);
  XSelectInput(window->display, window->window, im_mask|attributes.event_mask);
  XSetICFocus(window->xic);

  WMWindow result = {0};
  result.handle = window;
  return result;
}

void
wm_event_list_push(Arena *arena, LinuxWindow *window, WMEventList *list, WMEvent event)
{
  WMEvent *node = arena_push_struct(arena, WMEvent);
  mem_copy_struct(node, &event);
  node->window.handle = window;
  node->mouse_position = window->mouse;
  node->timestamp = window->timestamp;
  dllt_push_back(list, first, last, next, prev, node);
}

// TODO(nic): WM_KILLFOCUS window lose focus event
WMEventList
wm_events(Arena *arena)
{
  LinuxWindow *window = &lnx_window;
  WMEventList result = {0};
  XEvent x11_event = {0};
  while (XPending(window->display))
  {
    XNextEvent(window->display, &x11_event);
    if (XFilterEvent(&x11_event, None))
    {
      continue;
    }
    window->timestamp = time_nanos_now();
    switch (x11_event.type)
    {
      case FocusOut:
      {
        WMEvent event = {0};
        event.kind = WM_EVENT_LOST_FOCUS;
        wm_event_list_push(arena, window, &result, event);
      } break;
      case ClientMessage:
      {
        if (x11_event.xclient.data.l[0] == (i64)window->close_window)
        {
          WMEvent event = {0};
          event.kind = WM_EVENT_CLOSE;
          wm_event_list_push(arena, window, &result, event);
        }
      } break;
      case ConfigureNotify:
      {
        window->size.x = x11_event.xconfigure.width;
        window->size.y = x11_event.xconfigure.height;
      } break;
      case KeyPress:
      case KeyRelease:
      {
        char text[256];
        KeySym keysym = XLookupKeysym(&x11_event.xkey, 0);
        u64 str_size = Xutf8LookupString(window->xic, &x11_event.xkey, (char *)text, sizeof(text), 0, 0);
        WMEvent event = lnx_keysym_to_wm_event(keysym);
        if (str_size && x11_event.type == KeyPress)
        {
          WMEvent string_event = {0};
          string_event.string = str_copy(arena, str((u8 *)text, str_size));
          string_event.kind = WM_EVENT_STRING;
          string_event.string = str_copy(arena, str((u8 *)text, str_size));
          wm_event_list_push(arena, window, &result, string_event);
        }
        event.kind = (x11_event.type == KeyPress) ? WM_EVENT_PRESS : WM_EVENT_RELEASE;
        if (x11_event.xkey.state & ControlMask) event.modifiers |= WM_MODIFIER_CTRL;
        if (x11_event.xkey.state & ShiftMask) event.modifiers |= WM_MODIFIER_SHIFT;
        if (x11_event.xkey.state & Mod1Mask) event.modifiers |= WM_MODIFIER_ALT;
        wm_event_list_push(arena, window, &result, event);
      } break;
      case ButtonPress:
      case ButtonRelease:
      {
        WMEvent event = {0};
        event.kind = (x11_event.type == ButtonPress) ? WM_EVENT_PRESS : WM_EVENT_RELEASE;
        if (x11_event.xbutton.button == Button1) event.key = WM_KEY_LEFT_MOUSE;
        if (x11_event.xbutton.button == Button2) event.key = WM_KEY_MIDDLE_MOUSE;
        if (x11_event.xbutton.button == Button3) event.key = WM_KEY_RIGHT_MOUSE;
        if (x11_event.xbutton.button == Button4)
        {
          if (x11_event.type == ButtonRelease) break;
          event.kind = WM_EVENT_SCROLL;
          event.scroll.y += !!!(x11_event.xbutton.state & ShiftMask) * 1.0f;
          event.scroll.x +=  !!(x11_event.xbutton.state & ShiftMask) * 1.0f;
        }
        if (x11_event.xbutton.button == Button5)
        {
          if (x11_event.type == ButtonRelease) break;
          event.kind = WM_EVENT_SCROLL;
          event.scroll.y -= !!!(x11_event.xbutton.state & ShiftMask) * 1.0f;
          event.scroll.x -=  !!(x11_event.xbutton.state & ShiftMask) * 1.0f;
        }
        wm_event_list_push(arena, window, &result, event);
      } break;
      case MotionNotify:
      {
        WMEvent event = {0};
        event.kind = WM_EVENT_MOUSE;
        Vec2 new_mouse_position = v2(x11_event.xmotion.x, x11_event.xmotion.y);
        event.mouse_delta = v2_sub(new_mouse_position, window->mouse);
        window->mouse = new_mouse_position;
        wm_event_list_push(arena, window, &result, event);
      } break;
    }
  }
  return result;
}

UVec2
wm_window_size(WMWindow handle)
{
  LinuxWindow *window = handle.handle;
  return window->size;
}

void
wm_window_set_title(WMWindow handle, String title)
{
  LinuxWindow *window = handle.handle;
  Scratch scratch = scratch_start();
  String titlec = strc_copy(scratch.arena, title);
  XStoreName(window->display, window->window, (char *)titlec.str);
  scratch_end(scratch);
}

void
wm_present(WMWindow handle)
{
  LinuxWindow *window = handle.handle;
  glXSwapBuffers(window->display, window->window);
}

/////////////////////////////////////////////////
// NOTE(nic): Audio

global WMAudioParams wm_audio_params;
global b32 alsa_load_failed;
global snd_pcm_t *lnx_pcm_handle;
global b32 lnx_resume;

#define alsa__snd_alloca(ptr,type) do { *ptr = (type##_t *) alloca(alsa_##type##_sizeof()); memset(*ptr, 0, alsa_##type##_sizeof()); } while (0)
#define alsa_snd_pcm_hw_params_alloca(ptr) alsa__snd_alloca(ptr, snd_pcm_hw_params)
#define alsa_snd_pcm_sw_params_alloca(ptr) alsa__snd_alloca(ptr, snd_pcm_sw_params)

#define ALSA_PROCS(X) \
  X(snd_pcm_hw_params_sizeof) \
  X(snd_pcm_sw_params_sizeof) \
  X(snd_pcm_open) \
  X(snd_pcm_hw_params_any) \
  X(snd_pcm_hw_params_set_rate_resample) \
  X(snd_pcm_hw_params_set_access) \
  X(snd_pcm_hw_params_set_format) \
  X(snd_pcm_hw_params_set_channels) \
  X(snd_pcm_hw_params_set_rate_near) \
  X(snd_pcm_hw_params_set_buffer_size_near) \
  X(snd_pcm_hw_params_set_period_size_near) \
  X(snd_pcm_hw_params) \
  X(snd_pcm_hw_params_get_buffer_size) \
  X(snd_pcm_hw_params_get_period_size) \
  X(snd_pcm_sw_params_current) \
  X(snd_pcm_sw_params_set_start_threshold) \
  X(snd_pcm_sw_params_set_avail_min) \
  X(snd_pcm_sw_params) \
  X(snd_pcm_resume) \
  X(snd_pcm_prepare) \
  X(snd_pcm_mmap_writei)

#define X(name) global typeof(name) *alsa_##name;
ALSA_PROCS(X)
#undef X

// TODO(nic): load asound dynamically
// TODO(nic): error logging
void
wm_audio_start_playback(WMWindow handle, WMAudioParams params)
{
  wm_audio_params = params;

  // NOTE(nic): load alsa
  Lib alsa_lib = {0};
  lib_openf(&alsa_lib, LIB_LAZY, "libasound.so.2");
#define X(name) \
  alsa_##name = (typeof(name)*)lib_load(&alsa_lib, #name); \
  alsa_load_failed |= alsa_##name == 0;
  ALSA_PROCS(X)
#undef X
  if (!alsa_load_failed)
  {
    // NOTE(nic): open default device
    snd_pcm_hw_params_t *hw_params;
    snd_pcm_sw_params_t *sw_params;
    alsa_snd_pcm_hw_params_alloca(&hw_params);
    alsa_snd_pcm_sw_params_alloca(&sw_params);
    alsa_snd_pcm_open(&lnx_pcm_handle, "default", SND_PCM_STREAM_PLAYBACK, SND_PCM_NONBLOCK);

    // NOTE(nic): configure hardware params
    u32 sample_rate = params.sample_rate;
    u64 buffer_size = params.buffer_frames;
    // TODO(nic): not sure what this does, this is well below the samples fed per frame in release, yet never underruns
    u64 period_size = 200;
    alsa_snd_pcm_hw_params_any(lnx_pcm_handle, hw_params);
    alsa_snd_pcm_hw_params_set_rate_resample(lnx_pcm_handle, hw_params, 1);
    alsa_snd_pcm_hw_params_set_access(lnx_pcm_handle, hw_params, SND_PCM_ACCESS_MMAP_INTERLEAVED);
    alsa_snd_pcm_hw_params_set_format(lnx_pcm_handle, hw_params, SND_PCM_FORMAT_FLOAT_LE);
    alsa_snd_pcm_hw_params_set_channels(lnx_pcm_handle, hw_params, params.channels);
    alsa_snd_pcm_hw_params_set_rate_near(lnx_pcm_handle, hw_params, &sample_rate, 0);
    alsa_snd_pcm_hw_params_set_buffer_size_near(lnx_pcm_handle, hw_params, &buffer_size);
    alsa_snd_pcm_hw_params_set_period_size_near(lnx_pcm_handle, hw_params, &period_size, 0);
    alsa_snd_pcm_hw_params(lnx_pcm_handle, hw_params);

    // NOTE(nic): configure software params
    u64 pcm_buffer_size, pcm_period_size;
    alsa_snd_pcm_hw_params_get_buffer_size(hw_params, &pcm_buffer_size);
    alsa_snd_pcm_hw_params_get_period_size(hw_params, &pcm_period_size, 0);
    alsa_snd_pcm_sw_params_current(lnx_pcm_handle, sw_params);
    alsa_snd_pcm_sw_params_set_start_threshold(lnx_pcm_handle, sw_params, 0);
    alsa_snd_pcm_sw_params_set_avail_min(lnx_pcm_handle, sw_params, pcm_period_size);
    alsa_snd_pcm_sw_params(lnx_pcm_handle, sw_params);
  }
}

// TODO(nic): error logging
void
wm_audio_write_playback(u64 frame_count, f32 *frames)
{
  if (!alsa_load_failed)
  {
    // TODO(nic): figure out why this underruns and what to do about it
    if (lnx_resume)
    {
      i32 resume_result = alsa_snd_pcm_resume(lnx_pcm_handle);
      if (resume_result != -EAGAIN)
      {
        if (resume_result < 0)
        {
          i32 prepare_result = alsa_snd_pcm_prepare(lnx_pcm_handle);
          if (prepare_result < 0)
          {
            lnx_pcm_handle = 0;
          }
        }
        lnx_resume = false;
      }
    }
    if (!lnx_resume && lnx_pcm_handle)
    {
      f32 *ptr = frames;
      u64 cptr = frame_count;
      while (cptr > 0)
      {
        i32 mmap_write_result = alsa_snd_pcm_mmap_writei(lnx_pcm_handle, ptr, cptr);
        if (mmap_write_result < 0)
        {
          if (mmap_write_result == -EBADFD)
          {
            lnx_pcm_handle = 0;
          }
          if (mmap_write_result == -EPIPE)
          {
            printf("audio underrun\n");
            i32 prepare_result = alsa_snd_pcm_prepare(lnx_pcm_handle);
            if (prepare_result < 0)
            {
              lnx_pcm_handle = 0;
            }
          }
          // TODO(nic): ESTRPIPE
          break;
        }
        ptr += mmap_write_result*wm_audio_params.channels;
        cptr -= mmap_write_result;
      }
    }
  }
}
#endif // NB_LINUX
#endif // NB_PLATFORM_IMPLEMENTATION

#endif // NB_H
