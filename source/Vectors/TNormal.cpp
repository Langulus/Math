///                                                                           
/// Langulus::Math                                                            
/// Copyright (c) 2014 Dimo Markov <team@langulus.com>                        
/// Part of the Langulus framework, see https://langulus.com                  
///                                                                           
/// SPDX-License-Identifier: GPL-3.0-or-later                                 
///                                                                           
#include <Langulus/Text.hpp>
#include <Langulus/Code.hpp>
#include <Langulus/Vectors/TNormal.hpp>
#include <Langulus/Annies/Functional/Compare.hpp>


namespace Langulus::Math
{
   /// Combines S and T... to form a normal type                              
   ///   @tparam S size of the vector                                         
   template<size_t S>
   struct NormalTypeGenerator {
      template<class...T>
      static void Register(Types<T...>&&) {
         (((void) MetaOf<TNormal<TVector<T, S>>>()), ...);
      }
   };

   /// Register all normal types                                              
   LANGULUS_EXPORT() void RegisterNormals() {
      NormalTypeGenerator<2>::Register(Typelists::Reals {});
      NormalTypeGenerator<3>::Register(Typelists::Reals {});
      NormalTypeGenerator<4>::Register(Typelists::Reals {});
   }
}