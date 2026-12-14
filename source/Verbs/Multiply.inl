///                                                                           
/// Langulus::Math                                                            
/// Copyright (c) 2014 Dimo Markov <team@langulus.com>                        
/// Part of the Langulus framework, see https://langulus.com                  
///                                                                           
/// SPDX-License-Identifier: GPL-3.0-or-later                                 
///                                                                           
#pragma once
#include "Langulus/CT/Able.hpp"
#include <Langulus/Verbs/Multiply.hpp>
#include <Langulus/Numbers/Infinity.hpp>
#include <Langulus/TMany.hpp>
#include <concepts>
#include <limits>

#if 0
   #define VERBOSE_MUL(...) Logger::Verbose(__VA_ARGS__)
#else
   #define VERBOSE_MUL(...) LANGULUS(NOOP)
#endif


namespace Langulus::CTTI
{
   template<class T>
   concept BuiltinMullable = not CT::BuiltinNumber<T>
                         and requires (T& t)         { {t *= t} -> ::std::same_as<T&>; }
                         and requires (T& t)         { {t /= t} -> ::std::same_as<T&>; }
                         and requires (T const& t)   { {t *  t} -> ::std::same_as<T>;  }
                         and requires (T const& t)   { {t /  t} -> ::std::same_as<T>;  };


   /// Imbue all arithmetic types with the ability to multiply and divide     
   /// each other.                                                            
   //TODO Implement the same ability from Vulkan POV in order to utilize GPU. 
   //TODO Each module reflects its own verbs. We can inspect these verbs at   
   //TODO runtime and decide which implementation to use depending on context.
   LglsImplementAbilitiesForConcept(BuiltinMullable, LHS) {
      using Can = Verbs::Multiply;

      /// Destructive version, LHS is mutable. This won't allocate unless     
      /// conversion occurs.                                                  
      static bool Default(LHS& lhs, CT::Executable auto& verb) {
         auto const mass = static_cast<LHS>(verb.GetMass());
         Many const rhs  = verb.GetRHS();
         if (rhs.IsEmpty())
            return Default(static_cast<LHS const&>(lhs), verb);
         if (rhs.template IsSame<LHS>()) {
            // Easy path - types are the same                           
            auto& rhs_typed = reinterpret_cast<TMany<LHS> const&>(rhs);
            Inner(mass, lhs, rhs_typed);
            return true;
         }
         else {
            // Hard path - we must attempt conversion to LHS            
            TMany<LHS> converted;
            if (not rhs.ConvertTo(converted))
               return false;

            Inner(mass, lhs, converted);
            return true;
         }
      }
      
      /// Non-destructive version, LHS is constant. Will allocate if          
      /// conversion occurs, or if verb output isn't reserved enough.         
      static bool Default(LHS const& lhs, CT::Executable auto& verb) {
         auto const mass = static_cast<LHS>(verb.GetMass());
         Many const rhs  = verb.GetRHS();
         if (rhs.IsEmpty()) {
            if (verb.IsMissing())
               return false;
            if (mass < 0)
               verb << LHS {1} / (lhs * mass);
            else if (mass != 1)
               verb << lhs * mass;
            else verb << lhs;
            return true;
         }

         auto result = lhs;
         if (rhs.template IsSame<LHS>()) {
            // Easy path - types are the same                           
            auto& rhs_typed = reinterpret_cast<TMany<LHS> const&>(rhs);
            Inner(mass, result, rhs_typed);
            verb << result;
            return true;
         }
         else {
            // Hard path - we must attempt conversion to LHS            
            TMany<LHS> converted;
            if (not rhs.ConvertTo(converted))
               return false;

            Inner(mass, result, converted);
            verb << result;
            return true;
         }
      }

   private:
      /// Common helper                                                       
      static void Inner(LHS const mass, LHS& lhs, TMany<LHS> const& rhs) noexcept {
         if (mass > 0) {
            // Multiply                                                 
            for (LHS const& i : rhs)
               lhs *= i * mass;
         }
         else {
            // Divide                                                   
            for (LHS const& i : rhs)
               lhs /= i * mass;
         }
      }
   };


   ///                                                                        
   /// Addition/subtraction of infinities                                     
   LglsImplementAbilitiesFor(Math::Infinity) {
      using Can = Verbs::Multiply;

      /// Infinity * or / anything = infinity                                 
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

#undef VERBOSE_MUL