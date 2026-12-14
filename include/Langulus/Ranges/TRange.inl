///                                                                           
/// Langulus::Math                                                            
/// Copyright (c) 2014 Dimo Markov <team@langulus.com>                        
/// Part of the Langulus framework, see https://langulus.com                  
///                                                                           
/// SPDX-License-Identifier: GPL-3.0-or-later                                 
///                                                                           
#pragma once
#include <Langulus/Math/Number.hpp>


namespace Langulus::Math
{
   /// Copy constructor                                                       
   TEMPLATE() LANGULUS(INLINED)
   constexpr TME()::TRange(TRange const& a) noexcept {
      mMinMax = a.mMinMax; //SIMD::Convert<Default>(a.mMinMax, mMinMax);
   }

   /// Construct the range sequentially, like so:                             
   /// minX, minY, minZ..., maxX, maxY, maxZ...                               
   TEMPLATE() LANGULUS(INLINED)
   constexpr TME()::TRange(CT::Vector auto const& other) noexcept {
      SIMD::Convert<Default>(DeintCast(other), mMinMax);

      if constexpr (CT::Normalized<T>) {
         mMin = mMin.Normalize();
         mMax = mMax.Normalize();
      }
   }

   /// Construct the range from scalar                                        
   TEMPLATE() LANGULUS(INLINED)
   constexpr TME()::TRange(CT::Scalar auto const& other) noexcept {
      SIMD::Convert<Default>(DeintCast(other), mMinMax);

      if constexpr (CT::Normalized<T>) {
         mMin = mMin.Normalize();
         mMax = mMax.Normalize();
      }
   }

   /// Create range from a min and a max vectors                              
   TEMPLATE() LANGULUS(INLINED)
   constexpr TME()::TRange(PointType const& min, PointType const& max) noexcept {
      for (size_t i = 0; i < ExtentOf<T>; ++i) {
         mMinMax[i] = min.all[i];
         mMinMax[i + ExtentOf<T>] = max.all[i];
      }
   }

   /// Create range from a min and a max scalars                              
   TEMPLATE() LANGULUS(INLINED)
   constexpr TME()::TRange(ScalarType const& min, ScalarType const& max) noexcept {
      for (size_t i = 0; i < ExtentOf<T>; ++i) {
         mMinMax[i] = min;
         mMinMax[i + ExtentOf<T>] = max;
      }

      if constexpr (CT::Normalized<T>) {
         mMin = mMin.Normalize();
         mMax = mMax.Normalize();
      }
   }

   /// Create range from a min and a max vectors                              
   TEMPLATE() LANGULUS(INLINED)
   constexpr TME()::TRange(CT::Vector auto const& min, CT::Vector auto const& max) noexcept {
      for (size_t i = 0; i < ExtentOf<T>; ++i) {
         mMinMax[i] = min.all[i];
         mMinMax[i + ExtentOf<T>] = max.all[i];
      }
   }

   /// Create range from a min and a max scalars                              
   TEMPLATE() LANGULUS(INLINED)
   constexpr TME()::TRange(CT::Scalar auto const& min, CT::Scalar auto const& max) noexcept {
      for (size_t i = 0; i < ExtentOf<T>; ++i) {
         mMinMax[i] = min;
         mMinMax[i + ExtentOf<T>] = max;
      }

      if constexpr (CT::Normalized<T>) {
         mMin = mMin.Normalize();
         mMax = mMax.Normalize();
      }
   }
   
   /// Create from registers                                                  
   TEMPLATE() LANGULUS(INLINED)
   TME()::TRange(CT::SIMD auto const& source) noexcept {
      SIMD::Store(source, mMinMax);

      if constexpr (CT::Normalized<T>) {
         mMin = mMin.Normalize();
         mMax = mMax.Normalize();
      }
   }
   
