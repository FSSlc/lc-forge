// Downstream consumer for the installed umpire package: allocate and free
// memory through the default HOST allocator.
#include <cstdio>

#include "umpire/Allocator.hpp"
#include "umpire/ResourceManager.hpp"

int
main()
{
  auto& rm = umpire::ResourceManager::getInstance();
  umpire::Allocator alloc = rm.getAllocator("HOST");

  int* data = static_cast<int*>(alloc.allocate(4 * sizeof(int)));
  if (data == nullptr) {
    std::fprintf(stderr, "umpire host allocate returned nullptr\n");
    return 1;
  }

  data[0] = 42;
  const int value = data[0];
  alloc.deallocate(data);

  if (value != 42) {
    std::fprintf(stderr, "umpire host memory round trip failed\n");
    return 1;
  }

  std::printf("umpire host allocator ok\n");
  return 0;
}
