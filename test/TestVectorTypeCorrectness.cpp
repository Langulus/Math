///                                                                           
/// Langulus::Math                                                            
/// Copyright (c) 2014 Dimo Markov <team@langulus.com>                        
/// Part of the Langulus framework, see https://langulus.com                  
///                                                                           
/// SPDX-License-Identifier: GPL-3.0-or-later                                 
///                                                                           
#include "Common.hpp"
#include <Langulus/Math/Vector.hpp>


TEST_CASE_TEMPLATE("Vector interpretation", T, ALL_TYPES) {
   auto checkOverlap = []<class L, class R, size_t Expected> {
      static_assert(LglsOverlapExtents(Fake<L>(), Fake<R>()) == Expected);
      static_assert(LglsOverlapExtents(Fake<R>(), Fake<L>()) == Expected);
   };

   GIVEN("A vector") {
      static_assert(not CT::Fundamental<Byte>);
      static_assert(Exact<Lossless<T, Byte>, Byte>);
      static_assert(Exact<Lossless<Byte, T>, Byte>);
      LglsLamb(checkOverlap, T,    T,    1);
      LglsLamb(checkOverlap, T,    T[1], 1);
      LglsLamb(checkOverlap, T,    T[2], 2);
      LglsLamb(checkOverlap, T,    T[4], 4);
      LglsLamb(checkOverlap, T[1], T[1], 1);
      LglsLamb(checkOverlap, T[1], T[2], 2);
      LglsLamb(checkOverlap, T[1], T[4], 4);
      LglsLamb(checkOverlap, T[2], T[2], 2);
      LglsLamb(checkOverlap, T[2], T[4], 2);
      LglsLamb(checkOverlap, T[4], T[4], 4);

      WHEN("Interpreted as number") {
         Values<1,2,3,4,7>::ForEach([]<int S> {
            CAPTURE(S);
            auto meta = MetaOf<TVec<T, S>>();
            REQUIRE(meta);
            const auto number = MetaDataOf<AbstractNumber>();
            const auto scalar = MetaDataOf<T>();
            CHECK(meta.CastsTo(number) == (S == 1));
            CHECK(              meta.CastsTo(number, S));
            CHECK(meta.CastsTo(number, 1) == (S == 1));
            CHECK(meta.CastsTo(number, 2) == (S == 2));
            CHECK(meta.CastsTo(number, 3) == (S == 3));
            CHECK(meta.CastsTo(number, 4) == (S == 4));
            CHECK(meta.CastsTo(scalar, S, true));
            CHECK_FALSE(meta.CastsTo(scalar, S + 1, true));
            CHECK(MetaDataOf<const TVec<T, S>>().CastsTo(number, S));
         });
      }

      Values<1,2,3,4,7>::ForEach([&]<int S> {
         using V = TVec<T, S>;
         static_assert(V::CTTI_ContiguousLayout());
         static_assert(sizeof(V) == sizeof(T) * S);
         static_assert(sizeof(V[12]) == sizeof(T) * S * 12);
         static_assert(not CT::BoundedArray<V>);
         static_assert(CT::Array<V> == (S > 1));
         static_assert(ExtentOf<V> == S);
         static_assert(ExtentOf<V[12]> == 12);
         static_assert(AllExtentsOf<V[8][4]> == 32*S);

         {
            LglsLamb(checkOverlap, T,     V,    S);
            LglsLamb(checkOverlap, T[1],  V,    S);
            LglsLamb(checkOverlap, T[2],  V,    2);
            LglsLamb(checkOverlap, T[4],  V,    (S == 1 ? 4 : S < 4 ? S : 4));
            LglsLamb(checkOverlap, T[20], V,    (S == 1 ? 20 : S));
            LglsLamb(checkOverlap, T,     V[2], 2*S);
            LglsLamb(checkOverlap, T[1],  V[2], 2*S);
            LglsLamb(checkOverlap, T[2],  V[2], 2);
            LglsLamb(checkOverlap, T[4],  V[2], (S < 2 ? 2*S : 4));

            Values<1,2,3,4,7>::ForEach([&]<int S2> {
               using V2 = TVec<T, S2>;
               constexpr int overlap = S == 1 ? S2 : S2 == 1 ? S : S < S2 ? S : S2;
               constexpr int arrayOverlap = S2 == 1 ? 2*S : 2*S < S2 ? 2*S : S2;
               LglsLamb(checkOverlap, V,    V2,    overlap);
               LglsLamb(checkOverlap, V[2], V2,    arrayOverlap);
               LglsLamb(checkOverlap, V[2], V2[2], 2*(S < S2 ? S : S2));
               static_assert(Exact<LosslessVector<V, V2>, TVec<T, overlap>>);
            });
         }

         if constexpr (S > 1) {
            Values<0,1,2,3,4,5,6,7,8,9>::ForEach([&]<int I> {
               if constexpr (Exact<T, std::tuple_element_t<I, NumericTestTypes>>) {
                  Values<0,1,2,3,4,5,6,7,8,9>::ForEach([&]<int J> {
                     using U = std::tuple_element_t<J, NumericTestTypes>;
                     using Expected = std::tuple_element_t<NumericLossless[I][J], NumericTestTypes>;
                     using V2 = TVec<U, S>;
                     static_assert(Exact<Lossless<T, U>, Expected>);
                     static_assert(Exact<Lossless<V, V2>, Expected[S]>);
                     static_assert(Exact<LosslessVector<V, V2>, TVec<Expected, S>>);
                  });
               }
            });
         }
      });
   }
}
