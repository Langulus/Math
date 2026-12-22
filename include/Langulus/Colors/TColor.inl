///                                                                           
/// Langulus::Math                                                            
/// Copyright (c) 2014 Dimo Markov <team@langulus.com>                        
/// Part of the Langulus framework, see https://langulus.com                  
///                                                                           
/// SPDX-License-Identifier: GPL-3.0-or-later                                 
///                                                                           
#pragma once
#include "TColor.hpp"
#include <Langulus/CT/Akin.hpp>
#include <algorithm>


namespace Langulus::Math
{
   TEMPLATE() template<class T1, class...TN>
   constexpr void TColor<T>::SetFromReal(T1&& t1, TN&&...tn) noexcept {
      using Input = Decay<DeextAll<T1>>;
      const TVector<Input, ExtentOf<T>> values {LglsFwd(t1), LglsFwd(tn)...};
      for (size_t i = 0; i < ExtentOf<T>; ++i)
         all[i] = static_cast<ScalarType>(
            ::std::clamp(values.all[i], Input {0}, Input {1}) * Input {255});
   }

   /// A default color is always opaque white                                 
   TEMPLATE() LANGULUS(INLINED)
   constexpr TColor<T>::TColor() noexcept
      : TColor<T> {255} {}

   /// Any single-parameter constructor for a color should go through         
   /// this constructor, so that the color is properly converted              
   ///   @attention color normalization relies on the type of the argument    
   ///      - if it is an integer and this color is based on a real number,   
   ///        then the entire color will be normalized in [0;1]               
   ///      - if it is a real and this color is based on an integer number,   
   ///        then the entire color will be scaled up by a factor if 255      
   ///      - if both types are the same category, no conversion will happen  
   TEMPLATE() template<class T1>
   requires ::std::constructible_from<T, T1> LANGULUS(INLINED)
   constexpr TColor<T>::TColor(T1&& t1) noexcept {
      using ALT_T = DeextAll<T1>;
      if constexpr (T::IsReal and CT::Integer<ALT_T>) {
         // Make sure we normalize color if initializing a color made   
         // of real numbers with integers                               
         T::operator = (T {Math::Positive(t1)});
         SIMD::Divide(all, ScalarType {255}, all);
      }
      else if constexpr (not T::IsReal and CT::Real<ALT_T>) {
         // Make sure we scale up color if initializing a color made    
         // of integers with reals                                      
         SetFromReal(LglsFwd(t1));
      }
      else T::operator = (T {LglsFwd(t1)});

      // Make sure alpha channel is always opaque by default            
      // if not explicitly specified                                    
      if constexpr (ExtentOf<T1> < 4)
         MakeOpaque();
   }

   /// Any multi-parameter constructor for a color should go through          
   /// this constructor, so that the color is properly converted              
   ///   @attention color normalization relies on the type of the 1st argument
   ///      - if it is an integer and this color is based on a real number,   
   ///        then the entire color will be normalized in [0;1]               
   ///      - if it is a real and this color is based on an integer number,   
   ///        then the entire color will be scaled up by a factor if 255      
   ///      - if both types are the same category, no conversion will happen  
   TEMPLATE() template<class T1, class...TN>
   requires ::std::constructible_from<T, T1, TN...> LANGULUS(INLINED)
   constexpr TColor<T>::TColor(T1&& t1, TN&&...tn) noexcept {
      if constexpr (T::IsReal and CT::Integer<DeextAll<T1>>) {
         // If we're initializing real color using integers,            
         // we have to divide by 255 and saturate (TODO)                
         T::operator = (T {Math::Positive(t1), Math::Positive(tn)...});
         SIMD::Divide(all, ScalarType {255}, all);
      }
      else if constexpr (not T::IsReal and CT::Real<DeextAll<T1>>) {
         // If we're initializing integer color using reals,            
         // we have to multiply by 255 and saturate                     
         SetFromReal(LglsFwd(t1), LglsFwd(tn)...);
      }
      else T::operator = (T {Math::Positive(t1), Math::Positive(tn)...});

      // Make sure alpha channel is always opaque by default            
      // if not explicitly specified                                    
      if constexpr (ExtentOf<T1, TN...> < 4)
         MakeOpaque();
   }
   
