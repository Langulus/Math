///                                                                           
/// Langulus::Math                                                            
/// Copyright (c) 2014 Dimo Markov <team@langulus.com>                        
/// Part of the Langulus framework, see https://langulus.com                  
///                                                                           
/// SPDX-License-Identifier: GPL-3.0-or-later                                 
///                                                                           
#pragma once
#include "../Vectors/TVector.hpp"
#include <Langulus/CT/Normalized.hpp>
#include <Langulus/CT/Range.hpp>

#define TEMPLATE()   template<CT::CustomVector T>
#define TME()        TRange<T>


namespace Langulus::Math
{
   TEMPLATE() struct TRange;

   using Range1f   = TRange<Vec1f>;
   using Range1d   = TRange<Vec1d>;
                   
   using Range2f   = TRange<Vec2f>;
   using Range2d   = TRange<Vec2d>;
   using Range3f   = TRange<Vec3f>;
   using Range3d   = TRange<Vec3d>;
   using Range4f   = TRange<Vec4f>;
   using Range4d   = TRange<Vec4d>;
                   
   using Range1    = TRange<Vec1>;
   using Range2    = TRange<Vec2>;
   using Range3    = TRange<Vec3>;
   using Range4    = TRange<Vec4>;

   using Range1u8  = TRange<Vec1u8>;
   using Range1u16 = TRange<Vec1u16>;
   using Range1u32 = TRange<Vec1u32>;
   using Range1u64 = TRange<Vec1u64>;
   using Range1i8  = TRange<Vec1i8>;
   using Range1i16 = TRange<Vec1i16>;
   using Range1i32 = TRange<Vec1i32>;
   using Range1i64 = TRange<Vec1i64>;

   using Range2u8  = TRange<Vec2u8>;
   using Range2u16 = TRange<Vec2u16>;
   using Range2u32 = TRange<Vec2u32>;
   using Range2u64 = TRange<Vec2u64>;
   using Range2i8  = TRange<Vec2i8>;
   using Range2i16 = TRange<Vec2i16>;
   using Range2i32 = TRange<Vec2i32>;
   using Range2i64 = TRange<Vec2i64>;

   using Range3u8  = TRange<Vec3u8>;
   using Range3u16 = TRange<Vec3u16>;
   using Range3u32 = TRange<Vec3u32>;
   using Range3u64 = TRange<Vec3u64>;
   using Range3i8  = TRange<Vec3i8>;
   using Range3i16 = TRange<Vec3i16>;
   using Range3i32 = TRange<Vec3i32>;
   using Range3i64 = TRange<Vec3i64>;

   using Range4u8  = TRange<Vec4u8>;
   using Range4u16 = TRange<Vec4u16>;
   using Range4u32 = TRange<Vec4u32>;
   using Range4u64 = TRange<Vec4u64>;
   using Range4i8  = TRange<Vec4i8>;
   using Range4i16 = TRange<Vec4i16>;
   using Range4i32 = TRange<Vec4i32>;
   using Range4i64 = TRange<Vec4i64>;
}

namespace Langulus
{
   /// An abstract range that always concretizes into the most versatile      
   /// type and size, depending on context. Range4 by default.                
   struct Range {
      using CTTI_Abstract = Yup;
      using CTTI_Concrete = Math::Range4;
   };

   /// An abstract range of explicit size, that always concretizes into the   
   /// most versatile type depending on context. Real by default.             
   template<size_t S>
   struct RangeOfSize : Range {
      using CTTI_Concrete  = Math::TRange<Math::TVector<Langulus::Real, S>>;
      using CTTI_Bases     = Range;
      //using CTTI_Array     = Yes<S>;
   };

   /// An abstract range of explicit type, that always concretizes into the   
   /// most versatile size depending on context. 4D by default.               
   template<CT::Dense T>
   struct RangeOfType : Range {
      using CTTI_Concrete  = Math::TRange<Math::TVector<T, 4>>;
      //using CTTI_Typed     = T;
      using CTTI_Bases     = Range;
   };
}

namespace Langulus::Math
{
   ///                                                                        
   ///   Templated range                                                      
   #pragma pack(push, 1)
   TEMPLATE()
   struct TRange {
      static constexpr size_t ScalarCount = ExtentOf<T> * 2;
      static constexpr auto   Default     = T::Default;

      using PointType         = T;
      using ScalarType        = TypeOf<T>;
      using CoalescedType     = TVector<ScalarType, ScalarCount, static_cast<int>(Default)>;
      using PointTypeNotNormalized = TVector<ScalarType, ExtentOf<T>>;

      union {
         // Useful representation for directly feeding to SIMD          
         CoalescedType mMinMax {};

         struct {
            PointType mMin;
            PointType mMax;
         };
      };

