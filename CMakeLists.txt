cmake_minimum_required(VERSION 3.30)
project(LangulusMath
   VERSION         1.0.0
   DESCRIPTION     "Langulus math library"
   HOMEPAGE_URL    https://langulus.com
)

# Check if this project is built as standalone, or a part of something else		
if (PROJECT_IS_TOP_LEVEL OR NOT LANGULUS)
   set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${PROJECT_BINARY_DIR}/bin)
   set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${PROJECT_BINARY_DIR}/bin)
   set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${PROJECT_BINARY_DIR}/lib)
   include(LangulusUtilities.cmake)
   fetch_langulus_module(SIMD GIT_TAG wip)
   fetch_langulus_module(Flow GIT_TAG wip)
endif()

# Build and install Math library												
add_langulus_library(LangulusMath
   SOURCES  $<TARGET_OBJECTS:LangulusLogger>
            $<TARGET_OBJECTS:LangulusReflection>
            $<TARGET_OBJECTS:LangulusFractalloc>
            $<TARGET_OBJECTS:LangulusPercist>
            $<TARGET_OBJECTS:LangulusSIMD>
            $<TARGET_OBJECTS:LangulusAnnies>
            $<TARGET_OBJECTS:LangulusFlow>
            source/Colors/TColor.cpp
            source/Numbers/TAngle.cpp
            source/Numbers/TNumber.cpp
            source/Primitives/Primitive.cpp
            source/Ranges/TRange.cpp
            source/Vectors/TNormal.cpp
            source/Vectors/TVector.cpp
            source/Export.cpp
)

target_include_directories(LangulusMath 
   PUBLIC	include
)

target_link_libraries(LangulusMath
   PUBLIC   LangulusSIMD
            LangulusFlow
)

target_compile_definitions(LangulusMath
   PRIVATE  LANGULUS_EXPORT_ALL
)

if(LANGULUS_OPTION_TESTING)
   enable_testing()
   #todo add this to the main test
   add_langulus_test(LangulusMathReflectionTest
      SOURCES test/TestReflection.cpp
      LIBRARIES LangulusMath
   )
   add_subdirectory(test)
endif()