   /// Describe-construction                                                  
   TEMPLATE()
   TME()::TRange(Describe&& describe) {
      LglsAssumeUser(describe, "Empty descriptor for TRange");
      if (describe->ForEachDeep([&](TRange const& source) {
         mMinMax = source.mMinMax;
         return Loop::Break;
      }).count != 0)
         return;

      size_t count = 0;
      auto appendPoint = [&](auto const& point) {
         if (count < 2) {
            const auto converted = [&] {
               if constexpr (Same<Decay<decltype(point)>, PointType>)
                  return point;
               else if constexpr (ExtentOf<decltype(point)> == 1)
                  return PointType {point.all[0]};
               else
                  return PointType {point};
            }();
            for (size_t i = 0; i < ExtentOf<T>; ++i)
               mMinMax[count * ExtentOf<T> + i] = converted.all[i];
         }
         ++count;
      };

      if constexpr (not Same<TRange, Range4>) {
         if (describe->ForEachDeep([&](Range4 const& source) {
            appendPoint(source.mMin);
            appendPoint(source.mMax);
            return Loop::Break;
         }).count != 0)
            return;
      }

      ForEachOr(Types<PointType, Vec1, Vec2, Vec3, Vec4> {}, [&]<class V> {
         describe->ForEachDeep([&](V const& point) { appendPoint(point); });
         return count != 0;
      });

      if (count == 2)
         return;

      if (count == 0) {
         const bool found = ForEachOr(Typelists::Arithmetic {}, [&]<class Number> {
            Number values[2] {};
            const auto extracted = describe->ExtractData(values);
            if (extracted == 0)
               return false;
            const TRange converted {values[0], values[extracted - 1]};
            mMinMax = converted.mMinMax;
            return true;
         });
         if (found)
            return;
      }

      LglsError("Bad TRange descriptor, expected a range or two endpoints: ", *describe);
   }

   /// Copy range                                                             
   ///   @param r - the range to copy                                         
   ///   @return a reference to this range                                    
   TEMPLATE() LANGULUS(INLINED)
   constexpr auto TME()::operator = (TRange const& r) noexcept -> TRange& {
      return *new (this) TRange {r};
   }

   /// Copy range                                                             
   ///   @param r - the range to copy                                         
   ///   @return a reference to this range                                    
   /*TEMPLATE() LANGULUS(INLINED)
   constexpr auto TME()::operator = (CT::Range auto const& r) noexcept -> TRange& {
      return *new (this) TRange {DeintCast(r)};
   }*/

   /// Copy vector                                                            
   ///   @param v - the vector to copy                                        
   ///   @return a reference to this range                                    
   TEMPLATE() LANGULUS(INLINED)
   constexpr auto TME()::operator = (CT::Vector auto const& v) noexcept -> TRange& {
      return *new (this) TRange {DeintCast(v)};
   }
  
   /// Copy scalar                                                            
   ///   @param s - the scalar value                                          
   ///   @return a reference to this range                                    
   TEMPLATE() LANGULUS(INLINED)
   constexpr auto TME()::operator = (CT::Scalar auto const& s) noexcept -> TRange& {
      return *new (this) TRange {DeintCast(s)};
   }

   /// Set only a specific component                                          
   ///   @param c - the component to overwrite                                
   ///   @return a reference to this vector                                   
   TEMPLATE() template<class N, class D> LANGULUS(INLINED)
   constexpr auto& TME()::operator = (const TVectorComponent<N, D>& c) noexcept {
      return *new (this) TRange {PointType {c}};
   }

#ifdef LANGULUS_TEXT_INCLUDED
   /// Write the body of the vector (reused in vector specializations)     
   ///   @return the resulting body                                        
   TEMPLATE() template<class SELF>
   TME()::operator Annies::Text (this SELF const& self) {
      using Annies::Text;
      Text result;
      result += MetaDataOf<SELF>();
      result += Serial::OpenScope.Token;
      result += self.mMin;
      result += Serial::Pair.Token;
      result += self.mMax;
      result += Serial::CloseScope.Token;
      return result;
   }
#endif

#ifdef LANGULUS_CODE_INCLUDED
   /// Write the body of the vector (reused in vector specializations)     
   ///   @return the resulting body                                        
   TEMPLATE() template<class SELF>
   TME()::operator Flow::Code (this SELF const& self) {
      Annies::Text result;
      result += MetaDataOf<SELF>();
      result += Serial::OpenScope.Token;
      result += static_cast<Annies::Text const&>(static_cast<Flow::Code>(self.mMin));
      result += Serial::And.Token;
      result += static_cast<Annies::Text const&>(static_cast<Flow::Code>(self.mMax));
      result += Serial::CloseScope.Token;
      return result;
   }
#endif

