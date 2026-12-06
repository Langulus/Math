///                                                                           
/// Langulus::Math                                                            
/// Copyright (c) 2014 Dimo Markov <team@langulus.com>                        
/// Part of the Langulus framework, see https://langulus.com                  
///                                                                           
/// SPDX-License-Identifier: GPL-3.0-or-later                                 
///                                                                           
#include "Common.hpp"
#include <Langulus/Math/Range.hpp>
#include <Langulus/Math/Normal.hpp>

namespace
{
   struct DifferentlyTypedVector : TVec<float, 2> {
      using CTTI_Typed = int32_t;
   };

   static_assert(not TRange<DifferentlyTypedVector>::CTTI_ContiguousLayout());
   static_assert(TRange<Normal2f>::CTTI_ContiguousLayout());
}

TEST_CASE_TEMPLATE("Range interpretation", T, ALL_TYPES) {
   GIVEN("A range") {
      WHEN("Interpreted as number") {
         Values<1,2,3,4,7>::ForEach([]<int S> {
            CAPTURE(S);
            auto meta = MetaOf<TRange<TVec<T, S>>>();
            REQUIRE(meta);
            const auto number = MetaDataOf<AbstractNumber>();
            const auto scalar = MetaDataOf<T>();
            CHECK_FALSE(meta.CastsTo(number));
            CHECK(meta.CastsTo(number, 2*S));
            CHECK(meta.CastsTo(number, 1) == (2*S == 1));
            CHECK(meta.CastsTo(number, 2) == (2*S == 2));
            CHECK(meta.CastsTo(number, 3) == (2*S == 3));
            CHECK(meta.CastsTo(number, 4) == (2*S == 4));
            CHECK(meta.CastsTo(scalar, 2*S, true));
            CHECK_FALSE(meta.CastsTo(scalar, 2*S + 1, true));
            CHECK(MetaDataOf<const TRange<TVec<T, S>>>().CastsTo(number, 2*S));
         });
      }

      Values<1,2,3,4,7>::ForEach([]<int S> {
         using V = TVec<T, S>;
         using R = TRange<V>;
         static_assert(R::CTTI_ContiguousLayout());
         static_assert(sizeof(R) == sizeof(T) * S * 2);
         static_assert(sizeof(R[12]) == sizeof(T) * S * 24);
         static_assert(CT::Range<R>);
         static_assert(not CT::BoundedArray<R>);
         static_assert(CT::Array<R>);
         static_assert(ExtentOf<R> == 2*S);
         static_assert(ExtentOf<R[12]> == 12);
         static_assert(AllExtentsOf<R[12]> == 24*S);
         static_assert(AllExtentsOf<R[8][4]> == 64*S);
         static_assert(Exact<LosslessRange<R, V>, R>);
         static_assert(Exact<LosslessRange<V, R>, R>);

         if constexpr (S > 1) {
            Values<0,1,2,3,4,5,6,7,8,9>::ForEach([]<int I> {
               if constexpr (Exact<T, std::tuple_element_t<I, NumericTestTypes>>) {
                  Values<0,1,2,3,4,5,6,7,8,9>::ForEach([]<int J> {
                     using U = std::tuple_element_t<J, NumericTestTypes>;
                     using Expected = std::tuple_element_t<NumericLossless[I][J], NumericTestTypes>;
                     using V2 = TVec<U, S>;
                     using ExpectedRange = TRange<TVec<Expected, S>>;
                     static_assert(Exact<Lossless<R, V2>, Expected[S]>);
                     static_assert(Exact<Lossless<V2, R>, Expected[S]>);
                     static_assert(Exact<LosslessRange<R, V2>, ExpectedRange>);
                     static_assert(Exact<LosslessRange<V2, R>, ExpectedRange>);
                  });
               }
            });
         }
      });
   }
}
