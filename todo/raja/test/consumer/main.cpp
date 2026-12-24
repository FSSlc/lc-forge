// Downstream consumer for the installed RAJA package: run sequential and
// OpenMP RAJA::forall loops and call into the static library.
#ifndef _OPENMP
#error "RAJA's exported target did not enable OpenMP compilation"
#endif

#include <cstddef>
#include <cstdio>
#include <omp.h>

#include "RAJA/RAJA.hpp"

int
main()
{
  constexpr std::size_t N = 16;
  double* a = new double[N];
  double* b = new double[N];
  double* c = new double[N];

  for (std::size_t i = 0; i < N; ++i) {
    a[i] = static_cast<double>(i);
    b[i] = 0.0;
    c[i] = 0.0;
  }

  RAJA::forall<RAJA::seq_exec>(
      RAJA::RangeSegment(0, N),
      [=] RAJA_HOST_DEVICE(std::size_t i) { b[i] = a[i] * 2.0; });

  RAJA::forall<RAJA::omp_parallel_for_exec>(
      RAJA::RangeSegment(0, N),
      [=](std::size_t i) { c[i] = a[i] + 1.0; });

  int status = 0;
  for (std::size_t i = 0; i < N; ++i) {
    if (b[i] != static_cast<double>(i) * 2.0) {
      std::fprintf(stderr, "RAJA seq_exec loop failed at index %zu\n", i);
      status = 1;
      break;
    }
    if (c[i] != static_cast<double>(i) + 1.0) {
      std::fprintf(stderr, "RAJA omp_parallel_for_exec loop failed at index %zu\n", i);
      status = 1;
      break;
    }
  }

  if (status == 0 && RAJA::release_unused_internal_memory() != 0) {
    std::fprintf(stderr, "host-only RAJA unexpectedly released device memory\n");
    status = 1;
  }

  delete[] a;
  delete[] b;
  delete[] c;

  if (status == 0) {
    std::printf("RAJA seq_exec and OpenMP loops ok (max threads: %d)\n", omp_get_max_threads());
  }
  return status;
}