   /// Incorporate a point into the range                                     
   TEMPLATE() LANGULUS(INLINED)
   constexpr auto TME()::Embrace(auto const&...other) noexcept -> TRange& {
      ((mMin = Math::Min(mMin, other)),...);
      ((mMax = Math::Max(mMax, other)),...);
      return *this;
   }

   /// Get the intersection with another range                                
   TEMPLATE() LANGULUS(INLINED)
   constexpr auto TME()::Intersect(CT::Range auto const& limits) const noexcept -> TRange {
      TRange temp {Math::Max(mMin, limits.mMin), Math::Min(mMax, limits.mMax)};
      return temp.Length() < 0 ? TRange {} : temp;
   }

   /// Get the minimum value                                                  
   TEMPLATE() LANGULUS(INLINED)
   auto TME()::GetMin() const noexcept -> PointType const& {
      return mMin;
   }

   /// Get the maximum value                                                  
   TEMPLATE() LANGULUS(INLINED)
   auto TME()::GetMax() const noexcept -> PointType const& {
      return mMax;
   }

   /// Get the difference between the maximum and the minimum                 
   TEMPLATE() LANGULUS(INLINED)
   auto TME()::Length() const noexcept -> PointTypeNotNormalized {
      if constexpr (CT::Normalized<T>)
         return PointTypeNotNormalized {mMax} - PointTypeNotNormalized {mMin};
      else
         return mMax - mMin;
   }

   /// Get the range's center                                                 
   TEMPLATE() LANGULUS(INLINED)
   auto TME()::Center() const noexcept -> PointType {
      return mMin + Length() * 0.5f;
   }

   /// Check if the range is degenerate (has zero length)                     
   TEMPLATE() LANGULUS(INLINED)
   constexpr bool TME()::IsDegenerate() const noexcept {
      return mMin == mMax;
   }

   /// Check if a point resides inside the closed interval                    
   TEMPLATE() LANGULUS(INLINED)
   constexpr bool TME()::Contains(PointType const& a) const noexcept {
      return a >= mMin and a <= mMax;
   }

   /// Check if a point resides inside the half-closed interval               
   TEMPLATE() LANGULUS(INLINED)
   constexpr bool TME()::ContainsHalfClosed(PointType const& x) const noexcept {
      return x >= mMin and x < mMax;
   }

   TEMPLATE() LANGULUS(INLINED)
   constexpr auto TME()::ClampRev(PointType const& pos) const noexcept -> PointType {
      return pos.ClampRev(mMin, mMax);
   }

   TEMPLATE() LANGULUS(INLINED)
   constexpr auto TME()::Clamp(PointType const& pos) const noexcept -> PointType {
      return pos.Clamp(mMin, mMax);
   }

   TEMPLATE() LANGULUS(INLINED)
   constexpr auto TME()::operator | (const TME()& a) const noexcept -> TRange {
      return {
         mMin.Clamp(a.mMin, a.mMax),
         mMax.Clamp(a.mMin, a.mMax)
      };
   }

   TEMPLATE() LANGULUS(INLINED)
   constexpr auto TME()::operator |= (const TME()& a) noexcept -> TRange& {
      *this = *this | a;
   }
   