   private:
      /// Custom name generator at compile-time for ranges                    
      static consteval auto GenerateToken() {
         constexpr auto defaultClassName = LastCppNameOf<TRange>();
         ::std::array<char, defaultClassName.size() + 1> name {};
         ::std::size_t offset = 0;

         constexpr auto S = ExtentOf<T>;
         if constexpr (S > 4) {
            for (auto i : defaultClassName)
               name[offset++] = i;
            return name;
         }

         constexpr Token prefix = CT::Normalized<T> ? "NormalRange" : "Range";
         for (auto i : prefix)
            name[offset++] = i;

         // Write size                                                  
         name[offset++] = '0' + S;

         // Write suffix                                                
         for (auto i : SuffixOf<ScalarType>())
            name[offset++] = i;

         return name;
      }

   public:
      using CTTI_Range      = Yup;
      using CTTI_Normalized = Maybe<CT::Normalized<T>>;
      using CTTI_Typed      = ScalarType;
      //using CTTI_Vector     = No;
      using CTTI_Array      = Yes<ScalarCount>;
      using CTTI_Named      = Yes<GenerateToken()>;
      using CTTI_POD        = Maybe<CT::POD<T>>;
      using CTTI_Nullable   = Maybe<CT::Nullable<T>>;
      using CTTI_Members    = Members<&TRange::mMin, &TRange::mMax>;
      using CTTI_ContiguousLayoutOwner = TRange;
      using CTTI_Bases      = Types<
         RangeOfSize<(ScalarCount > 1 ? ScalarCount / 2 : 1)>,
         RangeOfType<ScalarType>,
         ScalarType
      >;

      static consteval bool CTTI_ContiguousLayout() {
         if constexpr (not ::std::is_standard_layout_v<TRange>
         or not requires { typename T::CTTI_ContiguousLayoutOwner; })
            return false;
         else {
            using PointOwner = typename T::CTTI_ContiguousLayoutOwner;
            if constexpr (not Same<T, PointOwner> and not ::std::derived_from<T, PointOwner>)
               return false;
            else
               return PointOwner::CTTI_ContiguousLayout()
                  and Same<TypeOf<PointOwner>, ScalarType>
                  and ExtentOf<PointOwner> == ExtentOf<T>
                  and CoalescedType::CTTI_ContiguousLayout()
                  and sizeof(T) == ExtentOf<T> * sizeof(ScalarType)
                  and sizeof(TRange) == 2 * sizeof(T)
                  and offsetof(TRange, mMinMax) == 0
                  and offsetof(TRange, mMin) == 0
                  and offsetof(TRange, mMax) == sizeof(T)
                  and Same<MembersOf<TRange>, Members<&TRange::mMin, &TRange::mMax>>;
         }
      }

   public:
      //WORKAROUND GCC doesn't respect deleted union element default constructor 
      //WORKAROUND so we have to explicitly constrain it                         
      constexpr TRange() noexcept requires CT::Defaultable<PointType> = default;
      constexpr TRange(TRange const&) noexcept;
      constexpr TRange(CT::Vector auto const&) noexcept;
      constexpr TRange(CT::Vector auto const&, CT::Vector auto const&) noexcept;
      constexpr TRange(CT::Scalar auto const&) noexcept;
      constexpr TRange(CT::Scalar auto const&, CT::Scalar auto const&) noexcept;
      constexpr TRange(PointType const&, PointType const&) noexcept;
      constexpr TRange(ScalarType const&, ScalarType const&) noexcept;

      TRange(CT::SIMD auto const&) noexcept;
      TRange(Describe&&);

      /// MARK: Assignment                                                    
      constexpr auto operator = (TRange const&) noexcept -> TRange&;
      //constexpr auto operator = (CT::Range  auto const&) noexcept -> TRange&;
      constexpr auto operator = (CT::Vector auto const&) noexcept -> TRange&;
      constexpr auto operator = (CT::Scalar auto const&) noexcept -> TRange&;

      template<class N, class D>
      constexpr auto& operator = (const TVectorComponent<N, D>&) noexcept;

      template<class SELF>
      explicit operator Annies::Text(this SELF const& self);
      template<class SELF>
      explicit operator Flow::Code(this SELF const& self);

      constexpr auto Embrace(auto const&...) noexcept -> TRange&;
      constexpr auto Intersect(CT::Range auto const&) const noexcept -> TRange;

      auto GetMin() const noexcept -> PointType const&;
      auto GetMax() const noexcept -> PointType const&;
      auto Length() const noexcept -> PointTypeNotNormalized;
      auto Center() const noexcept -> PointType;

      constexpr bool IsDegenerate() const noexcept;
      constexpr bool Contains(PointType const&) const noexcept;
      constexpr bool ContainsHalfClosed(PointType const&) const noexcept;
      constexpr auto ClampRev(PointType const&) const noexcept -> PointType;
      constexpr auto Clamp(PointType const&) const noexcept -> PointType;

