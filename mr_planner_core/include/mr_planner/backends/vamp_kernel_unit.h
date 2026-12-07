#pragma once

// One VAMP robot's kernel unit: VampInstance<Robot> plus the three member
// templates its consumers call (fkcc, fkcc_attach, sphere_fk).
//
// The generated robot header is ~575k lines, so a consumer that instantiates
// these pays minutes per translation unit. Compile them once in a library TU
// with MR_PLANNER_VAMP_KERNELS_DEFINE, and declare them in a small header with
// MR_PLANNER_VAMP_KERNELS_EXTERN; consumers then link the library instead of
// re-codegening.
//
// Both macros carry the same parameter list on purpose: the declaration and the
// definition cannot drift apart.
//
// Usage:
//   header:  #include "<robot>.hh"          // the struct must be declared
//            #include <mr_planner/backends/vamp_kernel_unit.h>
//            MR_PLANNER_VAMP_KERNELS_EXTERN(vamp::robots::MyRobot);
//   library: #include "<robot>.hh"
//            #include "<robot>_link_mapping.hh"  // if one exists
//            #include <mr_planner/backends/vamp_kernel_unit.h>
//            MR_PLANNER_VAMP_KERNELS_DEFINE(vamp::robots::MyRobot);
//
// The rake width is vamp::FloatVectorWidth, so every translation unit in one
// program must compile with the same -march.

#include <mr_planner/backends/vamp_instance.h>

#define MR_PLANNER_VAMP_KERNELS_EXTERN(Robot)                                          \
  extern template class VampInstance<Robot>;                                           \
  extern template bool Robot::fkcc<vamp::FloatVectorWidth>(                            \
      const vamp::collision::Environment<vamp::FloatVector<vamp::FloatVectorWidth>> &,  \
      const Robot::ConfigurationBlock<vamp::FloatVectorWidth> &) noexcept;             \
  extern template bool Robot::fkcc_attach<vamp::FloatVectorWidth>(                     \
      const vamp::collision::Environment<vamp::FloatVector<vamp::FloatVectorWidth>> &,  \
      const Robot::ConfigurationBlock<vamp::FloatVectorWidth> &) noexcept;             \
  extern template void Robot::sphere_fk<vamp::FloatVectorWidth>(                       \
      const Robot::ConfigurationBlock<vamp::FloatVectorWidth> &,                       \
      Robot::Spheres<vamp::FloatVectorWidth> &) noexcept

// Member templates first: the class instantiation below then reuses them
// instead of instantiating them implicitly.
#define MR_PLANNER_VAMP_KERNELS_DEFINE(Robot)                                          \
  template bool Robot::fkcc<vamp::FloatVectorWidth>(                                   \
      const vamp::collision::Environment<vamp::FloatVector<vamp::FloatVectorWidth>> &,  \
      const Robot::ConfigurationBlock<vamp::FloatVectorWidth> &) noexcept;             \
  template bool Robot::fkcc_attach<vamp::FloatVectorWidth>(                            \
      const vamp::collision::Environment<vamp::FloatVector<vamp::FloatVectorWidth>> &,  \
      const Robot::ConfigurationBlock<vamp::FloatVectorWidth> &) noexcept;             \
  template void Robot::sphere_fk<vamp::FloatVectorWidth>(                              \
      const Robot::ConfigurationBlock<vamp::FloatVectorWidth> &,                       \
      Robot::Spheres<vamp::FloatVectorWidth> &) noexcept;                              \
  template class VampInstance<Robot>
