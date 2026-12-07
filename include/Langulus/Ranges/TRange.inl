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
      TODO();
      /*if (describe->CastsTo<Range>()) {
         mMin = Describe{Many{Absorb, describe->GetMember(0)}};
         mMax = Describe{Many{Absorb, describe->GetMember(1)}};
         return;
      }
      else if (describe->CastsTo<Vector>() and describe->GetCount() == 2) {
         auto handle = describe->GetHandle();
         mMin = Describe {handle++};
         mMax = Describe {handle  };
         return;
      }
      else if (describe->CastsTo<Number>()) {
         mMinMax = LglsFwd(describe);

         if constexpr (CT::Normalized<T>) {
            mMin = mMin.Normalize();
            mMax = mMax.Normalize();
         }
         return;
      }*/

      // Nothing was initialized. This is always an error in the        
      // context of the describe-constructor. If descriptor was         
      // empty, the default constructor would've been explicitly        
      // called, instead of this one. This way we can differentiate     
      // whether or not a vector object was successfully initialized.   
      LglsError("Bad TRange descriptor, nothing was initialized: ", *describe);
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
      return self.operator Annies::Text();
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
      return SIMD::Equals(lhs.mMinMax, typename LHS::CoalescedType {rhs});
   }

   /// Vector == Range                                                        
   template<CT::Range RHS, CT::CustomVector LHS> 
   constexpr auto operator == (LHS const& lhs, RHS const& rhs) noexcept requires (ExtentOf<LHS> > 1) {
      return SIMD::Equals(typename RHS::CoalescedType {lhs}, rhs.mMinMax);
   }


   ///                                                                        
   /// MARK: NotEqual                                                         
   /// Range != Range                                                         
   constexpr auto operator != (CT::Range auto const& lhs, CT::Range auto const& rhs) noexcept {
      return SIMD::NotEquals(lhs.mMinMax, rhs.mMinMax);
   }

   /// Range != Scalar                                                        
   constexpr auto operator != (CT::Range auto const& lhs, CT::Scalar auto const& rhs) noexcept {
      return SIMD::NotEquals(lhs.mMinMax, rhs);
   }

   /// Scalar != Range                                                        
   constexpr auto operator != (CT::Scalar auto const& lhs, CT::Range auto const& rhs) noexcept {
      return SIMD::NotEquals(rhs.mMinMax, lhs);
   }

   /// Range != Vector                                                        
   template<CT::Range LHS, CT::CustomVector RHS> 
   constexpr auto operator != (LHS const& lhs, RHS const& rhs) noexcept requires (ExtentOf<RHS> > 1) {
      return SIMD::NotEquals(lhs.mMinMax, typename LHS::CoalescedType {rhs});
   }

   /// Vector != Range                                                        
   template<CT::Range RHS, CT::CustomVector LHS> 
   constexpr auto operator != (LHS const& lhs, RHS const& rhs) noexcept requires (ExtentOf<LHS> > 1) {
      return SIMD::NotEquals(typename RHS::CoalescedType {lhs}, rhs.mMinMax);
   }
}