   ///                                                                        
   ///   Operations                                                           
   ///                                                                        

   /// Returns an inverted range                                              
   LANGULUS(INLINED)
   constexpr auto operator - (CT::Range auto const& rhs) noexcept {
      return rhs * Decay<TypeOf<decltype(rhs)>> {-1};
   }
   
   /// Returns the sum of any two ranges                                      
   /// Only the intersecting elements are added and returned                  
   ///   min[4] + min[2] = min[2]                                             
   ///   max[4] + max[2] = max[2]                                             
   LANGULUS(INLINED)
   constexpr auto operator + (CT::Range auto const& lhs, CT::Range auto const& rhs) noexcept {
      using Ret = LosslessRange<decltype(lhs), decltype(rhs)>;
      return Ret {SIMD::Add(lhs.mMinMax, rhs.mMinMax)};
   }

   /// Range + Scalar                                                         
   LANGULUS(INLINED)
   constexpr auto operator + (CT::Range auto const& lhs, CT::Scalar auto const& rhs) noexcept {
      using Ret = LosslessRange<decltype(lhs), decltype(rhs)>;
      return Ret {SIMD::Add(lhs.mMinMax, rhs)};
   }

   /// Range + Vector                                                         
   LANGULUS(INLINED)
   constexpr auto operator + (CT::Range auto const& lhs, CT::CustomVector auto const& rhs) noexcept {
      using Ret = LosslessRange<decltype(lhs), decltype(rhs)>;
      return Ret {lhs.mMin + rhs, lhs.mMax + rhs}; //TODO can be optimized further by caching rhs in a register
   }

   /// Scalar + Range                                                         
   constexpr auto operator + (CT::Scalar auto const& lhs, CT::Range auto const& rhs) noexcept {
      using Ret = LosslessRange<decltype(lhs), decltype(rhs)>;
      return Ret {SIMD::Add(lhs, rhs.mMinMax)};
   }

   /// Vector + Range                                                         
   constexpr auto operator + (CT::CustomVector auto const& lhs, CT::Range auto const& rhs) noexcept {
      using Ret = LosslessRange<decltype(lhs), decltype(rhs)>;
      return Ret {lhs + rhs.mMin, lhs + rhs.mMax}; //TODO can be optimized further by caching lhs in a register
   }

   /// Returns the difference of any two ranges                               
   LANGULUS(INLINED)
   constexpr auto operator - (CT::Range auto const& lhs, CT::Range auto const& rhs) noexcept {
      using Ret = LosslessRange<decltype(lhs), decltype(rhs)>;
      return Ret {SIMD::Subtract(lhs.mMinMax, rhs.mMinMax)};
   }

   /// Range + Scalar                                                         
   LANGULUS(INLINED)
   constexpr auto operator - (CT::Range auto const& lhs, CT::Scalar auto const& rhs) noexcept {
      using Ret = LosslessRange<decltype(lhs), decltype(rhs)>;
      return Ret {SIMD::Subtract(lhs.mMinMax, rhs)};
   }

   /// Range + Vector                                                         
   LANGULUS(INLINED)
   constexpr auto operator - (CT::Range auto const& lhs, CT::CustomVector auto const& rhs) noexcept {
      using Ret = LosslessRange<decltype(lhs), decltype(rhs)>;
      return Ret {lhs.mMin - rhs, lhs.mMax - rhs}; //TODO can be optimized further by caching rhs in a register
   }

   /// Scalar + Range                                                         
   constexpr auto operator - (CT::Scalar auto const& lhs, CT::Range auto const& rhs) noexcept {
      using Ret = LosslessRange<decltype(lhs), decltype(rhs)>;
      return Ret {SIMD::Subtract(lhs, rhs.mMinMax)};
   }

