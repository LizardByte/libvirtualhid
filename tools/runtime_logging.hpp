/**
 * @file tools/runtime_logging.hpp
 * @brief Forward optional runtime diagnostics to a logger owned by the host.
 */
#pragma once

// standard includes
#include <memory>
#include <string>
#include <utility>

// lib includes
#include <libvirtualhid/types.hpp>
#include <lizardbyte/common/logging.h>

namespace lvh::tools {
  /**
   * @brief Map a runtime diagnostic to its native logging severity.
   * @param level Severity supplied by the runtime.
   * @return Equivalent spdlog level.
   */
  inline spdlog::level::level_enum log_level(LogLevel level) {
    switch (level) {
      case LogLevel::debug:
        return spdlog::level::debug;
      case LogLevel::info:
        return spdlog::level::info;
      case LogLevel::warning:
        return spdlog::level::warn;
      case LogLevel::error:
        return spdlog::level::err;
    }
    return spdlog::level::err;
  }

  /**
   * @brief Keep the logger alive for as long as the runtime retains the callback.
   * @param sink Host destination. The examples leave standard output for device data.
   * @param minimum Lowest severity to forward. Mouse coordinates require debug logging.
   * @return Synchronous callback for RuntimeOptions::log_callback.
   */
  inline LogCallback make_runtime_log_callback(
    spdlog::sink_ptr sink = std::make_shared<spdlog::sinks::stderr_color_sink_mt>(),
    spdlog::level::level_enum minimum = spdlog::level::info
  ) {
    namespace logging = lizardbyte::common::logging;
    auto logger = logging::make_logger("libvirtualhid", {std::move(sink)});
    logger->set_level(minimum);
    return [logger = std::move(logger)](LogLevel level, const std::string &message) {
      logger->log(logging::external_source(), log_level(level), "{}", message);
    };
  }
}  // namespace lvh::tools
