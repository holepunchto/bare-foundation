#pragma once

#import <assert.h>
#import <js.h>

#import <Foundation/Foundation.h>

#import "registry.h"

static js_value_t *
bare_foundation_operation_queue_main_queue(js_env_t *env, js_callback_info_t *info) {
  int err;

  bare_foundation_registry_t *registry;
  err = js_get_callback_info(env, info, NULL, NULL, NULL, (void **) &registry);
  assert(err == 0);

  return bare_foundation_bridge(env, registry, [NSOperationQueue mainQueue]);
}

static js_value_t *
bare_foundation_operation_queue_current_queue(js_env_t *env, js_callback_info_t *info) {
  int err;

  bare_foundation_registry_t *registry;
  err = js_get_callback_info(env, info, NULL, NULL, NULL, (void **) &registry);
  assert(err == 0);

  return bare_foundation_bridge(env, registry, [NSOperationQueue currentQueue]);
}
