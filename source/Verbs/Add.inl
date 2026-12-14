///                                                                           
/// Langulus::Math                                                            
/// Copyright (c) 2014 Dimo Markov <team@langulus.com>                        
/// Part of the Langulus framework, see https://langulus.com                  
///                                                                           
/// SPDX-License-Identifier: GPL-3.0-or-later                                 
///                                                                           
#pragma once
#include "Langulus/CT/Able.hpp"
#include <Langulus/Verbs/Add.hpp>
#include <Langulus/Numbers/Infinity.hpp>
#include <Langulus/TMany.hpp>
#include <cmath>
#include <concepts>
#include <limits>

#if 0
   #define VERBOSE_ADD(...) Logger::Verbose(__VA_ARGS__)
#else
   #define VERBOSE_ADD(...) LANGULUS(NOOP)
#endif


namespace Langulus::CTTI
{
   template<class T>
   concept BuiltinAddable = CT::Signed<T>
                        and requires (T& t)         { {t += t} -> ::std::same_as<T&>; }
                        and requires (T& t)         { {t -= t} -> ::std::same_as<T&>; }
                        and requires (T const& t)   { {t +  t} -> ::std::same_as<T>;  }
                        and requires (T const& t)   { {t -  t} -> ::std::same_as<T>;  };


   /// Imbue all arithmetic types with the ability to add and subtract        
   /// each other.                                                            
   //TODO Implement the same ability from Vulkan POV in order to utilize GPU. 
   //TODO Each module reflects its own verbs. We can inspect these verbs at   
   //TODO runtime and decide which implementation to use depending on context.
   LglsImplementAbilitiesForConcept(BuiltinAddable, LHS) {
      using Can = Verbs::Add;

      //TODO eventually for constexpr verb execution?
      /*
      static constexpr LHS& Positive(LHS& lhs, CT::Executable auto& rhs) noexcept {
          return lhs += rhs;
      }
                          
      static constexpr LHS Positive(LHS const& lhs, CT::Executable auto& rhs) noexcept {
         return lhs + rhs;
      }

      static constexpr LHS& Negative(LHS& lhs, CT::Executable auto& rhs) noexcept {
          return lhs -= rhs;
      }
                          
      static constexpr LHS Negative(LHS const& lhs, CT::Executable auto& rhs) noexcept {
         return lhs - rhs;
      }*/

      /// Destructive version, LHS is mutable. This won't allocate unless     
      /// conversion occurs.                                                  
      static bool Default(LHS& lhs, CT::Executable auto& verb) {
         auto const mass = verb.GetMass();
         Many const rhs  = verb.GetRHS();
         if (rhs.IsEmpty())
            return Default(static_cast<LHS const&>(lhs), verb);
         if (rhs.template IsSame<LHS>()) {
            // Easy path - types are the same                           
            auto& rhs_typed = reinterpret_cast<TMany<LHS> const&>(rhs);
            for (LHS const& i : rhs_typed)
               lhs += i * mass;
            verb << lhs;
            return true;
         }
         else {
            // Hard path - we must attempt conversion to LHS            
            TMany<LHS> converted;
            if (not rhs.ConvertTo(converted))
               return false;

            for (LHS const& i : converted)
               lhs += i * mass;
            verb << lhs;
            return true;
         }
      }
       
      /// Non-destructive version, LHS is constant. Will allocate if          
      /// conversion occurs, or if verb output isn't reserved enough.         
      static bool Default(LHS const& lhs, CT::Executable auto& verb) {
         auto const mass = verb.GetMass();
         Many const rhs  = verb.GetRHS();
         if (rhs.IsEmpty()) {
            if (verb.IsMissing())
               return false;
            if (mass == 1) {
               verb << lhs;
               return true;
            }
            if constexpr (CT::BuiltinNumber<LHS> and CT::Integer<LHS>) {
               if (mass == -1) {
                  if (lhs == ::std::numeric_limits<LHS>::min())
                     return false;
                  verb << static_cast<LHS>(-lhs);
               }
               else {
                  const auto scaled = static_cast<long double>(lhs) * mass;
                  const auto limit = ::std::ldexp(1.0L, ::std::numeric_limits<LHS>::digits);
                  if (not ::std::isfinite(scaled) or scaled < -limit or scaled >= limit)
                     return false;
                  verb << static_cast<LHS>(scaled);
               }
            }
            else verb << static_cast<LHS>(lhs * mass);
            return true;
         }

         auto result = lhs;
         if (rhs.template IsSame<LHS>()) {
            // Easy path - types are the same                           
            auto& rhs_typed = reinterpret_cast<TMany<LHS> const&>(rhs);
            for (LHS const& i : rhs_typed)
               result += i * mass;

            verb << result;
            return true;
         }
         else {
            // Hard path - we must attempt conversion to LHS            
            TMany<LHS> converted;
            if (not rhs.ConvertTo(converted))
               return false;

            for (LHS const& i : converted)
               result += i * mass;

            verb << result;
            return true;
         }
      } 

   };

   /// Addition/subtraction of infinities                                     
   LglsImplementAbilitiesFor(Math::Infinity) {
      using Can = Verbs::Add;

      /// Infinity +/- anything = infinity                                    
      static bool Default(Math::Infinity const& lhs, CT::Executable auto& verb) {
         if (verb.GetRHS().IsEmpty()) {
            if (verb.IsMissing())
               return false;
            if (verb.GetMass() < 0) {
               if (lhs.mOrder == ::std::numeric_limits<int>::min())
                  return false;
               verb << Math::Infinity {-lhs.mOrder};
            }
            else verb << lhs;
         }
         return true;
      }
   };
}

#undef VERBOSE_ADD