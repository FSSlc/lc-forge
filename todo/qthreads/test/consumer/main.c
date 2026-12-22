// Downstream consumer for the installed qthreads package: initializes the
// runtime, forks a qthread and waits on its full/empty-bit result.
#include <qthread/qthread.h>

#include <stdio.h>
#include <stdlib.h>

static aligned_t worker(void *arg) {
  (void)arg;
  return 42;
}

int main(void) {
  aligned_t result = 0;

  if (qthread_initialize() != QTHREAD_SUCCESS) {
    fprintf(stderr, "qthread_initialize failed\n");
    return EXIT_FAILURE;
  }

  if (qthread_fork(worker, NULL, &result) != QTHREAD_SUCCESS) {
    fprintf(stderr, "qthread_fork failed\n");
    return EXIT_FAILURE;
  }

  if (qthread_readFF(NULL, &result) != QTHREAD_SUCCESS) {
    fprintf(stderr, "qthread_readFF failed\n");
    return EXIT_FAILURE;
  }

  if (result != 42) {
    fprintf(stderr, "unexpected qthread return value: %lu\n",
                 (unsigned long)result);
    return EXIT_FAILURE;
  }

  printf("qthreads consumer ok: %u shepherd(s)\n",
              (unsigned)qthread_num_shepherds());
  return EXIT_SUCCESS;
}
