//sourcehash: bbcd780ff8796ac6c969e15f8eea571ba7aa7027e668e5ae7f7da28dbc4a1fb8

/*
  This file contains docstrings for use in the Python bindings.
  Do not edit! They were automatically extracted by pybind11_mkdoc.

  This is a modified version which allows for more than 8 arguments and includes def-guard
 */

#pragma once

#ifndef __DOCSTRINGS_HPP__
#define __DOCSTRINGS_HPP__

#define MKD_EXPAND(x)                                      x
#define MKD_COUNT(_1, _2, _3, _4, _5, _6, _7, _8, _9, _10, COUNT, ...)  COUNT
#define MKD_VA_SIZE(...)                                   MKD_EXPAND(MKD_COUNT(__VA_ARGS__, 10, 9, 8, 7, 6, 5, 4, 3, 2, 1, 0))
#define MKD_CAT1(a, b)                                     a ## b
#define MKD_CAT2(a, b)                                     MKD_CAT1(a, b)
#define MKD_DOC1(n1)                                       mkd_doc_##n1
#define MKD_DOC2(n1, n2)                                   mkd_doc_##n1##_##n2
#define MKD_DOC3(n1, n2, n3)                               mkd_doc_##n1##_##n2##_##n3
#define MKD_DOC4(n1, n2, n3, n4)                           mkd_doc_##n1##_##n2##_##n3##_##n4
#define MKD_DOC5(n1, n2, n3, n4, n5)                       mkd_doc_##n1##_##n2##_##n3##_##n4##_##n5
#define MKD_DOC6(n1, n2, n3, n4, n5, n6)                   mkd_doc_##n1##_##n2##_##n3##_##n4##_##n5##_##n6
#define MKD_DOC7(n1, n2, n3, n4, n5, n6, n7)               mkd_doc_##n1##_##n2##_##n3##_##n4##_##n5##_##n6##_##n7
#define MKD_DOC8(n1, n2, n3, n4, n5, n6, n7, n8)           mkd_doc_##n1##_##n2##_##n3##_##n4##_##n5##_##n6##_##n7##_##n8
#define MKD_DOC9(n1, n2, n3, n4, n5, n6, n7, n8, n9)       mkd_doc_##n1##_##n2##_##n3##_##n4##_##n5##_##n6##_##n7##_##n8##_##n9
#define MKD_DOC10(n1, n2, n3, n4, n5, n6, n7, n8, n9, n10) mkd_doc_##n1##_##n2##_##n3##_##n4##_##n5##_##n6##_##n7##_##n8##_##n9##_##n10
#define DOC(...)                                           MKD_EXPAND(MKD_EXPAND(MKD_CAT2(MKD_DOC, MKD_VA_SIZE(__VA_ARGS__)))(__VA_ARGS__))

#if defined(__GNUG__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-variable"
#endif

#endif // __DOCSTRINGS_HPP__
#if defined(__GNUG__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-variable"
#endif


static const char *mkd_doc_themachinethatgoesping_tools_math_fma_dispatch =
R"doc(Compute out[i] = x[i] * slope + base  (fused multiply-add)

Uses the best SIMD instruction set available on the current CPU,
detected at runtime via xsimd::dispatch.  Works even without
-march=native.

Args:
    out: Output array, must hold at least ``n`` elements.
    x: Input array, must hold at least ``n`` elements.
    slope: Scalar multiplier.
    base: Scalar addend.
    n: Number of elements to process.

Template Args:
    T: Floating-point element type (float or double).

)doc";

static const char *mkd_doc_themachinethatgoesping_tools_math_fma_dispatch_2 = R"doc(Returning variant: out = fma_dispatch(x, slope, base))doc";

static const char *mkd_doc_themachinethatgoesping_tools_math_fma_dispatch_3 =
R"doc(Write into an xtensor view/container: fma_dispatch(view, x, slope,
base)

Accepts any xtensor expression with contiguous .data() and .size(),
such as xt::view(tensor, row, xt::all()).

)doc";

static const char *mkd_doc_themachinethatgoesping_tools_math_fma_dispatch_arch =
R"doc(Return the name of the SIMD architecture selected by fma_dispatch at
runtime.

E.g. "avx2", "sse2", "avx512bw", etc.

)doc";

static const char *mkd_doc_themachinethatgoesping_tools_math_fma_dispatch_kernel = R"doc()doc";

static const char *mkd_doc_themachinethatgoesping_tools_math_fma_dispatch_kernel_operator_call = R"doc()doc";

static const char *mkd_doc_themachinethatgoesping_tools_math_fma_xtensor =
R"doc(Compute out[i] = x[i] * slope + base  using xt::fma

Wraps xtensor's fma which uses compile-time SIMD (requires
-march=native for best performance).  Provided for performance
comparison with fma_dispatch.

Args:
    out: Output array, must hold at least ``n`` elements.
    x: Input array, must hold at least ``n`` elements.
    slope: Scalar multiplier.
    base: Scalar addend.
    n: Number of elements to process.

Template Args:
    T: Floating-point element type (float or double).

)doc";

static const char *mkd_doc_themachinethatgoesping_tools_math_fma_xtensor_2 = R"doc(Returning variant: out = fma_xtensor(x, slope, base))doc";

static const char *mkd_doc_themachinethatgoesping_tools_math_fma_xtensor_3 =
R"doc(Write into an xtensor view/container: fma_xtensor(view, x, slope,
base)

)doc";

static const char *mkd_doc_themachinethatgoesping_tools_math_fmab_dispatch =
R"doc(Compute out[i] = x[i] * slope + base[i]  (fused multiply-add, array
base)

Like fma_dispatch but the addend is a per-element array instead of a
scalar.

Args:
    out: Output array, must hold at least ``n`` elements.
    x: Input array, must hold at least ``n`` elements.
    slope: Scalar multiplier.
    base: Per-element addend array, must hold at least ``n`` elements.
    n: Number of elements to process.

Template Args:
    T: Floating-point element type (float or double).

)doc";

static const char *mkd_doc_themachinethatgoesping_tools_math_fmab_dispatch_2 = R"doc(Returning variant: out = fmab_dispatch(x, slope, base_arr))doc";

static const char *mkd_doc_themachinethatgoesping_tools_math_fmab_dispatch_3 =
R"doc(Write into an xtensor view/container: fmab_dispatch(view, x, slope,
base_arr)

)doc";

static const char *mkd_doc_themachinethatgoesping_tools_math_fmab_dispatch_kernel = R"doc()doc";

static const char *mkd_doc_themachinethatgoesping_tools_math_fmab_dispatch_kernel_operator_call = R"doc()doc";

static const char *mkd_doc_themachinethatgoesping_tools_math_operator_call = R"doc()doc";

static const char *mkd_doc_themachinethatgoesping_tools_math_operator_call_2 = R"doc()doc";

#if defined(__GNUG__)
#pragma GCC diagnostic pop
#endif