   /// Vector + Range                                                         
   constexpr auto operator - (CT::CustomVector auto const& lhs, CT::Range auto const& rhs) noexcept {
      using Ret = LosslessRange<decltype(lhs), decltype(rhs)>;
      return Ret {lhs - rhs.mMin, lhs - rhs.mMax}; //TODO can be optimized further by caching lhs in a register
   }

   /// Returns the Hadamard product of any two ranges                         
   LANGULUS(INLINED)
   constexpr auto operator * (CT::Range auto const& lhs, CT::Range auto const& rhs) noexcept {
      using Ret = LosslessRange<decltype(lhs), decltype(rhs)>;
      return Ret {SIMD::Multiply(lhs.mMinMax, rhs.mMinMax)};
   }

   /// Range * Scalar                                                         
   LANGULUS(INLINED)
   constexpr auto operator * (CT::Range auto const& lhs, CT::Scalar auto const& rhs) noexcept {
      using Ret = LosslessRange<decltype(lhs), decltype(rhs)>;
      return Ret {SIMD::Multiply(lhs.mMinMax, rhs)};
   }

   /// Range * Vector                                                         
   LANGULUS(INLINED)
   constexpr auto operator * (CT::Range auto const& lhs, CT::CustomVector auto const& rhs) noexcept {
      using Ret = LosslessRange<decltype(lhs), decltype(rhs)>;
      return Ret {lhs.mMin * rhs, lhs.mMax * rhs}; //TODO can be optimized further by caching rhs in a register
   }

   /// Scalar * Range                                                         
   constexpr auto operator * (CT::Scalar auto const& lhs, CT::Range auto const& rhs) noexcept {
      using Ret = LosslessRange<decltype(lhs), decltype(rhs)>;
      return Ret {SIMD::Multiply(lhs, rhs.mMinMax)};
   }

   /// Vector * Range                                                         
   constexpr auto operator * (CT::CustomVector auto const& lhs, CT::Range auto const& rhs) noexcept {
      using Ret = LosslessRange<decltype(lhs), decltype(rhs)>;
      return Ret {lhs * rhs.mMin, lhs * rhs.mMax}; //TODO can be optimized further by caching lhs in a register
   }

   /// Returns the Hadamard division of any two ranges                        
   LANGULUS(INLINED)
   constexpr auto operator / (CT::Range auto const& lhs, CT::Range auto const& rhs) {
      using Ret = LosslessRange<decltype(lhs), decltype(rhs)>;
      return Ret {SIMD::Divide(lhs.mMinMax, rhs.mMinMax)};
   }

   /// Range / Scalar                                                         
   LANGULUS(INLINED)
   constexpr auto operator / (CT::Range auto const& lhs, CT::Scalar auto const& rhs) {
      using Ret = LosslessRange<decltype(lhs), decltype(rhs)>;
      return Ret {SIMD::Divide(lhs.mMinMax, rhs)};
   }

   /// Range / Vector                                                         
   LANGULUS(INLINED)
   constexpr auto operator / (CT::Range auto const& lhs, CT::CustomVector auto const& rhs) {
      using Ret = LosslessRange<decltype(lhs), decltype(rhs)>;
      return Ret {lhs.mMin / rhs, lhs.mMax / rhs}; //TODO can be optimized further by caching rhs in a register
   }

   /// Scalar / Range                                                         
   constexpr auto operator / (CT::Scalar auto const& lhs, CT::Range auto const& rhs) {
      using Ret = LosslessRange<decltype(lhs), decltype(rhs)>;
      return Ret {SIMD::Divide(lhs, rhs.mMinMax)};
   }

   /// Vector / Range                                                         
   constexpr auto operator / (CT::CustomVector auto const& lhs, CT::Range auto const& rhs) {
      using Ret = LosslessRange<decltype(lhs), decltype(rhs)>;
      return Ret {lhs / rhs.mMin, lhs / rhs.mMax}; //TODO can be optimized further by caching lhs in a register
   }


