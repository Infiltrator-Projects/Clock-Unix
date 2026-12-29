// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 1993-2026 Shannon Smith
#pragma once
#include "format.hpp"

namespace dial {

constexpr bool valid(Input) noexcept { return true; }


// Mathematical floor keeps the fractional second before the epoch at -1.
using Reading = Time;
constexpr Reading read(Input x) noexcept { return floor_div(x.us,second); }
constexpr std::uint32_t next(Input x) noexcept
{
    return milliseconds(second - modulo(x.us,second));
}
static_assert(read({-1,0,false,0,0}) == -1);

inline void write(Text &out, Reading v, bool, const char *) noexcept
{
    if (v < 0) out.put('-');
    out.number(static_cast<std::uint64_t>(v < 0 ? -v : v));
}
} // namespace dial