   /// Construct from a descriptor                                            
   ///   @param describe - the descriptor to scan                             
   TEMPLATE()
   TColor<T>::TColor(Describe&& describe) {
      LglsAssumeUser(*describe, "Empty descriptor for TColor");

      const bool foundVector = ForEachOr(Types<Vec1, Vec2, Vec3, Vec4, RGBA> {}, [&]<class V> {
         return describe->ForEachDeep([&](V const& vector) {
            if constexpr (ExtentOf<V> == 1)
               *this = TColor {vector.all[0]};
            else
               *this = TColor {vector};
            return Loop::Break;
         }).count != 0;
      });
      if (foundVector)
         return;

      // Attempt initializing without any conversion                    
      auto initialized = describe->ExtractData(all);
      if constexpr (T::IsReal) {
         if (initialized) {
            // It was initialized from similar data, but we still have  
            // to saturate if real, or in other words clamp in [0;1]    
            SIMD::Min(all, ScalarType {1}, all);
            SIMD::Max(all, ScalarType {0}, all);
         }
      }

      if (not initialized) {
         // Attempt converting from any other kinds of numbers          
         ForEachOr(Typelists::Arithmetic{}, [&]<class AS>{
            if constexpr (not Same<ScalarType, AS>) {
               AS all_as[ExtentOf<T>] {};
               initialized = describe->ExtractData(all_as);
               if (initialized) {
                  if constexpr (T::IsReal and CT::Integer<AS>) {
                     // If we're initializing real color using integers,
                     // we have to divide by 255 and saturate (TODO)    
                     SIMD::Convert<T::Default>(all_as, this->all);
                     SIMD::Divide(this->all, ScalarType {255}, this->all);
                  }
                  else if constexpr (not T::IsReal and CT::Real<AS>) {
                     // If we're initializing integer color using reals,
                     // we have to multiply by 255 and saturate         
                     SetFromReal(all_as);
                  }
                  else SIMD::Convert<T::Default>(all_as, this->all);
               }
               return initialized > 0;
            }
            else return false;
         });
      }

      if (not initialized)
         LglsError("Bad TColor descriptor, nothing was initialized: ", *describe);

      const auto fill = initialized == 1 ? all[0] : T::Default;
      for (size_t i = initialized; i < ExtentOf<T>; ++i)
         all[i] = fill;

      // If alpha isn't initialized, make sure color is opaque          
      if (initialized < 4)
         MakeOpaque();
   }

   /// Covert a console color to a 3-component color                          
   ///   @param from - the console color to create from                       
   TEMPLATE() LANGULUS(INLINED)
   constexpr TColor<T>::TColor(Logger::Color from) noexcept 
      : TColor<T> {255} {
      reinterpret_cast<unsigned&>(from) &= 
         ~(static_cast<unsigned>(Logger::NextColor)
         | static_cast<unsigned>(Logger::PreviousColor)
      );

      switch (from) {
      case Logger::DarkBlue:
      case Logger::DarkBlueBgr:
         if constexpr (T::IsReal)
            blue = 0.5;
         else
            blue = 128;
         break;
      case Logger::Blue:
      case Logger::BlueBgr:
         if constexpr (T::IsReal)
            blue = 1.0;
         else
            blue = 255;
         break;
      case Logger::DarkGreen:
      case Logger::DarkGreenBgr:
         if constexpr (T::IsReal)
            green = 0.5;
         else
            green = 128;
         break;
      case Logger::DarkCyan:
      case Logger::DarkCyanBgr:
         if constexpr (T::IsReal) {
            red = green = 0.33333;
            blue = 0.5;
         }
         else {
            red = green = 85;
            blue = 128;
         }
         break;
      case Logger::Cyan:
      case Logger::CyanBgr:
         if constexpr (T::IsReal) {
            red = green = 0.5;
            blue = 1.0;
         }
         else {
            red = green = 128;
            blue = 255;
         }
         break;
      case Logger::Green:
      case Logger::GreenBgr:
         if constexpr (T::IsReal)
            green = 1.0;
         else
            green = 255;
         break;
      case Logger::DarkRed:
      case Logger::DarkRedBgr:
         if constexpr (T::IsReal)
            red = 0.5;
         else
            red = 128;
         break;
      case Logger::DarkPurple:
      case Logger::DarkPurpleBgr:
         if constexpr (T::IsReal)
            red = blue = 0.5;
         else
            red = blue = 128;
         break;
      case Logger::Purple:
      case Logger::PurpleBgr:
         if constexpr (T::IsReal)
            red = blue = 1.0;
         else
            red = blue = 255;
         break;
      case Logger::DarkYellow:
      case Logger::DarkYellowBgr:
         if constexpr (T::IsReal) {
            red = 0.5;
            green = 0.333333;
         }
         else {
            red = 128;
            green = 85;
         }
         break;
      case Logger::DarkGray:
      case Logger::DarkGrayBgr:
         if constexpr (T::IsReal)
            red = green = blue = 0.33333;
         else
            red = green = blue = 85;
         break;
      case Logger::Yellow:
      case Logger::YellowBgr:
         if constexpr (T::IsReal) {
            red = 1.0;
            green = 0.5;
         }
         else {
            red = 255;
            green = 128;
         }
         break;
      case Logger::Red:
      case Logger::RedBgr:
         if constexpr (T::IsReal)
            red = 1.0;
         else
            red = 255;
         break;
      case Logger::White:
      case Logger::WhiteBgr:
         if constexpr (T::IsReal)
            red = green = blue = 1.0;
         else
            red = green = blue = 255;
         break;
      case Logger::Gray:
      case Logger::GrayBgr:
         if constexpr (T::IsReal)
            red = green = blue = 0.5;
         else
            red = green = blue = 128;
         break;
      case Logger::Black:
      case Logger::BlackBgr:
      case Logger::NoForeground:
      case Logger::NoBackground:
         if constexpr (T::IsReal)
            red = green = blue = 0.0;
         else
            red = green = blue = 0;
         break;
      default:
         // Not reachable, but avoid warnings                           
         break;
      }
   }

