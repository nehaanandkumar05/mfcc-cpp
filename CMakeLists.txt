cmake_minimum_required(VERSION 3.16)

project(mfcc-cpp)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(include)

# =====================================================
# MFCC Library
# =====================================================

add_library(mfcc
    src/mfcc.cpp
src/audio_frame.cpp
src/pre_emphasis.cpp
src/window.cpp
src/fft.cpp
src/spectrum.cpp
src/mel_filterbank.cpp
src/log_energy.cpp
src/dct.cpp
src/delta.cpp
src/delta_delta.cpp
src/cmn.cpp
src/lifter.cpp
src/feature_vector.cpp
src/wav.cpp
)

# =====================================================
# Window Test
# =====================================================

add_executable(test_window
    tests/test_window.cpp
)

target_link_libraries(test_window
    mfcc
)

# =====================================================
# Pre-emphasis Test
# =====================================================

add_executable(test_pre_emphasis
    tests/test_pre_emphasis.cpp
)

target_link_libraries(test_pre_emphasis
    mfcc
)

# =====================================================
# Audio Frame Test
# =====================================================

add_executable(test_audio_frame
    tests/test_audio_frame.cpp
)

target_link_libraries(test_audio_frame
    mfcc
)

# =====================================================
# FFT Test
# =====================================================

add_executable(test_fft
    tests/test_fft.cpp
)

target_link_libraries(test_fft
    mfcc
)


# =====================================================
# Spectrum Test
# =====================================================

add_executable(test_spectrum
    tests/test_spectrum.cpp
)

target_link_libraries(test_spectrum
    mfcc
)

# =====================================================
# Mel Filter Bank Test
# =====================================================

add_executable(test_mel
    tests/test_mel.cpp
)

target_link_libraries(test_mel
    mfcc
)

# =====================================================
# Complete MFCC Example
# =====================================================

add_executable(extract_mfcc
    examples/extract_mfcc.cpp
)

target_link_libraries(extract_mfcc
    mfcc
)

# Log Energy
add_executable(test_log_energy
    tests/test_log_energy.cpp
)

target_link_libraries(test_log_energy
    mfcc
)

add_executable(test_dct
    tests/test_dct.cpp
)

target_link_libraries(test_dct
    mfcc
)
add_executable(test_mfcc
    tests/test_mfcc.cpp
)

target_link_libraries(test_mfcc
    PRIVATE
    mfcc
)
add_executable(test_lifter
    tests/test_lifter.cpp
)

target_link_libraries(test_lifter
    PRIVATE
    mfcc
)