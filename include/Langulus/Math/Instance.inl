///                                                                           
/// Langulus::Math                                                            
/// Copyright (c) 2014 Dimo Markov <team@langulus.com>                        
/// Part of the Langulus framework, see https://langulus.com                  
///                                                                           
/// SPDX-License-Identifier: GPL-3.0-or-later                                 
///                                                                           
#pragma once 
#include "Instance.hpp"
#include <Langulus/Math/Tags.hpp>
#include <Langulus/Math/Quaternion.hpp>


namespace Langulus::Math
{
   /// Get the range of the instance (aka AABB) from a ref level              
   /// This doesn't take rotation into account, only scaling                  
   ///   @param level the reference level                                     
   ///   @return the AABB range                                               
   TEMPLATE()
   auto TME()::GetRange(Level level) const -> RangeType {
      const auto halfSize = GetScale() * ScalarType {.5};
      const auto factor   = Pow(Level::Unit, mLevel - level);
      const auto position = GetPosition();
      return (RangeType {-halfSize, halfSize} + position) * factor;
   }

   /// Get the range of the instance (aka AABB) from a ref level              
   /// This takes rotation and scale into account                             
   ///   @param level the reference level                                     
   ///   @return the AABB range                                               
   TEMPLATE()
   auto TME()::GetRangeRotated(Level level) const -> RangeType {
      // AABB before rotation                                           
      const auto aabb = GetRange(level);
      if (aabb.IsDegenerate())
         return {};

      const auto center = aabb.Center();

      // Rotate each point of the AABB                                  
      // We don't actually have to rotate all the points, because       
      // they're coplanar and can later be reconstructed.               
      // So we just rotate only one of the bases around the center.     
      const auto orientation_matrix = static_cast<MatrixType>(mAim);
      const PointType base[4] = {
         orientation_matrix * (aabb.mMax - center),
         orientation_matrix * (PointType(aabb.mMax.x, aabb.mMax.y, aabb.mMin.z) - center),
         orientation_matrix * (PointType(aabb.mMax.x, aabb.mMin.y, aabb.mMax.z) - center),
         orientation_matrix * (PointType(aabb.mMax.x, aabb.mMin.y, aabb.mMin.z) - center)
      };

      // Use the rotated base to reconstruct the rest of the points     
      // They're simply mirrored relative to the center                 
      const PointType points[8] = {
         base[0] + center,  base[1] + center,  base[2] + center,  base[3] + center,
        -base[0] + center, -base[1] + center, -base[2] + center, -base[3] + center
      };

      // Then recalculate min/max values of the new AABB                
      return {
         Min(points[0], points[1], points[2], points[3], 
             points[4], points[5], points[6], points[7]),
         Max(points[0], points[1], points[2], points[3], 
             points[4], points[5], points[6], points[7])
      };
   }

   /// Get the future-projected position                                      
   ///   @param dt delta time between frames                                  
   ///   @return the projected position, based on current velocity            
   TEMPLATE()
   auto TME()::GetPositionNext(ScalarType const& dt) const noexcept -> PointType {
      return mPosition + mVelocity * dt;
   }

   /// Get the past-projected position                                        
   ///   @param dt delta time between frames                                  
   ///   @return the projected position, based on current velocity            
   TEMPLATE()
   auto TME()::GetPositionPrev(ScalarType const& dt) const noexcept -> PointType {
      return mPosition - mVelocity * dt;
   }

   /// Get the future-projected velocity                                      
   ///   @param dt delta time between frames                                  
   ///   @return the projected velocity, based on current acceleration        
   TEMPLATE()
   auto TME()::GetVelocityNext(ScalarType const& dt) const noexcept -> PointType {
      return mVelocity + mAcceleration * dt;
   }

   /// Get the past-projected velocity                                        
   ///   @param dt delta time between frames                                  
   ///   @return the projected velocity, based on current acceleration        
   TEMPLATE()
   auto TME()::GetVelocityPrev(ScalarType const& dt) const noexcept -> PointType {
      return mVelocity - mAcceleration * dt;
   }

   /// Get the right normal of the instance                                   
   ///   @return the oriented right vector                                    
   TEMPLATE()
   auto TME()::GetRight() const noexcept -> PointType {
      return GetAim() * Axes::Right<ScalarType>;
   }

   /// Get the up normal of the instance                                      
   ///   @return the oriented up vector                                       
   TEMPLATE()
   auto TME()::GetUp() const noexcept -> PointType {
      return GetAim() * Axes::Up<ScalarType>;
   }

   /// Get the forward normal of the instance                                 
   ///   @return the oriented forward vector                                  
   TEMPLATE()
   auto TME()::GetForward() const noexcept -> PointType {
      return GetAim() * Axes::Forward<ScalarType>;
   }

