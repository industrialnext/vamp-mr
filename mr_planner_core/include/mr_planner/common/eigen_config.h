// Project-wide Eigen ABI contract. mr_planner_core force-includes this header
// as a PUBLIC compile option, so every consumer (core, plugins, bindings, the
// ROS wrapper, robot packages) compiles Eigen with the same alignment and
// allocator settings. Do not repeat these macros in package CMakeLists.
//
// The prebuilt VAMP engine runs under AVX2 with Eigen's handmade allocator.
// EIGEN_MALLOC_ALREADY_ALIGNED=1 would free engine allocations with libc free
// and corrupt the heap across the boundary.
#pragma once
#define EIGEN_MAX_ALIGN_BYTES 16
#define EIGEN_MAX_STATIC_ALIGN_BYTES 0
#define EIGEN_MALLOC_ALREADY_ALIGNED 0