   ///                                                                        
   ///   Mutators                                                             
   ///                                                                        
   /// Add                                                                    
   constexpr auto& operator += (CT::Range auto& lhs, CT::Range auto const& rhs) noexcept {
      lhs.mMinMax += rhs.mMinMax;
      return lhs;
   }

   constexpr auto& operator += (CT::Range auto& lhs, CT::CustomVector auto const& rhs) noexcept {
      using R = Deref<decltype(lhs)>;
      lhs.mMinMax += R {rhs, rhs};
      return lhs;
   }

   constexpr auto& operator += (CT::Range auto& lhs, CT::Scalar auto const& rhs) noexcept {
      lhs.mMinMax += rhs;
      return lhs;
   }

   /// Subtract                                                               
   constexpr auto& operator -= (CT::Range auto& lhs, CT::Range auto const& rhs) noexcept {
      lhs.mMinMax -= rhs.mMinMax;
      return lhs;
   }

   constexpr auto& operator -= (CT::Range auto& lhs, CT::CustomVector auto const& rhs) noexcept {
      using R = Deref<decltype(lhs)>;
      lhs.mMinMax -= R {rhs, rhs};
      return lhs;
   }

   constexpr auto& operator -= (CT::Range auto& lhs, CT::Scalar auto const& rhs) noexcept {
      lhs.mMinMax -= rhs;
      return lhs;
   }

   /// Multiply                                                               
   constexpr auto& operator *= (CT::Range auto& lhs, CT::Range auto const& rhs) noexcept {
      lhs.mMinMax *= rhs.mMinMax;
      return lhs;
   }

   constexpr auto& operator *= (CT::Range auto& lhs, CT::CustomVector auto const& rhs) noexcept {
      using R = Deref<decltype(lhs)>;
      lhs.mMinMax *= R {rhs, rhs};
      return lhs;
   }

   constexpr auto& operator *= (CT::Range auto& lhs, CT::Scalar auto const& rhs) noexcept {
      lhs.mMinMax *= rhs;
      return lhs;
   }

   /// Divide                                                                 
   constexpr auto& operator /= (CT::Range auto& lhs, CT::Range auto const& rhs) {
      lhs.mMinMax /= rhs.mMinMax;
      return lhs;
   }

   constexpr auto& operator /= (CT::Range auto& lhs, CT::CustomVector auto const& rhs) {
      using R = Deref<decltype(lhs)>;
      lhs.mMinMax /= R {rhs, rhs};
      return lhs;
   }

   constexpr auto& operator /= (CT::Range auto& lhs, CT::Scalar auto const& rhs) {
      lhs.mMinMax /= rhs;
      return lhs;
   }


   ///                                                                        
   ///   Comparing                                                            
   ///                                                                        
   /// Smaller                                                                
   constexpr auto operator <  (CT::Range auto const& lhs, CT::Range auto const& rhs) noexcept {
      return lhs.Length() < rhs.Length();
   }

   constexpr auto operator <  (CT::Range auto const& lhs, CT::Scalar auto const& rhs) noexcept {
      return lhs.mMax < rhs;
   }

   constexpr auto operator <  (CT::Scalar auto const& lhs, CT::Range auto const& rhs) noexcept {
      return lhs < rhs.mMin;
   }

   /// Bigger                                                                 
   constexpr auto operator >  (CT::Range auto const& lhs, CT::Range auto const& rhs) noexcept {
      return lhs.Length() > rhs.Length();
   }

   constexpr auto operator >  (CT::Range auto const& lhs, CT::Scalar auto const& rhs) noexcept {
      return lhs.mMin > rhs;
   }

   constexpr auto operator >  (CT::Scalar auto const& lhs, CT::Range auto const& rhs) noexcept {
      return lhs > rhs.mMax;
   }

   /// Bigger or equal                                                        
   constexpr auto operator >= (CT::Range auto const& lhs, CT::Range auto const& rhs) noexcept {
      return lhs.Length() >= rhs.Length();
   }

