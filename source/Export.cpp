///                                                                           
/// Langulus::Math                                                            
/// Copyright (c) 2014 Dimo Markov <team@langulus.com>                        
/// Part of the Langulus framework, see https://langulus.com                  
///                                                                           
/// SPDX-License-Identifier: GPL-3.0-or-later                                 
///                                                                           
#include <Langulus/Math/Export.hpp>
#include <Langulus/Math/Tags.hpp>
#include "Verbs/Add.inl"
#include "Verbs/Cerp.inl"
#include "Verbs/Exponent.inl"
#include "Verbs/Lerp.inl"
#include "Verbs/Modulate.inl"
#include "Verbs/Multiply.inl"
#include "Verbs/Randomize.inl"
#include "Verbs/Move.inl"

#include <Langulus/Annies/Functional/Compare.hpp>
#include <Langulus/Annies/Functional/Convert.hpp>
#include <Langulus/Annies/Functional/Insert.hpp>

namespace Langulus::RTTI
{
   template LANGULUS_EXPORT() DefinitionVerb const* DefinitionVerb::Reflect<Verbs::Add>(bool);
   template LANGULUS_EXPORT() DefinitionVerb const* DefinitionVerb::Reflect<Verbs::Exponent>(bool);
}

namespace Langulus::Math
{
   using RTTI::MetaVerb;

   /// Register tags                                                        
   void RegisterTags() {
      (void) MetaTagOf<Tags::X>();
      (void) MetaTagOf<Tags::Y>();
      (void) MetaTagOf<Tags::Z>();
      (void) MetaTagOf<Tags::W>();
      
      (void) MetaTagOf<Tags::U>();
      (void) MetaTagOf<Tags::V>();
      (void) MetaTagOf<Tags::S>();
      (void) MetaTagOf<Tags::T>();
      
      (void) MetaTagOf<Tags::R>();
      (void) MetaTagOf<Tags::G>();
      (void) MetaTagOf<Tags::B>();
      (void) MetaTagOf<Tags::A>();
      (void) MetaTagOf<Tags::D>();
      
      (void) MetaTagOf<Tags::Transform>();
      (void) MetaTagOf<Tags::View>();
      (void) MetaTagOf<Tags::Projection>();
      (void) MetaTagOf<Tags::Solid>();
      (void) MetaTagOf<Tags::Pickable>();
      (void) MetaTagOf<Tags::Signed>();
      (void) MetaTagOf<Tags::Bilateral>();
      (void) MetaTagOf<Tags::Static>();
      (void) MetaTagOf<Tags::Boundness>();
      (void) MetaTagOf<Tags::Relative>();
      (void) MetaTagOf<Tags::Place>();
      (void) MetaTagOf<Tags::Size>();
      (void) MetaTagOf<Tags::Aim>();
      (void) MetaTagOf<Tags::Velocity>();
      (void) MetaTagOf<Tags::Acceleration>();
      (void) MetaTagOf<Tags::Sampler>();
      (void) MetaTagOf<Tags::Level>();
      (void) MetaTagOf<Tags::Interpolator>();
      (void) MetaTagOf<Tags::Perspective>();
   }

   /// Register verbs                                                         
   void RegisterVerbs() {
      // Register Multiply's built-in extensions before reflecting numeric operands.
      (void) MetaVerbOf<Verbs::Multiply>();
      (void) MetaVerbOf<Verbs::Exponent>();
      (void) MetaVerbOf<Verbs::Modulate>();
      (void) MetaVerbOf<Verbs::Randomize>();
      (void) MetaVerbOf<Verbs::Add>();
      (void) MetaVerbOf<Verbs::Lerp>();
      (void) MetaVerbOf<Verbs::Cerp>();
      (void) MetaVerbOf<Verbs::Move>();
   }
}