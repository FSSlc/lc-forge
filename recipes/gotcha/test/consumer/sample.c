#include <gotcha/gotcha.h>

static gotcha_wrappee_handle_t orig_retx_handle;

static int retx_wrapper(int x) {
  typeof(&retx_wrapper) orig = gotcha_get_wrappee(orig_retx_handle);
  if (!orig) return -1;
  return orig(x) + 1;
}

int retX(int x) { return x; }

static struct gotcha_binding_t bindings[] = {
    {"retX", retx_wrapper, &orig_retx_handle},
};

int sample_init(void) {
  return gotcha_wrap(bindings, 1, "gotcha_consumer_tool") == GOTCHA_SUCCESS ? 0
                                                                            : 1;
}
