// c++ -std=c++17 -Isrc/common tests/video_frame_cadence_test.cpp -o cadence-test
#include "video_frame_cadence.h"

#include <iostream>

int main() {
  constexpr int64_t start_us = 1'000'000;
  for (const int fps : {30, 60, 120}) {
    minirtc::VideoFrameCadence cadence;
    const int64_t interval_us = 1'000'000 / fps;
    const int64_t next_us = start_us + interval_us;

    // After an idle frame, use the faster interval without admitting a burst.
    if (!cadence.Accept(start_us, 5) ||
        cadence.Accept(start_us + interval_us / 2, fps) ||
        !cadence.Accept(next_us, fps) ||
        cadence.Accept(next_us, fps) ||
        !cadence.Accept(next_us + interval_us, fps)) {
      std::cerr << "Failed to resume at " << fps << " fps\n";
      return 1;
    }

    // A long capture pause must not build up a backlog of overdue frames.
    const int64_t resumed_us = start_us + 2'000'000;
    if (!cadence.Accept(resumed_us, fps) ||
        cadence.Accept(resumed_us + 1'000, fps) ||
        !cadence.Accept(resumed_us + interval_us, fps)) {
      std::cerr << "Unexpected admission after capture pause at " << fps << " fps\n";
      return 1;
    }
  }
  return 0;
}
