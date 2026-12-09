#pragma once

#import <assert.h>
#import <js.h>

#import <Foundation/Foundation.h>

#import "bridging.h"
#import "registry.h"
#import "values.h"

static js_value_t *
bare_foundation_notification_init(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 3;
  js_value_t *argv[3];

  bare_foundation_registry_t *registry;
  err = js_get_callback_info(env, info, &argc, argv, NULL, (void **) &registry);
  assert(err == 0);

  assert(argc == 3);

  js_value_t *result;

  @autoreleasepool {
    NSString *name;
    if (!bare_foundation__read_string(env, argv[0], "name", &name)) return NULL;

    id object;
    if (bare_foundation__read_nullable_type(env, registry, argv[1], "object", [NSObject class], &object) < 0) return NULL;

    NSDictionary *user_info;
    if (!bare_foundation__read_nullable_dictionary(env, registry, argv[2], &user_info)) return NULL;

    NSNotification *notification = [[[NSNotification alloc] initWithName:name object:object userInfo:user_info] autorelease];

    result = bare_foundation_bridge(env, registry, notification);
  }

  return result;
}

static js_value_t *
bare_foundation_notification_name(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 1;
  js_value_t *argv[1];

  bare_foundation_registry_t *registry;
  err = js_get_callback_info(env, info, &argc, argv, NULL, (void **) &registry);
  assert(err == 0);

  assert(argc == 1);

  void *handle;
  if (bare_foundation_read_tag(env, registry, argv[0], "handle", &handle) < 0) return NULL;

  js_value_t *result;

  @autoreleasepool {
    err = js_create_string_utf8(env, (const utf8_t *) ((__bridge NSNotification *) handle).name.UTF8String, -1, &result);
    assert(err == 0);
  }

  return result;
}

static js_value_t *
bare_foundation_notification_object(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 1;
  js_value_t *argv[1];

  bare_foundation_registry_t *registry;
  err = js_get_callback_info(env, info, &argc, argv, NULL, (void **) &registry);
  assert(err == 0);

  assert(argc == 1);

  void *handle;
  if (bare_foundation_read_tag(env, registry, argv[0], "handle", &handle) < 0) return NULL;

  js_value_t *result;

  @autoreleasepool {
    result = bare_foundation_bridge(env, registry, ((__bridge NSNotification *) handle).object);
  }

  return result;
}

// Read only, as the dictionary can hold only Foundation values. An object
// without a JavaScript value is passed to the function in the last argument.
static js_value_t *
bare_foundation_notification_user_info(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 2;
  js_value_t *argv[2];

  bare_foundation_registry_t *registry;
  err = js_get_callback_info(env, info, &argc, argv, NULL, (void **) &registry);
  assert(err == 0);

  assert(argc == 2);

  void *handle;
  if (bare_foundation_read_tag(env, registry, argv[0], "handle", &handle) < 0) return NULL;

  js_value_t *result;

  @autoreleasepool {
    NSDictionary *user_info = ((__bridge NSNotification *) handle).userInfo;

    if (user_info == nil) {
      err = js_get_null(env, &result);
      assert(err == 0);
    } else {
      result = bare_foundation__from_dictionary(env, registry, user_info, argv[1]);
    }
  }

  return result;
}
