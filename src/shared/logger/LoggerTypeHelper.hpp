#pragma once

#include <sstream>
#include <spdlog/fmt/bundled/format.h>
#include "utils/PublicTypeHelper.hpp"

#define OB_LOG_FORMATTER(type)                                                                                       \
    template <> struct fmt::formatter<type> {                                                                         \
        constexpr auto parse(format_parse_context &ctx) -> decltype(ctx.begin()) {                                    \
            return ctx.end();                                                                                         \
        }                                                                                                             \
template <typename FormatContext> auto format(const type &input, FormatContext &ctx) -> decltype(format_to(ctx.out(), "ok")){ \
            return format_to(ctx.out(), "ok");                                                             \
        }                                                                                                             \
    };


