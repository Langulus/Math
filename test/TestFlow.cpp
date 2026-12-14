///                                                                           
/// Langulus::Math                                                            
/// Copyright (c) 2014 Dimo Markov <team@langulus.com>                        
/// Part of the Langulus framework, see https://langulus.com                  
///                                                                           
/// SPDX-License-Identifier: GPL-3.0-or-later                                 
///                                                                           
#include "Common.hpp"
#include <Langulus/Math/Tags.hpp>
#include <Langulus/Many.hpp>
#include <Langulus/Math/Export.hpp>
#include <Langulus/Math/Vector.hpp>
#include <Langulus/Math/Normal.hpp>
#include <Langulus/Verbs/Create.hpp>
#include <Langulus/Verbs/Select.hpp>
#include <Langulus/Verbs/Conjunct.hpp>
#include <Langulus/Verbs/Do.hpp>
#include <Langulus/Verbs/Move.hpp>
#include <Langulus/Verbs/Add.hpp>
#include <Langulus/Verbs/Exponent.hpp>
#include <Langulus/Verbs/Multiply.hpp>
#include <limits>

TEST_CASE("Prefix create dispatches on the recipe through its binary ability") {
   const auto recipe = Recipe::For<Vec2>(Real(2), Real(3));
   Verbs::Create direct {recipe};
   Verbs::Create integrated {recipe};

   REQUIRE(direct.Run());
   REQUIRE(Flow::ExecuteVerb({}, integrated, true));
   CHECK(direct.GetOutput() == Many {Vec2 {2, 3}});
   CHECK(integrated.GetOutput() == direct.GetOutput());
   CHECK(direct.GetLHS().IsEmpty());
   CHECK(direct.GetRHS() == Many {recipe});
}

TEST_CASE("Prefix addition reuses binary dispatch without modifying its operands") {
   const Many operands {Real(2), Real(3)};
   auto direct = Verbs::Add {Absorb, operands}.SetMass(-1);
   auto integrated = Verbs::Add {Absorb, operands}.SetMass(-1);

   REQUIRE(direct.Run());
   REQUIRE(Flow::ExecuteVerb({}, integrated, true));
   CHECK(direct.GetOutput() == Many {Real(-2), Real(-3)});
   CHECK(integrated.GetOutput() == direct.GetOutput());
   CHECK(direct.GetLHS().IsEmpty());
   CHECK(direct.GetRHS() == Many {Real(2), Real(3)});
   CHECK(integrated.GetRHS() == direct.GetRHS());

   auto positive = Verbs::Add {::std::numeric_limits<long long>::max()};
   REQUIRE(positive.Run());
   CHECK(positive.GetOutput() == positive.GetRHS());

   auto overflow = Verbs::Add {::std::numeric_limits<int>::min()}.SetMass(-1);
   CHECK_FALSE(overflow.Run(true));
   CHECK_FALSE(overflow.IsDone());

   auto missing = Verbs::Add {Absorb, Many::Past()}.SetMass(-1);
   CHECK_FALSE(missing.Run(true));
   CHECK_FALSE(Flow::ExecuteVerb({}, missing, true));
}