   /// Get scale, relative to a given octave                                  
   ///   @param octave the octave                                             
   ///   @return the scale                                                    
   TEMPLATE()
   auto TME()::GetScale(Level level) const -> SizeType {
      const auto factor = Math::Pow(Level::Unit, mLevel - level);
      return GetScale() * factor;
   }

   /// Get scale                                                              
   ///   @return the scale                                                    
   TEMPLATE()
   auto TME()::GetScale() const noexcept -> SizeType {
      return mParent ? SizeType {mParent->GetScale() * mScale} : mScale;
   }

   /// Get orientation                                                        
   ///   @return the orientation quaternion                                   
   TEMPLATE()
   auto TME()::GetAim() const noexcept -> QuatType {
      return mParent ? (mParent->GetAim() * mAim).Normalize() : mAim;
   }

   /// Get position, relative to a given level                                
   ///   @param level the level                                               
   ///   @return the position                                                 
   TEMPLATE()
   auto TME()::GetPosition(Level level) const -> PointType {
      const auto factor = Math::Pow(Level::Unit, mLevel - level);
      return GetPosition() * factor;
   }

   /// Get position                                                           
   ///   @return the position                                                 
   TEMPLATE()
   auto TME()::GetPosition() const noexcept -> PointType {
      return mParent ? mParent->GetPosition() + mPosition : mPosition;
   }

   /// Get octave                                                             
   ///   @return the octave                                                   
   TEMPLATE()
   auto TME()::GetLevel() const noexcept -> Level {
      return mLevel;
   }

   /// Get model transformation, relative to a given level                    
   ///   @param level the level                                               
   ///   @return the model matrix                                             
   TEMPLATE()
   auto TME()::GetModelTransform(Level level) const -> MatrixType {
      const auto factor = Math::Pow(Level::Unit, mLevel - level);
      const auto translate = GetPosition() * factor;
      auto scale = GetScale() * factor;
      if (scale.IsDegenerate())
         scale = 1;
      return Matrix::From<PointType>(GetAim(), translate, scale);
   }

   /// Get model transformation                                               
   ///   @return the model matrix                                             
   TEMPLATE()
   auto TME()::GetModelTransform() const -> MatrixType {
      auto scale = GetScale();
      if (scale.IsDegenerate())
         scale = 1;
      return Matrix::From<PointType>(GetAim(), GetPosition(), scale);
   }

   /// Get view transformation, relative to a given level                     
   ///   @param level the level                                               
   ///   @return the view matrix                                              
   TEMPLATE()
   auto TME()::GetViewTransform(Level level) const -> MatrixType {
      return Matrix::From<PointType>(GetAim(), GetPosition(level));
   }

   /// Get view transformation                                                
   ///   @return the view matrix                                              
   TEMPLATE()
   auto TME()::GetViewTransform() const -> MatrixType {
      return Matrix::From<PointType>(GetAim(), GetPosition());
   }

   /// Constrain to another instance                                          
   ///   @param limits instance representing the possible volume              
   ///   @param range symoblic range that transforms the limits               
   TEMPLATE()
   void TME()::ConstrainPosition(const TInstance& limits, const RangeType& range) {
      // Clamp inside object                                            
      constexpr ScalarType half {.5};
      const auto thisscale = GetScale() * half;
      const auto otherscale = limits.GetScale() * half;
      const auto innerscale = (otherscale + thisscale) * range.mMin;
      const auto outerscale = (otherscale - thisscale) * range.mMax;
      const auto otherpos = limits.GetPosition();
      const RangeType inner {otherpos - innerscale, otherpos + innerscale};
      const RangeType outer {otherpos - outerscale, otherpos + outerscale};

      // Push outside inner limit                                       
      mPosition = inner.ClampRev(mPosition);

      // Push inside outer limit                                        
      mPosition = outer.Clamp(mPosition);
   }

   /// Set relative or absolute scale                                         
   ///   @tparam RELATIVE - if true, then ignores mParent chain               
   ///   @param scale the new scale                                           
   TEMPLATE() template<bool RELATIVE>
   void TME()::SetScale(CT::CustomVector auto const& scale) {
      if constexpr (RELATIVE)
         mScale = scale;
      else {
         if (mParent)
            mScale = scale / mParent->GetScale();
         else
            mScale = scale;
      }
   }

   /// Set relative or absolute position                                      
   ///   @tparam RELATIVE if true, then ignores mParent chain                 
   ///   @param scale the new scale                                           
   TEMPLATE() template<bool RELATIVE>
   void TME()::SetPosition(CT::CustomVector auto const& position) {
      if constexpr (RELATIVE)
         mPosition = position;
      else {
         if (mParent)
            mPosition = position - mParent->GetPosition();
         else
            mPosition = position;
      }
   }

