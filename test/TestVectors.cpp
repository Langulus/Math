///                                                                           
/// Langulus::Math                                                            
/// Copyright (c) 2014 Dimo Markov <team@langulus.com>                        
/// Part of the Langulus framework, see https://langulus.com                  
///                                                                           
/// SPDX-License-Identifier: GPL-3.0-or-later                                 
///                                                                           
#include "Common.hpp"
#include <Langulus/Math/Vector.hpp>
#include <Langulus/Math/Normal.hpp>


TEST_CASE("Unsigned vector negation") {
   constexpr Vec4u8 input {0, 1, 2, 255};
   constexpr auto negated = -input;
   static_assert(negated.Get(0) == 0);
   static_assert(negated.Get(1) == 255);
   static_assert(negated.Get(2) == 254);
   static_assert(negated.Get(3) == 1);
   constexpr auto negated16 = -Vec2u16 {1, 65535};
   static_assert(negated16.Get(0) == 65535);
   static_assert(negated16.Get(1) == 1);
   constexpr auto negated64 = -Vec2u64 {0, 1};
   static_assert(negated64.Get(1) == static_cast<uint64_t>(-1));

   auto vector = input;
   const auto swizzled = -vector.yx();
   REQUIRE(swizzled == Vec2u8 {255, 0});
   REQUIRE(vector == input);
   REQUIRE((-Vec2u {0, 1}) == Vec2u {0, static_cast<unsigned>(-1)});
}