   /// Fill the alpha channel                                                 
   /// Colors that do not have an alpha channel are implicitly opaque         
   TEMPLATE() LANGULUS(INLINED)
   constexpr void TColor<T>::MakeOpaque() noexcept {
      if constexpr (ExtentOf<T> >= 4) {
         if constexpr (T::IsReal)
            alpha = ScalarType {1};
         else
            alpha = ScalarType {255};
      }
      else LANGULUS(NOOP);
   }

   /// Copy a channel                                                         
   TEMPLATE() template<CT::Number ALTT, CT::Dimension D> LANGULUS(INLINED)
   constexpr auto TColor<T>::operator = (const TColorComponent<ALTT, D>& com) noexcept -> TColor& {
      static_assert(D::Index < ExtentOf<T>, "Index out of bounds");
      Get(D::Index) = Adapt(com.mValue);
      return *this; 
   }

   /// Convert from any color to code                                         
   /*TEMPLATE() LANGULUS(INLINED)
   TColor<T>::operator Flow::Code() const {
      return T::template Serialize<Flow::Code, TColor>();
   }

   /// Convert from any color to text                                         
   TEMPLATE() LANGULUS(INLINED)
   TColor<T>::operator Annies::Text() const {
      return T::template Serialize<Annies::Text, TColor>();
   }*/

   /// Covert to a console color                                              
   TEMPLATE() LANGULUS(INLINED)
   TColor<T>::operator Logger::Color() const {
      constexpr Logger::Color ColorMap[3][3][3] = {
         {
            // 0 Red                                                    
            { Logger::Black,     Logger::DarkBlue,    Logger::Blue   }, // 0 Green   
            { Logger::DarkGreen, Logger::DarkCyan,    Logger::Cyan   }, // 1 Green   
            { Logger::Green,     Logger::Cyan,        Logger::Cyan   }, // 2 Green   
            // ^ 0 blue       |   ^ 1 blue         |   ^ 2 blue         
         },
         {
            // 1 Red                                                    
            { Logger::DarkRed,   Logger::DarkPurple,  Logger::Purple }, // 0 Green   
            { Logger::DarkYellow,Logger::Gray,        Logger::Cyan   }, // 1 Green   
            { Logger::Yellow,    Logger::Green,       Logger::Cyan   }, // 2 Green   
            // ^ 0 blue       |   ^ 1 blue         |   ^ 2 blue         
         },
         {
            // 2 Red                                                    
            { Logger::Red,       Logger::Red,         Logger::Purple }, // 0 Green   
            { Logger::Yellow,    Logger::Red,         Logger::Purple }, // 1 Green   
            { Logger::Yellow,    Logger::Yellow,      Logger::White   },// 2 Green   
            // ^ 0 blue       |   ^ 1 blue         |   ^ 2 blue         
         }
      };

      constexpr bool IsReal = CT::Real<ScalarType>;
      constexpr ScalarType d3 {3};
      if constexpr (IsReal) {
         const auto rr = static_cast<::std::uint8_t>(Clamp01(r) * d3);
         const auto gg = static_cast<::std::uint8_t>(Clamp01(g) * d3);
         const auto bb = static_cast<::std::uint8_t>(Clamp01(b) * d3);
         return ColorMap[rr][gg][bb];
      }
      else {
         constexpr auto third = ::std::numeric_limits<ScalarType>::max() / d3;
         return ColorMap[r / third][g / third][b / third];
      }
   }
}