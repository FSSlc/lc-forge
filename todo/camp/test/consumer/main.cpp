// Downstream consumer for the installed camp package: exercises the
// meta-programming headers and the host resource backend.
#include <camp/camp.hpp>
#include <camp/resource.hpp>

#include <cstdio>

int
main()
{
  camp::resources::Host host = camp::resources::Host::get_default();

  int* data = host.allocate<int>(4);
  if (data == nullptr) {
    std::fprintf(stderr, "camp host allocate returned nullptr\n");
    return 1;
  }

  data[0] = 42;
  int value = data[0];
  host.deallocate(data);

  if (value != 42) {
    std::fprintf(stderr, "camp host memory round trip failed\n");
    return 1;
  }

  std::printf("camp host resource ok\n");
  return 0;
}