   /// Get a constrained random position that uses this instance volume       
   ///   @param rng random number genrator to use                             
   ///   @param range the symbolic range for modifying the volume             
   ///   @return the generated position                                       
   TEMPLATE()
   auto TME()::RandomPosition(RNG& rng, const RangeType& range) const -> PointType {
      // Clamp inside object                                            
      const auto thisscale  = GetScale() * ScalarType {.5};
      const auto innerscale = thisscale * range.mMin;
      const auto outerscale = thisscale * range.mMax;

      // Get a random vector                                            
      const auto rnewpos = PointType {
         rng.Get<ScalarType>(),
         rng.Get<ScalarType>(),
         rng.Get<ScalarType>()
      } * ScalarType {2} - ScalarType {1};

      auto newpos = rnewpos * (outerscale - innerscale);
      newpos[0] += innerscale[0] * Math::Sign(newpos[0]);
      newpos[1] += innerscale[1] * Math::Sign(newpos[1]);
      newpos[2] += innerscale[2] * Math::Sign(newpos[2]);
      return newpos + GetPosition();
   }

   /// Rotate by euler angles                                                 
   ///   @param angle the oriented angle                                      
   ///   @param relative whether or not the angle is relative to current      
   TEMPLATE()
   void TME()::Rotate(CT::Angle auto const& angle, bool relative) {
      if (relative) {
         // The rotation axis is relative                               
         mAim *= QuatType::FromAngle(angle);
      }
      else {
         // The rotation axis is absolute                               
         using D = typename Decay<decltype(angle)>::Dimension;
         if constexpr (Same<D, Tags::X>)
            mAim *= QuatType::FromAxis(GetRight(), angle);
         else if constexpr (Same<D, Tags::Y>)
            mAim *= QuatType::FromAxis(GetUp(), angle);
         else if constexpr (Same<D, Tags::Z>)
            mAim *= QuatType::FromAxis(GetForward(), angle);
         else
            static_assert(false, "Unsupported dimension");
      }
   }

   /// Resize instance (movement inwards/outwards)                            
   ///   @param sizer the new size                                            
   ///   @param relative whether or not size is relative to current           
   TEMPLATE()
   void TME()::Move(CT::Scale auto const& sizer, bool relative) {
      if (relative)
         mScale += sizer;
      else
         mScale = sizer;
   }

   /// Sets a new position or move along a direction - applies one-time       
   /// impulse, that can be counter-acted only by collision                   
   ///   @param position the new position or direction (depending if Normal   
   ///      or not)                                                           
   ///   @param relative whether or not position/normal is relative to        
   ///      current orientation                                               
   TEMPLATE()
   void TME()::Move(CT::CustomVector auto const& position, bool relative) {
      if (relative)
         mUseImpulse += mAim * (position * PointType {1,1,-1});
      else
         mUseImpulse += position;
   }

   /// Add a multioctave force - changes velocity in a persistent way, that   
   /// can be counter-acted by other forces only                              
   ///   @param force the force to apply                                      
   ///   @param relative whether or not force is relative to current          
   TEMPLATE()
   void TME()::Move(CT::Force auto const& force, bool relative) {
      if (relative)
         mUseVelocity += mAim * (force.GetMidref(mLevel) * PointType {1,1,-1});
      else
         mUseVelocity += force.GetMidref(mLevel);
   }

   inline bool IsRelativeMove(Verb const& verb) {
      bool relative = false;
      bool bareRelative = false;
      verb.ForEachDeep([&](Many const& part) {
         part.ForEach(
            [&](Annies::Tag const& tag) {
               if (tag.IsTag<Tags::Relative>())
                  relative = tag.As<bool>();
            },
            [&](RTTI::TMeta const& tag) {
               if (tag == MetaTagOf<Tags::Relative>())
                  bareRelative = true;
            }
         );
      });
      return bareRelative or relative;
   }

