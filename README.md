[![Langulus::Math CI](https://github.com/Langulus/Math/actions/workflows/ci.yml/badge.svg)](https://github.com/Langulus/Math/actions/workflows/ci.yml)

# Langulus::Math

Langulus::Math provides fixed-size numerical types, geometry, and procedural
math for the Langulus framework. You can use its types directly in C++, or
expose them to Langulus reflection, type-erased containers, and Flow scripts.
It uses Langulus::SIMD for many lane-wise operations and is **NOT** a standalone,
dependency-free linear algebra library.

## Getting started

Link the `LangulusMath` CMake target and include the headers for the types you
use. The build requires CMake 3.30 or newer and a compiler with the C++26 support
required by Langulus::Core. The target brings in `LangulusSIMD` and `LangulusFlow`.

```cpp
#include <Langulus/Math/Vector.hpp>
#include <Langulus/Math/Range.hpp>

namespace math = Langulus::Math;

void example() {
    const math::Vec3f displacement {3.f, 4.f, 0.f};
    const auto distance = displacement.Length();      // 5
    const auto direction = displacement.Normalize();  // {0.6, 0.8, 0}
    const auto yx = displacement.yx();                // {4, 3}

    const math::Range3f bounds {math::Vec3f {0.f}, math::Vec3f {5.f}};
    const bool inside = bounds.ContainsHalfClosed(displacement); // true
}
```

## Main features

- **Typed, fixed-size math.** Vectors, matrices, quaternions, ranges, colors, and
  angles have concrete types and common aliases. Many operations are `constexpr`
  where their operands and implementation allow it.
- **Lane-wise SIMD and shader-style operations.** Vectors support scalar
  broadcasting, swizzles, arithmetic and comparisons, plus explicit horizontal
  reductions. SIMD coverage depends on the operand types and build target.
- **Spatial and procedural tools.** Build transforms, work with bounds and
  geometric primitives, compute point-to-shape distances, and generate random
  values or procedural hashes.
- **Reflection and scripting.** Supported types have reflected names and traits,
  can be constructed from descriptors, and can participate in Flow dispatch.
  Vector and range serialization distinguishes precision-preserving Flow code
  from compact display text.

## Operation catalogue

### Scalars, vectors, and transforms

| Category | Types and operations | Notes |
| --- | --- | --- |
| [Numbers](./include/Langulus/Math/Number.hpp) | `TNumber<T>`, arithmetic, remainder, comparisons, shifts, XOR; [descriptor `Infinity`](./include/Langulus/Numbers/Infinity.hpp) | A reflected scalar wrapper; separate from the descriptor representation of infinity. |
| [Arithmetic helpers](./include/Langulus/Functions/Arithmetics.hpp) | `Abs`, `Sign`, `Positive`, `Round`, `Floor`, `Floori`, `Ceil`, `Ceili`, `Frac`, `Mod`, `Sq`, `Sqrt`, `Pow`, `Exp`, `Exp2`, `Min`, `Max`, `Clamp`, `ClampRev`, `Saturate`, `Center`, `Sum`, `KahanSum` | Scalar operations and forwarding to compatible types where supported. `Saturate` clamps to `[0, 1]`; `KahanSum` performs compensated accumulation. |
| [Angles](./include/Langulus/Math/Angle.hpp) and [trigonometry](./include/Langulus/Functions/Trigonometry.hpp) | `Degrees`, `Radians`, `Yaw`, `Pitch`, `Roll`, `_deg`, `_rad`, `DegToRad`, `RadToDeg`, `Sin`, `Cos`, `Atan`, `Atan2`; constants such as `PI`, `TAU`, `HALFPI`, and `GOLDEN_ANGLE` | Angles carry their unit; yaw, pitch, and roll also carry an axis tag. |
| [Vector operators and access](./include/Langulus/Math/Vector.hpp) | `TVector<T, N>`, `Vec1` through `Vec4` and their numeric variants; scalar and vector arithmetic, integer shifts and XOR, comparison, indexing, `AsCast`, `Swz<...>()`, named swizzles such as `yx()` and `xyz()` | Named swizzles select available `x`, `y`, `z`, and `w` lanes; mutable swizzles can be assigned to. Relational operators compare all lanes rather than sorting lexicographically. |
| Vector math | `Length`, `LengthSquared`, `Distance`, `Dot`, `Dot2`, `Cross`, `Normalize`, `Volume`, `HMin`, `HMax`, `HSum`, `HMul`, `Sort`, `Warp`; component-wise rounding, sign, clamping, min/max, fraction, remainder, power, root, exponential, sine, and cosine | `Cross` uses the first three components; vector normalization requires a multi-component real vector. `Langulus::Axes` provides basis and direction constants. |
| [Interpolation](./include/Langulus/Functions/Arithmetics.hpp) | `Lerp`, `Cerp`, `CerpTan`, `Step`, `SmoothStep` | Linear interpolation, cubic interpolation with sample points or explicit tangents, and threshold/smoothing helpers. |
| [Matrices](./include/Langulus/Math/Matrix.hpp) | `TMatrix<T, Cols, Rows>`, `Mat2`/`Mat3`/`Mat4` and numeric variants; row and column access, matrix/vector products, arithmetic with scalars, `Identity`, `Null`, `Determinant`, `Transpose`, `Cofactor`, `Adjoint`, `Invert` | Column-based storage. Several operations require a square matrix; inversion is implemented for 2x2, 3x3, and 4x4 matrices. |
| [Transforms and projections](./include/Langulus/Math/Matrix.hpp) | `LookAt`, `Rotate`, `RotateAxis`, `Translate`, `Scale`; `Matrix::From`, `Matrix::PerspectiveFOV`, `Matrix::PerspectiveRegion`, `Matrix::Orthographic` | Build transforms and read back axes, position, or scale. Include `<Langulus/Math/Quaternion.hpp>` for quaternion-based `Matrix::From`. |
| [Quaternions](./include/Langulus/Math/Quaternion.hpp) | `TQuaternion<T>`, `Quat`, `Quatf`, `Quatd`; `FromAxis`, `FromAngle`, `LookAt`, `Conjugate`, `Normalize`, multiplication, basis directions, matrix conversion | Compose rotations or rotate vectors. |

### Bounds, geometry, and scene types

| Category | Types and operations | Notes |
| --- | --- | --- |
| [Ranges](./include/Langulus/Math/Range.hpp) | `TRange<Point>`, `Range1` through `Range4` and numeric variants; `GetMin`, `GetMax`, `Length`, `Center`, `Embrace`, `Intersect`, `Contains`, `ContainsHalfClosed`, `Clamp`, `ClampRev`, bounding union (`\|`), endpoint arithmetic | Use scalar or vector bounds. `ContainsHalfClosed` excludes the upper endpoint. |
| [Shape and topology types](./include/Langulus/Primitives/) | Boxes and rounded boxes, spheres and ellipsoids, cones, cylinders and capped cylinders, tori, planes, rays, frusta, polygons, lines, line loops/strips, triangles, and triangle strips/fans | Primitive and topology types have their own headers. Plane normalization and flipping, frustum construction from a view-projection matrix, and 3D frustum/AABB intersection are available. |
| [Point-to-shape distances](./include/Langulus/SignedDistance/) | `SignedDistance` overloads for boxes, rounded boxes, spheres, cones, cylinders, capped cylinders, tori, planes, line segments, and triangles | Shape and dimension determine the overload. Not every result is signed: the line-segment overload, for example, returns a non-negative distance. |
| [Normals](./include/Langulus/Math/Normal.hpp), [scales](./include/Langulus/Math/Scale.hpp), [samplers](./include/Langulus/Math/Sampler.hpp), and [forces](./include/Langulus/Math/Force.hpp) | `TNormal`, `TScale`, `TSampler`, `TForce` | Semantic vector types for unit directions, scaling (defaulting to one), sampling coordinates, and level-aware forces. A sampler vector stores coordinates; it does not fetch texels. |
| [Levels](./include/Langulus/Math/Level.hpp) and [adaptive values](./include/Langulus/Math/Adaptive.hpp) | `Level`, `Adaptive<T>`, `GetFactor`, `GetRefPoint`, `GetMidref`, level-aware arithmetic and comparisons | Convert values between scales and compare or combine adaptive values at a common reference level. |
| [Instances](./include/Langulus/Math/Instance.hpp) and [level of detail](./include/Langulus/Math/LOD.hpp) | `TInstance`, `LOD`; model/view transforms, position and velocity projection, bounds, and distance-based LOD indexing | Scene helpers built on vectors, quaternions, ranges, frusta, and `Level`. |
| [State gradients](./include/Langulus/Math/Gradient.hpp) | `TGradient<T, N>`, `Current`, `Previous`, `Update`, `Revert`, `Delta`, `Project`, `Reset`, `Sum` | Fixed-size history of values, not a color ramp or a symbolic derivative. |

### Color, procedural generation, and Flow

| Category | Types and operations | Notes |
| --- | --- | --- |
| [Color](./include/Langulus/Math/Color.hpp) | `TColor`, `RGB24`/`RGBA32`, `RGB96`/`RGBA128`, tagged color/depth components, `MakeOpaque`, named colors, BT.601/BT.709 luma weights | Integer color addition, subtraction, and multiplication use saturation; floating-point RGB/RGBA variants are available. |
| [Mapping modes](./include/Langulus/Math/Mapping.hpp) | `MapModeType`; `MapMode::Auto`, `World`, `Model`, `Projector`, `Screen`, `Primitive`, `Triplanar`, `Cube`, `Face`, `Pack`, `AdaptivePack`, `Contour`, `Unfold`, `Custom` | Describes the requested mapping; does not execute the projection or unwrap. |
| [Random numbers](./include/Langulus/Math/MersenneTwister.hpp) | `MersenneTwister` (`RNG`), `Get<T>()`, `Get(min, max)` | Integer and real sampling, including caller-supplied bounds. |
| [Procedural hashes](./include/Langulus/Randomness/Hashes.hpp) | `THoskins::Hash`, `THoskins::Hash<true>`, `SinHash`, `IntHash` | Numeric hash helpers for procedural generation, with GLSL source for supported Hoskins variants. |
| [Reflection and tags](./include/Langulus/Math/Export.hpp) | `RegisterTags`, `RegisterVerbs`, and registration functions for vectors, ranges, normals, colors, numbers, angles, and primitives | Register the names and verbs your Flow code uses before parsing. Available tags include vector/color components and semantic tags for transforms, position, size, motion, and interpolation. |
| [Flow verbs](./include/Langulus/Verbs/) | `Add`, `Multiply`, `Modulate`, `Exponent`, `Randomize`, `Lerp`, `Cerp`, `Move` | Reflected verb types; which operands and execution paths are supported depends on the verb and context. |

## Tests

Enable `LANGULUS_OPTION_TESTING` to build `LangulusMathTest` and
`LangulusMathReflectionTest`. The suites cover arithmetic helpers, vectors,
ranges, colors, matrices, quaternions, type reflection, and Flow parsing.

```sh
ctest --test-dir <build-directory> -R "^LangulusMath(Reflection)?Test$" --output-on-failure
```

## Considerations
Langulus::Math's current API is likely to change drastically. A lot more functions remain to be added, more tests need to be written, and they are likely going to spark radical changes in the API.

> [!WARNING]
> **I have no academic background in mathematics!** There are risks that some math functions are wrong. Make sure you report mistakes, and I will immediately fix them. I'm always learning!

## Community feedback
I would love feedback and suggestions, please feel free to join the [forum](https://github.com/Langulus/Math/discussions).
However it should be stated clearly, that Langulus is primarily a personal project that I've been developing for over 15 years, and is aiming primarily at satisfying my own requirements.
As such, ideas and suggestions may not be necessarily implemented by [me](https://github.com/Epixu), unless I find them exceedingly useful.
If you really need me to add or improve something that isn't on my daily agenda, you should consider sponsoring me.
