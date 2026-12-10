#pragma once

#import <assert.h>
#import <bare.h>
#import <js.h>
#import <math.h>
#import <string.h>

#import <Foundation/Foundation.h>

#import "bridging.h"
#import "registry.h"
#import "values.h"

// The structs a value is made from, in the order of `BARE_FOUNDATION_VALUE_*`
// in JavaScript.
enum {
  bare_foundation_value_range = 0,
  bare_foundation_value_point = 1,
  bare_foundation_value_size = 2,
  bare_foundation_value_rect = 3,
};

static const char *
bare_foundation__value_encoding(uint32_t kind) {
  switch (kind) {
  case bare_foundation_value_range:
    return @encode(NSRange);
  case bare_foundation_value_point:
    return @encode(CGPoint);
  case bare_foundation_value_size:
    return @encode(CGSize);
  default:
    return @encode(CGRect);
  }
}

// `valueWithRange:`, and the factories of the geometry structs, which are
// `valueWithRect:` and its kind on macOS, and `valueWithCGRect:` and its kind
// on iOS. Each makes the value that `valueWithBytes:objCType:` makes from the
// struct.
static js_value_t *
bare_foundation_value_with(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 5;
  js_value_t *argv[5];

  bare_foundation_registry_t *registry;
  err = js_get_callback_info(env, info, &argc, argv, NULL, (void **) &registry);
  assert(err == 0);

  assert(argc >= 1);

  uint32_t kind;
  err = js_get_value_uint32(env, argv[0], &kind);
  assert(err == 0);

  static const char *names[][4] = {
    {"location", "length"},
    {"x", "y"},
    {"width", "height"},
    {"x", "y", "width", "height"},
  };

  size_t count = kind == bare_foundation_value_rect ? 4 : 2;

  assert(argc == count + 1);

  double fields[4];

  for (size_t i = 0; i < count; i++) {
    if (!bare_foundation__read_double(env, argv[i + 1], names[kind][i], &fields[i])) return NULL;

    if (kind == bare_foundation_value_range && !(fields[i] >= 0 && fields[i] == trunc(fields[i]) && fields[i] < 0x1p63)) {
      err = js_throw_range_errorf(env, NULL, "Expected a non-negative integer for '%s'", names[kind][i]);
      assert(err == 0);

      return NULL;
    }
  }

  js_value_t *result;

  @autoreleasepool {
    NSValue *value;

    switch (kind) {
    case bare_foundation_value_range: {
      NSRange range = NSMakeRange((NSUInteger) fields[0], (NSUInteger) fields[1]);
      value = [NSValue valueWithRange:range];
      break;
    }
    case bare_foundation_value_point: {
      CGPoint point = {fields[0], fields[1]};
      value = [NSValue valueWithBytes:&point objCType:@encode(CGPoint)];
      break;
    }
    case bare_foundation_value_size: {
      CGSize size = {fields[0], fields[1]};
      value = [NSValue valueWithBytes:&size objCType:@encode(CGSize)];
      break;
    }
    default: {
      CGRect rect = {{fields[0], fields[1]}, {fields[2], fields[3]}};
      value = [NSValue valueWithBytes:&rect objCType:@encode(CGRect)];
      break;
    }
    }

    result = bare_foundation_bridge(env, registry, value);
  }

  return result;
}

// `rangeValue`, and the getters of the geometry structs. Foundation raises for
// a value that holds another struct, which ends the process, so that throws.
static js_value_t *
bare_foundation_value_get(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 2;
  js_value_t *argv[2];

  bare_foundation_registry_t *registry;
  err = js_get_callback_info(env, info, &argc, argv, NULL, (void **) &registry);
  assert(err == 0);

  assert(argc == 2);

  void *handle;
  if (bare_foundation_read_tag(env, registry, argv[0], "handle", &handle) < 0) return NULL;

  uint32_t kind;
  err = js_get_value_uint32(env, argv[1], &kind);
  assert(err == 0);

  NSValue *value = (__bridge NSValue *) handle;

  if (strcmp(value.objCType, bare_foundation__value_encoding(kind)) != 0) {
    err = js_throw_type_errorf(env, NULL, "Value holds a %s", value.objCType);
    assert(err == 0);

    return NULL;
  }

  return bare_foundation_from_value(env, registry, value, NULL);
}
