///                                                                           
/// Langulus::Math                                                            
/// Copyright (c) 2014 Dimo Markov <team@langulus.com>                        
/// Part of the Langulus framework, see https://langulus.com                  
///                                                                           
/// SPDX-License-Identifier: GPL-3.0-or-later                                 
///                                                                           
#pragma once
#include <Langulus/Logger.hpp>
#include <Langulus/Text.hpp>
#include <Langulus/Testing/CommonTypes.hpp>
#include <Langulus/Testing/Dumping.hpp>
#include <Langulus/TTag.hpp>
#include <Langulus/Code.hpp>
#include <Langulus/Neat.hpp>

#include <Langulus/Math/Export.hpp>
#include <Langulus/Functions/Arithmetics.hpp>
#include <Langulus/Downcastable.hpp>
#include <cmath>
#include <tuple>

using namespace Langulus;
using namespace Langulus::Math;
using namespace Langulus::Flow;

struct Approx {
   double value;
   double tolerance = -1;

   explicit Approx(double v) : value {v} {}
   Approx& margin(double m) { tolerance = m; return *this; }

   template<class T>
   friend bool operator == (T lhs, Approx const& rhs) {
      if (rhs.tolerance >= 0)
         return ::std::abs(static_cast<double>(lhs) - rhs.value) <= rhs.tolerance;
      return lhs == doctest::Approx(rhs.value);
   }
};

template<class T>
Code SerializeCode(T const& value) {
   Code result;
   REQUIRE(Langulus::Serialize(value, result));
   return result;
}

#define REAL_TYPES float, double
#define SIGNED_INTEGER_TYPES ::std::int8_t, ::std::int16_t, ::std::int32_t, ::std::int64_t
#define UNSIGNED_TYPES ::std::uint8_t, ::std::uint16_t, ::std::uint32_t, ::std::uint64_t
#define INTEGER_TYPES SIGNED_INTEGER_TYPES, UNSIGNED_TYPES
#define SIGNED_TYPES SIGNED_INTEGER_TYPES, REAL_TYPES
#define ALL_TYPES INTEGER_TYPES, REAL_TYPES

using NumericTestTypes = std::tuple<ALL_TYPES>;
// Indices into NumericTestTypes, ordered as signed, unsigned, then real types.
inline constexpr int NumericLossless[10][10] {
   {0, 1, 2, 3, 0, 1, 2, 3, 8, 9},
   {1, 1, 2, 3, 1, 1, 2, 3, 8, 9},
   {2, 2, 2, 3, 2, 2, 2, 3, 8, 9},
   {3, 3, 3, 3, 3, 3, 3, 3, 8, 9},
   {0, 1, 2, 3, 4, 5, 6, 7, 8, 9},
   {1, 1, 2, 3, 5, 5, 6, 7, 8, 9},
   {2, 2, 2, 3, 6, 6, 6, 7, 8, 9},
   {3, 3, 3, 3, 7, 7, 7, 7, 8, 9},
   {8, 8, 8, 8, 8, 8, 8, 8, 8, 9},
   {9, 9, 9, 9, 9, 9, 9, 9, 9, 9},
};

/// A mockup of a fraction                                                    
struct Fraction : Downcastable {
   using CTTI_Abstract = No;
   using CTTI_Bases = Downcastable;
   Fraction() : Downcastable {this} {}
};