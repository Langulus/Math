[![Langulus::Math CI](https://github.com/Langulus/Math/actions/workflows/ci.yml/badge.svg)](https://github.com/Langulus/Math/actions/workflows/ci.yml)
# Langulus::Math

Include `<Langulus/Math/Tags.hpp>` when using general math tags such as
`Tags::Place` or `Tags::Size`. Vector and angle headers provide only component
tags; they no longer include the general tags transitively.

For vector and range serialization, include `<Langulus/Code.hpp>` for Flow
code or `<Langulus/Text.hpp>` for display text before the Math headers.
