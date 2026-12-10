#pragma once

#import <assert.h>
#import <js.h>

#import <Foundation/Foundation.h>

#import "registry.h"

static js_value_t *
bare_foundation_object_init(js_env_t *env, js_callback_info_t *info) {
  int err;

  bare_foundation_registry_t *registry;
  err = js_get_callback_info(env, info, NULL, NULL, NULL, (void **) &registry);
  assert(err == 0);

  js_value_t *result;

  @autoreleasepool {
    result = bare_foundation_bridge(env, registry, [[[NSObject alloc] init] autorelease]);
  }

  return result;
}

// The classes that the module wraps, most specific first.
#define BARE_FOUNDATION_CLASSES(V) \
  V(NSMutableAttributedString) \
  V(NSAttributedString) \
  V(NSNotificationCenter) \
  V(NSNotification) \
  V(NSOperationQueue) \
  V(NSProcessInfo) \
  V(NSRunLoop) \
  V(NSURLRequest) \
  V(NSUndoManager) \
  V(NSValue)

// The name of the class that the module wraps an object as, which is the most
// specific one it binds.
static js_value_t *
bare_foundation_object_wrapped_class(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 1;
  js_value_t *argv[1];

  bare_foundation_registry_t *registry;
  err = js_get_callback_info(env, info, &argc, argv, NULL, (void **) &registry);
  assert(err == 0);

  assert(argc == 1);

  void *handle;
  if (bare_foundation_read_tag(env, registry, argv[0], "handle", &handle) < 0) return NULL;

  const char *name = "NSObject";

#define V(type) \
  if ([(__bridge id) handle isKindOfClass:[type class]]) name = #type; \
  else

  BARE_FOUNDATION_CLASSES(V) {}
#undef V

  js_value_t *result;
  err = js_create_string_utf8(env, (const utf8_t *) name, -1, &result);
  assert(err == 0);

  return result;
}
