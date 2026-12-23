/*
 *  Copyright (C) 2026 Team Kodi
 *  This file is part of Kodi - https://kodi.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#pragma once

#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <string>

#if defined(__ANDROID__)
#include <sys/system_properties.h>
#endif

struct dvfp;

// Owns one libdvfelplay session. Use only from the MediaCodec input thread.
class CAndroidFEL
{
public:
  enum class Result
  {
    UNFILTERED,
    FILTERED,
    FALLBACK,
    ERROR
  };

  CAndroidFEL(int width, int height) : m_width(width), m_height(height) {}
  ~CAndroidFEL();
  CAndroidFEL(const CAndroidFEL&) = delete;
  CAndroidFEL& operator=(const CAndroidFEL&) = delete;

  static bool IsAvailable();

  // onn 4K Pro (jarvis2): SurfaceFlinger skips a vsync when the previous present fence has
  // not signalled by the time it wakes up, and at 23.976/24 Hz every skip drops a video
  // frame. While Kodi's GUI layer is composed by the GPU, SurfaceFlinger wakes
  // debug.sf.early_gl_phase_offset_ns after the vsync: the vendor value (1 ms) is too early
  // for the Dolby Vision path (fence 2-5 ms after the vsync), and about a third of the
  // frames are lost. The dvfel Magisk module raises it at boot. Below 4 ms, FEL keeps the
  // current refresh rate instead.
  static bool RefreshRateSwitchSafe()
  {
    return std::atoll(Property("debug.sf.early_gl_phase_offset_ns").c_str()) >= 4000000;
  }

  Result Prepare(const uint8_t* input, size_t size, const uint8_t*& output, size_t& outputSize);
  void Commit(int64_t mediaCodecPtsUs);
  void Drop();
  void Flush();
  bool IsActive() const { return m_handle != nullptr; }

private:
  // Empty when unset (and in the host tests)
  static std::string Property([[maybe_unused]] const char* name)
  {
#if defined(__ANDROID__)
    char value[PROP_VALUE_MAX] = {};
    if (__system_property_get(name, value) > 0)
      return value;
#endif
    return {};
  }

  dvfp* m_handle{nullptr};
  int m_width;
  int m_height;
  bool m_pending{false};
};
