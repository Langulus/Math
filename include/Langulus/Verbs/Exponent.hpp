///                                                                           
/// Langulus::Math                                                            
/// Copyright (c) 2014 Dimo Markov <team@langulus.com>                        
/// Part of the Langulus framework, see https://langulus.com                  
///                                                                           
/// SPDX-License-Identifier: GPL-3.0-or-later                                 
///                                                                           
#pragma once
#include <Langulus/TVerb.hpp>


///                                                                           
/// MARK: Exponent/Root                                                       
/// Performs exponentiation or root                                           
///                                                                           
LANGULUS_DEFINE_OPERATOR(Exponent, Root, "^", "^-", 6,
   "Performs exponentiation or root",
   float, double, long double
);

namespace Langulus::RTTI
{
   // Math instantiates reflection where the arithmetic abilities are visible.
   extern template DefinitionVerb const* DefinitionVerb::Reflect<Verbs::Exponent>(bool);
}

/*namespace Langulus::Verbs
{
   using namespace Flow;

   struct Exponent : ArithmeticVerb<Exponent, true> {
      LANGULUS(POSITIVE_VERB) "Exponent";
      LANGULUS(NEGATIVE_VERB) "Root";
      LANGULUS(POSITIVE_OPERATOR) "^";
      LANGULUS(NEGATIVE_OPERATOR) "^^";
      LANGULUS(PRECEDENCE) 6;
      LANGULUS(INFO) "Performs exponentiation or root";

      using ArithmeticVerb::ArithmeticVerb;*/

      /*template<CT::Dense, CT::NotVoid...>
      static constexpr bool AvailableFor() noexcept;
      template<CT::Dense, CT::NotVoid...>
      static constexpr auto Of() noexcept;

      template<CT::Dense T>
      static bool ExecuteIn(T&, Verb&);*/

      /*static bool ExecuteDefault(Many const&, Verb&);
      static bool ExecuteDefault(Many&, Verb&);

      template<CT::NotVoid...>
      static bool OperateOnTypes(Many const&, Many const&, Verb&);
      template<CT::NotVoid...>
      static bool OperateOnTypes(Many const&, Many&, Verb&);
   };
}*/