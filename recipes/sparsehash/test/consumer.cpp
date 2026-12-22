// Downstream consumer for the installed sparsehash headers.
//
// Uses both the sparsehash/ include prefix and the legacy google/ one that
// upstream keeps for backwards compatibility.
#include <cstdio>

#include <google/dense_hash_map>
#include <sparsehash/dense_hash_map>
#include <sparsehash/sparse_hash_map>

int
main()
{
  google::dense_hash_map<int, int> dense;
  dense.set_empty_key(-1);
  dense[1] = 42;

  google::sparse_hash_map<int, int> sparse;
  sparse[2] = 7;

  if (dense[1] != 42 || sparse[2] != 7) {
    std::fprintf(stderr, "sparsehash lookup returned wrong values\n");
    return 1;
  }

  std::printf("sparsehash consumer ok\n");
  return 0;
}