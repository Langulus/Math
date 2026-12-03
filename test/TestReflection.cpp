///                                                                           
/// Langulus::Math                                                            
/// Copyright (c) 2014 Dimo Markov <team@langulus.com>                        
/// Part of the Langulus framework, see https://langulus.com                  
///                                                                           
/// SPDX-License-Identifier: GPL-3.0-or-later                                 
///                                                                           
#include <Langulus/Text.hpp>
#include <Langulus/Math/Angle.hpp>
#include <Langulus/Math/Export.hpp>
#include <Langulus/Math/Vector.hpp>
#include <Langulus/RTTI/Registry.hpp>
#include <Langulus/Testing.hpp>

using namespace Langulus;
using namespace Langulus::Math;

SCENARIO("Math specializations have distinct reflection tokens") {
   REQUIRE(NameOf<Yaw>() == "Yaw");
   REQUIRE(NameOf<Yawd>() == "Yawd");
   REQUIRE(NameOf<Pitch>() == "Pitch");
   REQUIRE(NameOf<Roll>() == "Roll");
   REQUIRE(NameOf<Yawdf>() != NameOf<Yawdd>());
   REQUIRE(NameOf<Yawrf>() != NameOf<Yawrd>());
   REQUIRE(NameOf<Yawdf>() != NameOf<Yawrf>());
   REQUIRE(NameOf<Yawdd>() != NameOf<Yawrd>());
   REQUIRE(NameOf<Yawdf>() != NameOf<Yawrd>());
   REQUIRE(NameOf<Yawdd>() != NameOf<Yawrf>());
   if constexpr (Same<float, Real>) {
      REQUIRE(NameOf<Yawrd>() == "Yawrd");
      REQUIRE(NameOf<Yawdd>() == "Yawdd");
   }
   else if constexpr (Same<double, Real>) {
      REQUIRE(NameOf<Yawrf>() == "Yawrf");
      REQUIRE(NameOf<Yawdf>() == "Yawdf");
   }

   REQUIRE_NOTHROW(RegisterAngles());
   REQUIRE_NOTHROW(RegisterVectors());

   #if LANGULUS_FEATURE(MANAGED_REFLECTION)
      REQUIRE(RTTI::Registry::GetMetaDataByToken(NameOf<Yawdf>()) == MetaDataOf<Yawdf>());
      REQUIRE(RTTI::Registry::GetMetaDataByToken(NameOf<Yawdd>()) == MetaDataOf<Yawdd>());
      REQUIRE(RTTI::Registry::GetMetaDataByToken(NameOf<Yawrf>()) == MetaDataOf<Yawrf>());
      REQUIRE(RTTI::Registry::GetMetaDataByToken(NameOf<Yawrd>()) == MetaDataOf<Yawrd>());
      REQUIRE(RTTI::Registry::GetMetaConstByToken("Axes::X"));
      REQUIRE(RTTI::Registry::GetMetaConstByToken("Axes::Xu8"));
      REQUIRE(RTTI::Registry::GetMetaConstByToken("Origin"));
      REQUIRE(RTTI::Registry::GetMetaConstByToken("Originu8"));
      if constexpr (not Same<double, Real>) {
         REQUIRE(RTTI::Registry::GetMetaConstByToken("Axes::Xd"));
         REQUIRE(RTTI::Registry::GetMetaConstByToken("Cardinal::Leftd"));
         REQUIRE(CMeta(RTTI::Registry::GetMetaConstByToken("Cardinal::Leftd")).GetCppName() ==
            CppNameOf<Axes::Left<double>>());
      }
      if constexpr (not Same<float, Real>) {
         REQUIRE(RTTI::Registry::GetMetaConstByToken("Axes::Xf"));
         REQUIRE(RTTI::Registry::GetMetaConstByToken("Cardinal::Leftf"));
         REQUIRE(CMeta(RTTI::Registry::GetMetaConstByToken("Cardinal::Leftf")).GetCppName() ==
            CppNameOf<Axes::Left<float>>());
      }
      REQUIRE(CMeta(RTTI::Registry::GetMetaConstByToken("Axes::X")).GetCppName() ==
         CppNameOf<Axes::X<Real>>());
      REQUIRE(CMeta(RTTI::Registry::GetMetaConstByToken("Axes::Xu8")).GetCppName() ==
         CppNameOf<Axes::X<uint8_t>>());
      REQUIRE(RTTI::Registry::GetMetaConstByToken("Axes::Xu8") !=
         RTTI::Registry::GetMetaConstByToken("Axes::X"));
      REQUIRE(CMeta(RTTI::Registry::GetMetaConstByToken("Originu8")).GetCppName() ==
         CppNameOf<Axes::Origin<uint8_t>>());
   #endif
}