TEST_CASE_TEMPLATE("Vectors", TestType, 
   Vec1f   ,
   Vec1d   ,
   Vec1i   ,
   Vec1u   ,
   Vec1i8  ,
   Vec1u8  ,
   Vec1i16 ,
   Vec1u16 ,
   Vec1i32 ,
   Vec1u32 ,
   Vec1i64 ,
   Vec1u64 ,
   Vec2f   ,
   Vec2d   ,
   Vec2i   ,
   Vec2u   ,
   Vec2i8  ,
   Vec2u8  ,
   Vec2i16 ,
   Vec2u16 ,
   Vec2i32 ,
   Vec2u32 ,
   Vec2i64 ,
   Vec2u64 ,
   Vec3f   ,
   Vec3d   ,
   Vec3i   ,
   Vec3u   ,
   Vec3i8  ,
   Vec3u8  ,
   Vec3i16 ,
   Vec3u16 ,
   Vec3i32 ,
   Vec3u32 ,
   Vec3i64 ,
   Vec3u64 ,
   Vec4f   ,
   Vec4d   ,
   Vec4i   ,
   Vec4u   ,
   Vec4i8  ,
   Vec4u8  ,
   Vec4i16 ,
   Vec4u16 ,
   Vec4i32 ,
   Vec4u32 ,
   Vec4i64 ,
   Vec4u64 ,

   Normal2f,
   Normal2d,
   Normal3f,
   Normal3d,
   Normal4f,
   Normal4d
) {
   using Annies::Text;
   using Flow::Code;
   using T = TestType;
   using E = TypeOf<T>;
   constexpr auto C = ExtentOf<T>;

   GIVEN("A vector") {
      if constexpr (not CT::Normalized<T>) {
         WHEN("Default-initialized") {
            T x;
            REQUIRE(x == 0);
         }
      }
      else static_assert(not CT::Defaultable<T>);

      WHEN("Constructing a non-scalar vector with missing information (2D)") {
         T x {1, 0};

         REQUIRE(x.x == 1);

         if constexpr (C >= 2)
            REQUIRE(x.y == 0);
         if constexpr (C >= 3)
            REQUIRE(x.z == 0);
         if constexpr (C >= 4)
            REQUIRE(x.w == 0);
      }

      WHEN("Constructing a non-scalar vector with missing information (3D)") {
         T x {1, 0, 0};

         REQUIRE(x.x == 1);

         if constexpr (C >= 2)
            REQUIRE(x.y == 0);
         if constexpr (C >= 3)
            REQUIRE(x.z == 0);
         if constexpr (C >= 4)
            REQUIRE(x.w == 0);
      }

		WHEN("Assigning a vector manually") {
         T x {1, 2, 3, 4};
         x = T {0, 5, 12, 1};

         REQUIRE(x == T {0, 5, 12, 1});
		}

		WHEN("Horizontally adding a vector") {
         T x {1, 5, 12, 1};

         if constexpr (not CT::Normalized<T>) {
            if constexpr (C == 1)
               REQUIRE(x.HSum() == 1);
            else if constexpr (C == 2)
               REQUIRE(x.HSum() == (1 + 5));
            else if constexpr (C == 3)
               REQUIRE(x.HSum() == (1 + 5 + 12));
            else if constexpr (C == 4)
               REQUIRE(x.HSum() == (1 + 5 + 12 + 1));
            else
               static_assert(false, "TODO");
         }
         else {
            if constexpr (C == 2)
               REQUIRE(x.HSum() == Approx(1.1767).margin(0.0001));
            else if constexpr (C == 3)
               REQUIRE(x.HSum() == Approx(1.3805).margin(0.0001));
            else if constexpr (C == 4)
               REQUIRE(x.HSum() == Approx(1.4529).margin(0.0001));
            else
               static_assert(false, "TODO");
         }
      }

		WHEN("Horizontally multiplying a vector") {
         T x {1, 5, 12, 1};

         if constexpr (not CT::Normalized<T>) {
            if      constexpr (C == 1)
               REQUIRE(x.HMul() == 1);
            else if constexpr (C == 2)
               REQUIRE(x.HMul() == (1 * 5));
            else if constexpr (C == 3)
               REQUIRE(x.HMul() == (1 * 5 * 12));
            else if constexpr (C == 4)
               REQUIRE(x.HMul() == (1 * 5 * 12 * 1));
            else
               static_assert(false, "TODO");
         }
         else {
            if constexpr (C == 2)
               REQUIRE(x.HMul() == Approx(0.19231).margin(0.0001));
            else if constexpr (C == 3)
               REQUIRE(x.HMul() == Approx(0.02707).margin(0.0001));
            else if constexpr (C == 4)
               REQUIRE(x.HMul() == Approx(0.00205).margin(0.0001));
            else
               static_assert(false, "TODO");
         }
		}

		WHEN("Testing swizzling") {
         T x {1, 5, 12, 1};

         auto tester = []<class TEST>(TEST cx) {
            if constexpr (C == 1)
               REQUIRE(cx == 1);
            else if constexpr (C == 2) {
               if constexpr (CT::Normalized<T>) {
                  REQUIRE(cx.xy().x == Approx(0.19611).margin(0.0001));
                  REQUIRE(cx.xy().y == Approx(0.98058).margin(0.0001));

                  REQUIRE(cx.yx().x == Approx(0.98058).margin(0.0001));
                  REQUIRE(cx.yx().y == Approx(0.19611).margin(0.0001));
               }
               else {
                  REQUIRE(cx.xy()   == T {1, 5});
                  REQUIRE(cx.yx()   == T {5, 1});
               }
            }
            else if constexpr (C == 3) {
               if constexpr (CT::Normalized<T>) {
                  REQUIRE(cx.xy().x  == Approx(0.0767).margin(0.0001));
                  REQUIRE(cx.xy().y  == Approx(0.3834).margin(0.0001));
                                     
                  REQUIRE(cx.yx().x  == Approx(0.3834).margin(0.0001));
                  REQUIRE(cx.yx().y  == Approx(0.0767).margin(0.0001));

                  REQUIRE(cx.xyz().x == Approx(0.0767).margin(0.0001));
                  REQUIRE(cx.xyz().y == Approx(0.3834).margin(0.0001));
                  REQUIRE(cx.xyz().z == Approx(0.9203).margin(0.0001));

                  REQUIRE(cx.yxz().x == Approx(0.3834).margin(0.0001));
                  REQUIRE(cx.yxz().y == Approx(0.0767).margin(0.0001));
                  REQUIRE(cx.yxz().z == Approx(0.9203).margin(0.0001));

                  REQUIRE(cx.zyx().x == Approx(0.9203).margin(0.0001));
                  REQUIRE(cx.zyx().y == Approx(0.3834).margin(0.0001));
                  REQUIRE(cx.zyx().z == Approx(0.0767).margin(0.0001));
               }
               else {
                  REQUIRE(cx.xy()   == TVector<E, 2> { 1, 5});
                  REQUIRE(cx.yx()   == TVector<E, 2> { 5, 1});
                  REQUIRE(cx.xyz()  == TVector<E, 3> { 1, 5, 12});
                  REQUIRE(cx.yxz()  == TVector<E, 3> { 5, 1, 12});
                  REQUIRE(cx.zyx()  == TVector<E, 3> {12, 5, 1});
               }
            }
            else if constexpr (C == 4) {
               if constexpr (CT::Normalized<T>) {
                  REQUIRE(cx.xy().x == Approx(0.0765).margin(0.0001));
                  REQUIRE(cx.xy().y == Approx(0.3824).margin(0.0001));

                  REQUIRE(cx.yx().x == Approx(0.3824).margin(0.0001));
                  REQUIRE(cx.yx().y == Approx(0.0765).margin(0.0001));

                  REQUIRE(cx.xyz().x == Approx(0.0765).margin(0.0001));
                  REQUIRE(cx.xyz().y == Approx(0.3824).margin(0.0001));
                  REQUIRE(cx.xyz().z == Approx(0.9177).margin(0.0001));

                  REQUIRE(cx.yxz().x == Approx(0.3824).margin(0.0001));
                  REQUIRE(cx.yxz().y == Approx(0.0765).margin(0.0001));
                  REQUIRE(cx.yxz().z == Approx(0.9177).margin(0.0001));

                  REQUIRE(cx.zyx().x == Approx(0.9177).margin(0.0001));
                  REQUIRE(cx.zyx().y == Approx(0.3824).margin(0.0001));
                  REQUIRE(cx.zyx().z == Approx(0.0765).margin(0.0001));

                  REQUIRE(cx.xyzw().x == Approx(0.0765).margin(0.0001));
                  REQUIRE(cx.xyzw().y == Approx(0.3824).margin(0.0001));
                  REQUIRE(cx.xyzw().z == Approx(0.9177).margin(0.0001));
                  REQUIRE(cx.xyzw().w == Approx(0.0765).margin(0.0001));

                  REQUIRE(cx.yxzw().x == Approx(0.3824).margin(0.0001));
                  REQUIRE(cx.yxzw().y == Approx(0.0765).margin(0.0001));
                  REQUIRE(cx.yxzw().z == Approx(0.9177).margin(0.0001));
                  REQUIRE(cx.yxzw().w == Approx(0.0765).margin(0.0001));

                  REQUIRE(cx.zyxw().x == Approx(0.9177).margin(0.0001));
                  REQUIRE(cx.zyxw().y == Approx(0.3824).margin(0.0001));
                  REQUIRE(cx.zyxw().z == Approx(0.0765).margin(0.0001));
                  REQUIRE(cx.zyxw().w == Approx(0.0765).margin(0.0001));

                  REQUIRE(cx.wyzx().x == Approx(0.0765).margin(0.0001));
                  REQUIRE(cx.wyzx().y == Approx(0.3824).margin(0.0001));
                  REQUIRE(cx.wyzx().z == Approx(0.9177).margin(0.0001));
                  REQUIRE(cx.wyzx().w == Approx(0.0765).margin(0.0001));
               }
               else {
                  REQUIRE(cx.xy()   == TVector<E, 2> { 1, 5});
                  REQUIRE(cx.yx()   == TVector<E, 2> { 5, 1});
                  REQUIRE(cx.xyz()  == TVector<E, 3> { 1, 5, 12});
                  REQUIRE(cx.yxz()  == TVector<E, 3> { 5, 1, 12});
                  REQUIRE(cx.zyx()  == TVector<E, 3> {12, 5, 1});
                  REQUIRE(cx.xyzw() == TVector<E, 4> { 1, 5, 12, 1});
                  REQUIRE(cx.yxzw() == TVector<E, 4> { 5, 1, 12, 1});
                  REQUIRE(cx.zyxw() == TVector<E, 4> {12, 5, 1, 1});
                  REQUIRE(cx.wyzx() == TVector<E, 4> { 1, 5, 12, 1});
               }
            }
            else static_assert(false, "TODO");
         };

         tester.template operator() <T const&> (x);
         tester.template operator() <      T&> (x);
      }
	}

	GIVEN("Two vectors and a resulting vector") {
		T x {0, 5, 12, 1};
      T y {2, 24, 4, 2};

		WHEN("Adding the vectors (commutative)") {
         auto tester = [&](T sum) {
            T r = sum;

            if constexpr (not CT::Normalized<T>) {
               REQUIRE(r == T {0 + 2, 5 + 24, 12 + 4, 1 + 2});
            }
            else if constexpr (C == 4) {
               REQUIRE(r.x == Approx(0.0466).margin(0.0001));
               REQUIRE(r.y == Approx(0.7787).margin(0.0001));
               REQUIRE(r.z == Approx(0.6190).margin(0.0001));
               REQUIRE(r.w == Approx(0.0904).margin(0.0001));
            }
            else if constexpr (C == 3) {
               REQUIRE(r.x == Approx(0.0468).margin(0.0001));
               REQUIRE(r.y == Approx(0.7820).margin(0.0001));
               REQUIRE(r.z == Approx(0.6214).margin(0.0001));
            }
            else if constexpr (C == 2) {
               REQUIRE(r.x == Approx(0.0415).margin(0.0001));
               REQUIRE(r.y == Approx(0.9991).margin(0.0001));
            }
            else static_assert(false, "TODO");
         };

         tester(x + y);
         tester(y + x);
      }

		WHEN("Subtracting the vectors") {
			T r = x - y;

         if constexpr (not CT::Normalized<T>) {
            REQUIRE(r == T {0 - 2, 5 - 24, 12 - 4, 1 - 2});
         }
         else if constexpr (C == 4) {
            REQUIRE(r.x == Approx(-0.0844).margin(0.0001));
            REQUIRE(r.y == Approx(-0.6165).margin(0.0001));
            REQUIRE(r.z == Approx( 0.7827).margin(0.0001));
            REQUIRE(r.w == Approx(-0.0051).margin(0.0001));
         }
         else if constexpr (C == 3) {
            REQUIRE(r.x == Approx(-0.0844).margin(0.0001));
            REQUIRE(r.y == Approx(-0.6168).margin(0.0001));
            REQUIRE(r.z == Approx( 0.7825).margin(0.0001));
         }
         else if constexpr (C == 2) {
            REQUIRE(r.x == Approx(-0.9991).margin(0.0001));
            REQUIRE(r.y == Approx( 0.0415).margin(0.0001));
         }
         else static_assert(false, "TODO");
      }

		WHEN("Subtracting the vectors in reverse order") {
			T r = y - x;

         if constexpr (not CT::Normalized<T>) {
            REQUIRE(r == T {2 - 0, 24 - 5, 4 - 12, 2 - 1});
         }
         else if constexpr (C == 4) {
            REQUIRE(r.x == Approx( 0.0844).margin(0.0001));
            REQUIRE(r.y == Approx( 0.6165).margin(0.0001));
            REQUIRE(r.z == Approx(-0.7827).margin(0.0001));
            REQUIRE(r.w == Approx( 0.0051).margin(0.0001));
         }
         else if constexpr (C == 3) {
            REQUIRE(r.x == Approx( 0.0844).margin(0.0001));
            REQUIRE(r.y == Approx( 0.6168).margin(0.0001));
            REQUIRE(r.z == Approx(-0.7825).margin(0.0001));
         }
         else if constexpr (C == 2) {
            REQUIRE(r.x == Approx( 0.9991).margin(0.0001));
            REQUIRE(r.y == Approx(-0.0415).margin(0.0001));
         }
         else static_assert(false, "TODO");
      }

		WHEN("Multiplying the vectors (commutative)") {
         auto tester = [&](T product) {
            T r = product;

            if constexpr (not CT::Normalized<T>) {
               REQUIRE(r == T {0 * 2, 5 * 24, 12 * 4, 1 * 2});
            }
            else if constexpr (C == 4) {
               REQUIRE(r.x == 0);
               REQUIRE(r.y == Approx(0.9284).margin(0.0001));
               REQUIRE(r.z == Approx(0.3713).margin(0.0001));
               REQUIRE(r.w == Approx(0.0155).margin(0.0001));
            }
            else if constexpr (C == 3) {
               REQUIRE(r.x == 0);
               REQUIRE(r.y == Approx(0.9284).margin(0.0001));
               REQUIRE(r.z == Approx(0.3713).margin(0.0001));
            }
            else if constexpr (C == 2) {
               REQUIRE(r.x == 0);
               REQUIRE(r.y == Approx(1));
            }
            else static_assert(false, "TODO");
         };

         tester(x * y);
         tester(y * x);
      }

		WHEN("Dividing the vectors") {
			T r = x / y;

         if constexpr (not CT::Normalized<T>) {
            REQUIRE(r.x == 0);
            if constexpr (C >= 2)
               REQUIRE(r.y == Approx(E(5) / E(24)));
            if constexpr (C >= 3)
               REQUIRE(r.z == Approx(E(12) / E(4)));
            if constexpr (C >= 4)
               REQUIRE(r.w == Approx(E(1) / E(2)));
         }
         else if constexpr (C == 4) {
            REQUIRE(r.x == 0);
            REQUIRE(r.y == Approx(0.0683).margin(0.0001));
            REQUIRE(r.z == Approx(0.9841).margin(0.0001));
            REQUIRE(r.w == Approx(0.1640).margin(0.0001));
         }
         else if constexpr (C == 3) {
            REQUIRE(r.x == 0);
            REQUIRE(r.y == Approx(0.0692).margin(0.0001));
            REQUIRE(r.z == Approx(0.9976).margin(0.0001));
         }
         else if constexpr (C == 2) {
            REQUIRE(r.x == 0);
            REQUIRE(r.y == Approx(1));
         }
         else static_assert(false, "TODO");
		}

		WHEN("Dividing the vectors in reverse order") {
         T r {1, 2, 3, 4};
			REQUIRE_THROWS(r = y / x);
		}
	}

   if constexpr (not CT::Normalized<T>) {
      GIVEN("A preinitialized integer vector") {
         T x {0, 5, 12, 1};

         WHEN("Contained in type-erased container") {
            Many packed = x;

            REQUIRE(packed == x);
         }

         WHEN("Serialized as text") {
            if constexpr (C == 1) {
               const auto serialized = static_cast<Text>(x);
               REQUIRE(serialized == "0");
            }
            else if constexpr (C == 2) {
               const auto serialized = static_cast<Text>(x);
               const auto required = MetaDataOf<T>() + "(0, 5)"_txt;
               REQUIRE(serialized == required);
            }
            else if constexpr (C == 3) {
               const auto serialized = static_cast<Text>(x);
               const auto required = MetaDataOf<T>() + "(0, 5, 12)"_txt;
               REQUIRE(serialized == required);
            }
            else if constexpr (C == 4) {
               const auto serialized = static_cast<Text>(x);
               const auto required = MetaDataOf<T>() + "(0, 5, 12, 1)"_txt;
               REQUIRE(serialized == required);
            }
         }

         WHEN("Serialized as code") {
            if constexpr (C == 1) {
               const auto serialized = SerializeCode(x);
               REQUIRE(serialized == "0");
            }
            else if constexpr (C == 2) {
               const auto serialized = SerializeCode(x);
               const Code required = MetaDataOf<T>() + "(0, 5)"_txt;
               REQUIRE(serialized == required);
            }
            else if constexpr (C == 3) {
               const auto serialized = SerializeCode(x);
               const Code required = MetaDataOf<T>() + "(0, 5, 12)"_txt;
               REQUIRE(serialized == required);
            }
            else if constexpr (C == 4) {
               const auto serialized = SerializeCode(x);
               const Code required = MetaDataOf<T>() + "(0, 5, 12, 1)"_txt;
               REQUIRE(serialized == required);
            }
         }
      }
   }

   if constexpr (CT::Real<E>) {
      GIVEN("A preinitialized float vector") {
         T x {E {0.0f}, E {5.00001f}, E {-12.532f}, E {6666.1f}};

         WHEN("Contained in type-erased container") {
            Many packed = x;
            Logger::Info(packed, " == ", SerializeCode(x));

            if constexpr (CT::Normalized<T>) {
               if constexpr (C == 3) {
                  REQUIRE(packed.As<T>().x == Approx( 0).margin(0.0001));
                  REQUIRE(packed.As<T>().y == Approx( 0.3705).margin(0.0001));
                  REQUIRE(packed.As<T>().z == Approx(-0.9288).margin(0.0001));
               }
               else if constexpr (C == 4) {
                  REQUIRE(packed.As<T>().x == Approx( 0).margin(0.0001));
                  REQUIRE(packed.As<T>().y == Approx( 0.0008).margin(0.0001));
                  REQUIRE(packed.As<T>().z == Approx(-0.0019).margin(0.0001));
                  REQUIRE(packed.As<T>().w == Approx( 1).margin(0.0001));
               }
            }
            else {
               REQUIRE(packed == x);
            }
         }

         WHEN("Serialized as text") {
            const auto serialized = static_cast<Text>(x);
            if constexpr (C == 1)
               CHECK(serialized == "0");
            else if constexpr (C == 2)
               CHECK(serialized == MetaDataOf<T>() + (CT::Normalized<T> ? "(0, 1)"_txt : "(0, ~5)"_txt));
            else if constexpr (C == 3)
               CHECK(serialized == MetaDataOf<T>() + (CT::Normalized<T> ? "(0, ~0.37, ~-0.93)"_txt : "(0, ~5, ~-12.53)"_txt));
            else if constexpr (C == 4) {
               if constexpr (CT::Normalized<T>)
                  CHECK(serialized == MetaDataOf<T>() + "(0, ~0, ~-0, ~1)"_txt);
               else if constexpr (Same<E, float>)
                  CHECK(serialized == MetaDataOf<T>() + "(0, ~5, ~-12.53, 6666.1)"_txt);
               else
                  CHECK(serialized == MetaDataOf<T>() + "(0, ~5, ~-12.53, ~6666.1)"_txt);
            }
         }

         WHEN("Serialized as code") {
            Text required;
            if constexpr (C > 1)
               required = MetaDataOf<T>() + "("_txt;
            for (size_t i = 0; i < C; ++i) {
               if (i != 0)
                  required += ", "_txt;
               required += Text::FromNumber(x.all[i]);
            }
            if constexpr (C > 1)
               required += ")"_txt;

            CHECK(SerializeCode(x) == required);
         }
      }
   }

   GIVEN("A scalar descriptor with number literal") {
      const Code descriptor = NameOf<T>() + "(1)"_code;
      const auto parsed = descriptor.Parse();
      if constexpr (CT::Normalized<T>) {
         const T required {1};
         for (size_t i = 0; i < C; ++i)
            REQUIRE(parsed.As<T>().all[i] == Approx(required.all[i]));
      }
      else REQUIRE(parsed == T {1});
   }

   GIVEN("A component descriptor with number literals") {
      WHEN("Parsing the vector {1, 2, 3, 4}") {
         const Code descriptor = NameOf<T>() + "(1, 2, 3, 4)"_code;
         const auto parsed = descriptor.Parse();
         Logger::Info(parsed, " == ", SerializeCode(T {1, 2, 3, 4}));

         if constexpr (CT::Normalized<T>) {
            if constexpr (C == 3) {
               REQUIRE(parsed.As<T>().x == Approx(0.26726).margin(0.0001));
               REQUIRE(parsed.As<T>().y == Approx(0.53452).margin(0.0001));
               REQUIRE(parsed.As<T>().z == Approx(0.80178).margin(0.0001));
            }
            else if constexpr (C == 4) {
               REQUIRE(parsed.As<T>().x == Approx(0.18257).margin(0.0001));
               REQUIRE(parsed.As<T>().y == Approx(0.36515).margin(0.0001));
               REQUIRE(parsed.As<T>().z == Approx(0.54772).margin(0.0001));
               REQUIRE(parsed.As<T>().w == Approx(0.7303) .margin(0.0001));
            }
         }
         else {
            REQUIRE(parsed == T {1, 2, 3, 4});
         }
      }

      if constexpr (CT::Signed<E>) {
         WHEN("Parsing a negative vector component in every position") {
            constexpr auto maxSourceSize = C < 3 ? 3 : C;
            for (size_t size = 3; size <= maxSourceSize; ++size) {
               for (size_t axis = 0; axis < size; ++axis) {
                  CAPTURE(size);
                  CAPTURE(axis);
                  Code descriptor = MetaDataOf<T>() + "("_txt;
                  for (size_t i = 0; i < size; ++i) {
                     if (i != 0)
                        descriptor += ", "_txt;
                     descriptor += i == axis ? "-1"_txt : "0"_txt;
                  }
                  descriptor += ")"_txt;

                  TVector<E, C> components {};
                  if (axis < C)
                     components[axis] = E {-1};
                  const T required {components};

                  CHECK(descriptor.Parse() == required);
                  auto serialized = SerializeCode(required);
                  if constexpr (C == 1) {
                     // Vec1 emits a bare scalar, so supply its type to the parser.
                     serialized = Code {MetaDataOf<T>() + "("_txt
                        + static_cast<Text const&>(serialized) + ")"_txt};
                  }
                  CHECK(serialized.Parse() == required);
               }
            }
         }
      }
   }

   GIVEN("Nested descriptors") {
      const Code descriptor = NameOf<T>() + "(Vec4(1, 2, 3, 4))"_code;
      const auto parsed = descriptor.Parse();
      Logger::Info(parsed, " == ", SerializeCode(T {1, 2, 3, 4}));

      if constexpr (CT::Normalized<T>) {
         if constexpr (C == 3) {
            REQUIRE(parsed.As<T>().x == Approx(0.26726).margin(0.0001));
            REQUIRE(parsed.As<T>().y == Approx(0.53452).margin(0.0001));
            REQUIRE(parsed.As<T>().z == Approx(0.80178).margin(0.0001));
         }
         else if constexpr (C == 4) {
            REQUIRE(parsed.As<T>().x == Approx(0.18257).margin(0.0001));
            REQUIRE(parsed.As<T>().y == Approx(0.36515).margin(0.0001));
            REQUIRE(parsed.As<T>().z == Approx(0.54772).margin(0.0001));
            REQUIRE(parsed.As<T>().w == Approx(0.7303).margin(0.0001));
         }
      }
      else {
         REQUIRE(parsed == T {1, 2, 3, 4});
      }
   }

   GIVEN("Descriptors involving CMeta") {
      WHEN("Using Cardinal::Forward") {
         const Code descriptor = NameOf<T>() + "(Cardinal::Forward)"_code;
         REQUIRE(descriptor.Parse() == T {Axes::Forward<E>});
      }

      WHEN("Using Cardinal::Right") {
         const Code descriptor = NameOf<T>() + "(Cardinal::Right)"_code;
         REQUIRE(descriptor.Parse() == T {Axes::Right<E>});
      }

      if constexpr (CT::Signed<E>) {
         WHEN("Using Cardinal::Backward") {
            const Code descriptor = NameOf<T>() + "(Cardinal::Backward)"_code;
            REQUIRE(descriptor.Parse() == T {Axes::Backward<E>});
         }
         WHEN("Using Cardinal::Left") {
            const Code descriptor = NameOf<T>() + "(Cardinal::Left)"_code;
            REQUIRE(descriptor.Parse() == T {Axes::Left<E>});
         }
      }
   }
}

TEST_CASE("Vector code keeps digits omitted from debug text") {
   const Vec2d precise {1.0000000000000002, -9.999};
   CHECK(static_cast<Annies::Text>(precise) == MetaDataOf<Vec2d>() + "(~1, ~-10)"_txt);
   CHECK(SerializeCode(precise) == MetaDataOf<Vec2d>() + "(1.0000000000000002, -9.999)"_txt);

   const Vec2 native {Real(0.12345678), Real(1.2345678e20)};
   CHECK(SerializeCode(native).Parse() == native);
}