   /// Execute a move/rotate/scale verb                                       
   ///   @param verb movement verb                                            
   TEMPLATE()
   void TME()::Move(Verb& verb) {
      const bool relative = IsRelativeMove(verb);

      verb.ForEachDeep([&](Many const& part) {
         size_t done = part.ForEach(
            [&](Normal3 const& normal) {
               // Move towards normalized direction                     
               // All points move in the same direction                 
               VERBOSE_TINSTANCE("Moving along normal: " << normal 
                  << (relative ? " (relatively)" : ""));
               Move(Normal3 {normal * verb.GetMass()}, relative);
               verb.Done();
            },
            [&](Vec2 const& point) {
               // Move towards a point in space                         
               // All points move in the same direction                 
               VERBOSE_TINSTANCE("Moving to a point2: " << point
                  << (relative ? " (relatively)" : ""));
               Move(point * verb.GetMass(), relative);
               verb.Done();
            },
            [&](Vec3 const& point) {
               // Move towards a point in space                         
               // All points move in the same direction                 
               VERBOSE_TINSTANCE("Moving to a point3: " << point
                  << (relative ? " (relatively)" : ""));
               Move(point * verb.GetMass(), relative);
               verb.Done();
            },
            [&](Vec4 const& point) {
               // Move towards a point in space                         
               // All points move in the same direction                 
               VERBOSE_TINSTANCE("Moving to a point3: " << point
                  << (relative ? " (relatively)" : ""));
               Move(point.xyz() * verb.GetMass(), relative);
               verb.Done();
            },
            [&](Force2 const& force) {
               // Apply a force                                         
               // All points move in the same direction                 
               VERBOSE_TINSTANCE("Applying a force2: " << force
                  << (relative ? " (relatively)" : ""));
               Move(force * verb.GetMass(), relative);
               verb.Done();
            },
            [&](Force3 const& force) {
               // Apply a force                                         
               // All points move in the same direction                 
               VERBOSE_TINSTANCE("Applying a force3: " << force
                  << (relative ? " (relatively)" : ""));
               Move(force * verb.GetMass(), relative);
               verb.Done();
            },
            [&](Level const& octave) {
               // Apply a change in octave                              
               // All points of a physical object move to/from center   
               VERBOSE_TINSTANCE("Applying an octave: " << octave
                  << (relative ? " (relatively)" : ""));
               ChangeLevel(octave * verb.GetMass(), relative);
               verb.Done();
            },
            [&](Scale3 const& size) {
               // Apply a change in size                                
               // All points of a physical object move to/from center   
               VERBOSE_TINSTANCE("Applying a size: " << size
                  << (relative ? " (relatively)" : ""));
               if (relative)
                  SetScale<true >(size * verb.GetMass());
               else
                  SetScale<false>(size * verb.GetMass());
               verb.Done();
            }
         );

         if (done > 0)
            return;

         if constexpr (Dimensions > 2) {
            // Yaw and pitch are allowed only above 2D                  
            done = part.ForEach(
               [this,&verb,&relative](Yawd const& angle) {
                  // Rotate via a yaw angle (turning around Y)          
                  // All points move around the center                  
                  VERBOSE_TINSTANCE("Yaw (degrees): " << angle 
                     << (relative ? " (relatively)" : ""));
                  Rotate(angle * verb.GetMass(), relative);
                  verb.Done();
               },
               [this,&verb,&relative](Yawr const& angle) {
                  // Rotate via a yaw angle (turning around Y)          
                  // All points move around the center                  
                  VERBOSE_TINSTANCE("Yaw (radians): " << angle
                     << (relative ? " (relatively)" : ""));
                  Rotate(angle * verb.GetMass(), relative);
                  verb.Done();
               },
               [this,&verb,&relative](Pitchd const& angle) {
                  // Rotate via a pitch angle (turning around X)        
                  // All points move around the center                  
                  VERBOSE_TINSTANCE("Pitch (degrees): " << angle 
                     << (relative ? " (relatively)" : ""));
                  Rotate(angle * verb.GetMass(), relative);
                  verb.Done();
               },
               [this,&verb,&relative](Pitchr const& angle) {
                  // Rotate via a pitch angle (turning around X)        
                  // All points move around the center                  
                  VERBOSE_TINSTANCE("Pitch (radians): " << angle
                     << (relative ? " (relatively)" : ""));
                  Rotate(angle* verb.GetMass(), relative);
                  verb.Done();
               }
            );

            if (done > 0)
               return;
         }

         done = part.ForEach(
            [this,&verb,&relative](Rolld const& angle) {
               // Rotate via a roll angle (turning around Z)            
               // All points of a physical object move around the center
               VERBOSE_TINSTANCE("Roll (degrees): " << angle 
                  << (relative ? " (relatively)" : ""));
               Rotate(angle * verb.GetMass(), relative);
               verb.Done();
            },
            [this,&verb,&relative](Rollr const& angle) {
               // Rotate via a roll angle (turning around Z)            
               // All points of a physical object move around the center
               VERBOSE_TINSTANCE("Roll (radians): " << angle
                  << (relative ? " (relatively)" : ""));
               Rotate(angle * verb.GetMass(), relative);
               verb.Done();
            }
         );
      });
   }

   /// Add/subtract a level, essentially resizing the instance                
   ///   @param level the level offset                                        
   ///   @param relative whether or not level is relative to current          
   TEMPLATE()
   void TME()::ChangeLevel(Level const& level, bool relative) {
      if (relative)
         mUseLevelChange += level;
      else
         mUseLevelChange  = level;
   }
}