SCENARIO("Parsing scripts") {
   using Annies::Many;

   Many pastMissing = Many::Past();
   Many futureMissing = Many::Future();

   GIVEN("The script: - 4 ^ 2") {
      const auto code = "- 4 ^ 2"_code;

      WHEN("Parsed without optimization") {
         Many required = Verbs::Add {//Many {
            Verbs::Exponent {Real(2)}.In(Real(4))
         //}
         }.SetMass(-1);

         const auto parsed = code.Parse(false);
         DumpResults(code, parsed, required);
         REQUIRE(parsed == required);
      }

      WHEN("Parsed with optimization") {
         Many required = Real(-16);

         const auto parsed = code.Parse();
         DumpResults(code, parsed, required);
         REQUIRE(parsed == required);
      }
   }

   GIVEN("The script: - .sampler.y ^ 2") {
      const auto code = "- .sampler.y ^ 2"_code;

      WHEN("Parsed without optimization") {
         Many required = Verbs::Add {//Many {
            Verbs::Exponent {Real(2)}.In(
               Verbs::Select {MetaOf<Tags::Y>()}.In(
                  Verbs::Select {MetaOf<Tags::Sampler>()}
               )
            )
         //}
         }.SetMass(-1);

         const auto parsed = code.Parse();
         DumpResults(code, parsed, required);
         REQUIRE(parsed == required);
      }
   }

   GIVEN("The script: Vec2(.sampler.x, -(.time * 8.75 - .sampler.y ^ 2))") {
      const auto code = "Vec2(.sampler.x, -(.time * 8.75 - .sampler.y ^ 2))"_code;

      WHEN("Parsed as a runtime construction") {
         Many required = Verbs::Create {}.In(Recipe::For<Vec2>(
            Verbs::Select {MetaOf<Tags::X>()}.In(
               Verbs::Select {MetaOf<Tags::Sampler>()}
            ),
            Verbs::Add {Piecewise,
               Verbs::Add {
                  Verbs::Exponent {Real(2)}.In(
                     Verbs::Select {MetaOf<Tags::Y>()}.In(
                        Verbs::Select {MetaOf<Tags::Sampler>()}
                     )
                  )
               }.In(
                  Verbs::Multiply {Real(8.75)}.In(
                     Verbs::Select {MetaOf<Tags::Time>()}
                  )
               ).SetMass(-1)
            }.SetMass(-1)
         ));

         const auto parsed = code.Parse();
         DumpResults(code, parsed, required);
         REQUIRE(parsed == required);
      }
   }

   GIVEN("The script: Vec2(.sampler.x, -(.time * (-8.75) - .sampler.y ^ 2))") {
      const auto code = "Vec2(.sampler.x, -(.time * (-8.75) - .sampler.y ^ 2))"_code;

      WHEN("Parsed with a folded negative factor") {
         Many required = Verbs::Create {}.In(Recipe::For<Vec2>(
            Verbs::Select {MetaOf<Tags::X>()}.In(
               Verbs::Select {MetaOf<Tags::Sampler>()}
            ),
            Verbs::Add {Piecewise,
               Verbs::Add {
                  Verbs::Exponent {Real(2)}.In(
                     Verbs::Select {MetaOf<Tags::Y>()}.In(
                        Verbs::Select {MetaOf<Tags::Sampler>()}
                     )
                  )
               }.In(
                  Verbs::Multiply {Real(-8.75)}.In(
                     Verbs::Select {MetaOf<Tags::Time>()}
                  )
               ).SetMass(-1)
            }.SetMass(-1)
         ));

         const auto parsed = code.Parse();
         DumpResults(code, parsed, required);
         REQUIRE(parsed == required);
      }
   }
   
   GIVEN("The script: Create^1(Count(1)) Add^3 2") {
      const Code code = "Create^1(Count(1)) Add^3 2";
      Many const required = Verbs::Add {Real(2)}.In(
            Verbs::Create {Tags::Count {Real(1)}}.SetRate(1)
         ).SetRate(3);

      WHEN("Parsed") {
         const auto parsed = code.Parse();
         DumpResults(code, parsed, required);
         REQUIRE(parsed == required);
      }
   }

   GIVEN("The script: Create^1(Count(1)) Add^3(2)") {
      const Code code = "Create^1(Count(1)) Add^3(2)";
      Many const required = Verbs::Add {Real(2)}.In(
            Verbs::Create {Tags::Count {Real(1)}}.SetRate(1)
         ).SetRate(3);

      WHEN("Parsed") {
         const auto parsed = code.Parse();
         DumpResults(code, parsed, required);
         REQUIRE(parsed == required);
      }
   }

   GIVEN("The script: Create^1(Count(1)) Add^3(-2)") {
      const Code code = "Create^1(Count(1)) Add^3(-2)";
      Many const required = Verbs::Add {Real(-2)}.In(
            Verbs::Create {Tags::Count {Real(1)}}.SetRate(1)
         ).SetRate(3);

      WHEN("Parsed") {
         const auto parsed = code.Parse();
         DumpResults(code, parsed, required);
         REQUIRE(parsed == required);
      }
   }

   GIVEN("The script: Create^1(Count(1)) Add^2(2) Multiply^3(4)") {
      const Code code = "Create^1(Count(1)) Add^2(2) Multiply^3(4)";
      Many const multiply = Verbs::Multiply {Real(4)}
         .In(Real(2)).SetRate(3);
      Many const required = Verbs::Add {Absorb, multiply}
         .SetRate(2).In(
            Verbs::Create {Tags::Count {Real(1)}}.SetRate(1)
         );

      WHEN("Parsed") {
         const auto parsed = code.Parse();
         DumpResults(code, parsed, required);
         REQUIRE(parsed == required);
      }
   }

   GIVEN("The script: Create^1(Count(1)) + 2 * 4") {
      const Code code = "Create^1(Count(1)) + 2 * 4";
      Many const required = Verbs::Add {Real(8)}.In(
            Verbs::Create {Tags::Count {Real(1)}}.SetRate(1)
         );

      WHEN("Parsed") {
         const auto parsed = code.Parse();
         DumpResults(code, parsed, required);
         REQUIRE(parsed == required);
      }
   }

   GIVEN("The script: Create^1(Count(1)) + 2 * (-4)") {
      const Code code = "Create^1(Count(1)) + 2 * (-4)";
      Many const required = Verbs::Add {Real(-8)}.In(
            Verbs::Create {Tags::Count {Real(1)}}.SetRate(1)
         );

      WHEN("Parsed") {
         const auto parsed = code.Parse();
         DumpResults(code, parsed, required);
         REQUIRE(parsed == required);
      }
   }

   GIVEN("The script: -(2 * 8.75 - 14 ^ 2)") {
      const Code code = "-(2 * 8.75 - 14 ^ 2)";
      Many const exponent = Verbs::Exponent {Real(2)}
         .In(Real(14));
      Many const addition = Verbs::Add {Absorb, exponent}
         .SetMass(-1).In(
            Verbs::Multiply {Real(8.75)}.In(Real(2))
         );
      Many const required = Verbs::Add {Absorb, addition}
         .SetMass(-1);

      WHEN("Parsed without optimization") {
         const auto parsed = code.Parse(false);
         DumpResults(code, parsed, required);
         REQUIRE(parsed == required);
      }

      WHEN("Parsed with optimization") {
         Many required2 = Real(178.5);
         const auto parsed = code.Parse();
         DumpResults(code, parsed, required2);
         REQUIRE(parsed == required2);
      }
   }
   
   GIVEN("The script: (number? + Fraction(number??)) or (? Conjunct!8 ??)") {
      const Code code = "(number? + Fraction(number??)) or (? Conjunct!8 ??)";
      Many pastNumber {pastMissing};
      pastNumber << MetaDataOf<AbstractNumber>();
      Many futrNumber {futureMissing};
      futrNumber << MetaDataOf<AbstractNumber>();

      Verbs::Add add {Verbs::Create {}.In(Recipe::For<Fraction>(Absorb, futrNumber))};
      add.In(pastNumber);

      Verbs::Conjunct conjunct {Absorb, futureMissing};
      conjunct.In(pastMissing);
      conjunct.SetPrecedence(8);

      //Many required {Verb {add}, Verb {conjunct}};
      Many required {add, conjunct};
      required.EnableOr();

      WHEN("Parsed") {
         const auto parsed = code.Parse();
         DumpResults(code, parsed, required);
         REQUIRE(parsed == required);
      }
   }

   GIVEN("The script: (? + Fraction(number??)) or (? Conjunct!8 ??)") {
      const Code code = "(? + Fraction(number??)) or (? Conjunct!8 ??)";
      Many futrNumber {futureMissing};
      futrNumber << MetaDataOf<AbstractNumber>();

      Verbs::Add add {Verbs::Create {}.In(Recipe::For<Fraction>(Absorb, futrNumber))};
      add.In(pastMissing);

      Verbs::Conjunct conjunct {Absorb, futureMissing};
      conjunct.In(pastMissing);
      conjunct.SetPrecedence(8);

      //Many required {Verb {add}, Verb {conjunct}};
      Many required {add, conjunct};
      required.EnableOr();

      WHEN("Parsed") {
         const auto parsed = code.Parse();
         DumpResults(code, parsed, required);
         REQUIRE(parsed == required);
      }
   }

   GIVEN("The script: move (Normal3(0, 0, 1), relative)") {
      const Code code = "move (Normal3(0, 0, 1), relative)";
      Many required = Verbs::Move {
         Math::Normal3 {0, 0, 1},
         MetaTagOf<Tags::Relative>()
      };

      WHEN("Parsed") {
         const auto parsed = code.Parse();
         DumpResults(code, parsed, required);
         REQUIRE(parsed == required);
      }
   }
}
