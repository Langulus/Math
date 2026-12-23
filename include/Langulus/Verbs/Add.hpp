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
/// MARK: Add/Subtract                                                        
/// Performs arithmetic addition or subtraction                               
///                                                                           
LANGULUS_DEFINE_OPERATOR(Add, Subtract, " + ", " - ", 4,
   "Performs arithmetic addition or subtraction",
   int, long, long long, float, double, long double
);

namespace Langulus::RTTI
{
   // Math instantiates reflection where the arithmetic abilities are visible.
   extern template DefinitionVerb const* DefinitionVerb::Reflect<Verbs::Add>(bool);
}

/*namespace Langulus::Verbs
{
   using namespace Flow;

   struct Add : ArithmeticVerb<Add, true> {
      LANGULUS(POSITIVE_VERB) "Add";
      LANGULUS(NEGATIVE_VERB) "Subtract";
      LANGULUS(POSITIVE_OPERATOR) " + ";
      LANGULUS(NEGATIVE_OPERATOR) " - ";
      LANGULUS(PRECEDENCE) 4;
      LANGULUS(INFO) "";

      using ArithmeticVerb::ArithmeticVerb;*/

      /*template<CT::Dense, CT::NotVoid...>
      static constexpr bool AvailableFor() noexcept;
      template<CT::Dense, CT::NotVoid...>
      static constexpr auto Of() noexcept;

      template<CT::Dense T>
      static bool ExecuteIn(T&, Verb&);*/

      /*static bool ExecuteDefault(Many const&, Verb&);
      static bool ExecuteDefault(Many&, Verb&);
      static bool ExecuteStateless(Verb&);

      template<CT::NotVoid...>
      static bool OperateOnTypes(Many const&, Many const&, Verb&);
      template<CT::NotVoid...>
      static bool OperateOnTypes(Many const&, Many&, Verb&);
      template<CT::NotVoid...>
      static bool OperateOnTypes(Many&, Verb&);
   };
}*/