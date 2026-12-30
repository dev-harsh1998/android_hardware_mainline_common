/*
 * SPDX-FileCopyrightText: The LineageOS Project
 * SPDX-License-Identifier: Apache-2.0
 */

#pragma once

#include <atomic>
#include <cstdint>

namespace aidl::android::hardware::audio::core::mainline {

// One counter shared by the module and its readers. Odd generations are
// muted. A mute followed by an unmute during a read still changes the
// generation, while repeating the current setting leaves it alone.
class MicMute {
  public:
    void Set(bool muted) {
        uint64_t generation = Snapshot();
        while (Muted(generation) != muted) {
            if (generation_.compare_exchange_weak(generation, generation + 1)) return;
        }
    }

    uint64_t Snapshot() const { return generation_.load(); }
    bool IsMuted() const { return Muted(Snapshot()); }
    bool MutedSince(uint64_t before) const { return Muted(before) || Snapshot() != before; }

  private:
    static bool Muted(uint64_t generation) { return (generation & 1) != 0; }

    std::atomic<uint64_t> generation_ = 0;
};

}  // namespace aidl::android::hardware::audio::core::mainline
