#pragma once

#import <assert.h>
#import <js.h>
#import <stdlib.h>

#import <Foundation/Foundation.h>

#import "bridging.h"
#import "registry.h"

typedef struct {
  js_env_t *env;
  js_ref_t *ref;
  js_threadsafe_function_t *threadsafe;
  bare_foundation_registry_t *registry;
} bare_foundation_observer_t;

static void
bare_foundation__observe(js_env_t *env, bare_foundation_observer_t *observer, NSNotification *notification) {
  int err;

  js_handle_scope_t *scope;
  err = js_open_handle_scope(env, &scope);
  assert(err == 0);

  js_value_t *fn;
  err = js_get_reference_value(env, observer->ref, &fn);
  assert(err == 0);

  js_value_t *global;
  err = js_get_global(env, &global);
  assert(err == 0);

  js_value_t *argv[1] = {bare_foundation_bridge(env, observer->registry, notification)};

  err = js_call_function(env, global, fn, 1, argv, NULL);

  // A block that throws is reported like an uncaught exception, because the
  // notification center carries on.
  if (err < 0) {
    js_value_t *exception;
    err = js_get_and_clear_last_exception(env, &exception);
    assert(err == 0);

    if (exception != NULL) {
      err = js_fatal_exception(env, exception);
      assert(err == 0);
    }
  }

  err = js_close_handle_scope(env, scope);
  assert(err == 0);
}

static void
bare_foundation__on_observe(js_env_t *env, js_value_t *function, void *context, void *data) {
  NSNotification *notification = (NSNotification *) data;

  if (env != NULL) bare_foundation__observe(env, context, notification);

  [notification release];
}

// The threadsafe function goes once every call queued on it has run, so the
// function is let go of on the thread of the environment.
static void
bare_foundation__on_observer_finalize(js_env_t *env, void *data, void *finalize_hint) {
  bare_foundation_observer_t *observer = data;

  int err = js_delete_reference(env, observer->ref);
  assert(err == 0);

  free(observer);
}

// Lives as long as the block that the notification center holds, which ends
// when the observer is removed.
@interface BareNotificationObserver : NSObject {
@public
  bare_foundation_observer_t *observer;
  NSThread *thread;
}

@end

@implementation BareNotificationObserver

- (void)dealloc {
  int err = js_release_threadsafe_function(observer->threadsafe, js_threadsafe_function_release);
  assert(err == 0);

  [thread release];

  [super dealloc];
}

// A notification is delivered on the thread it was posted on, or on the queue
// given, so it is passed to the thread of the environment when it is another.
- (void)observe:(NSNotification *)notification {
  if (NSThread.currentThread == thread) {
    bare_foundation__observe(observer->env, observer, notification);
  } else {
    [notification retain];

    int err = js_call_threadsafe_function(observer->threadsafe, notification, js_threadsafe_function_blocking);

    if (err < 0) [notification release];
  }
}

@end

static js_value_t *
bare_foundation_notification_center_init(js_env_t *env, js_callback_info_t *info) {
  int err;

  bare_foundation_registry_t *registry;
  err = js_get_callback_info(env, info, NULL, NULL, NULL, (void **) &registry);
  assert(err == 0);

  js_value_t *result;

  @autoreleasepool {
    result = bare_foundation_bridge(env, registry, [[[NSNotificationCenter alloc] init] autorelease]);
  }

  return result;
}

static js_value_t *
bare_foundation_notification_center_default_center(js_env_t *env, js_callback_info_t *info) {
  int err;

  bare_foundation_registry_t *registry;
  err = js_get_callback_info(env, info, NULL, NULL, NULL, (void **) &registry);
  assert(err == 0);

  return bare_foundation_bridge(env, registry, [NSNotificationCenter defaultCenter]);
}

static js_value_t *
bare_foundation_notification_center_add_observer_for_name(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 5;
  js_value_t *argv[5];

  bare_foundation_registry_t *registry;
  err = js_get_callback_info(env, info, &argc, argv, NULL, (void **) &registry);
  assert(err == 0);

  assert(argc == 5);

  void *handle;
  if (bare_foundation_read_tag(env, registry, argv[0], "handle", &handle) < 0) return NULL;

  js_value_t *result;

  @autoreleasepool {
    NSString *name;
    if (bare_foundation__read_nullable_string(env, argv[1], "name", &name) < 0) return NULL;

    id object;
    if (bare_foundation__read_nullable_type(env, registry, argv[2], "object", [NSObject class], &object) < 0) return NULL;

    id queue;
    if (bare_foundation__read_nullable_type(env, registry, argv[3], "queue", [NSOperationQueue class], &queue) < 0) return NULL;

    js_value_type_t type;
    err = js_typeof(env, argv[4], &type);
    assert(err == 0);

    if (type != js_function) {
      err = js_throw_type_errorf(env, NULL, "Expected a function for 'block'");
      assert(err == 0);

      return NULL;
    }

    bare_foundation_observer_t *observer = malloc(sizeof(bare_foundation_observer_t));

    observer->env = env;
    observer->registry = registry;

    err = js_create_reference(env, argv[4], 1, &observer->ref);
    assert(err == 0);

    err = js_create_threadsafe_function(env, NULL, 0, 1, bare_foundation__on_observer_finalize, NULL, observer, bare_foundation__on_observe, &observer->threadsafe);
    assert(err == 0);

    // An observer does not keep the process alive.
    err = js_unref_threadsafe_function(env, observer->threadsafe);
    assert(err == 0);

    BareNotificationObserver *target = [[[BareNotificationObserver alloc] init] autorelease];

    target->observer = observer;
    target->thread = [NSThread.currentThread retain];

    id token = [(__bridge NSNotificationCenter *) handle addObserverForName:name
                                                                     object:object
                                                                      queue:queue
                                                                 usingBlock:^(NSNotification *notification) {
                                                                   [target observe:notification];
                                                                 }];

    result = bare_foundation_bridge(env, registry, token);
  }

  return result;
}

static js_value_t *
bare_foundation_notification_center_remove_observer(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 2;
  js_value_t *argv[2];

  bare_foundation_registry_t *registry;
  err = js_get_callback_info(env, info, &argc, argv, NULL, (void **) &registry);
  assert(err == 0);

  assert(argc == 2);

  void *handle;
  if (bare_foundation_read_tag(env, registry, argv[0], "handle", &handle) < 0) return NULL;

  void *observer;
  if (bare_foundation_read_type(env, registry, argv[1], "observer", [NSObject class], &observer) < 0) return NULL;

  @autoreleasepool {
    [(__bridge NSNotificationCenter *) handle removeObserver:(__bridge id) observer];
  }

  return NULL;
}

static js_value_t *
bare_foundation_notification_center_post_notification_name(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 4;
  js_value_t *argv[4];

  bare_foundation_registry_t *registry;
  err = js_get_callback_info(env, info, &argc, argv, NULL, (void **) &registry);
  assert(err == 0);

  assert(argc == 4);

  void *handle;
  if (bare_foundation_read_tag(env, registry, argv[0], "handle", &handle) < 0) return NULL;

  @autoreleasepool {
    NSString *name;
    if (!bare_foundation__read_string(env, argv[1], "name", &name)) return NULL;

    id object;
    if (bare_foundation__read_nullable_type(env, registry, argv[2], "object", [NSObject class], &object) < 0) return NULL;

    NSDictionary *user_info;
    if (!bare_foundation__read_nullable_dictionary(env, registry, argv[3], &user_info)) return NULL;

    [(__bridge NSNotificationCenter *) handle postNotificationName:name object:object userInfo:user_info];
  }

  return NULL;
}