      constexpr auto operator |  (TRange const&) const noexcept -> TRange;
      constexpr auto operator |= (TRange const&)       noexcept -> TRange&;

      constexpr bool operator == (TRange const& rhs) const noexcept {
         return SIMD::Equals(mMinMax, rhs.mMinMax);
      }

      /// Get Nth range element                                               
      ///   @attention assumes index is in range's extent limits              
      ///   @param a index of the element. Given E == ExtentOf<T>:            
      ///         0,     1,     2,     ...   E + 0,   E + 1,   E + 2  ...     
      ///         minX   minY   minZ   ...   maxX     maxY     maxZ   ...     
      ///   @returns a reference to the component                             
      constexpr auto& operator [] (this auto&& self, size_t a) noexcept {
         return self.mMinMax[a];
      }
   };
   #pragma pack(pop)

   namespace Inner
   {
      template<class LHS, class RHS>
      consteval auto LosslessRange() {
         using L = Decay<LHS>;
         using R = Decay<RHS>;
         if constexpr (CT::Range<L>) {
            if constexpr (CT::Range<R>)
               return (TRange<LosslessVector<typename L::PointType, typename R::PointType>>*) nullptr;
            else
               return (TRange<LosslessVector<typename L::PointType, R>>*) nullptr;
         }
         else {
            if constexpr (CT::Range<R>)
               return (TRange<LosslessVector<L, typename R::PointType>>*) nullptr;
            else
               return (TRange<LosslessVector<L, R>>*) nullptr;
         }
      }
   }

   /// Generate a lossless range type from provided LHS and RHS types         
   ///   @tparam LHS - left hand side, can be scalar/array/vector/range       
   ///   @tparam RHS - right hand side, can be scalar/array/vector/range      
   template<class LHS, class RHS>
   using LosslessRange = Deptr<decltype(Inner::LosslessRange<LHS, RHS>())>;
}

#include "TRange.inl"

#undef TEMPLATE
#undef TME

LANGULUS_MORPHISM_CONCEPT(CT::Range, Annies::Text, Flow::Code);

namespace Langulus::Ranges
{
   using Math::Range3;
   using Math::Vec3;

   //TODO use infinities instead of big numbers
   constexpr Range3 In      { -1,   +1   };
   constexpr Range3 On      { +1,   +1   };
   constexpr Range3 Center  { +0,   +0   };
   constexpr Range3 Middle  { -0.5, +0.5 };

   constexpr Range3 Under   { {-1,    -1,    -1   }, {+1,    -1,    +1   } };
   constexpr Range3 Above   { {-1,    +1,    -1   }, {+1,    +1000, +1   } };
   constexpr Range3 Below   { {-1,    -1000, -1   }, {+1,    -1,    +1   } };
   constexpr Range3 Rear    { {-1,    -1,    -1   }, {+1,    +1,    -1   } };
   constexpr Range3 Behind  { {-1,    -1,    -1000}, {+1,    +1,    -1   } };
   constexpr Range3 Front   { {-1,    -1,    +1   }, {+1,    +1,    +1   } };
   constexpr Range3 Ahead   { {-1,    -1,    +1   }, {+1,    +1,    +1000} };
   constexpr Range3 Left    { {-1000, -1,    -1   }, {-1,    +1,    +1   } };
   constexpr Range3 Right   { {+1,    -1,    -1   }, {+1000, +1,    +1   } };
}

namespace Langulus::CTTI
{
   /// Range constants                                                        
   template<>
   struct DefineConstant<Math::Range3> : Types<
      NamedValue<Ranges::In,     "Ranges::In",        "A canonical `in` range">,
      NamedValue<Ranges::On,     "Ranges::On",        "A canonical `on the surface` range">,
      NamedValue<Ranges::Under,  "Ranges::Under",     "A canonical `on the underside` range">,
      NamedValue<Ranges::Above,  "Ranges::Above",     "A canonical `above and beyond` range">,
      NamedValue<Ranges::Below,  "Ranges::Below",     "A canonical `below and beyond` range">,
      NamedValue<Ranges::Center, "Ranges::Center",    "A canonical center range (not really a range)">,
      NamedValue<Ranges::Middle, "Ranges::Middle",    "A canonical `middle` range">,
      NamedValue<Ranges::Rear,   "Ranges::Rear",      "A canonical `on the rear surface` range">,
      NamedValue<Ranges::Behind, "Ranges::Behind",    "A canonical `behind and beyond` range">,
      NamedValue<Ranges::Front,  "Ranges::Front",     "A canonical `on the front surface` range">,
      NamedValue<Ranges::Ahead,  "Ranges::Ahead",     "A canonical `ahead and beyond` range">,
      NamedValue<Ranges::Left,   "Ranges::Leftside",  "A canonical `on the left and beyond` range">,
      NamedValue<Ranges::Right,  "Ranges::Rightside", "A canonical `on the right and beyond` range">
   > {};
}
