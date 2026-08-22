// Copyright (c) Orbbec Inc. All Rights Reserved.
// Licensed under the MIT License.

#pragma once

#include <sstream>
#include <spdlog/fmt/fmt.h>
#include "utils/PublicTypeHelper.hpp"

// format() is const, and format_to is qualified.
//
// fmt 10 made both mandatory: a non-const format() no longer matches the
// formatter concept, so every one of these silently stopped being used and the
// build fails inside fmt with "no matching member function for call to
// 'format'". Unqualified format_to also stopped resolving, because the argument
// is a fmt appender rather than something in namespace fmt.
//
// spdlog/fmt/fmt.h rather than spdlog/fmt/bundled/format.h: the bundled copy is
// not there when spdlog is used with SPDLOG_FMT_EXTERNAL, which is how ossia
// score builds it.
#define OB_LOG_FORMATTER(type)                                                                                  \
    namespace fmt {                                                                                             \
    template <> struct formatter<type> {                                                                        \
        constexpr auto parse(format_parse_context &ctx) -> decltype(ctx.begin()) {                              \
            return ctx.end();                                                                                   \
        }                                                                                                       \
        template <typename FormatContext>                                                                       \
        auto format(const type &input, FormatContext &ctx) const -> decltype(ctx.out()) {                       \
            std::ostringstream oss;                                                                             \
            oss << input;                                                                                       \
            return fmt::format_to(ctx.out(), "{}", oss.str());                                                  \
        }                                                                                                       \
    };                                                                                                          \
    }

OB_LOG_FORMATTER(OBFormat)
OB_LOG_FORMATTER(OBFrameType)
OB_LOG_FORMATTER(OBStreamType)
OB_LOG_FORMATTER(OBSensorType)
OB_LOG_FORMATTER(OBIMUSampleRate)
OB_LOG_FORMATTER(OBGyroFullScaleRange)
OB_LOG_FORMATTER(OBAccelFullScaleRange)
OB_LOG_FORMATTER(OBCameraParam)
OB_LOG_FORMATTER(OBCalibrationParam)
OB_LOG_FORMATTER(OBPoint3f)
OB_LOG_FORMATTER(OBPoint2f)
OB_LOG_FORMATTER(OBExtrinsic)
OB_LOG_FORMATTER(OBCameraIntrinsic)
OB_LOG_FORMATTER(OBCameraDistortion)
OB_LOG_FORMATTER(OBFilterConfigValueType)
OB_LOG_FORMATTER(OBExceptionType)
OB_LOG_FORMATTER(OBPlaybackStatus)
OB_LOG_FORMATTER(OBMultiDeviceSyncConfig)
OB_LOG_FORMATTER(OBDeviceSyncConfig)
OB_LOG_FORMATTER(OBDeviceAccessMode)
OB_LOG_FORMATTER(OBClockType)