   constexpr auto operator >= (CT::Range auto const& lhs, CT::Scalar auto const& rhs) noexcept {
      return lhs.mMin >= rhs;
   }

   constexpr auto operator >= (CT::Scalar auto const& lhs, CT::Range auto const& rhs) noexcept {
      return lhs >= rhs.mMax;
   }

   /// Smaller or equal                                                       
   constexpr auto operator <= (CT::Range auto const& lhs, CT::Range auto const& rhs) noexcept {
      return lhs.Length() <= rhs.Length();
   }

   constexpr auto operator <= (CT::Range auto const& lhs, CT::Scalar auto const& rhs) noexcept {
      return lhs.mMax <= rhs;
   }

   constexpr auto operator <= (CT::Scalar auto const& lhs, CT::Range auto const& rhs) noexcept {
      return lhs <= rhs.mMin;
   }


   ///                                                                        
   /// MARK: Equal                                                            
   /// Range == Range                                                         
   constexpr auto operator == (CT::Range auto const& lhs, CT::Range auto const& rhs) noexcept {
      return SIMD::Equals(lhs.mMinMax, rhs.mMinMax);
   }

   /// Range == Scalar                                                        
   constexpr auto operator == (CT::Range auto const& lhs, CT::Scalar auto const& rhs) noexcept {
      return SIMD::Equals(lhs.mMinMax, rhs);
   }

   /// Scalar == Range                                                        
   constexpr auto operator == (CT::Scalar auto const& lhs, CT::Range auto const& rhs) noexcept {
      return SIMD::Equals(rhs.mMinMax, lhs);
   }

   /// Range == Vector                                                        
   template<CT::Range LHS, CT::CustomVector RHS> 
   constexpr auto operator == (LHS const& lhs, RHS const& rhs) noexcept requires (ExtentOf<RHS> > 1) {
      if constexpr (ExtentOf<LHS> == ExtentOf<RHS>)
         return static_cast<bool>(SIMD::Equals(lhs.mMinMax, rhs));
      else
         return false;
   }

   /// Vector == Range                                                        
   template<CT::Range RHS, CT::CustomVector LHS> 
   constexpr auto operator == (LHS const& lhs, RHS const& rhs) noexcept requires (ExtentOf<LHS> > 1) {
      return rhs == lhs;
   }


   ///                                                                        
   /// MARK: NotEqual                                                         
   /// A range differs if any compared lane differs, not only if all do.
   /// Range != Range                                                         
   constexpr bool operator != (CT::Range auto const& lhs, CT::Range auto const& rhs) noexcept {
      return SIMD::NotEquals(lhs.mMinMax, rhs.mMinMax).mValue != 0;
   }

   /// Range != Scalar                                                        
   constexpr bool operator != (CT::Range auto const& lhs, CT::Scalar auto const& rhs) noexcept {
      return SIMD::NotEquals(lhs.mMinMax, rhs).mValue != 0;
   }

   /// Scalar != Range                                                        
   constexpr bool operator != (CT::Scalar auto const& lhs, CT::Range auto const& rhs) noexcept {
      return rhs != lhs;
   }

   /// Range != Vector                                                        
   template<CT::Range LHS, CT::CustomVector RHS> 
   constexpr bool operator != (LHS const& lhs, RHS const& rhs) noexcept requires (ExtentOf<RHS> > 1) {
      if constexpr (ExtentOf<LHS> == ExtentOf<RHS>)
         return SIMD::NotEquals(lhs.mMinMax, rhs).mValue != 0;
      else
         return true;
   }

   /// Vector != Range                                                        
   template<CT::Range RHS, CT::CustomVector LHS> 
   constexpr bool operator != (LHS const& lhs, RHS const& rhs) noexcept requires (ExtentOf<LHS> > 1) {
      return rhs != lhs;
   }
}