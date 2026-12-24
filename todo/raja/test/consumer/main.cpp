// Downstream consumer for the installed RAJA package: run a sequential
// RAJA::forall loop and call into the static library.
#include <cstdio>

#include "RAJA/RAJA.hpp"

int
main()
{
  constexpr std::size_t N = 16;
  double a[N];
  double b[N];

  for (std::size_t i = 0; i < N; ++i) {
    a[i] = static_cast<double>(i);
    b[i] = 0.0;
  }

  RAJA::forall<RAJA::seq_exec>(
      RAJA::RangeSegment(0, N),
      [=] RAJA_HOST_DEVICE(std::size_t i) { b[i] = a[i] * 2.0; });

  for (std::size_t i = 0; i < N; ++i) {
    if (b[i] != static_cast<double>(i) * 2.0) {
      std::fprintf(stderr, "RAJA seq_exec loop failed at index %zu\n", i);
      return 1;
    }
  }

  if (RAJA::release_unused_internal_memory() != 0) {
    std::fprintf(stderr, "host-only RAJA unexpectedly released device memory\n");
    return 1;
  }

  std::printf("RAJA seq_exec loop ok\n");
  return 0;
}
